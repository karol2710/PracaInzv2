#!/usr/bin/env python3
"""One-time Stage 71 bootstrap. Run as cluster administrator, NOT as API SA.
Existing Stage 63B role definitions are not replaced with empty roles.
The script verifies the two old admission expressions before extending them.
It revokes new RBAC bindings if admission/authorization smoke tests fail.
"""
import copy
import datetime
import json
import pathlib
import subprocess
import sys
import time

BASE = pathlib.Path(__file__).resolve().parent
ACTOR = 'system:serviceaccount:admin-api:admin-api-sa'
GROUP = 'rbac.authorization.k8s.io'
SUBJECT = {'kind':'ServiceAccount','name':'admin-api-sa','namespace':'admin-api'}
MANUAL = 'platform-manual-deployer'
MANAGEMENT = 'platform-client-management-resources'
NAMESPACES = 'platform-client-management-delete'
PVS = 'platform-client-management-pvs'
SCHEDULES = 'platform-client-management-schedules'
NEW = 'admin-api-client-rbac-auto'


def run(*args, data=None, check=True):
    p = subprocess.run(['kubectl', *args], input=data, text=True, capture_output=True)
    if check and p.returncode:
        raise RuntimeError('kubectl ' + ' '.join(args) + ': ' + p.stderr.strip())
    return p


def get(*args):
    return json.loads(run('get', *args, '-o', 'json').stdout)


def canonical_subjects(subjects):
    return [{k:v for k,v in x.items() if not (k=='apiGroup' and not v)} for x in subjects]


def check_binding(obj, name, kind):
    if obj['metadata']['name'] != name or obj.get('roleRef') != {'apiGroup':GROUP,'kind':kind,'name':name} or canonical_subjects(obj.get('subjects',[])) != [SUBJECT]:
        raise RuntimeError('Unexpected binding: '+obj['metadata']['name'])
    if obj['metadata'].get('deletionTimestamp'):
        raise RuntimeError('Terminating binding: '+name)


def verify_role(obj):
    if obj.get('aggregationRule') or obj['metadata'].get('deletionTimestamp') or any(k.startswith('rbac.authorization.k8s.io/aggregate-to-') for k in obj['metadata'].get('labels',{})):
        raise RuntimeError('Unexpected aggregate/terminating role: '+obj['metadata']['name'])


def can_i(verb, resource, want, *extra):
    p=run('auth','can-i',verb,resource,'--as='+ACTOR,*extra,check=False)
    if p.stdout.strip()!=want:
        raise RuntimeError(f'Expected {want} for {verb} {resource}; got {p.stdout.strip()} {p.stderr.strip()}')


def dry_replace(obj, should_allow=True, expected=''):
    meta = obj['metadata']
    base = '/apis/rbac.authorization.k8s.io/v1'
    if obj['kind'] == 'ClusterRole':
        path = base + '/clusterroles/' + meta['name']
    elif obj['kind'] in ('Role','RoleBinding'):
        path = base + '/namespaces/' + meta['namespace'] + '/' + obj['kind'].lower() + 's/' + meta['name']
    else:
        raise RuntimeError('Unsupported RBAC kind')
    for attempt in range(30):
        p = run(
            'replace',
            '--as=' + ACTOR,
            '--raw=' + path + '?dryRun=All',
            '-f', '-',
            data=json.dumps(obj),
            check=False
        )

        output = p.stderr + p.stdout

        if should_allow and p.returncode == 0:
           return

        if not should_allow and p.returncode != 0 and expected in output:
           return

        print(
           f"RBAC verification: {meta['name']}, "
           f"attempt {attempt + 1}/30, "
           f"expected_allow={should_allow}, rc={p.returncode}",
           flush=True
        )

        if attempt < 29:
         time.sleep(2)

    raise RuntimeError(
        f"RBAC verification failed for {meta['name']}; "
        f"expected_allow={should_allow}; "
        f"expected_policy={expected}; "
        f"rc={p.returncode}; "
        f"stderr={p.stderr.strip()}; "
        f"stdout={p.stdout[:500]}"
    )


def exact(group,resource,names):
    return [{'apiGroups':[group],'resources':[resource],'resourceNames':names,'verbs':['get','update','delete']}]


