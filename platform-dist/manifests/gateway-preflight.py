#!/usr/bin/env python3
"""Read-only validation of RKE2-managed Gateway API before platform installation."""
import json, re, subprocess, sys

def validate(items):
    by_name={d['metadata']['name']:d for d in items}
    for name in ('gatewayclasses','gateways','httproutes','grpcroutes','referencegrants','backendtlspolicies'):
        full=name+'.gateway.networking.k8s.io'
        d=by_name.get(full)
        if not d: raise ValueError('Brak CRD RKE2: '+full)
        version=d['metadata'].get('annotations',{}).get('gateway.networking.k8s.io/bundle-version','')
        if not re.fullmatch(r'v?1\.6\.\d+',version):
            raise ValueError(f'{full}: wymagany pakiet Gateway API 1.6.x dla Envoy 1.10.0, znaleziono {version!r}. Nie usuwaj polityki safe-upgrades.')
        if not any(c['type']=='Established' and c['status']=='True' for c in d.get('status',{}).get('conditions',[])):
            raise ValueError(full+' nie jest Established')
    return 'Gateway API RKE2 1.6.x: OK (CRD pozostają bez zmian)'
if __name__=='__main__':
    try: print(validate(json.loads(subprocess.check_output(['kubectl','get','crd','-o','json'],text=True))['items']))
    except (ValueError,subprocess.CalledProcessError) as e: print(e,file=sys.stderr);sys.exit(1)
