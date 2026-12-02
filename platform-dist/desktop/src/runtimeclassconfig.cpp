#include "runtimeclassconfig.h"
#include "ui_runtimeclassconfig.h"
RuntimeClassConfig::RuntimeClassConfig(QWidget *parent) : ResourceFormBase("RuntimeClass", parent), ui(new Ui::RuntimeClassConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("handler", ui->field_handler, R"schema("s")schema", nullptr);
    bindField("overhead.podFixed.cpu", ui->field_overhead_podFixed_cpu, R"schema("s")schema", nullptr);
    bindField("overhead.podFixed.memory", ui->field_overhead_podFixed_memory, R"schema("s")schema", nullptr);
    bindField("scheduling.tolerations", ui->field_scheduling_tolerations, R"schema([{"key":"s","operator":["enum","Equal","Exists"],"value":"s","effect":["enum","NoSchedule","PreferNoSchedule","NoExecute"],"tolerationSeconds":"i"}])schema", nullptr);
}
RuntimeClassConfig::~RuntimeClassConfig() { delete ui; }
