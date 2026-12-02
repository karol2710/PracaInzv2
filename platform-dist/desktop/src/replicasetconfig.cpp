#include "replicasetconfig.h"
#include "ui_replicasetconfig.h"
ReplicaSetConfig::ReplicaSetConfig(QWidget *parent) : ResourceFormBase("ReplicaSet", parent), ui(new Ui::ReplicaSetConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.replicas", ui->field_spec_replicas, R"schema("i")schema", nullptr);
    bindField("spec.minReadySeconds", ui->field_spec_minReadySeconds, R"schema("i")schema", nullptr);
    bindField("spec.selector.matchLabels", ui->field_spec_selector_matchLabels, R"schema("map")schema", nullptr);
    bindField("spec.selector.matchExpressions", ui->field_spec_selector_matchExpressions, R"schema([{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}])schema", nullptr);
    setupPod(ui->BaddPod, ui->podTemplatePanel, ui->podTemplateLayout);
}
ReplicaSetConfig::~ReplicaSetConfig() { delete ui; }
