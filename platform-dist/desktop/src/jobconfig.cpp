#include "jobconfig.h"
#include "ui_jobconfig.h"
JobConfig::JobConfig(QWidget *parent) : ResourceFormBase("Job", parent), ui(new Ui::JobConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.parallelism", ui->field_spec_parallelism, R"schema("i")schema", nullptr);
    bindField("spec.completions", ui->field_spec_completions, R"schema("i")schema", nullptr);
    bindField("spec.backoffLimit", ui->field_spec_backoffLimit, R"schema("i")schema", nullptr);
    bindField("spec.activeDeadlineSeconds", ui->field_spec_activeDeadlineSeconds, R"schema("i")schema", nullptr);
    bindField("spec.ttlSecondsAfterFinished", ui->field_spec_ttlSecondsAfterFinished, R"schema("i")schema", nullptr);
    bindField("spec.completionMode", ui->field_spec_completionMode, R"schema(["enum","NonIndexed","Indexed"])schema", nullptr);
    bindField("spec.manualSelector", ui->field_spec_manualSelector, R"schema("b")schema", nullptr);
    bindField("spec.backoffLimitPerIndex", ui->field_spec_backoffLimitPerIndex, R"schema("i")schema", nullptr);
    bindField("spec.maxFailedIndexes", ui->field_spec_maxFailedIndexes, R"schema("i")schema", nullptr);
    bindField("spec.podReplacementPolicy", ui->field_spec_podReplacementPolicy, R"schema(["enum","TerminatingOrFailed","Failed"])schema", nullptr);
    bindField("spec.podFailurePolicy.rules", ui->field_spec_podFailurePolicy_rules, R"schema([{"action":["enum","FailJob","FailIndex","Ignore","Count"],"onExitCodes":{"containerName":"s","operator":["enum","In","NotIn"],"values":["i"]},"onPodConditions":[{"type":"s","status":["enum","True","False","Unknown"]}]}])schema", nullptr);
    bindField("spec.successPolicy.rules", ui->field_spec_successPolicy_rules, R"schema([{"succeededCount":"i","succeededIndexes":"s"}])schema", nullptr);
    bindField("spec.selector.matchLabels", ui->field_spec_selector_matchLabels, R"schema("map")schema", nullptr);
    bindField("spec.selector.matchExpressions", ui->field_spec_selector_matchExpressions, R"schema([{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}])schema", nullptr);
    setupPod(ui->BaddPod, ui->podTemplatePanel, ui->podTemplateLayout);
}
JobConfig::~JobConfig() { delete ui; }
