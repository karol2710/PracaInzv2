#!/usr/bin/env python3
"""Helm post-renderer for this platform's own releases; never run on client charts."""
import os, sys, pathlib
from decimal import Decimal
import yaml

DEFAULTS = {'metallb': 50, 'eg': 100, 'cert-manager': 50, 'longhorn': 50,
            'seaweedfs': 100, 'velero': 100, 'vpa': 50}
SINGLE_DEFAULTS = {**DEFAULTS, 'metallb':25, 'eg':50, 'cert-manager':25, 'velero':50, 'vpa':25}
NAMED = {'longhorn': {'longhorn-manager':100,'longhorn-global-manager':50,'longhorn-ui':30,'longhorn-driver-deployer':50},
         'velero': {'velero':100,'node-agent':100}}

def millicpu(value):
    s=str(value)
    factors={'n':Decimal('0.000001'),'u':Decimal('0.001'),'m':Decimal(1),'k':Decimal(1000000),'M':Decimal(1000000000)}
    return Decimal(s[:-1])*factors[s[-1]] if s[-1] in factors else Decimal(s)*1000

def transform(doc, component):
    if not isinstance(doc, dict): return doc
    kind=doc.get('kind')
    if kind=='List':
        for item in doc.get('items',[]): transform(item,component)
        return doc
    spec=doc.get('spec',{})
    if kind=='Pod': ps=spec
    elif kind=='CronJob': ps=spec['jobTemplate']['spec']['template']['spec']
    elif kind in ('Deployment','StatefulSet','DaemonSet','ReplicaSet','Job'): ps=spec['template']['spec']
    else: return doc
    for c in ps.get('containers',[])+ps.get('initContainers',[]):
        profile=os.environ.get('PLATFORM_CPU_PROFILE','multi')
        if profile not in ('single','multi'): raise ValueError('Unknown CPU profile '+profile)
        defaults=SINGLE_DEFAULTS if profile=='single' else DEFAULTS
        n=NAMED.get(component,{}).get(c['name'],defaults[component])
        if profile=='single' and component=='velero': n=defaults[component]
        if component=='seaweedfs': n=int(millicpu(os.environ.get('SEAWEEDFS_CPU_REQUEST','100m')))
        r=c.setdefault('resources',{})
        lim=r.get('limits',{}).get('cpu')
        if lim is not None:
            # Never raise an existing CPU limit or set request above it.
            n=min(Decimal(n),millicpu(lim))
            if n<1: raise ValueError(f'Unsupported CPU limit {lim} in {c["name"]}')
        r.setdefault('requests',{})['cpu']=f'{int(n)}m'
    return doc

def render(text,component):
    if component not in DEFAULTS: raise ValueError('Unknown platform component '+component)
    return yaml.safe_dump_all([transform(d,component) for d in yaml.safe_load_all(text) if d is not None],sort_keys=False,explicit_start=True)

if __name__=='__main__':
    component=os.environ.get('PLATFORM_CPU_COMPONENT','')
    if len(sys.argv)>1:
        for path in map(pathlib.Path,sys.argv[1:]):
            path.write_text(render(path.read_text(),component))
    else: sys.stdout.write(render(sys.stdin.read(),component))
