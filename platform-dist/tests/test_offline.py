#!/usr/bin/env python3
"""Offline regression tests; not a substitute for installing on a real RKE2/Windows host."""
import importlib.util,json,os,pathlib,re,subprocess,tempfile,unittest,xml.etree.ElementTree as ET
import yaml
from unittest.mock import patch
ROOT=pathlib.Path(__file__).resolve().parents[1]
def mod(name):
    s=importlib.util.spec_from_file_location(name,ROOT/'manifests'/f'{name}.py');m=importlib.util.module_from_spec(s);s.loader.exec_module(m);return m
cpu=mod('cpu-profile');audit=mod('cpu-audit')
def run(*args,**kw): return subprocess.run(args,cwd=ROOT,check=True,text=True,capture_output=True,**kw).stdout
class Offline(unittest.TestCase):
    def test_shell_syntax(self):
        for p in ('install.sh','uninstall.sh'):run('bash','-n',p)
    def test_render_both_profiles(self):
        for conf,replicas in [('platform.conf','1'),('platform-3nodes.conf','3')]:
            with tempfile.TemporaryDirectory() as td:
                run('bash','install.sh','--render-only',conf,td)
                p=pathlib.Path(td)
                def docs(name):return list(yaml.safe_load_all((p/name).read_text()))
                self.assertEqual(docs('local-ca.yaml')[1]['spec']['ipAddresses'],['192.168.0.202'])
                self.assertTrue(docs('local-ca.yaml')[1]['spec']['isCA'])
                self.assertEqual(docs('admin-cert.yaml')[0]['spec']['ipAddresses'],['192.168.0.202'])
                self.assertEqual(docs('admin-cert.yaml')[0]['spec']['dnsNames'],['api.twoja-domena.local'])
                route=docs('admin-route.yaml')[0]['spec'];self.assertNotIn('hostnames',route);self.assertEqual(route['parentRefs'][0]['name'],'admin-gateway')
                g=next(x for x in docs('gateways.yaml') if x['kind']=='Gateway' and x['metadata']['name']=='admin-gateway')
                listener=g['spec']['listeners'][0];self.assertNotIn('hostname',listener);self.assertEqual(listener['protocol'],'HTTPS');self.assertEqual(listener['allowedRoutes']['namespaces']['selector']['matchLabels']['kubernetes.io/metadata.name'],'admin-api')
                self.assertEqual(docs('api.yaml')[0]['spec']['template']['spec']['containers'][0]['resources']['requests']['cpu'],'100m' if replicas=='1' else '150m')
                self.assertEqual(docs('postgres.yaml')[-1]['spec']['template']['spec']['containers'][0]['resources']['requests']['cpu'],'150m')
                self.assertEqual(str(docs('storage.yaml')[0]['parameters']['numberOfReplicas']),replicas)
                self.assertEqual(docs('storage.yaml')[0]['parameters']['encrypted'],'true')
                csi=yaml.safe_load((p/'longhorn-values.yaml').read_text());self.assertEqual(csi['csi']['attacherReplicaCount'],1);self.assertEqual(len(json.loads(csi['defaultSettings']['systemManagedCSIComponentsResourceLimits'])),7)
                self.assertEqual(csi['longhornGlobalManager']['replicas'],int(replicas))
                self.assertEqual(json.loads(csi['defaultSettings']['guaranteedInstanceManagerCPU'])['v1'],'8' if replicas=='1' else '12')
                for proxy in (x for x in docs('gateways.yaml') if x['kind']=='EnvoyProxy'):
                    self.assertEqual(proxy['spec']['provider']['kubernetes']['envoyDeployment']['container']['resources']['requests']['cpu'],'50m' if replicas=='1' else '100m')
    def test_cpu_profile_keeps_limits_and_memory(self):
        d={'apiVersion':'apps/v1','kind':'Deployment','spec':{'template':{'spec':{'containers':[{'name':'app','resources':{'requests':{'cpu':'1','memory':'500Mi'},'limits':{'cpu':'30m','memory':'1Gi'}}}], 'initContainers':[{'name':'init'}]}}}}
        out=yaml.safe_load(cpu.render(yaml.safe_dump(d),'metallb'))['spec']['template']['spec']
        self.assertEqual(out['containers'][0]['resources'],{'requests':{'cpu':'30m','memory':'500Mi'},'limits':{'cpu':'30m','memory':'1Gi'}})
        self.assertEqual(out['initContainers'][0]['resources']['requests']['cpu'],'50m')
    def test_single_profile_requests(self):
        d={'kind':'Deployment','spec':{'template':{'spec':{'containers':[{'name':'velero','resources':{'requests':{'memory':'128Mi'},'limits':{'cpu':'1'}}}]}}}}
        for component,expected in [('metallb',25),('eg',50),('cert-manager',25),('velero',50),('vpa',25)]:
            with patch.dict(os.environ,{'PLATFORM_CPU_PROFILE':'single'}):
                c=yaml.safe_load(cpu.render(yaml.safe_dump(d),component))['spec']['template']['spec']['containers'][0]
                self.assertEqual(c['resources']['requests'],{'cpu':f'{expected}m','memory':'128Mi'})
                self.assertEqual(c['resources']['limits']['cpu'],'1')
    def test_measured_budget(self):
        env=dict(API_CPU_REQUEST='100m',POSTGRES_CPU_REQUEST='150m',SEAWEEDFS_CPU_REQUEST='75m',ENVOY_PROXY_CPU_REQUEST='50m',LONGHORN_GLOBAL_MANAGER_REPLICAS='1',LONGHORN_CSI_REPLICAS='1',LONGHORN_INSTANCE_CPU_PERCENT='8')
        with patch.dict(os.environ,env):
            self.assertEqual(audit.single_platform_estimate(4000),1615)
            self.assertEqual(4000-1575-audit.single_platform_estimate(4000),810)
    def test_gateway_preflight(self):
        g=mod('gateway-preflight')
        items=[{'metadata':{'name':n+'.gateway.networking.k8s.io','annotations':{'gateway.networking.k8s.io/bundle-version':'v1.6.3'}},'status':{'conditions':[{'type':'Established','status':'True'}]}} for n in ('gatewayclasses','gateways','httproutes','grpcroutes','referencegrants','backendtlspolicies')]
        self.assertIn('OK',g.validate(items))
        items[0]['metadata']['annotations']['gateway.networking.k8s.io/bundle-version']='v1.4.0'
        with self.assertRaises(ValueError):g.validate(items)
        with self.assertRaises(ValueError):g.validate(items[1:])
    def test_installer_regressions(self):
        s=(ROOT/'install.sh').read_text()
        self.assertIn('chmod 0755 manifests/cpu-profile.py',s)
        self.assertIn('--set crds.gatewayAPI.enabled=false',s)
        self.assertIn('--skip-crds --set crds.enabled=false',s)
        self.assertNotIn('systemctl start platform-postgres-backup.service',s)
        self.assertIn('TimeoutStartSec=${DB_BACKUP_TIMEOUT_SEC}s',s)
        self.assertIn('chmod 0644 desktop/site/ca.crt desktop/site/ca.cer',s)
        self.assertIn('cpu-audit.py --strict',s)
    def test_audit_scheduler_init_and_overhead(self):
        def c(m,side=False):return {'resources':{'requests':{'cpu':m}},**({'restartPolicy':'Always'} if side else {})}
        p={'spec':{'containers':[c('100m'),c('50m')],'initContainers':[c('40m',True),c('300m')],'overhead':{'cpu':'10m'}}}
        self.assertEqual(audit.pod_cpu(p),350)
        p['spec']['initContainers']=[c('40m',True),c('10m')];self.assertEqual(audit.pod_cpu(p),200)
        p['spec']['resources']={'requests':{'cpu':'500m'}};self.assertEqual(audit.pod_cpu(p),510)
        self.assertEqual(cpu.millicpu('0.25'),250)
    def test_stage71_original_policy_compatibility(self):
        ext=json.loads((ROOT/'manifests/stage71-policy-extensions.json').read_text())
        p={d['metadata']['name']:d['spec']['validations'][0]['expression'] for f in ('helm-identity-policies.yaml','client-workload-role-policy.yaml') for d in yaml.safe_load_all((ROOT/'manifests'/f).read_text()) if d['kind']=='ValidatingAdmissionPolicy'}
        for k,v in ext.items():self.assertEqual(' '.join(p[k].split()),' '.join(v['old'].split()))
    def test_desktop_sources_present_and_tls(self):
        src=ROOT/'desktop/src';cm=(src/'CMakeLists.txt').read_text()
        for name in re.findall(r'\b[\w]+\.(?:cpp|h|ui)\b',cm):self.assertTrue((src/name).is_file(),name)
        for f in src.glob('*.ui'):ET.parse(f)
        for f in ('login.cpp','mainwindow.cpp'):
            text=(src/f).read_text();self.assertNotIn('api/baseUrl',text);self.assertNotIn('ignoreSslErrors',text);self.assertIn('configurePlatformRequest',text)
        self.assertIn('CERT_SYSTEM_STORE_CURRENT_USER',(src/'platformconnection.cpp').read_text())
    def test_migrations(self):
        files=sorted(p.name for p in (ROOT/'migrations').glob('00*.sql'));self.assertEqual(files,['001_admin_clients.sql','001_app_users.sql','002_auth_sessions.sql','003_client_yaml_content.sql','004_client_provisioning.sql','005_provisioning_receipts.sql','006_local_certificate_environment.sql','007_service_publications.sql'])
    def test_uninstall_offline_dry_run(self):
        out=run('bash','uninstall.sh','--full','--local-only');self.assertIn('DRY RUN',out)
    def test_openssl_ip_san_model(self):
        with tempfile.TemporaryDirectory() as td:
            p=pathlib.Path(td);ip='192.168.0.202'
            def ssl(*args):return subprocess.run(['openssl',*args],cwd=p,check=True,capture_output=True,text=True).stdout
            ssl('req','-x509','-newkey','rsa:2048','-nodes','-days','1','-subj','/CN=Kubernetes Local Root CA','-addext','basicConstraints=critical,CA:TRUE','-addext','keyUsage=critical,keyCertSign,cRLSign','-addext',f'subjectAltName=IP:{ip},DNS:api.twoja-domena.local','-keyout','ca.key','-out','ca.crt')
            ssl('req','-newkey','rsa:2048','-nodes','-subj','/CN=api.twoja-domena.local','-keyout','leaf.key','-out','leaf.csr')
            (p/'ext').write_text(f'basicConstraints=CA:FALSE\nkeyUsage=digitalSignature,keyEncipherment\nextendedKeyUsage=serverAuth\nsubjectAltName=IP:{ip},DNS:api.twoja-domena.local\n')
            ssl('x509','-req','-in','leaf.csr','-CA','ca.crt','-CAkey','ca.key','-CAcreateserial','-days','1','-extfile','ext','-out','leaf.crt')
            self.assertIn('does match',ssl('x509','-in','ca.crt','-noout','-checkip',ip))
            self.assertIn('OK',ssl('verify','-CAfile','ca.crt','-verify_ip',ip,'leaf.crt'))
            wrong=subprocess.run(['openssl','verify','-CAfile','ca.crt','-verify_ip','192.168.0.203','leaf.crt'],cwd=p,capture_output=True)
            self.assertNotEqual(wrong.returncode,0)
if __name__=='__main__':unittest.main(verbosity=2)
