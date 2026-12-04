#!/usr/bin/env python3
"""Live accounting of active bound and unbound pods, including init sidecars."""
import json, os, subprocess, sys
from decimal import Decimal, ROUND_CEILING
from collections import defaultdict
from pathlib import Path
# Same parser as post-renderer, but imported without executing it.
import importlib.util
spec=importlib.util.spec_from_file_location('cpuprofile',Path(__file__).with_name('cpu-profile.py'))
mod=importlib.util.module_from_spec(spec);spec.loader.exec_module(mod)
milli=mod.millicpu

def req(c):
    r=c.get('resources',{});return milli(r.get('requests',{}).get('cpu',r.get('limits',{}).get('cpu','0')))
def pod_cpu(p):
    s=p['spec'];regular=sum((req(c) for c in s.get('containers',[])),Decimal(0));side=peak=Decimal(0)
    for c in s.get('initContainers',[]):
        n=req(c)
        if c.get('restartPolicy')=='Always':side+=n;peak=max(peak,side)
        else:peak=max(peak,side+n)
    result=max(regular+side,peak)
    podlevel=s.get('resources',{}).get('requests',{}).get('cpu')
    if podlevel is not None: result=milli(podlevel)
    return int((result+milli(s.get('overhead',{}).get('cpu','0'))).to_integral_value(rounding=ROUND_CEILING))
def get(*args):return json.loads(subprocess.check_output(['kubectl','get',*args,'-o','json'],text=True))
def single_platform_estimate(alloc):
    # Measured 2400m platform delta on RKE2; revised fixed requests total 820m
    # excluding API, PostgreSQL, SeaweedFS, 2 Envoy proxies and instance manager.
    e=os.environ
    return (820 + sum(int(milli(e[k])) for k in ('API_CPU_REQUEST','POSTGRES_CPU_REQUEST','SEAWEEDFS_CPU_REQUEST'))
            + 2*int(milli(e['ENVOY_PROXY_CPU_REQUEST']))
            + 50*int(e['LONGHORN_GLOBAL_MANAGER_REPLICAS'])
            + 130*(int(e['LONGHORN_CSI_REPLICAS'])-1)
            + (alloc*int(e['LONGHORN_INSTANCE_CPU_PERCENT'])+99)//100)

def main():
    nodes=get('nodes')['items']; pods=get('pods','-A')['items'];used=defaultdict(int);by_ns=defaultdict(int);pending=[];unbound=0
    for p in pods:
        if p.get('status',{}).get('phase') in ('Succeeded','Failed'):continue
        n=pod_cpu(p);ns=p['metadata']['namespace'];by_ns[ns]+=n
        node=p['spec'].get('nodeName')
        if node:used[node]+=n
        else:
            unbound+=n;pending.append(f'{ns}/{p["metadata"]["name"]} ({n}m)')
    for ns,n in sorted(by_ns.items()):print(f'{ns:30} {n:6}m')
    reserve=int(os.environ.get('CPU_RESERVE_M','500'));bad=False;free=0
    for node in nodes:
        name=node['metadata']['name'];alloc=int(milli(node['status']['allocatable']['cpu']));available=alloc-used[name]
        if not node.get('spec',{}).get('unschedulable'):free+=available
        print(f'{name}: requests={used[name]}m, allocatable={alloc}m, free={available}m')
        if not node.get('spec',{}).get('unschedulable') and available<reserve:bad=True
    print(f'Unbound requests={unbound}m; total scheduled requests={sum(used.values())}m')
    if pending:print('Unbound pods: '+', '.join(pending))
    if '--fresh-preflight' in sys.argv and os.environ.get('PLATFORM_CPU_PROFILE')=='single':
        if len(nodes)!=1 or nodes[0].get('spec',{}).get('unschedulable') or pending:
            print('Profil single wymaga jednego schedulowalnego węzła bez nieprzydzielonych podów.',file=sys.stderr);return 1
        node=nodes[0]; name=node['metadata']['name'];alloc=int(milli(node['status']['allocatable']['cpu']))
        estimate=single_platform_estimate(alloc); projected=alloc-used[name]-estimate
        print(f'Prognoza laboratoryjna: platforma={estimate}m, wolne po instalacji={projected}m; minimum={reserve}m (nie jest gwarancją).')
        if projected<reserve: return 1
    if '--strict' in sys.argv and (bad or pending):
        print('CPU/readiness gate: insufficient reserve or unbound pods. Inspect kubectl describe pod/events.',file=sys.stderr);return 1
    return 0
if __name__=='__main__':sys.exit(main())
