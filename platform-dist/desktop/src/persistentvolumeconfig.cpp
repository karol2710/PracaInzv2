#include "persistentvolumeconfig.h"
#include "ui_persistentvolumeconfig.h"
PersistentVolumeConfig::PersistentVolumeConfig(QWidget *parent) : ResourceFormBase("PersistentVolume", parent), ui(new Ui::PersistentVolumeConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.capacity.storage", ui->field_spec_capacity_storage, R"schema("s")schema", nullptr);
    bindField("spec.accessModes", ui->field_spec_accessModes, R"schema([["enum","ReadWriteOnce","ReadOnlyMany","ReadWriteMany","ReadWriteOncePod"]])schema", nullptr);
    bindField("spec.volumeMode", ui->field_spec_volumeMode, R"schema(["enum","Filesystem","Block"])schema", nullptr);
    bindField("spec.storageClassName", ui->field_spec_storageClassName, R"schema("s")schema", ui->field_spec_storageClassNameEmpty);
    bindField("spec.volumeAttributesClassName", ui->field_spec_volumeAttributesClassName, R"schema("s")schema", nullptr);
    bindField("spec.persistentVolumeReclaimPolicy", ui->field_spec_persistentVolumeReclaimPolicy, R"schema(["enum","Retain","Delete","Recycle"])schema", nullptr);
    bindField("spec.mountOptions", ui->field_spec_mountOptions, R"schema(["s"])schema", nullptr);
    bindField("spec.claimRef.apiVersion", ui->field_spec_claimRef_apiVersion, R"schema("s")schema", nullptr);
    bindField("spec.claimRef.kind", ui->field_spec_claimRef_kind, R"schema("s")schema", nullptr);
    bindField("spec.claimRef.name", ui->field_spec_claimRef_name, R"schema("s")schema", nullptr);
    bindField("spec.claimRef.namespace", ui->field_spec_claimRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.claimRef.uid", ui->field_spec_claimRef_uid, R"schema("s")schema", nullptr);
    bindField("spec.claimRef.resourceVersion", ui->field_spec_claimRef_resourceVersion, R"schema("s")schema", nullptr);
    bindField("spec.nodeAffinity.required.nodeSelectorTerms", ui->field_spec_nodeAffinity_required_nodeSelectorTerms, R"schema([{"matchExpressions":[{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}],"matchFields":[{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}]}])schema", nullptr);
    bindField("spec.csi.driver", ui->field_spec_csi_driver, R"schema("s")schema", nullptr);
    bindField("spec.csi.volumeHandle", ui->field_spec_csi_volumeHandle, R"schema("s")schema", nullptr);
    bindField("spec.csi.fsType", ui->field_spec_csi_fsType, R"schema("s")schema", nullptr);
    bindField("spec.csi.readOnly", ui->field_spec_csi_readOnly, R"schema("b")schema", nullptr);
    bindField("spec.csi.volumeAttributes", ui->field_spec_csi_volumeAttributes, R"schema("map")schema", nullptr);
    bindField("spec.csi.controllerPublishSecretRef.name", ui->field_spec_csi_controllerPublishSecretRef_name, R"schema("s")schema", nullptr);
    bindField("spec.csi.controllerPublishSecretRef.namespace", ui->field_spec_csi_controllerPublishSecretRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.csi.nodeStageSecretRef.name", ui->field_spec_csi_nodeStageSecretRef_name, R"schema("s")schema", nullptr);
    bindField("spec.csi.nodeStageSecretRef.namespace", ui->field_spec_csi_nodeStageSecretRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.csi.nodePublishSecretRef.name", ui->field_spec_csi_nodePublishSecretRef_name, R"schema("s")schema", nullptr);
    bindField("spec.csi.nodePublishSecretRef.namespace", ui->field_spec_csi_nodePublishSecretRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.csi.controllerExpandSecretRef.name", ui->field_spec_csi_controllerExpandSecretRef_name, R"schema("s")schema", nullptr);
    bindField("spec.csi.controllerExpandSecretRef.namespace", ui->field_spec_csi_controllerExpandSecretRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.csi.nodeExpandSecretRef.name", ui->field_spec_csi_nodeExpandSecretRef_name, R"schema("s")schema", nullptr);
    bindField("spec.csi.nodeExpandSecretRef.namespace", ui->field_spec_csi_nodeExpandSecretRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.nfs.server", ui->field_spec_nfs_server, R"schema("s")schema", nullptr);
    bindField("spec.nfs.path", ui->field_spec_nfs_path, R"schema("s")schema", nullptr);
    bindField("spec.nfs.readOnly", ui->field_spec_nfs_readOnly, R"schema("b")schema", nullptr);
    bindField("spec.local.path", ui->field_spec_local_path, R"schema("s")schema", nullptr);
    bindField("spec.local.fsType", ui->field_spec_local_fsType, R"schema("s")schema", nullptr);
    bindField("spec.hostPath.path", ui->field_spec_hostPath_path, R"schema("s")schema", nullptr);
    bindField("spec.hostPath.type", ui->field_spec_hostPath_type, R"schema(["enum","DirectoryOrCreate","Directory","FileOrCreate","File","Socket","CharDevice","BlockDevice"])schema", nullptr);
    bindField("spec.claimRef.fieldPath", ui->field_spec_claimRef_fieldPath, R"schema("s")schema", nullptr);
}
PersistentVolumeConfig::~PersistentVolumeConfig() { delete ui; }
