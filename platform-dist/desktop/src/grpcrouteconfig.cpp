#include "grpcrouteconfig.h"
#include "ui_grpcrouteconfig.h"
GRPCRouteConfig::GRPCRouteConfig(QWidget *parent) : ResourceFormBase("GRPCRoute", parent), ui(new Ui::GRPCRouteConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindGatewayParent(ui->field_gatewaySectionName);
    bindField("spec.hostnames", ui->field_spec_hostnames, R"schema(["s"])schema", nullptr);
    bindField("spec.rules", ui->field_spec_rules, R"schema([{"name":"s","matches":[{"headers":[{"name":"s","value":"s","type":["enum","Exact","RegularExpression"]}],"method":{"type":["enum","Exact","RegularExpression"],"service":"s","method":"s"}}],"filters":[{"requestHeaderModifier":{"set":[{"name":"s","value":"s"}],"add":[{"name":"s","value":"s"}],"remove":["s"]},"responseHeaderModifier":{"set":[{"name":"s","value":"s"}],"add":[{"name":"s","value":"s"}],"remove":["s"]},"requestMirror":{"backendRef":{"name":"s","namespace":"s","port":"i"},"percent":"i","fraction":{"numerator":"i","denominator":"i"}},"type":["enum","RequestHeaderModifier","ResponseHeaderModifier","RequestMirror"]}],"backendRefs":[{"group":"s","kind":"s","name":"s","namespace":"s","port":"i","weight":"i","filters":[{"requestHeaderModifier":{"set":[{"name":"s","value":"s"}],"add":[{"name":"s","value":"s"}],"remove":["s"]},"responseHeaderModifier":{"set":[{"name":"s","value":"s"}],"add":[{"name":"s","value":"s"}],"remove":["s"]},"requestMirror":{"backendRef":{"name":"s","namespace":"s","port":"i"},"percent":"i","fraction":{"numerator":"i","denominator":"i"}},"type":["enum","RequestHeaderModifier","ResponseHeaderModifier","RequestMirror"]}]}]}])schema", nullptr);
}
GRPCRouteConfig::~GRPCRouteConfig() { delete ui; }
