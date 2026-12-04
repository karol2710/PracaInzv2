import os,sys,pathlib,yaml,json
p=pathlib.Path(__file__).parent; out=pathlib.Path(sys.argv[1]); out.mkdir(parents=True,exist_ok=True)
e=os.environ
def dump(name,objs):
 (out/name).write_text(yaml.safe_dump_all(objs,sort_keys=False))
def load(name): return list(yaml.safe_load_all((p/name).read_text()))
def obj(api,kind,name,ns=None,**kw):
 return dict(apiVersion=api,kind=kind,metadata=dict(name=name,**({'namespace':ns} if ns else {})),**kw)
g='envoy-gateway-system'; a='admin-api'; ga='gateway.networking.k8s.io/v1'; rg='rbac.authorization.k8s.io/v1'
def proxy(n,ip):return obj('gateway.envoyproxy.io/v1alpha1','EnvoyProxy',n,g,spec={'provider':{'type':'Kubernetes','kubernetes':{'envoyDeployment':{'replicas':1,'container':{'resources':{'requests':{'cpu':e['ENVOY_PROXY_CPU_REQUEST']}}},'patch':{'type':'StrategicMerge','value':{'spec':{'template':{'spec':{'containers':[{'name':'shutdown-manager','resources':{'requests':{'cpu':'20m'}}}]}}}}}},'envoyService':{'type':'LoadBalancer','externalTrafficPolicy':'Local','annotations':{'metallb.io/loadBalancerIPs':ip}}}}})
def gateway(n,prox,listeners):return obj(ga,'Gateway',n,g,spec={'gatewayClassName':'platform-envoy','infrastructure':{'parametersRef':{'group':'gateway.envoyproxy.io','kind':'EnvoyProxy','name':prox}},'listeners':listeners})
listener={'name':'https','port':443,'protocol':'HTTPS','tls':{'mode':'Terminate','certificateRefs':[{'kind':'Secret','name':'admin-api-tls'}]},'allowedRoutes':{'namespaces':{'from':'Selector','selector':{'matchLabels':{'kubernetes.io/metadata.name':a}}},'kinds':[{'kind':'HTTPRoute'}]}}
dump('metallb.yaml',[obj('metallb.io/v1beta1','IPAddressPool','public-pool','metallb-system',spec={'addresses':[e['METALLB_POOL']],'autoAssign':False}),obj('metallb.io/v1beta1','L2Advertisement','public-l2','metallb-system',spec={'ipAddressPools':['public-pool']})])
dump('gateways.yaml',[obj(ga,'GatewayClass','platform-envoy',spec={'controllerName':'gateway.envoyproxy.io/gatewayclass-controller'}),proxy('public-envoyproxy',e['PUBLIC_IP']),proxy('admin-envoyproxy',e['ADMIN_IP']),gateway('platform-gateway','public-envoyproxy',[{'name':'http','port':80,'protocol':'HTTP','allowedRoutes':{'namespaces':{'from':'All'}}}]),gateway('admin-gateway','admin-envoyproxy',[listener]),obj(ga,'HTTPRoute','platform-https-redirect',g,spec={'parentRefs':[{'name':'platform-gateway','sectionName':'http'}],'rules':[{'matches':[{'path':{'type':'PathPrefix','value':'/'}}],'filters':[{'type':'RequestRedirect','requestRedirect':{'scheme':'https','port':443,'statusCode':301}}]}]})])
root=load('admin-api-local-ca.yaml');root[1]['spec']['ipAddresses']=[e['ADMIN_IP']];root[1]['spec']['dnsNames']=[e['API_HOST']];root[1]['spec']['duration']=e['LOCAL_CA_DURATION'];root[1]['spec']['renewBefore']=e['LOCAL_CA_RENEW_BEFORE'];root[1]['spec']['privateKey']['rotationPolicy']='Never';dump('local-ca.yaml',root)
c=load('admin-api-certificate.yaml')[0];c['spec']['commonName']=e['API_HOST'];c['spec']['dnsNames']=[e['API_HOST']];c['spec']['ipAddresses']=[e['ADMIN_IP']];c['spec']['duration']=e['ADMIN_CERT_DURATION'];c['spec']['renewBefore']=e['ADMIN_CERT_RENEW_BEFORE'];dump('admin-cert.yaml',[c])
r=load('admin-api-route.yaml')[0];r['spec']['parentRefs']=[{'name':'admin-gateway','namespace':g,'sectionName':'https'}];r['spec'].pop('hostnames',None);r['spec']['rules'][0]['timeouts']={'request':'900s','backendRequest':'900s'};dump('admin-route.yaml',[r])
for f in ('cert-issuer-prod.yaml','cert-issuer-staging.yaml'):
 o=load(f)[0];o['spec']['acme']['email']=e['ACME_EMAIL'];dump(f,[o])
