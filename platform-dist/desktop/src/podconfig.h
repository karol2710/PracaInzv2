#ifndef PODCONFIG_H
#define PODCONFIG_H

#include <QWidget>
#include <QJsonObject>
#include <QLineEdit>
#include <QBoxLayout>
#include <QComboBox>
#include <QMap>

class QGroupBox;

namespace Ui {
class PodConfig;
}

class PodConfig : public QWidget
{
    Q_OBJECT

public:
    explicit PodConfig(QWidget *parent = nullptr);
    ~PodConfig();
    void setNamespace(const QString &namespaceName);
    QJsonObject toJson() const;
    QJsonObject podTemplateJson() const;
    void setResourceName(const QString &name);
    void setDeploymentTemplateMode(const QString &deploymentName);
    void setJobTemplateMode(const QString &name);
    void setTemplateDisplayName(const QString &name);

private slots:
    void on_BaddNameserver_clicked();
    void on_BaddSearch_clicked();
    void on_BaddOption_clicked();
    void on_BaddHostAlias_clicked();
    void on_BaddTol_clicked();
    void on_BaddTop_clicked();
    void on_BaddWeightNode_clicked();
    void on_BaddMatchExprNode_clicked();
    void on_BaddMatchFieldsNode_clicked();
    void on_BaddWeightPod_clicked();
    void on_BaddLabelSelPod_clicked();
    void on_BaddNameSelPod_clicked();
    void on_BaddWeightAnti_clicked();
    void on_BaddLabelSelAnti_clicked();
    void on_BaddNameSelAnti_clicked();

    void on_BaddSysctlsParam_clicked();

    void on_BaddImageSecret_clicked();

    void on_BaddContainer_clicked();
    void on_BaddVolume_clicked();

    void on_hidePod_clicked();

    void on_metaName_editingFinished();

private:
    Ui::PodConfig *ui;
    struct resourceRow
    {
        QLineEdit *key;
        QLineEdit *value;
    };
    struct resourceRowSingle
    {
        QLineEdit *value;
    };
    struct HostnameRow
    {
        QLineEdit *hostname;
        QHBoxLayout *layout;
    };
    struct IpRow
    {
        QLineEdit *ip;
        QWidget *container;
        QVBoxLayout *hostnameLayout;
        QList<HostnameRow*> hostnames;
    };
    struct tolerationRow
    {
        QLineEdit *key;
        QComboBox *effect;
        QComboBox *operato;
        QLineEdit *tolSec;
        QLineEdit *value;
    };
    struct ExpressionRow
    {
        QWidget *container;
        QLineEdit *key;
        QComboBox *operato;
        QVBoxLayout *valuesLayout;
        QList<QLineEdit*> values;
        QList<QLineEdit*> capabilityAdd;
        QList<QLineEdit*> capabilityDrop;
    };
    struct LabelRow
    {
        QWidget *container;
        QLineEdit *key;
        QLineEdit *value;
    };
    struct WeightValueRow
    {
        QWidget *container;
        QLineEdit *value;
    };
    struct WeightNodeRow
    {
        QWidget *container;
        QLineEdit *weight;

        QVBoxLayout *expressionsLayout;
        QVBoxLayout *fieldsLayout;

        QList<ExpressionRow*> expressions;
        QList<ExpressionRow*> fields;
    };
    struct TopologyRow
    {
        QWidget *container;

        QLineEdit *topologyKey;
        QLineEdit *maxSkew;
        QLineEdit *minDomains;

        QComboBox *nodeAffinityPolicy;
        QComboBox *nodeTaintsPolicy;
        QComboBox *whenUnsatisfiable;

        QVBoxLayout *expressionsLayout;
        QVBoxLayout *labelsLayout;

        QList<ExpressionRow*> expressions;
        QList<LabelRow*> labels;
    };
    struct NodeAffinityRow
    {
        QWidget *container;
        QVBoxLayout *expressionsLayout;
        QVBoxLayout *fieldsLayout;

        QList<ExpressionRow*> expressions;
        QList<ExpressionRow*> fields;
    };
    struct SelectorRow
    {
        QWidget *container;
        QVBoxLayout *expressionsLayout;
        QVBoxLayout *labelsLayout;

