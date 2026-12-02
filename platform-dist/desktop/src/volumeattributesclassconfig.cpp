#include "volumeattributesclassconfig.h"
#include "ui_volumeattributesclassconfig.h"
VolumeAttributesClassConfig::VolumeAttributesClassConfig(QWidget *parent) : ResourceFormBase("VolumeAttributesClass", parent), ui(new Ui::VolumeAttributesClassConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("driverName", ui->field_driverName, R"schema("s")schema", nullptr);
    bindField("parameters", ui->field_parameters, R"schema("map")schema", nullptr);
}
VolumeAttributesClassConfig::~VolumeAttributesClassConfig() { delete ui; }
