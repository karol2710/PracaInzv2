#include "limitrangeconfig.h"
#include "ui_limitrangeconfig.h"
LimitRangeConfig::LimitRangeConfig(QWidget *parent) : ResourceFormBase("LimitRange", parent), ui(new Ui::LimitRangeConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.limits", ui->field_spec_limits, R"schema([{"type":["enum","Container","Pod","PersistentVolumeClaim"],"default":{"cpu":"s","memory":"s","storage":"s"},"defaultRequest":{"cpu":"s","memory":"s","storage":"s"},"min":{"cpu":"s","memory":"s","storage":"s"},"max":{"cpu":"s","memory":"s","storage":"s"},"maxLimitRequestRatio":{"cpu":"s","memory":"s","storage":"s"}}])schema", nullptr);
}
LimitRangeConfig::~LimitRangeConfig() { delete ui; }