s=load('StorageClass.yaml')[0];s['parameters']['numberOfReplicas']=e['LONGHORN_REPLICAS'];dump('storage.yaml',[s])
pgo=load('admin-postgres.yaml'); ss=pgo[-1]; c=ss['spec']['template']['spec']['containers'][0];c['image']=e['POSTGRES_IMAGE'];c['resources']={'requests':{'cpu':e['POSTGRES_CPU_REQUEST'],'memory':e['POSTGRES_MEMORY_REQUEST']},'limits':{'cpu':e['POSTGRES_CPU_LIMIT'],'memory':e['POSTGRES_MEMORY_LIMIT']}}; c['startupProbe']={'exec':{'command':['pg_isready','-h','127.0.0.1','-U','postgres','-d','postgres']},'periodSeconds':10,'timeoutSeconds':5,'failureThreshold':90};ss['spec']['volumeClaimTemplates'][0]['spec']['resources']['requests']['storage']=e['POSTGRES_SIZE'];ss['spec']['template']['spec']['automountServiceAccountToken']=False
for probe in ('readinessProbe','livenessProbe'):c[probe]['exec']['command']=['pg_isready','-h','127.0.0.1','-U','postgres','-d','postgres'];c[probe]['timeoutSeconds']=5
if e['APPARMOR_PROFILE_FILE']:ss['spec']['template']['spec']['securityContext']={'appArmorProfile':{'type':'Localhost','localhostProfile':'platform-containerd-fixed'}}
dump('postgres.yaml',pgo)
d=load('admin-api-deployment.yaml')[0]; spec=d['spec']['template']['spec']; c=spec['containers'][0];c['image']=e['API_IMAGE'];c['imagePullPolicy']='IfNotPresent';c['startupProbe']={'httpGet':{'path':'/api/v1/live','port':8080},'periodSeconds':5,'timeoutSeconds':3,'failureThreshold':60};spec['securityContext']={'seccompProfile':{'type':'RuntimeDefault'}}; spec.pop('imagePullSecrets',None)
if e['REGISTRY_CONFIG']:spec['imagePullSecrets']=[{'name':'dockerhub-secret'}]
vals={'CLIENT_PROVISIONING_ENABLED':'true','HELM_DEPLOYMENT_ENABLED':e['HELM_ENABLED'],'HELM_PREVIEW_ENABLED':e['HELM_ENABLED'],'HELM_ALLOWED_HOSTS':e['HELM_ALLOWED_HOSTS'],'CLIENT_MANAGEMENT_ENABLED':'true','CLIENT_DELETION_ENABLED':e['CLIENT_DELETION_ENABLED'],'MANUAL_RESOURCE_DEPLOYMENT_ENABLED':'true','MANUAL_CLUSTER_RESOURCES_ENABLED':e['MANUAL_CLUSTER_RESOURCES_ENABLED'],'KUBERNETES_CLUSTER_NAME':e['CLUSTER_NAME'],'CLUSTER_SYNC_INTERVAL':e['CLUSTER_SYNC_INTERVAL']}
if e['API_RUNTIME_CONFIG']=='true': vals.update({'PLATFORM_ADMIN_HOST':e['API_HOST'],'PLATFORM_BACKUP_CRON':e['CLIENT_BACKUP_CRON'],'PLATFORM_BACKUP_TTL':e['CLIENT_BACKUP_TTL']})
c['env']=[x for x in c['env'] if x['name'] not in vals]+[{'name':k,'value':v} for k,v in vals.items()];c['resources']={'requests':{'cpu':e['API_CPU_REQUEST'],'memory':e['API_MEMORY_REQUEST']},'limits':{'cpu':e['API_CPU_LIMIT'],'memory':e['API_MEMORY_LIMIT']}}
svc=obj('v1','Service','admin-api-service',a,spec={'selector':{'app':'admin-api'},'ports':[{'port':8080,'targetPort':8080}]})
np=obj('networking.k8s.io/v1','NetworkPolicy','admin-isolation',a,spec={'podSelector':{},'policyTypes':['Ingress'],'ingress':[{'from':[{'podSelector':{}}]},{'from':[{'namespaceSelector':{'matchLabels':{'kubernetes.io/metadata.name':g}},'podSelector':{'matchLabels':{'app.kubernetes.io/component':'proxy','gateway.envoyproxy.io/owning-gateway-name':'admin-gateway','gateway.envoyproxy.io/owning-gateway-namespace':g}}}],'ports':[{'protocol':'TCP','port':8080}]}]})
dump('api.yaml',[d,svc,np])
# Base roles must exist before stage71 installer, no cluster-wide binding for namespaced management.
sa={'kind':'ServiceAccount','name':'admin-api-sa','namespace':a}; roles=[obj('v1','ServiceAccount','admin-api-sa',a)]
rules=[{'apiGroups':[group],'resources':rs,'verbs':['get','list']} for group,rs in [('', ['nodes','namespaces','pods','services','persistentvolumes','persistentvolumeclaims','configmaps','serviceaccounts']),('apps',['deployments','statefulsets','daemonsets','replicasets']),('networking.k8s.io',['ingresses','networkpolicies'])]]
roles += [obj(rg,'ClusterRole','admin-api-cr',rules=rules),obj(rg,'ClusterRoleBinding','admin-api-crb',roleRef={'apiGroup':'rbac.authorization.k8s.io','kind':'ClusterRole','name':'admin-api-cr'},subjects=[sa])]
for n in ('platform-client-management-resources','platform-client-management-delete','platform-client-management-pvs'):
 roles.append(obj(rg,'ClusterRole',n,rules=[]))
 if n!='platform-client-management-resources':roles.append(obj(rg,'ClusterRoleBinding',n,roleRef={'apiGroup':'rbac.authorization.k8s.io','kind':'ClusterRole','name':n},subjects=[sa]))
