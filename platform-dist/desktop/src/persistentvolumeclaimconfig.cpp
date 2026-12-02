#include "persistentvolumeclaimconfig.h"
#include "ui_persistentvolumeclaimconfig.h"
PersistentVolumeClaimConfig::PersistentVolumeClaimConfig(QWidget *parent) : ResourceFormBase("PersistentVolumeClaim", parent), ui(new Ui::PersistentVolumeClaimConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.accessModes", ui->field_spec_accessModes, R"schema([["enum","ReadWriteOnce","ReadOnlyMany","ReadWriteMany","ReadWriteOncePod"]])schema", nullptr);
    bindField("spec.volumeMode", ui->field_spec_volumeMode, R"schema(["enum","Filesystem","Block"])schema", nullptr);
    bindField("spec.resources.requests.storage", ui->field_spec_resources_requests_storage, R"schema("s")schema", nullptr);
    bindField("spec.resources.limits.storage", ui->field_spec_resources_limits_storage, R"schema("s")schema", nullptr);
    bindField("spec.storageClassName", ui->field_spec_storageClassName, R"schema("s")schema", ui->field_spec_storageClassNameEmpty);
    bindField("spec.volumeAttributesClassName", ui->field_spec_volumeAttributesClassName, R"schema("s")schema", nullptr);
    bindField("spec.volumeName", ui->field_spec_volumeName, R"schema("s")schema", nullptr);
    bindField("spec.dataSource.apiGroup", ui->field_spec_dataSource_apiGroup, R"schema("s")schema", nullptr);
    bindField("spec.dataSource.kind", ui->field_spec_dataSource_kind, R"schema("s")schema", nullptr);
    bindField("spec.dataSource.name", ui->field_spec_dataSource_name, R"schema("s")schema", nullptr);
    bindField("spec.dataSourceRef.apiGroup", ui->field_spec_dataSourceRef_apiGroup, R"schema("s")schema", nullptr);
    bindField("spec.dataSourceRef.kind", ui->field_spec_dataSourceRef_kind, R"schema("s")schema", nullptr);
    bindField("spec.dataSourceRef.name", ui->field_spec_dataSourceRef_name, R"schema("s")schema", nullptr);
    bindField("spec.dataSourceRef.namespace", ui->field_spec_dataSourceRef_namespace, R"schema("s")schema", nullptr);
    bindField("spec.selector.matchLabels", ui->field_spec_selector_matchLabels, R"schema("map")schema", nullptr);
    bindField("spec.selector.matchExpressions", ui->field_spec_selector_matchExpressions, R"schema([{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}])schema", nullptr);
}
PersistentVolumeClaimConfig::~PersistentVolumeClaimConfig() { delete ui; }
