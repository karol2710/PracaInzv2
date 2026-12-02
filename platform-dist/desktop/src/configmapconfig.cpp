#include "configmapconfig.h"
#include "ui_configmapconfig.h"
ConfigMapConfig::ConfigMapConfig(QWidget *parent) : ResourceFormBase("ConfigMap", parent), ui(new Ui::ConfigMapConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("data", ui->field_data, R"schema("multimap")schema", nullptr);
    bindField("binaryData", ui->field_binaryData, R"schema("multimap")schema", nullptr);
    bindField("immutable", ui->field_immutable, R"schema("b")schema", nullptr);
}
ConfigMapConfig::~ConfigMapConfig() { delete ui; }