        QList<ExpressionRow*> expressions;
        QList<LabelRow*> labels;
    };
    struct WeightPodRow
    {
        QWidget *container;

        QLineEdit *weight;
        QLineEdit *topologyKey;

        ExpressionRow namespaces;
        ExpressionRow matchLabelKeys;
        ExpressionRow mismatchLabelKeys;

        SelectorRow labelSelector;
        SelectorRow namespaceSelector;
    };
    struct PodSelectorRow
    {
        QWidget *container;
        bool namespaceSelector = false;

        QVBoxLayout *expressionsLayout;
        QVBoxLayout *labelsLayout;

        QList<ExpressionRow*> expressions;
        QList<LabelRow*> labels;
    };
    struct WeightAntiRow
    {
        QWidget *container;

        QLineEdit *weight;
        QLineEdit *topologyKey;

        ExpressionRow namespaces;
        ExpressionRow matchLabelKeys;
        ExpressionRow mismatchLabelKeys;

        SelectorRow labelSelector;
        SelectorRow namespaceSelector;
    };
    struct EnvRow
    {
        QWidget *container;
        QLineEdit *name;
        QLineEdit *value;

        QComboBox *valueFromType;

        QLineEdit *refKey;
        QLineEdit *refName;

        QLineEdit *apiVersion;
        QLineEdit *fieldPath;

        QLineEdit *resourceContainerName;
        QLineEdit *resource;
        QLineEdit *divisor;
    };
    struct EnvFromRow
    {
        QWidget *container;
        QLineEdit *prefix;
        QComboBox *type;
        QLineEdit *name;
    };
    struct PortRow
    {
        QWidget *container;
        QLineEdit *name;
        QLineEdit *hostIP;
        QLineEdit *hostPort;
        QLineEdit *containerPort;
        QComboBox *protocol;
    };
    struct HttpHeaderRow
    {
        QWidget *container;
        QLineEdit *name;
        QLineEdit *value;
    };
    struct LifecycleHandlerRow
    {
        QWidget *container;
        QComboBox *type;

        ExpressionRow execCommand;

        QLineEdit *httpHost;
        QLineEdit *httpPath;
        QLineEdit *httpPort;
        QComboBox *httpScheme;

        QVBoxLayout *headersLayout;
        QList<HttpHeaderRow*> headers;

        QLineEdit *sleepSeconds;
    };
    // Uniwersalny wiersz dla powtarzalnych, zagnieżdżonych pól kontenera.
    // Kluczem w mapie jest nazwa pola z API Kubernetes.
    struct DynamicFieldsRow
    {
        QWidget *container;
        QMap<QString, QLineEdit*> textFields;
        QMap<QString, QComboBox*> comboFields;
        QList<QLineEdit*> values;
        QList<QLineEdit*> capabilityAdd;
        QList<QLineEdit*> capabilityDrop;
    };
    struct VolumeItemRow
    {
        QWidget *container;
        QLineEdit *key;
        QLineEdit *path;
        QLineEdit *mode;
    };
    struct VolumeRow
    {
        QWidget *container;
        QLineEdit *name;
        QComboBox *type;
        QGroupBox *configMapGroup;
        QLineEdit *configMapName;
        QLineEdit *configMapDefaultMode;
        QVBoxLayout *configMapItemsLayout;
        QList<VolumeItemRow*> configMapItems;
        QGroupBox *emptyDirGroup;
        QLineEdit *emptyDirMedium;
        QLineEdit *emptyDirSizeLimit;
        QGroupBox *ephemeralGroup;
        QLineEdit *metadataName;
        QLineEdit *metadataNamespace;
        QVBoxLayout *metadataAnnotationsLayout;
        QList<LabelRow*> metadataAnnotations;
        QLineEdit *volumeMode;
        QLineEdit *volumeName;
        QLineEdit *storageClassName;
        QLineEdit *volumeAttributesClassName;
        ExpressionRow accessModes;
        QLineEdit *dataSourceName;
        QLineEdit *dataSourceApiGroup;
        QLineEdit *dataSourceKind;
        QLineEdit *dataSourceRefName;
        QLineEdit *dataSourceRefNamespace;
        QLineEdit *dataSourceRefApiGroup;
        QLineEdit *dataSourceRefKind;
        QLineEdit *limitsStorage;
        QLineEdit *requestsStorage;
        QVBoxLayout *selectorExpressionsLayout;
        QVBoxLayout *selectorLabelsLayout;
        QList<ExpressionRow*> selectorExpressions;
        QList<LabelRow*> selectorLabels;
        QVBoxLayout *metadataLabelsLayout;
        QList<LabelRow*> metadataLabels;
        QGroupBox *hostPathGroup;
        QLineEdit *hostPathPath;
        QComboBox *hostPathType;
        QGroupBox *pvcGroup;
        QLineEdit *claimName;
        QComboBox *readOnly;
        QGroupBox *secretGroup;
        QLineEdit *secretName;
        QLineEdit *secretDefaultMode;
        QVBoxLayout *secretItemsLayout;
        QList<VolumeItemRow*> secretItems;
    };
    struct ContainerRow
    {
        QWidget *container;
        QComboBox *containerType;