def main():
    ext=json.loads((BASE/'stage71-policy-extensions.json').read_text())
    backup=pathlib.Path.cwd()/('backup-stage71-'+datetime.datetime.now(datetime.timezone.utc).strftime('%Y%m%dT%H%M%SZ'))
    backup.mkdir(mode=0o700,exist_ok=False)
    # Verify the exact Stage 63B objects; no privilege reset during installation.
    oldroles={n:get('clusterrole',n) for n in (MANUAL,MANAGEMENT,NAMESPACES,PVS)}
    for r in oldroles.values():verify_role(r)
    crbs=get('clusterrolebindings')
    rolebindings=get('rolebindings','-A')
    namespaces={x['metadata']['name']:x for x in get('namespaces')['items']}
    db=run('exec','-n','admin-api','admin-postgres-0','--','psql','-X','-A','-t','-F','\t','-v','ON_ERROR_STOP=1','-U','admin_clients_user','-d','admin_clients','-c',"SELECT n.namespace_name,n.kubernetes_uid FROM client_namespaces n JOIN clients c ON c.id=n.client_id WHERE c.provisioning_status IN ('active','suspended','provisioning','deleting') AND n.kubernetes_uid IS NOT NULL AND n.kubernetes_uid<>''").stdout
    recorded=dict(x.split('\t',1) for x in db.splitlines() if x.strip())
    seen=set()
    for b in crbs['items']:
        r=b.get('roleRef',{}).get('name')
        if r in (MANUAL,MANAGEMENT):raise RuntimeError('Unsafe cluster-wide binding: '+b['metadata']['name'])
        if r in (NAMESPACES,PVS):check_binding(b,r,'ClusterRole');seen.add(r)
    if seen!={NAMESPACES,PVS}:raise RuntimeError('Stage 63B exact-name cluster bindings missing; bootstrap the previously installed Stage 63B once.')
    sample=None
    for b in rolebindings['items']:
        r=b.get('roleRef',{}).get('name');ns=b['metadata']['namespace']
        if r in (MANUAL,MANAGEMENT):
            check_binding(b,r,'ClusterRole')
            m=namespaces.get(ns,{}).get('metadata',{})
            if not recorded.get(ns) or recorded[ns]!=m.get('uid') or m.get('labels',{}).get('platform-client')!='true':
                raise RuntimeError('Management binding outside a verified DB namespace: '+ns)
            if r==MANUAL and sample is None:sample=b
        elif r in (NAMESPACES,PVS):raise RuntimeError('Unexpected namespaced binding to exact-name cluster role: '+ns)
    schedule_role=get('role',SCHEDULES,'-n','velero');verify_role(schedule_role)
    schedule_binding=get('rolebinding',SCHEDULES,'-n','velero');check_binding(schedule_binding,SCHEDULES,'Role')
    policies={}
    for name,p in ext.items():
        live=get('validatingadmissionpolicy',name)
        bindings=get('validatingadmissionpolicybinding',name)
        if bindings['spec']['policyName']!=name or 'Deny' not in bindings['spec']['validationActions']:
            raise RuntimeError('Required Deny binding missing: '+name)
        expr=live['spec']['validations'][0]['expression']
        normalize=lambda s:' '.join(s.split())
        if normalize(expr) not in (normalize(p['old']),normalize(p['new'])):
            raise RuntimeError('Existing admission policy differs from Stage 24/71; refusing to overwrite: '+name)
        policies[name]=live
    for name,obj in [('clusterroles',oldroles),('clusterrolebindings',crbs),('rolebindings',rolebindings),('velero-role',schedule_role),('velero-binding',schedule_binding),('policies',policies)]:
        (backup/(name+'.json')).write_text(json.dumps(obj,indent=2)+'\n')
    print('Saved original RBAC/policies in',backup,flush=True)
    guard=str(BASE/'stage71-rbac-guardrails.yaml');perm=str(BASE/'stage71-rbac-permissions.yaml')
    run('apply','--dry-run=server','-f',guard);run('apply','-f',guard)
    for name,p in ext.items():
        current=policies[name]['spec']['validations'][0]['expression']
        if ' '.join(current.split())==' '.join(p['new'].split()):continue
        patch=json.dumps([{'op':'test','path':'/spec/validations/0/expression','value':current},{'op':'replace','path':'/spec/validations/0/expression','value':p['new']}])
        args=('patch','validatingadmissionpolicy',name,'--type=json','-p',patch)
        run(*args,'--dry-run=server');run(*args)
    run('apply','--dry-run=server','-f',perm)
    granted=False
    try:
        granted=True;run('apply','-f',perm)
        # Authorization cache/admission policies can take a moment to propagate.
        for attempt in range(10):
            try:
                can_i('update','clusterroles/'+MANAGEMENT,'yes')
                can_i('escalate','clusterroles/'+MANAGEMENT,'yes')
                can_i('bind','clusterroles/'+MANUAL,'yes')
                can_i('update','roles/'+SCHEDULES,'yes','-n','velero')
                break
            except RuntimeError:
                if attempt==9:raise
                time.sleep(2)
        can_i('escalate','clusterroles/cluster-admin','no')
        can_i('bind','clusterroles/cluster-admin','no')
        can_i('create','clusterrolebindings','no')
        can_i('update','validatingadmissionpolicies','no')
        a=get('clusterrole',MANAGEMENT);a['rules']=[{'apiGroups':[''],'resources':['pods'],'verbs':['get','list']}];dry_replace(a)
        a['rules']=[{'apiGroups':['*'],'resources':['*'],'verbs':['*']}];dry_replace(a,False,'platform-auto-rbac-clusterrole')
        a=get('clusterrole',NAMESPACES);a['rules']=exact('','namespaces',['stage71-probe']);dry_replace(a)
        a['rules']=exact('','namespaces',['default']);dry_replace(a,False,'platform-auto-rbac-clusterrole')
        a=get('clusterrole',PVS);a['rules']=exact('','persistentvolumes',['stage71-probe']);dry_replace(a)
        a['rules']=[{'apiGroups':[''],'resources':['persistentvolumes'],'verbs':['get','update','delete']}];dry_replace(a,False,'platform-auto-rbac-clusterrole')
        a=get('role',SCHEDULES,'-n','velero');a['rules']=exact('velero.io','schedules',['stage71-probe-daily']);dry_replace(a)
        a['rules']=[{'apiGroups':['*'],'resources':['*'],'verbs':['*']}];dry_replace(a,False,'platform-client-workload-role')
        if sample:
            a=get('rolebinding',MANUAL,'-n',sample['metadata']['namespace']);dry_replace(a)
            a['subjects']=[{'kind':'ServiceAccount','name':'default','namespace':sample['metadata']['namespace']}]
            # Both the pre-existing extended Helm policy and the new fixed binding
            # policy deny this. The error may name either of them.
            q=run('replace','--as='+ACTOR,'--dry-run=server','-f','-',data=json.dumps(a),check=False)
            if q.returncode==0 or not any(x in q.stderr for x in ('platform-helm-binding','platform-auto-rbac-fixed-binding')):
                raise RuntimeError('Unexpected subject was not denied by binding policy: '+q.stderr)
        bad={'apiVersion':'rbac.authorization.k8s.io/v1','kind':'ClusterRoleBinding','metadata':{'name':'stage71-forbidden-cluster-binding-probe'},'roleRef':{'apiGroup':GROUP,'kind':'ClusterRole','name':MANAGEMENT},'subjects':[SUBJECT]}
        p=run('create','--dry-run=server','-f','-',data=json.dumps(bad),check=False)
        if p.returncode==0 or 'platform-auto-rbac-no-cluster-binding' not in p.stderr:
            raise RuntimeError('Global binding guard did not reject test: '+p.stderr)
        # Check CEL type warnings. Missing status is not treated as success of
        # this check alone; the live dry-runs above must already have passed.
        policy_names=list(ext)+['platform-auto-rbac-clusterrole','platform-auto-rbac-no-cluster-binding','platform-auto-rbac-fixed-binding','platform-auto-rbac-client-namespace','platform-auto-rbac-client-pv']
        for name in policy_names:
            warnings=get('validatingadmissionpolicy',name).get('status',{}).get('typeChecking',{}).get('expressionWarnings',[])
            if warnings:raise RuntimeError('CEL type warnings '+name+': '+json.dumps(warnings))
    except BaseException:
        if granted:
            print('Installation verification failed; revoking NEW reconciliation bindings.',file=sys.stderr)
            for args in [('delete','clusterrolebinding',NEW,'--ignore-not-found'),('delete','rolebinding',NEW,'-n','velero','--ignore-not-found')]:
                p=run(*args,check=False)
                if p.returncode:print('URGENT: revoke manually: kubectl '+' '.join(args),file=sys.stderr)
        raise
    print('Stage 71 RBAC installed; positive/negative server-side dry-run tests passed.')
    print('Do not run the old refresh-client-management-rbac.sh routinely anymore.')

if __name__=='__main__':
    try:main()
    except Exception as exc:
        print('ERROR:',exc,file=sys.stderr);sys.exit(1)
