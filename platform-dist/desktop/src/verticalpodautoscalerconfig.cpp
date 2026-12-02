#include "verticalpodautoscalerconfig.h"
#include "ui_verticalpodautoscalerconfig.h"
VerticalPodAutoscalerConfig::VerticalPodAutoscalerConfig(QWidget *parent) : ResourceFormBase("VerticalPodAutoscaler", parent), ui(new Ui::VerticalPodAutoscalerConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("finalizers", ui->field_finalizers, R"schema(["s"])schema", nullptr);
    bindField("spec.targetRef.apiVersion", ui->field_spec_targetRef_apiVersion, R"schema("s")schema", nullptr);
    bindField("spec.targetRef.kind", ui->field_spec_targetRef_kind, R"schema("s")schema", nullptr);
    bindField("spec.targetRef.name", ui->field_spec_targetRef_name, R"schema("s")schema", nullptr);
    bindField("spec.updatePolicy.updateMode", ui->field_spec_updatePolicy_updateMode, R"schema(["enum","Off","Initial","Recreate","InPlaceOrRecreate","InPlace","Auto"])schema", nullptr);
    bindField("spec.updatePolicy.minReplicas", ui->field_spec_updatePolicy_minReplicas, R"schema("i")schema", nullptr);
    bindField("spec.updatePolicy.evictionRequirements", ui->field_spec_updatePolicy_evictionRequirements, R"schema([{"resources":["s"],"changeRequirement":["enum","TargetHigherThanRequests","TargetLowerThanRequests"]}])schema", nullptr);
    bindField("spec.resourcePolicy.containerPolicies", ui->field_spec_resourcePolicy_containerPolicies, R"schema([{"containerName":"s","mode":["enum","Auto","Off"],"minAllowed":"map","maxAllowed":"map","controlledResources":["s"],"controlledValues":["enum","RequestsAndLimits","RequestsOnly"]}])schema", nullptr);
    bindField("spec.recommenders", ui->field_spec_recommenders, R"schema([{"name":"s"}])schema", nullptr);
}
VerticalPodAutoscalerConfig::~VerticalPodAutoscalerConfig() { delete ui; }
