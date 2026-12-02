#include "statefulsetconfig.h"
#include "ui_statefulsetconfig.h"
StatefulSetConfig::StatefulSetConfig(QWidget *parent) : ResourceFormBase("StatefulSet", parent), ui(new Ui::StatefulSetConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.replicas", ui->field_spec_replicas, R"schema("i")schema", nullptr);
    bindField("spec.minReadySeconds", ui->field_spec_minReadySeconds, R"schema("i")schema", nullptr);
    bindField("spec.serviceName", ui->field_spec_serviceName, R"schema("s")schema", nullptr);
    bindField("spec.podManagementPolicy", ui->field_spec_podManagementPolicy, R"schema(["enum","OrderedReady","Parallel"])schema", nullptr);
    bindField("spec.revisionHistoryLimit", ui->field_spec_revisionHistoryLimit, R"schema("i")schema", nullptr);
    bindField("spec.updateStrategy.type", ui->field_spec_updateStrategy_type, R"schema(["enum","RollingUpdate","OnDelete"])schema", nullptr);
    bindField("spec.updateStrategy.rollingUpdate.partition", ui->field_spec_updateStrategy_rollingUpdate_partition, R"schema("i")schema", nullptr);
    bindField("spec.updateStrategy.rollingUpdate.maxUnavailable", ui->field_spec_updateStrategy_rollingUpdate_maxUnavailable, R"schema("x")schema", nullptr);
    bindField("spec.ordinals.start", ui->field_spec_ordinals_start, R"schema("i")schema", nullptr);
    bindField("spec.persistentVolumeClaimRetentionPolicy.whenDeleted", ui->field_spec_persistentVolumeClaimRetentionPolicy_whenDeleted, R"schema(["enum","Retain","Delete"])schema", nullptr);
    bindField("spec.persistentVolumeClaimRetentionPolicy.whenScaled", ui->field_spec_persistentVolumeClaimRetentionPolicy_whenScaled, R"schema(["enum","Retain","Delete"])schema", nullptr);
    bindField("spec.volumeClaimTemplates", ui->field_spec_volumeClaimTemplates, R"schema([{"metadata":{"name":"s","labels":"map","annotations":"map","ownerReferences":[{"apiVersion":"s","kind":"s","name":"s","uid":"s","blockOwnerDeletion":"b","controller":"b"}]},"spec":{"accessModes":[["enum","ReadWriteOnce","ReadOnlyMany","ReadWriteMany","ReadWriteOncePod"]],"volumeMode":["enum","Filesystem","Block"],"storageClassName":"s","volumeAttributesClassName":"s","volumeName":"s","resources":{"limits":{"storage":"s"},"requests":{"storage":"s"}},"selector":{"matchLabels":"map","matchExpressions":[{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}]},"dataSource":{"apiGroup":"s","kind":"s","name":"s"},"dataSourceRef":{"apiGroup":"s","kind":"s","name":"s","namespace":"s"}},"apiVersion":{"$const":"v1"},"kind":{"$const":"PersistentVolumeClaim"}}])schema", nullptr);
    bindField("spec.selector.matchLabels", ui->field_spec_selector_matchLabels, R"schema("map")schema", nullptr);
    bindField("spec.selector.matchExpressions", ui->field_spec_selector_matchExpressions, R"schema([{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}])schema", nullptr);
    setupPod(ui->BaddPod, ui->podTemplatePanel, ui->podTemplateLayout);
}
StatefulSetConfig::~StatefulSetConfig() { delete ui; }
