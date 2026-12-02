#include "cronjobconfig.h"
#include "ui_cronjobconfig.h"
CronJobConfig::CronJobConfig(QWidget *parent) : ResourceFormBase("CronJob", parent), ui(new Ui::CronJobConfig)
{
    ui->setupUi(this);
    setupForm(ui->metaName, ui->metaNamespace, ui->hideResource, ui->resourceWidget);
    bindField("labels", ui->field_labels, R"schema("map")schema", nullptr);
    bindField("annotations", ui->field_annotations, R"schema("map")schema", nullptr);
    bindField("ownerReferences", ui->field_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","controller":"b","blockOwnerDeletion":"b"}])schema", nullptr);
    bindField("spec.schedule", ui->field_spec_schedule, R"schema("s")schema", nullptr);
    bindField("spec.timeZone", ui->field_spec_timeZone, R"schema("s")schema", nullptr);
    bindField("spec.concurrencyPolicy", ui->field_spec_concurrencyPolicy, R"schema(["enum","Allow","Forbid","Replace"])schema", nullptr);
    bindField("spec.startingDeadlineSeconds", ui->field_spec_startingDeadlineSeconds, R"schema("i")schema", nullptr);
    bindField("spec.successfulJobsHistoryLimit", ui->field_spec_successfulJobsHistoryLimit, R"schema("i")schema", nullptr);
    bindField("spec.failedJobsHistoryLimit", ui->field_spec_failedJobsHistoryLimit, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.metadata.labels", ui->field_spec_jobTemplate_metadata_labels, R"schema("map")schema", nullptr);
    bindField("spec.jobTemplate.metadata.annotations", ui->field_spec_jobTemplate_metadata_annotations, R"schema("map")schema", nullptr);
    bindField("spec.jobTemplate.spec.parallelism", ui->field_spec_jobTemplate_spec_parallelism, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.completions", ui->field_spec_jobTemplate_spec_completions, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.backoffLimit", ui->field_spec_jobTemplate_spec_backoffLimit, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.activeDeadlineSeconds", ui->field_spec_jobTemplate_spec_activeDeadlineSeconds, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.ttlSecondsAfterFinished", ui->field_spec_jobTemplate_spec_ttlSecondsAfterFinished, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.completionMode", ui->field_spec_jobTemplate_spec_completionMode, R"schema(["enum","NonIndexed","Indexed"])schema", nullptr);
    bindField("spec.jobTemplate.spec.manualSelector", ui->field_spec_jobTemplate_spec_manualSelector, R"schema("b")schema", nullptr);
    bindField("spec.jobTemplate.spec.backoffLimitPerIndex", ui->field_spec_jobTemplate_spec_backoffLimitPerIndex, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.maxFailedIndexes", ui->field_spec_jobTemplate_spec_maxFailedIndexes, R"schema("i")schema", nullptr);
    bindField("spec.jobTemplate.spec.podReplacementPolicy", ui->field_spec_jobTemplate_spec_podReplacementPolicy, R"schema(["enum","TerminatingOrFailed","Failed"])schema", nullptr);
    bindField("spec.jobTemplate.spec.podFailurePolicy.rules", ui->field_spec_jobTemplate_spec_podFailurePolicy_rules, R"schema([{"action":["enum","FailJob","FailIndex","Ignore","Count"],"onExitCodes":{"containerName":"s","operator":["enum","In","NotIn"],"values":["i"]},"onPodConditions":[{"type":"s","status":["enum","True","False","Unknown"]}]}])schema", nullptr);
    bindField("spec.jobTemplate.spec.successPolicy.rules", ui->field_spec_jobTemplate_spec_successPolicy_rules, R"schema([{"succeededCount":"i","succeededIndexes":"s"}])schema", nullptr);
    bindField("spec.jobTemplate.spec.selector.matchLabels", ui->field_spec_jobTemplate_spec_selector_matchLabels, R"schema("map")schema", nullptr);
    bindField("spec.jobTemplate.spec.selector.matchExpressions", ui->field_spec_jobTemplate_spec_selector_matchExpressions, R"schema([{"key":"s","operator":["enum","In","NotIn","Exists","DoesNotExist"],"values":["s"]}])schema", nullptr);
    bindField("spec.jobTemplate.metadata.ownerReferences", ui->field_spec_jobTemplate_metadata_ownerReferences, R"schema([{"apiVersion":"s","kind":"s","name":"s","uid":"s","blockOwnerDeletion":"b","controller":"b"}])schema", nullptr);
    setupPod(ui->BaddPod, ui->podTemplatePanel, ui->podTemplateLayout);
}
CronJobConfig::~CronJobConfig() { delete ui; }