n='platform-client-management-schedules';roles += [obj(rg,'Role',n,'velero',rules=[]),obj(rg,'RoleBinding',n,'velero',roleRef={'apiGroup':'rbac.authorization.k8s.io','kind':'Role','name':n},subjects=[sa])]
dump('base-rbac.yaml',roles)

# Explicit CSI resources: generated by Longhorn, not part of Helm's rendered workloads.
csi_names=('csi-attacher','csi-provisioner','csi-resizer','csi-snapshotter','longhorn-csi-plugin','node-driver-registrar','longhorn-liveness-probe')
csi_resources={n:{'requests':{'cpu':('50m' if n=='longhorn-csi-plugin' else '25m'),'memory':('128Mi' if n=='longhorn-csi-plugin' else '64Mi')}} for n in csi_names}
(out/'longhorn-values.yaml').write_text(yaml.safe_dump({'defaultSettings':{'guaranteedInstanceManagerCPU':json.dumps({'v1':e['LONGHORN_INSTANCE_CPU_PERCENT'],'v2':'12'},separators=(',',':')),'v1DataEngine':True,'v2DataEngine':False,'systemManagedCSIComponentsResourceLimits':json.dumps(csi_resources,separators=(',',':'))},'csi':{n+'ReplicaCount':int(e['LONGHORN_CSI_REPLICAS']) for n in ('attacher','provisioner','resizer','snapshotter')},'longhornUI':{'replicas':int(e['LONGHORN_CSI_REPLICAS'])},'longhornGlobalManager':{'replicas':int(e['LONGHORN_GLOBAL_MANAGER_REPLICAS'])}}))
