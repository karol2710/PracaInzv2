#include "secretconfig.h"
#include "ui_secretconfig.h"
SecretConfig::SecretConfig(QWidget *parent) : ResourceFormBase("Secret", parent), ui(new Ui::SecretConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("type", ui->field_type, R"schema("s")schema", nullptr);
    bindField("stringData", ui->field_stringData, R"schema("multimap")schema", nullptr);
    bindField("data", ui->field_data, R"schema("multimap")schema", nullptr);
    bindField("immutable", ui->field_immutable, R"schema("b")schema", nullptr);
}
SecretConfig::~SecretConfig() { delete ui; }
