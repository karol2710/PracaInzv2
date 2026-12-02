#include "serviceconfig.h"
#include "ui_serviceconfig.h"
ServiceConfig::ServiceConfig(QWidget *parent) : ResourceFormBase("Service", parent), ui(new Ui::ServiceConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.type", ui->field_spec_type, R"schema(["enum","ClusterIP","NodePort","LoadBalancer","ExternalName"])schema", nullptr);
    bindField("spec.selector", ui->field_spec_selector, R"schema("map")schema", nullptr);
    bindField("spec.ports", ui->field_spec_ports, R"schema([{"name":"s","protocol":["enum","TCP","UDP","SCTP"],"appProtocol":"s","port":"i","targetPort":"x"}])schema", nullptr);
    bindField("spec.clusterIP", ui->field_spec_clusterIP, R"schema("s")schema", nullptr);
    bindField("spec.externalName", ui->field_spec_externalName, R"schema("s")schema", nullptr);
    bindField("spec.sessionAffinity", ui->field_spec_sessionAffinity, R"schema(["enum","None","ClientIP"])schema", nullptr);
    bindField("spec.sessionAffinityConfig.clientIP.timeoutSeconds", ui->field_spec_sessionAffinityConfig_clientIP_timeoutSeconds, R"schema("i")schema", nullptr);
    bindField("spec.publishNotReadyAddresses", ui->field_spec_publishNotReadyAddresses, R"schema("b")schema", nullptr);
    bindField("spec.trafficDistribution", ui->field_spec_trafficDistribution, R"schema("s")schema", nullptr);
}
ServiceConfig::~ServiceConfig() { delete ui; }