        // Podstawowe pola
        QLineEdit *name;
        QLineEdit *image;
        QComboBox *imagePullPolicy;
        QComboBox *stdinEnabled;
        QComboBox *stdinOnce;
        QComboBox *tty;
        QLineEdit *terminationMessagePath;
        QComboBox *terminationMessagePolicy;
        QLineEdit *workingDir;
        QComboBox *restartPolicy;
        QList<EnvRow*> envRows;
        QList<EnvFromRow*> envFromRows;
        QList<PortRow*> portRows;
        QList<DynamicFieldsRow*> lifecycleRows;
        QList<DynamicFieldsRow*> probeRows;
        QList<DynamicFieldsRow*> volumeMountRows;
        QList<DynamicFieldsRow*> volumeDeviceRows;
        QList<DynamicFieldsRow*> resizePolicyRows;
        QList<DynamicFieldsRow*> restartRuleRows;
        DynamicFieldsRow *resources;
        DynamicFieldsRow *securityContext;

        LifecycleHandlerRow *postStart;
        LifecycleHandlerRow *preStop;

        // Listy tekstowe
        ExpressionRow args;
        ExpressionRow command;

        // Sekcje zagnieżdżone
        QVBoxLayout *lifecycleLayout;
        QVBoxLayout *envLayout;
        QVBoxLayout *envFromLayout;
        QVBoxLayout *portsLayout;
        QVBoxLayout *probesLayout;
        QVBoxLayout *volumeMountsLayout;
        QVBoxLayout *volumeDevicesLayout;
        QVBoxLayout *resourcesLayout;
        QVBoxLayout *resizePolicyLayout;
        QVBoxLayout *restartPolicyRulesLayout;
        QVBoxLayout *securityContextLayout;
    };

    QList<ContainerRow*> containerRows;
    QList<VolumeRow*> volumeRows;
    QList<WeightAntiRow*> weightAntiRows;
    QList<PodSelectorRow*> antiSelectorRows;
    QList<PodSelectorRow*> podSelectorRows;
    QList<WeightPodRow*> weightPodRows;
    QList<TopologyRow*> topologyRows;
    QList<WeightNodeRow*> weightNodeRows;
    QList<NodeAffinityRow*> nodeAffinityRows;

    QList<resourceRow> resourceRows;
    QList<resourceRow> resourceRowsLab;
    QList<resourceRowSingle> resourceRowsNameServer;
    QList<resourceRowSingle> resourceRowsSearches;
    QList<resourceRow> resourceRowsOptions;
    QList<IpRow*> ipRows;
    QList<tolerationRow> tolRow;
    QList<LabelRow*> sysctlRows;
    QList<LabelRow*> secretRows;

    void addFieldsAnn();
    void addFieldsLab();
    void addHostname(IpRow *ipRow);

    void addMatchExpression(QVBoxLayout *layout, QList<ExpressionRow*> *expressions);
    void addMatchLabel(QVBoxLayout *layout, QList<LabelRow*> *labels);
    void addExpressionValue(ExpressionRow *expression);
    void addWeightExpression(WeightNodeRow *weightNode, bool matchFields);
    void addWeightValue(ExpressionRow *expression);

};

#endif // PODCONFIG_H
