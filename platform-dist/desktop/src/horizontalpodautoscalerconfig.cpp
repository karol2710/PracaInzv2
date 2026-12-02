#include "horizontalpodautoscalerconfig.h"
#include "ui_horizontalpodautoscalerconfig.h"
HorizontalPodAutoscalerConfig::HorizontalPodAutoscalerConfig(QWidget *parent) : ResourceFormBase("HorizontalPodAutoscaler", parent), ui(new Ui::HorizontalPodAutoscalerConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("finalizers", ui->field_finalizers, R"schema(["s"])schema", nullptr);
    bindField("spec.scaleTargetRef.apiVersion", ui->field_spec_scaleTargetRef_apiVersion, R"schema("s")schema", nullptr);
    bindField("spec.scaleTargetRef.kind", ui->field_spec_scaleTargetRef_kind, R"schema("s")schema", nullptr);
    bindField("spec.scaleTargetRef.name", ui->field_spec_scaleTargetRef_name, R"schema("s")schema", nullptr);
    bindField("spec.minReplicas", ui->field_spec_minReplicas, R"schema("i")schema", nullptr);
    bindField("spec.maxReplicas", ui->field_spec_maxReplicas, R"schema("i")schema", nullptr);
    bindField("spec.metrics", ui->field_spec_metrics, R"schema([{"type":["enum","Resource","ContainerResource","Pods","Object","External"],"resource":{"name":"s","target":{"type":["enum","Utilization","Value","AverageValue"],"averageUtilization":"i","value":"s","averageValue":"s"}},"containerResource":{"name":"s","container":"s","target":{"type":["enum","Utilization","Value","AverageValue"],"averageUtilization":"i","value":"s","averageValue":"s"}},"pods":{"metric":{"name":"s","selector":{"matchLabels":"map","matchExpressions":[{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}]}},"target":{"type":["enum","Utilization","Value","AverageValue"],"averageUtilization":"i","value":"s","averageValue":"s"}},"external":{"metric":{"name":"s","selector":{"matchLabels":"map","matchExpressions":[{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}]}},"target":{"type":["enum","Utilization","Value","AverageValue"],"averageUtilization":"i","value":"s","averageValue":"s"}},"object":{"describedObject":{"apiVersion":"s","kind":"s","name":"s"},"metric":{"name":"s","selector":{"matchLabels":"map","matchExpressions":[{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}]}},"target":{"type":["enum","Utilization","Value","AverageValue"],"averageUtilization":"i","value":"s","averageValue":"s"}}}])schema", nullptr);
    bindField("spec.behavior.scaleUp.stabilizationWindowSeconds", ui->field_spec_behavior_scaleUp_stabilizationWindowSeconds, R"schema("i")schema", nullptr);
    bindField("spec.behavior.scaleUp.selectPolicy", ui->field_spec_behavior_scaleUp_selectPolicy, R"schema(["enum","Max","Min","Disabled"])schema", nullptr);
    bindField("spec.behavior.scaleUp.policies", ui->field_spec_behavior_scaleUp_policies, R"schema([{"type":["enum","Pods","Percent"],"value":"i","periodSeconds":"i"}])schema", nullptr);
    bindField("spec.behavior.scaleDown.stabilizationWindowSeconds", ui->field_spec_behavior_scaleDown_stabilizationWindowSeconds, R"schema("i")schema", nullptr);
    bindField("spec.behavior.scaleDown.selectPolicy", ui->field_spec_behavior_scaleDown_selectPolicy, R"schema(["enum","Max","Min","Disabled"])schema", nullptr);
    bindField("spec.behavior.scaleDown.policies", ui->field_spec_behavior_scaleDown_policies, R"schema([{"type":["enum","Pods","Percent"],"value":"i","periodSeconds":"i"}])schema", nullptr);
}
HorizontalPodAutoscalerConfig::~HorizontalPodAutoscalerConfig() { delete ui; }
