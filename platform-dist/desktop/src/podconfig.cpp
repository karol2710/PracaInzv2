#include "podconfig.h"
#include "ui_podconfig.h"
#include "resourcejson.h"
#include <QCheckBox>
#include <QToolBox>
#include <QLineEdit>
#include <QList>
#include <QPushButton>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QGroupBox>
#include <QLabel>
#include <QMap>
#include <QStringList>


PodConfig::PodConfig(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PodConfig)
{
    ui->setupUi(this);
    connect(ui->BaddAnnotation, &QPushButton::clicked, this, &PodConfig::addFieldsAnn);
    connect(ui->Baddlabel, &QPushButton::clicked, this, &PodConfig::addFieldsLab);

    auto *intval = new QRegularExpressionValidator(QRegularExpression("[0-9]{0,15}"),this);
    ui->metaDeletionGrace->setValidator(intval);
    ui->podDeathTime->setValidator(intval);
    ui->terminationGracePeriod->setValidator(intval);
    ui->priority->setValidator(intval);
    ui->fsGroup->setValidator(intval);
    ui->runAsGroup->setValidator(intval);
    ui->runAsUser->setValidator(intval);
    ui->metaNamespace->setReadOnly(true);
    // Kubernetes owns this metadata on deletion, not on resource creation.
    ui->metaDeletionGrace->setEnabled(false);
    ui->metaDeletionGrace->setToolTip(tr("Server-managed metadata; use Pod terminationGracePeriodSeconds to set shutdown grace."));
    for(auto *c : QList<QCheckBox*>{ui->metaOwnerController,ui->metaOwnerBlockOwner,ui->automountServiceAccountToken,
            ui->checkBox,ui->checkBox_2,ui->checkBox_3,ui->checkBox_4,ui->checkBox_5,ui->checkBox_6,ui->checkBox_8})
        ResourceJson::optionalCheck(c);
    ResourceJson::optionalCombo(ui->restartPolicy);
    ui->priority->setValidator(new QRegularExpressionValidator(QRegularExpression("-?[0-9]{0,10}"),this));
    for(auto *field : QList<QLineEdit*>{ui->namespacesPod,ui->namespacesAnti,ui->matchLabelKeysPod,ui->mismatchLabelKeysPod,ui->matchLabelKeysAnti,ui->mismatchLabelKeysAnti,ui->supplementalGroups})
        field->setToolTip(tr("Comma-separated list"));

}

PodConfig::~PodConfig()
{
    delete ui;
}

void PodConfig::addFieldsAnn()
{
    QHBoxLayout *row = new QHBoxLayout();

    QLineEdit *key = new QLineEdit();
    QLineEdit *value = new QLineEdit();

    key->setPlaceholderText("key");
    value->setPlaceholderText("value");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(key);
    row->addWidget(value);
    row->addWidget(remove);

    resourceRows.append(resourceRow{key, value});

    ui->annVertical->addLayout(row);

    connect(remove, &QPushButton::clicked, this, [this, row, key, value, remove]()
    {
        for (int i = 0; i < resourceRows.size(); i++)
        {
            if (resourceRows[i].key == key)
            {
                resourceRows.removeAt(i);
                break;
            }
        }

        ui->annVertical->removeItem(row);

        delete key;
        delete value;
        delete remove;
        delete row;
    });

    /* To get those values
    for (const ResourceRow &row : resourceRows)
    {
    QString key = row.key->text();
    QString value = row.value->text();

    qDebug() << key << ":" << value;
    }
    */
}

void PodConfig::addFieldsLab()
{
    QHBoxLayout *row = new QHBoxLayout();

    QLineEdit *key = new QLineEdit();
    QLineEdit *value = new QLineEdit();

    key->setPlaceholderText("key");
    value->setPlaceholderText("value");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(key);
    row->addWidget(value);
    row->addWidget(remove);

    resourceRowsLab.append(resourceRow{key, value});

    ui->labVertical->addLayout(row);

    connect(remove, &QPushButton::clicked, this, [this, row, key, value, remove]()
        {
            for (int i = 0; i < resourceRowsLab.size(); i++)
            {
                if (resourceRowsLab[i].key == key)
                {
                    resourceRowsLab.removeAt(i);
                    break;
                }
            }

            ui->labVertical->removeItem(row);

            delete key;
            delete value;
            delete remove;
            delete row;
        });

    /* To get those values
    for (const ResourceRow &row : resourceRows)
    {
    QString key = row.key->text();
    QString value = row.value->text();

    qDebug() << key << ":" << value;
    }
    */
}
void PodConfig::on_BaddNameserver_clicked()
{
    QHBoxLayout *row = new QHBoxLayout();

    QLineEdit *value = new QLineEdit();

    value->setPlaceholderText("Ip Address");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(value);
    row->addWidget(remove);

    resourceRowsNameServer.append(resourceRowSingle{value});

    ui->nameserversVertical->addLayout(row);

    connect(remove, &QPushButton::clicked, this, [this, row, value, remove]()
        {
            for (int i = 0; i < resourceRowsNameServer.size(); i++)
            {
                if (resourceRowsNameServer[i].value == value)
                {
                    resourceRowsNameServer.removeAt(i);
                    break;
                }
            }

            ui->nameserversVertical->removeItem(row);

            delete value;
            delete remove;
            delete row;
        });

    /* To get those values
    for (const ResourceRow &row : resourceRows)
    {
    QString key = row.key->text();
    QString value = row.value->text();

    qDebug() << key << ":" << value;
    }
    */
}


void PodConfig::on_BaddSearch_clicked()
{
    QHBoxLayout *row = new QHBoxLayout();

    QLineEdit *value = new QLineEdit();

    value->setPlaceholderText("Search");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(value);
    row->addWidget(remove);

    resourceRowsSearches.append(resourceRowSingle{value});

    ui->searchesVertical->addLayout(row);

    connect(remove, &QPushButton::clicked, this, [this, row, value, remove]()
        {
            for (int i = 0; i < resourceRowsSearches.size(); i++)
            {
                if (resourceRowsSearches[i].value == value)
                {
                    resourceRowsSearches.removeAt(i);
                    break;
                }
            }

            ui->searchesVertical->removeItem(row);

            delete value;
            delete remove;
            delete row;
        });

    /* To get those values
    for (const ResourceRow &row : resourceRows)
    {
    QString key = row.key->text();
    QString value = row.value->text();

    qDebug() << key << ":" << value;
    }
    */
}


void PodConfig::on_BaddOption_clicked()
{
    QHBoxLayout *row = new QHBoxLayout();

    QLineEdit *key = new QLineEdit();
    QLineEdit *value = new QLineEdit();

    key->setPlaceholderText("key");
    value->setPlaceholderText("value");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(key);
    row->addWidget(value);
    row->addWidget(remove);

    resourceRowsOptions.append(resourceRow{key, value});

    ui->optionsVertical->addLayout(row);

    connect(remove, &QPushButton::clicked, this, [this, row, key, value, remove]()
        {
            for (int i = 0; i < resourceRowsOptions.size(); i++)
            {
                if (resourceRowsOptions[i].key == key)
                {
                    resourceRowsOptions.removeAt(i);
                    break;
                }
            }

            ui->optionsVertical->removeItem(row);

            delete key;
            delete value;
            delete remove;
            delete row;
        });

    /* To get those values
    for (const ResourceRow &row : resourceRows)
    {
    QString key = row.key->text();
    QString value = row.value->text();

    qDebug() << key << ":" << value;
    }
    */
}


void PodConfig::on_BaddHostAlias_clicked()
{
    IpRow *ipRow = new IpRow();

    // Kontener pojedynczego IP
    ipRow->container = new QWidget();

    QVBoxLayout *containerLayout = new QVBoxLayout(ipRow->container);

    // Wiersz IP
    QHBoxLayout *ipLayout = new QHBoxLayout();

    ipRow->ip = new QLineEdit();
    ipRow->ip->setPlaceholderText("IP Address");

    QPushButton *BaddHostname = new QPushButton("+ Hostname");

    QPushButton *removeIp = new QPushButton("x");
    removeIp->setFixedWidth(30);

    ipLayout->addWidget(ipRow->ip);
    ipLayout->addWidget(BaddHostname);
    ipLayout->addWidget(removeIp);

    containerLayout->addLayout(ipLayout);

    // Osobny layout hostname dla tego IP
    ipRow->hostnameLayout = new QVBoxLayout();

    containerLayout->addLayout(ipRow->hostnameLayout);

    // Dodanie całego kontenera do głównego layoutu
    ui->hostAliasesVertical->addWidget(ipRow->container);

    ipRows.append(ipRow);

    // Dodawanie hostname do konkretnego IP
    connect(BaddHostname, &QPushButton::clicked,
        this, [this, ipRow]()
        {
            addHostname(ipRow);
        });

    // Usuwanie IP i wszystkich jego hostname
    connect(removeIp, &QPushButton::clicked,
        this, [this, ipRow]()
        {
            ipRows.removeOne(ipRow);

            for (HostnameRow *hostname : ipRow->hostnames)
            {
                delete hostname;
            }

            delete ipRow->container;
            delete ipRow;
        });

    /* odczytywanie
    for (const IpRow *ipRow : ipRows)
    {
        QString ip = ipRow->ip->text();

        qDebug() << "IP:" << ip;

        for (const HostnameRow *hostnameRow : ipRow->hostnames)
        {
            QString hostname = hostnameRow->hostname->text();

            qDebug() << "Hostname:" << hostname;
        }
    }
    */
}

void PodConfig::addHostname(IpRow *ipRow)
{
    HostnameRow *hostnameRow = new HostnameRow();

    QHBoxLayout *row = new QHBoxLayout();

    hostnameRow->hostname = new QLineEdit();
    hostnameRow->hostname->setPlaceholderText("Hostname");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(hostnameRow->hostname);
    row->addWidget(remove);

    hostnameRow->layout = row;

    // Dodajemy hostname do layoutu konkretnego IP
    ipRow->hostnameLayout->addLayout(row);

    ipRow->hostnames.append(hostnameRow);

    // Usuwanie pojedynczego hostname
    connect(remove, &QPushButton::clicked,
        this, [ipRow, hostnameRow, remove]()
        {
            ipRow->hostnames.removeOne(hostnameRow);

            ipRow->hostnameLayout->removeItem(hostnameRow->layout);

            delete hostnameRow->hostname;
            delete remove;
            delete hostnameRow->layout;
            delete hostnameRow;
        });
}

void PodConfig::on_BaddTol_clicked()
{
    QVBoxLayout *row = new QVBoxLayout();

    // --- Pierwszy rząd ---
    QHBoxLayout *firstRow = new QHBoxLayout();

    QLineEdit *key = new QLineEdit();
    QComboBox *effect = new QComboBox();
    effect->addItems({"NoExecute", "NoSchedule", "PreferNoSchedule"});
    ResourceJson::optionalCombo(effect);

    QComboBox *operato = new QComboBox();
    operato->addItems({"Equal", "Exists", "Gt", "Lt"});
    ResourceJson::optionalCombo(operato);

    firstRow->addWidget(key);
    firstRow->addWidget(effect);
    firstRow->addWidget(operato);

    // --- Drugi rząd ---
    QHBoxLayout *secondRow = new QHBoxLayout();

    QLineEdit *tolSec = new QLineEdit();
    QLineEdit *value = new QLineEdit();

    auto *intvals = new QRegularExpressionValidator(QRegularExpression("[0-9]{0,15}"),this);
    tolSec->setValidator(intvals);

    value->setPlaceholderText("Value");
    key->setPlaceholderText("Key");
    tolSec->setPlaceholderText("Toleration Seconds");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    secondRow->addWidget(value);
    secondRow->addWidget(tolSec);
    secondRow->addWidget(remove);

    // --- Połączenie rzędów ---
    row->addLayout(firstRow);
    row->addLayout(secondRow);

    tolRow.append(tolerationRow{key, effect, operato, tolSec, value});

    ui->tolerationsVertical->addLayout(row);

    // --- Usuwanie ---
    connect(remove, &QPushButton::clicked, this,
    [this, row, value, key, effect, operato, tolSec, remove]()
    {
        for (int i = 0; i < tolRow.size(); i++)
        {
            if (tolRow[i].value == value)
            {
                tolRow.removeAt(i);
                break;
            }
        }

        ui->tolerationsVertical->removeItem(row);

        delete value;
        delete key;
        delete effect;
        delete operato;
        delete tolSec;
        delete remove;
        delete row;
    });

    /* To get those values
    for (const tolerationRow &row : tolRow)
    {
        QString key = row.key->text();
        QString effect = row.effect->currentText();
        QString operato = row.operato->currentText();
        QString tolSec = row.tolSec->text();
        QString value = row.value->text();

        qDebug() << key << effect << operato << tolSec << value;
    }
    */
}


void PodConfig::on_BaddTop_clicked()
{
    TopologyRow *topology = new TopologyRow;

    topology->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(topology->container);

    // --- Podstawowe pola ---

    QHBoxLayout *row1 = new QHBoxLayout;

    topology->topologyKey = new QLineEdit;
    topology->topologyKey->setPlaceholderText("Topology Key");

    topology->maxSkew = new QLineEdit;
    topology->maxSkew->setPlaceholderText("Max Skew");

    topology->minDomains = new QLineEdit;
    topology->minDomains->setPlaceholderText("Min Domains");

    auto *validator = new QRegularExpressionValidator(
        QRegularExpression("[0-9]{0,15}"), topology->container);

    topology->maxSkew->setValidator(validator);
    topology->minDomains->setValidator(validator);

    row1->addWidget(topology->topologyKey);
    row1->addWidget(topology->maxSkew);
    row1->addWidget(topology->minDomains);

    QHBoxLayout *row2 = new QHBoxLayout;

    topology->nodeAffinityPolicy = new QComboBox;
    topology->nodeAffinityPolicy->addItems({"Affinity policy", "Honor", "Ignore"});

    topology->nodeTaintsPolicy = new QComboBox;
    topology->nodeTaintsPolicy->addItems({"Taints policy", "Honor", "Ignore"});

    topology->whenUnsatisfiable = new QComboBox;
    topology->whenUnsatisfiable->addItems({
        "When unsatisfiable",
        "DoNotSchedule",
        "ScheduleAnyway"
    });

    row2->addWidget(topology->nodeAffinityPolicy);
    row2->addWidget(topology->nodeTaintsPolicy);
    row2->addWidget(topology->whenUnsatisfiable);

    mainLayout->addLayout(row1);
    mainLayout->addLayout(row2);

    // --- Match Expressions ---

    mainLayout->addWidget(new QLabel("Match Expressions"));

    topology->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(topology->expressionsLayout);

    QPushButton *addExpressionButton =
        new QPushButton("+ Match Expression");

    mainLayout->addWidget(addExpressionButton);

    // --- Match Labels ---

    mainLayout->addWidget(new QLabel("Match Labels"));

    topology->labelsLayout = new QVBoxLayout;
    mainLayout->addLayout(topology->labelsLayout);

    QPushButton *addLabelButton =
        new QPushButton("+ Match Label");

    mainLayout->addWidget(addLabelButton);

    // --- Usuwanie całego bloku ---

    QPushButton *removeTopology = new QPushButton("Remove Topology");

    mainLayout->addWidget(removeTopology);

    // Dodanie do głównego layoutu
    ui->topologyVertical->addWidget(topology->container);

    topologyRows.append(topology);

    connect(addExpressionButton, &QPushButton::clicked,
    this, [this, topology]()
    {
        addMatchExpression(
            topology->expressionsLayout,
            &topology->expressions
            );
    });

    connect(addLabelButton, &QPushButton::clicked,
            this, [this, topology]()
            {
                addMatchLabel(
                    topology->labelsLayout,
                    &topology->labels
                    );
            });

    connect(removeTopology, &QPushButton::clicked,
    this, [this, topology]()
    {
        topologyRows.removeOne(topology);

        qDeleteAll(topology->expressions);
        qDeleteAll(topology->labels);

        delete topology->container;
        delete topology;
    });
    /* Odczytywanie
    for (const TopologyRow *topology : topologyRows)
    {
        qDebug() << "Topology Key:"
                 << topology->topologyKey->text();

        qDebug() << "Max Skew:"
                 << topology->maxSkew->text();

        qDebug() << "Min Domains:"
                 << topology->minDomains->text();

        qDebug() << "Node Affinity Policy:"
                 << topology->nodeAffinityPolicy->currentText();

        qDebug() << "Node Taints Policy:"
                 << topology->nodeTaintsPolicy->currentText();

        qDebug() << "When Unsatisfiable:"
                 << topology->whenUnsatisfiable->currentText();

        // Match Expressions
        for (const ExpressionRow *expression : topology->expressions)
        {
            qDebug() << "Expression:"
                     << expression->key->text()
                     << expression->operato->currentText();

            for (QLineEdit *value : expression->values)
            {
                qDebug() << "Value:" << value->text();
            }
        }

        // Match Labels
        for (const LabelRow *label : topology->labels)
        {
            qDebug() << "Label:"
                     << label->key->text()
                     << label->value->text();
        }
    }
    */
}

void PodConfig::addMatchExpression(QVBoxLayout *layout, QList<ExpressionRow*> *expressions)
{
    ExpressionRow *expression = new ExpressionRow;

    expression->container = new QWidget;
    QVBoxLayout *mainLayout =
        new QVBoxLayout(expression->container);

    QHBoxLayout *row = new QHBoxLayout;

    expression->key = new QLineEdit;
    expression->key->setPlaceholderText("Key");

    expression->operato = new QComboBox;
    expression->operato->addItems({
        "In",
        "NotIn",
        "Exists",
        "DoesNotExist"
    });

    QPushButton *addValue = new QPushButton("+ Value");
    QPushButton *remove = new QPushButton("x");

    row->addWidget(expression->key);
    row->addWidget(expression->operato);
    row->addWidget(addValue);
    row->addWidget(remove);

    mainLayout->addLayout(row);

    expression->valuesLayout = new QVBoxLayout;
    mainLayout->addLayout(expression->valuesLayout);

    layout->addWidget(expression->container);
    expressions->append(expression);

    connect(addValue, &QPushButton::clicked,
            this, [this, expression]()
            {
                addExpressionValue(expression);
            });

    connect(remove, &QPushButton::clicked,
            this, [expressions, expression]()
            {
                expressions->removeOne(expression);

                delete expression->container;
                delete expression;
            });
}

void PodConfig::addExpressionValue(ExpressionRow *expression)
{
    QHBoxLayout *row = new QHBoxLayout;

    QLineEdit *value = new QLineEdit;
    value->setPlaceholderText("Value");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(value);
    row->addWidget(remove);

    expression->valuesLayout->addLayout(row);
    expression->values.append(value);

    connect(remove, &QPushButton::clicked,
    this, [expression, value, row, remove]()
    {
        expression->values.removeOne(value);

        delete value;
        delete remove;
        delete row;
    });
}

void PodConfig::addMatchLabel(QVBoxLayout *layout, QList<LabelRow*> *labels)
{
    LabelRow *label = new LabelRow;

    label->container = new QWidget;
    QHBoxLayout *row = new QHBoxLayout(label->container);

    label->key = new QLineEdit;
    label->key->setPlaceholderText("Key");

    label->value = new QLineEdit;
    label->value->setPlaceholderText("Value");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(label->key);
    row->addWidget(label->value);
    row->addWidget(remove);

    layout->addWidget(label->container);
    labels->append(label);

    connect(remove, &QPushButton::clicked,
            this, [labels, label]()
            {
                labels->removeOne(label);
                delete label->container;
                delete label;
            });
}

void PodConfig::on_BaddWeightNode_clicked()
{
    WeightNodeRow *weightNode = new WeightNodeRow;

    weightNode->container = new QWidget;
    QVBoxLayout *mainLayout =
        new QVBoxLayout(weightNode->container);

    // --- Weight ---

    QHBoxLayout *weightLayout = new QHBoxLayout;

    weightNode->weight = new QLineEdit;
    weightNode->weight->setPlaceholderText("Weight");

    auto *validator = new QRegularExpressionValidator(
        QRegularExpression("[0-9]{0,15}"),
        weightNode->weight
        );

    weightNode->weight->setValidator(validator);

    QPushButton *removeNode = new QPushButton("Remove Node");

    weightLayout->addWidget(weightNode->weight);
    weightLayout->addWidget(removeNode);

    mainLayout->addLayout(weightLayout);

    // --- Match Expressions ---

    mainLayout->addWidget(new QLabel("Match Expressions"));

    weightNode->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(weightNode->expressionsLayout);

    QPushButton *addExpression =
        new QPushButton("+ Match Expression");

    mainLayout->addWidget(addExpression);

    // --- Match Fields ---

    mainLayout->addWidget(new QLabel("Match Fields"));

    weightNode->fieldsLayout = new QVBoxLayout;
    mainLayout->addLayout(weightNode->fieldsLayout);

    QPushButton *addField =
        new QPushButton("+ Match Field");

    mainLayout->addWidget(addField);

    // --- Dodanie bloku do layoutu ---

    ui->PDSIDENodeVer->addWidget(weightNode->container);

    weightNodeRows.append(weightNode);

    // --- Połączenia ---

    connect(addExpression, &QPushButton::clicked,
    this, [this, weightNode]()
    {
        addMatchExpression(
            weightNode->expressionsLayout,
            &weightNode->expressions
            );
    });

    connect(addField, &QPushButton::clicked,
    this, [this, weightNode]()
    {
        addMatchExpression(
            weightNode->fieldsLayout,
            &weightNode->fields
            );
    });

    connect(removeNode, &QPushButton::clicked,
    this, [this, weightNode]()
    {
        weightNodeRows.removeOne(weightNode);

        qDeleteAll(weightNode->expressions);
        qDeleteAll(weightNode->fields);

        delete weightNode->container;
        delete weightNode;
    });
    /* Odczytywanie
    for (const ExpressionRow *expression : node->expressions)
    {
        qDebug() << expression->key->text()
                 << expression->operato->currentText();

        for (QLineEdit *value : expression->values)
        {
            qDebug() << "Value:" << value->text();
        }
    }
    */
}

void PodConfig::on_BaddMatchExprNode_clicked()
{
    NodeAffinityRow *node = new NodeAffinityRow;

    node->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(node->container);

    node->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(node->expressionsLayout);

    ui->RDSIDENodeVer->addWidget(node->container);

    nodeAffinityRows.append(node);

    addMatchExpression(
        node->expressionsLayout,
        &node->expressions
        );
}

void PodConfig::on_BaddMatchFieldsNode_clicked()
{
    NodeAffinityRow *node = new NodeAffinityRow;

    node->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(node->container);

    node->fieldsLayout = new QVBoxLayout;
    mainLayout->addLayout(node->fieldsLayout);

    ui->RDSIDENodeVer->addWidget(node->container);

    nodeAffinityRows.append(node);

    addMatchExpression(
        node->fieldsLayout,
        &node->fields
        );
}


void PodConfig::on_BaddWeightPod_clicked()
{
    WeightPodRow *pod = new WeightPodRow;

    pod->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(pod->container);

    // Weight
    QHBoxLayout *weightLayout = new QHBoxLayout;

    QLabel *weightLabel = new QLabel("Weight:");
    pod->weight = new QLineEdit;
    pod->weight->setPlaceholderText("Weight");

    weightLayout->addWidget(weightLabel);
    weightLayout->addWidget(pod->weight);

    mainLayout->addLayout(weightLayout);

    // Pod Affinity Term
    QGroupBox *affinityGroup = new QGroupBox("Pod Affinity Term");
    QVBoxLayout *affinityLayout = new QVBoxLayout(affinityGroup);

    // Namespaces
    affinityLayout->addWidget(new QLabel("Namespaces:"));

    pod->namespaces.valuesLayout = new QVBoxLayout;
    affinityLayout->addLayout(pod->namespaces.valuesLayout);

    QPushButton *addNamespace = new QPushButton("+ Namespace");
    affinityLayout->addWidget(addNamespace);

    connect(addNamespace, &QPushButton::clicked,
    this, [this, pod]() {
        addExpressionValue(&pod->namespaces);
    });

    // Topology Key
    QHBoxLayout *topologyLayout = new QHBoxLayout;

    topologyLayout->addWidget(new QLabel("Topology Key:"));

    pod->topologyKey = new QLineEdit;
    pod->topologyKey->setPlaceholderText("Topology Key");

    topologyLayout->addWidget(pod->topologyKey);

    affinityLayout->addLayout(topologyLayout);

    // Label Selector
    QGroupBox *labelSelectorGroup = new QGroupBox("Label Selector");
    QVBoxLayout *labelSelectorLayout = new QVBoxLayout(labelSelectorGroup);

    pod->labelSelector.container = labelSelectorGroup;

    // Label Selector - Match Expressions
    labelSelectorLayout->addWidget(new QLabel("Match Expressions:"));

    pod->labelSelector.expressionsLayout = new QVBoxLayout;
    labelSelectorLayout->addLayout(pod->labelSelector.expressionsLayout);

    QPushButton *addLabelExpression =
        new QPushButton("+ Match Expression");

    labelSelectorLayout->addWidget(addLabelExpression);

    connect(addLabelExpression, &QPushButton::clicked,
    this, [this, pod]() {
        addMatchExpression(
            pod->labelSelector.expressionsLayout,
            &pod->labelSelector.expressions
            );
    });

    // Label Selector - Match Labels
    labelSelectorLayout->addWidget(new QLabel("Match Labels:"));

    pod->labelSelector.labelsLayout = new QVBoxLayout;
    labelSelectorLayout->addLayout(pod->labelSelector.labelsLayout);

    QPushButton *addLabel = new QPushButton("+ Match Label");
    labelSelectorLayout->addWidget(addLabel);

    connect(addLabel, &QPushButton::clicked,
    this, [this, pod]() {
        addMatchLabel(
            pod->labelSelector.labelsLayout,
            &pod->labelSelector.labels
            );
    });

    affinityLayout->addWidget(labelSelectorGroup);

    // Match Label Keys
    affinityLayout->addWidget(new QLabel("Match Label Keys:"));

    pod->matchLabelKeys.valuesLayout = new QVBoxLayout;
    affinityLayout->addLayout(pod->matchLabelKeys.valuesLayout);

    QPushButton *addMatchLabelKey =
        new QPushButton("+ Match Label Key");

    affinityLayout->addWidget(addMatchLabelKey);

    connect(addMatchLabelKey, &QPushButton::clicked,
    this, [this, pod]() {
        addExpressionValue(&pod->matchLabelKeys);
    });

    // Mismatch Label Keys
    affinityLayout->addWidget(new QLabel("Mismatch Label Keys:"));

    pod->mismatchLabelKeys.valuesLayout = new QVBoxLayout;
    affinityLayout->addLayout(pod->mismatchLabelKeys.valuesLayout);

    QPushButton *addMismatchLabelKey =
        new QPushButton("+ Mismatch Label Key");

    affinityLayout->addWidget(addMismatchLabelKey);

    connect(addMismatchLabelKey, &QPushButton::clicked,
    this, [this, pod]() {
        addExpressionValue(&pod->mismatchLabelKeys);
    });

    // Namespace Selector
    QGroupBox *namespaceSelectorGroup =
        new QGroupBox("Namespace Selector");

    QVBoxLayout *namespaceSelectorLayout =
        new QVBoxLayout(namespaceSelectorGroup);

    pod->namespaceSelector.container = namespaceSelectorGroup;

    // Namespace Selector - Match Expressions
    namespaceSelectorLayout->addWidget(new QLabel("Match Expressions:"));

    pod->namespaceSelector.expressionsLayout = new QVBoxLayout;
    namespaceSelectorLayout->addLayout(
        pod->namespaceSelector.expressionsLayout
        );

    QPushButton *addNamespaceExpression =
        new QPushButton("+ Match Expression");

    namespaceSelectorLayout->addWidget(addNamespaceExpression);

    connect(addNamespaceExpression, &QPushButton::clicked,
    this, [this, pod]() {
        addMatchExpression(
            pod->namespaceSelector.expressionsLayout,
            &pod->namespaceSelector.expressions
            );
    });

    // Namespace Selector - Match Labels
    namespaceSelectorLayout->addWidget(new QLabel("Match Labels:"));

    pod->namespaceSelector.labelsLayout = new QVBoxLayout;
    namespaceSelectorLayout->addLayout(
        pod->namespaceSelector.labelsLayout
        );

    QPushButton *addNamespaceLabel =
        new QPushButton("+ Match Label");

    namespaceSelectorLayout->addWidget(addNamespaceLabel);

    connect(addNamespaceLabel, &QPushButton::clicked,
    this, [this, pod]() {
        addMatchLabel(
            pod->namespaceSelector.labelsLayout,
            &pod->namespaceSelector.labels
            );
    });

    affinityLayout->addWidget(namespaceSelectorGroup);

    mainLayout->addWidget(affinityGroup);

    // Remove entire block
    QPushButton *removePod = new QPushButton("Remove Weighted Pod");

    mainLayout->addWidget(removePod);

    connect(removePod, &QPushButton::clicked,
    this, [this, pod]() {
        weightPodRows.removeOne(pod);
        delete pod->container;
        delete pod;
    });

    // Add block to UI
    ui->PDSIDEPodVer->addWidget(pod->container);

    weightPodRows.append(pod);
     /* odczytywanie
    for (WeightPodRow *pod : weightPodRows)
    {
        QString weight = pod->weight->text();
        QString topologyKey = pod->topologyKey->text();

        auto labelExpressions =
            getMatchExpressions(pod->labelSelector.expressions);

        auto namespaceExpressions =
            getMatchExpressions(pod->namespaceSelector.expressions);

        auto labelLabels =
            getMatchLabels(pod->labelSelector.labels);

        auto namespaceLabels =
            getMatchLabels(pod->namespaceSelector.labels);
    }
     */
}

void PodConfig::on_BaddLabelSelPod_clicked()
{
    PodSelectorRow *selector = new PodSelectorRow;

    selector->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(selector->container);
    mainLayout->addWidget(new QLabel("Pod label selector"));

    // Match Expressions
    mainLayout->addWidget(new QLabel("Match Expressions:"));

    selector->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->expressionsLayout);

    QPushButton *addExpression =
        new QPushButton("+ Match Expression");

    mainLayout->addWidget(addExpression);

    connect(addExpression, &QPushButton::clicked,
            this, [this, selector]()
            {
                addMatchExpression(
                    selector->expressionsLayout,
                    &selector->expressions
                    );
            });

    // Match Labels
    mainLayout->addWidget(new QLabel("Match Labels:"));

    selector->labelsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->labelsLayout);

    QPushButton *addLabel =
        new QPushButton("+ Match Label");

    mainLayout->addWidget(addLabel);

    connect(addLabel, &QPushButton::clicked,
            this, [this, selector]()
            {
                addMatchLabel(
                    selector->labelsLayout,
                    &selector->labels
                    );
            });

    // Remove
    QPushButton *remove = new QPushButton("Remove Selector");
    mainLayout->addWidget(remove);

    connect(remove, &QPushButton::clicked,
            this, [this, selector]()
            {
                podSelectorRows.removeOne(selector);
                delete selector->container;
                delete selector;
            });

    // Add to UI
    ui->RDSIDEPodVer->addWidget(selector->container);

    podSelectorRows.append(selector);
}

void PodConfig::on_BaddNameSelPod_clicked()
{
    PodSelectorRow *selector = new PodSelectorRow;
    selector->namespaceSelector = true;

    selector->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(selector->container);
    mainLayout->addWidget(new QLabel("Namespace selector"));

    // Match Expressions
    mainLayout->addWidget(new QLabel("Match Expressions:"));

    selector->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->expressionsLayout);

    QPushButton *addExpression =
        new QPushButton("+ Match Expression");

    mainLayout->addWidget(addExpression);

    connect(addExpression, &QPushButton::clicked,
            this, [this, selector]()
            {
                addMatchExpression(
                    selector->expressionsLayout,
                    &selector->expressions
                    );
            });

    // Match Labels
    mainLayout->addWidget(new QLabel("Match Labels:"));

    selector->labelsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->labelsLayout);

    QPushButton *addLabel =
        new QPushButton("+ Match Label");

    mainLayout->addWidget(addLabel);

    connect(addLabel, &QPushButton::clicked,
            this, [this, selector]()
            {
                addMatchLabel(
                    selector->labelsLayout,
                    &selector->labels
                    );
            });

    // Remove
    QPushButton *remove = new QPushButton("Remove Selector");
    mainLayout->addWidget(remove);

    connect(remove, &QPushButton::clicked,
            this, [this, selector]()
            {
                podSelectorRows.removeOne(selector);
                delete selector->container;
                delete selector;
            });

    // Add to UI
    ui->RDSIDEPodVer->addWidget(selector->container);

    podSelectorRows.append(selector);
}

void PodConfig::on_BaddWeightAnti_clicked()
{
    WeightAntiRow *anti = new WeightAntiRow;

    anti->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(anti->container);

    // Weight
    QHBoxLayout *weightLayout = new QHBoxLayout;

    weightLayout->addWidget(new QLabel("Weight:"));

    anti->weight = new QLineEdit;
    anti->weight->setPlaceholderText("Weight");

    weightLayout->addWidget(anti->weight);
    mainLayout->addLayout(weightLayout);

    // Pod Affinity Term
    QGroupBox *affinityGroup = new QGroupBox("Pod Affinity Term");
    QVBoxLayout *affinityLayout = new QVBoxLayout(affinityGroup);

    // Namespaces
    affinityLayout->addWidget(new QLabel("Namespaces:"));

    anti->namespaces.valuesLayout = new QVBoxLayout;
    affinityLayout->addLayout(anti->namespaces.valuesLayout);

    QPushButton *addNamespace = new QPushButton("+ Namespace");
    affinityLayout->addWidget(addNamespace);

    connect(addNamespace, &QPushButton::clicked,
            this, [this, anti]() {
                addExpressionValue(&anti->namespaces);
            });

    // Topology Key
    QHBoxLayout *topologyLayout = new QHBoxLayout;

    topologyLayout->addWidget(new QLabel("Topology Key:"));

    anti->topologyKey = new QLineEdit;
    anti->topologyKey->setPlaceholderText("Topology Key");

    topologyLayout->addWidget(anti->topologyKey);
    affinityLayout->addLayout(topologyLayout);

    // Label Selector
    QGroupBox *labelSelectorGroup = new QGroupBox("Label Selector");
    QVBoxLayout *labelSelectorLayout =
        new QVBoxLayout(labelSelectorGroup);

    anti->labelSelector.container = labelSelectorGroup;

    // Match Expressions
    labelSelectorLayout->addWidget(new QLabel("Match Expressions:"));

    anti->labelSelector.expressionsLayout = new QVBoxLayout;
    labelSelectorLayout->addLayout(
        anti->labelSelector.expressionsLayout
        );

    QPushButton *addLabelExpression =
        new QPushButton("+ Match Expression");

    labelSelectorLayout->addWidget(addLabelExpression);

    connect(addLabelExpression, &QPushButton::clicked,
            this, [this, anti]() {
                addMatchExpression(
                    anti->labelSelector.expressionsLayout,
                    &anti->labelSelector.expressions
                    );
            });

    // Match Labels
    labelSelectorLayout->addWidget(new QLabel("Match Labels:"));

    anti->labelSelector.labelsLayout = new QVBoxLayout;
    labelSelectorLayout->addLayout(
        anti->labelSelector.labelsLayout
        );

    QPushButton *addLabel = new QPushButton("+ Match Label");
    labelSelectorLayout->addWidget(addLabel);

    connect(addLabel, &QPushButton::clicked,
            this, [this, anti]() {
                addMatchLabel(
                    anti->labelSelector.labelsLayout,
                    &anti->labelSelector.labels
                    );
            });

    affinityLayout->addWidget(labelSelectorGroup);

    // Match Label Keys
    affinityLayout->addWidget(new QLabel("Match Label Keys:"));

    anti->matchLabelKeys.valuesLayout = new QVBoxLayout;
    affinityLayout->addLayout(anti->matchLabelKeys.valuesLayout);

    QPushButton *addMatchLabelKey =
        new QPushButton("+ Match Label Key");

    affinityLayout->addWidget(addMatchLabelKey);

    connect(addMatchLabelKey, &QPushButton::clicked,
            this, [this, anti]() {
                addExpressionValue(&anti->matchLabelKeys);
            });

    // Mismatch Label Keys
    affinityLayout->addWidget(new QLabel("Mismatch Label Keys:"));

    anti->mismatchLabelKeys.valuesLayout = new QVBoxLayout;
    affinityLayout->addLayout(anti->mismatchLabelKeys.valuesLayout);

    QPushButton *addMismatchLabelKey =
        new QPushButton("+ Mismatch Label Key");

    affinityLayout->addWidget(addMismatchLabelKey);

    connect(addMismatchLabelKey, &QPushButton::clicked,
            this, [this, anti]() {
                addExpressionValue(&anti->mismatchLabelKeys);
            });

    // Namespace Selector
    QGroupBox *namespaceSelectorGroup =
        new QGroupBox("Namespace Selector");

    QVBoxLayout *namespaceSelectorLayout =
        new QVBoxLayout(namespaceSelectorGroup);

    anti->namespaceSelector.container = namespaceSelectorGroup;

    // Match Expressions
    namespaceSelectorLayout->addWidget(
        new QLabel("Match Expressions:")
        );

    anti->namespaceSelector.expressionsLayout = new QVBoxLayout;

    namespaceSelectorLayout->addLayout(
        anti->namespaceSelector.expressionsLayout
        );

    QPushButton *addNamespaceExpression =
        new QPushButton("+ Match Expression");

    namespaceSelectorLayout->addWidget(addNamespaceExpression);

    connect(addNamespaceExpression, &QPushButton::clicked,
            this, [this, anti]() {
                addMatchExpression(
                    anti->namespaceSelector.expressionsLayout,
                    &anti->namespaceSelector.expressions
                    );
            });

    // Match Labels
    namespaceSelectorLayout->addWidget(
        new QLabel("Match Labels:")
        );

    anti->namespaceSelector.labelsLayout = new QVBoxLayout;

    namespaceSelectorLayout->addLayout(
        anti->namespaceSelector.labelsLayout
        );

    QPushButton *addNamespaceLabel =
        new QPushButton("+ Match Label");

    namespaceSelectorLayout->addWidget(addNamespaceLabel);

    connect(addNamespaceLabel, &QPushButton::clicked,
            this, [this, anti]() {
                addMatchLabel(
                    anti->namespaceSelector.labelsLayout,
                    &anti->namespaceSelector.labels
                    );
            });

    affinityLayout->addWidget(namespaceSelectorGroup);
    mainLayout->addWidget(affinityGroup);

    // Remove
    QPushButton *removeAnti =
        new QPushButton("Remove Weighted Anti");

    mainLayout->addWidget(removeAnti);

    connect(removeAnti, &QPushButton::clicked,
            this, [this, anti]() {
                weightAntiRows.removeOne(anti);
                delete anti->container;
                delete anti;
            });

    // Add to UI
    ui->PDSIDEAntiVer->addWidget(anti->container);

    weightAntiRows.append(anti);
}

void PodConfig::on_BaddLabelSelAnti_clicked()
{
    PodSelectorRow *selector = new PodSelectorRow;

    selector->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(selector->container);
    mainLayout->addWidget(new QLabel("Pod label selector"));

    // Match Expressions
    mainLayout->addWidget(new QLabel("Match Expressions:"));

    selector->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->expressionsLayout);

    QPushButton *addExpression =
        new QPushButton("+ Match Expression");

    mainLayout->addWidget(addExpression);

    connect(addExpression, &QPushButton::clicked,
            this, [this, selector]() {
                addMatchExpression(
                    selector->expressionsLayout,
                    &selector->expressions
                    );
            });

    // Match Labels
    mainLayout->addWidget(new QLabel("Match Labels:"));

    selector->labelsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->labelsLayout);

    QPushButton *addLabel =
        new QPushButton("+ Match Label");

    mainLayout->addWidget(addLabel);

    connect(addLabel, &QPushButton::clicked,
            this, [this, selector]() {
                addMatchLabel(
                    selector->labelsLayout,
                    &selector->labels
                    );
            });

    // Remove
    QPushButton *remove =
        new QPushButton("Remove Label Selector");

    mainLayout->addWidget(remove);

    connect(remove, &QPushButton::clicked,
            this, [this, selector]() {
                antiSelectorRows.removeOne(selector);
                delete selector->container;
                delete selector;
            });

    // Add to UI
    ui->RDSIDEAntiVer->addWidget(selector->container);

    antiSelectorRows.append(selector);
}

void PodConfig::on_BaddNameSelAnti_clicked()
{
    PodSelectorRow *selector = new PodSelectorRow;
    selector->namespaceSelector = true;

    selector->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(selector->container);
    mainLayout->addWidget(new QLabel("Namespace selector"));

    // Match Expressions
    mainLayout->addWidget(new QLabel("Match Expressions:"));

    selector->expressionsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->expressionsLayout);

    QPushButton *addExpression =
        new QPushButton("+ Match Expression");

    mainLayout->addWidget(addExpression);

    connect(addExpression, &QPushButton::clicked,
            this, [this, selector]() {
                addMatchExpression(
                    selector->expressionsLayout,
                    &selector->expressions
                    );
            });

    // Match Labels
    mainLayout->addWidget(new QLabel("Match Labels:"));

    selector->labelsLayout = new QVBoxLayout;
    mainLayout->addLayout(selector->labelsLayout);

    QPushButton *addLabel =
        new QPushButton("+ Match Label");

    mainLayout->addWidget(addLabel);

    connect(addLabel, &QPushButton::clicked,
            this, [this, selector]() {
                addMatchLabel(
                    selector->labelsLayout,
                    &selector->labels
                    );
            });

    // Remove
    QPushButton *remove =
        new QPushButton("Remove Namespace Selector");

    mainLayout->addWidget(remove);

    connect(remove, &QPushButton::clicked,
            this, [this, selector]() {
                antiSelectorRows.removeOne(selector);
                delete selector->container;
                delete selector;
            });

    // Add to UI
    ui->RDSIDEAntiVer->addWidget(selector->container);

    antiSelectorRows.append(selector);
}
/* odczytanie
// Weighted Pod Anti Affinity
for (WeightAntiRow *anti : weightAntiRows)
{
    QString weight = anti->weight->text();
    QString topologyKey = anti->topologyKey->text();

    auto namespaces = anti->namespaces.values;

    auto matchLabelKeys = anti->matchLabelKeys.values;
    auto mismatchLabelKeys = anti->mismatchLabelKeys.values;

    auto labelExpressions =
        getMatchExpressions(anti->labelSelector.expressions);

    auto labelLabels =
        getMatchLabels(anti->labelSelector.labels);

    auto namespaceExpressions =
        getMatchExpressions(anti->namespaceSelector.expressions);

    auto namespaceLabels =
        getMatchLabels(anti->namespaceSelector.labels);
}

// Label Selector / Namespace Selector
for (PodSelectorRow *selector : antiSelectorRows)
{
    auto expressions =
        getMatchExpressions(selector->expressions);

    auto labels =
        getMatchLabels(selector->labels);
}
 */

void PodConfig::on_BaddSysctlsParam_clicked()
{
    LabelRow *sysctl = new LabelRow;

    sysctl->container = new QWidget;
    QHBoxLayout *row = new QHBoxLayout(sysctl->container);

    sysctl->key = new QLineEdit;
    sysctl->key->setPlaceholderText("Name");

    sysctl->value = new QLineEdit;
    sysctl->value->setPlaceholderText("Value");

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(sysctl->key);
    row->addWidget(sysctl->value);
    row->addWidget(remove);

    ui->sysctlsVer->addWidget(sysctl->container);

    sysctlRows.append(sysctl);

    connect(remove, &QPushButton::clicked,
    this, [this, sysctl]()
    {
        sysctlRows.removeOne(sysctl);
        delete sysctl->container;
        delete sysctl;
    });
    /* odczytywanie
    for (SysctlRow *sysctl : sysctlRows)
    {
        QString key = sysctl->key->text();
        QString value = sysctl->value->text();
    }
    */
}


void PodConfig::on_BaddImageSecret_clicked()
{
    LabelRow *secret = new LabelRow;

    secret->container = new QWidget;
    QHBoxLayout *row = new QHBoxLayout(secret->container);

    secret->key = new QLineEdit;
    secret->key->setPlaceholderText("Image pull secret name");

    secret->value = new QLineEdit;
    secret->value->hide();

    QPushButton *remove = new QPushButton("x");
    remove->setFixedWidth(30);

    row->addWidget(secret->key);
    row->addWidget(secret->value);
    row->addWidget(remove);

    ui->sysctlsVer->addWidget(secret->container);

    secretRows.append(secret);

    connect(remove, &QPushButton::clicked,
            this, [this, secret]()
            {
                secretRows.removeOne(secret);
                delete secret->container;
                delete secret;
            });
    /* odczytywanie
    for (secretRow *secret : secretRows)
    {
        QString key = secret->key->text();
        QString value = secret->value->text();
    }
    */
}

void PodConfig::on_BaddContainer_clicked()
{
    ContainerRow *container = new ContainerRow;

    container->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(container->container);

    // Typ kontenera Kubernetes
    QHBoxLayout *containerTypeLayout = new QHBoxLayout;
    containerTypeLayout->addWidget(new QLabel("Container Type:"));

    container->containerType = new QComboBox;
    container->containerType->addItems({
        "Container",
        "initContainers"
    });

    containerTypeLayout->addWidget(container->containerType);
    mainLayout->addLayout(containerTypeLayout);

    // Name
    container->name = new QLineEdit;
    container->name->setPlaceholderText("Name");
    mainLayout->addWidget(container->name);

    // Image
    container->image = new QLineEdit;
    container->image->setPlaceholderText("Image");
    mainLayout->addWidget(container->image);

    // Image Pull Policy
    QHBoxLayout *imagePolicyLayout = new QHBoxLayout;
    imagePolicyLayout->addWidget(new QLabel("Image Pull Policy:"));

    container->imagePullPolicy = new QComboBox;
    container->imagePullPolicy->addItems({
        "Always",
        "IfNotPresent",
        "Never"
    });

    imagePolicyLayout->addWidget(container->imagePullPolicy);
    mainLayout->addLayout(imagePolicyLayout);

    // Args
    QLabel *argsLabel = new QLabel("Args:");
    mainLayout->addWidget(argsLabel);

    container->args.valuesLayout = new QVBoxLayout;
    mainLayout->addLayout(container->args.valuesLayout);

    QPushButton *addArg = new QPushButton("+ Argument");
    mainLayout->addWidget(addArg);

    connect(addArg, &QPushButton::clicked,
            this, [this, container]()
            {
                addExpressionValue(&container->args);
            });

    // Command
    QLabel *commandLabel = new QLabel("Command:");
    mainLayout->addWidget(commandLabel);

    container->command.valuesLayout = new QVBoxLayout;
    mainLayout->addLayout(container->command.valuesLayout);

    QPushButton *addCommand = new QPushButton("+ Command");
    mainLayout->addWidget(addCommand);

    connect(addCommand, &QPushButton::clicked,
            this, [this, container]()
            {
                addExpressionValue(&container->command);
            });

    // stdin, stdinOnce, tty
    QHBoxLayout *stdinLayout = new QHBoxLayout;

    stdinLayout->addWidget(new QLabel("stdin:"));
    container->stdinEnabled = new QComboBox;
    container->stdinEnabled->addItems({"false", "true"});
    stdinLayout->addWidget(container->stdinEnabled);

    stdinLayout->addWidget(new QLabel("stdinOnce:"));
    container->stdinOnce = new QComboBox;
    container->stdinOnce->addItems({"false", "true"});
    stdinLayout->addWidget(container->stdinOnce);

    stdinLayout->addWidget(new QLabel("tty:"));
    container->tty = new QComboBox;
    container->tty->addItems({"false", "true"});
    stdinLayout->addWidget(container->tty);

    mainLayout->addLayout(stdinLayout);

    // Termination Message Path
    container->terminationMessagePath = new QLineEdit;
    container->terminationMessagePath->setPlaceholderText(
        "Termination Message Path"
        );
    mainLayout->addWidget(container->terminationMessagePath);

    // Termination Message Policy
    QHBoxLayout *terminationPolicyLayout = new QHBoxLayout;
    terminationPolicyLayout->addWidget(
        new QLabel("Termination Message Policy:")
        );

    container->terminationMessagePolicy = new QComboBox;
    container->terminationMessagePolicy->addItems({
        "File",
        "FallbackToLogsOnError"
    });

    terminationPolicyLayout->addWidget(
        container->terminationMessagePolicy
        );
    mainLayout->addLayout(terminationPolicyLayout);

    // Working Directory
    container->workingDir = new QLineEdit;
    container->workingDir->setPlaceholderText("Working Directory");
    mainLayout->addWidget(container->workingDir);

    // Restart Policy
    QHBoxLayout *restartPolicyLayout = new QHBoxLayout;
    restartPolicyLayout->addWidget(new QLabel("Restart Policy:"));

    container->restartPolicy = new QComboBox;
    container->restartPolicy->addItems({
        "Always",
        "OnFailure",
        "Never"
    });

    restartPolicyLayout->addWidget(container->restartPolicy);
    mainLayout->addLayout(restartPolicyLayout);
    for(auto *combo: QList<QComboBox*>{container->imagePullPolicy,container->stdinEnabled,container->stdinOnce,container->tty,container->terminationMessagePolicy,container->restartPolicy})
        ResourceJson::optionalCombo(combo);

    // Remove Container
    QPushButton *remove = new QPushButton("Remove Container");
    ui->cantainersVer->addWidget(container->container);

    containerRows.append(container);

    connect(remove, &QPushButton::clicked,
    this, [this, container]()
    {
        containerRows.removeOne(container);

        for (EnvRow *row : container->envRows) delete row;
        for (EnvFromRow *row : container->envFromRows) delete row;
        for (PortRow *row : container->portRows) delete row;
        for (DynamicFieldsRow *row : container->lifecycleRows) delete row;
        for (DynamicFieldsRow *row : container->probeRows) delete row;
        for (DynamicFieldsRow *row : container->volumeMountRows) delete row;
        for (DynamicFieldsRow *row : container->volumeDeviceRows) delete row;
        for (DynamicFieldsRow *row : container->resizePolicyRows) delete row;
        for (DynamicFieldsRow *row : container->restartRuleRows) delete row;
        delete container->resources;
        delete container->securityContext;

        delete container->container;
        delete container;
    });
    // ENV
    QGroupBox *envGroup = new QGroupBox("Environment Variables");
    QVBoxLayout *envGroupLayout = new QVBoxLayout(envGroup);

    QPushButton *addEnv = new QPushButton("+ Environment Variable");

    envGroupLayout->addWidget(addEnv);
    mainLayout->addWidget(envGroup);

    connect(addEnv, &QPushButton::clicked,
    this, [this, container, envGroupLayout]()
    {
        EnvRow *env = new EnvRow;

        env->container = new QWidget;
        QVBoxLayout *layout = new QVBoxLayout(env->container);

        env->name = new QLineEdit;
        env->name->setPlaceholderText("Variable Name");

        env->value = new QLineEdit;
        env->value->setPlaceholderText("Value");

        env->valueFromType = new QComboBox;
        env->valueFromType->addItems({
            "None",
            "configMapKeyRef",
            "fieldRef",
            "resourceFieldRef",
            "secretKeyRef"
        });

        layout->addWidget(env->name);
        layout->addWidget(env->value);
        layout->addWidget(new QLabel("Value From:"));
        layout->addWidget(env->valueFromType);

        env->refKey = new QLineEdit;
        env->refKey->setPlaceholderText("Key");

        env->refName = new QLineEdit;
        env->refName->setPlaceholderText("Name");

        env->apiVersion = new QLineEdit;
        env->apiVersion->setPlaceholderText("API Version");

        env->fieldPath = new QLineEdit;
        env->fieldPath->setPlaceholderText("Field Path");

        env->resourceContainerName = new QLineEdit;
        env->resourceContainerName->setPlaceholderText("Container Name");

        env->resource = new QLineEdit;
        env->resource->setPlaceholderText("Resource");

        env->divisor = new QLineEdit;
        env->divisor->setPlaceholderText("Divisor");

        layout->addWidget(env->refKey);
        layout->addWidget(env->refName);
        layout->addWidget(env->apiVersion);
        layout->addWidget(env->fieldPath);
        layout->addWidget(env->resourceContainerName);
        layout->addWidget(env->resource);
        layout->addWidget(env->divisor);

        env->refKey->hide();
        env->refName->hide();
        env->apiVersion->hide();
        env->fieldPath->hide();
        env->resourceContainerName->hide();
        env->resource->hide();
        env->divisor->hide();

        connect(env->valueFromType,
        &QComboBox::currentTextChanged,
        this, [env](const QString &type)
        {
            env->refKey->setVisible(
                type == "configMapKeyRef" || type == "secretKeyRef"
                );

            env->refName->setVisible(
                type == "configMapKeyRef" || type == "secretKeyRef"
                );

            env->apiVersion->setVisible(type == "fieldRef");
            env->fieldPath->setVisible(type == "fieldRef");

            env->resourceContainerName->setVisible(
                type == "resourceFieldRef"
                );

            env->resource->setVisible(type == "resourceFieldRef");
            env->divisor->setVisible(type == "resourceFieldRef");
        });

        QPushButton *remove = new QPushButton("Remove Variable");
        layout->addWidget(remove);

        envGroupLayout->insertWidget(
            envGroupLayout->count() - 1,
            env->container
            );

        container->envRows.append(env);

        connect(remove, &QPushButton::clicked,
        this, [container, env]()
        {
            container->envRows.removeOne(env);
            delete env->container;
            delete env;
        });
    });
    // ENV FROM
    QGroupBox *envFromGroup = new QGroupBox("Environment From");
    QVBoxLayout *envFromLayout = new QVBoxLayout(envFromGroup);

    QPushButton *addEnvFrom = new QPushButton("+ Environment From");
    envFromLayout->addWidget(addEnvFrom);

    mainLayout->addWidget(envFromGroup);

    connect(addEnvFrom, &QPushButton::clicked,
    this, [this, container, envFromLayout]()
    {
        EnvFromRow *env = new EnvFromRow;

        env->container = new QWidget;
        QHBoxLayout *layout = new QHBoxLayout(env->container);

        env->prefix = new QLineEdit;
        env->prefix->setPlaceholderText("Prefix");

        env->type = new QComboBox;
        env->type->addItems({"configMapRef", "secretRef"});

        env->name = new QLineEdit;
        env->name->setPlaceholderText("Name");

        QPushButton *remove = new QPushButton("x");
        remove->setFixedWidth(30);

        layout->addWidget(env->prefix);
        layout->addWidget(env->type);
        layout->addWidget(env->name);
        layout->addWidget(remove);

        envFromLayout->insertWidget(
            envFromLayout->count() - 1,
            env->container
            );

        container->envFromRows.append(env);

        connect(remove, &QPushButton::clicked,
        this, [container, env]()
        {
            container->envFromRows.removeOne(env);
            delete env->container;
            delete env;
        });
    });
    // PORTS
    QGroupBox *portsGroup = new QGroupBox("Ports");
    QVBoxLayout *portsLayout = new QVBoxLayout(portsGroup);

    QPushButton *addPort = new QPushButton("+ Port");
    portsLayout->addWidget(addPort);

    mainLayout->addWidget(portsGroup);

    connect(addPort, &QPushButton::clicked,
    this, [this, container, portsLayout]()
    {
        PortRow *port = new PortRow;

        port->container = new QWidget;
        QVBoxLayout *layout = new QVBoxLayout(port->container);

        port->name = new QLineEdit;
        port->name->setPlaceholderText("Name");

        port->hostIP = new QLineEdit;
        port->hostIP->setPlaceholderText("Host IP");

        port->hostPort = new QLineEdit;
        port->hostPort->setPlaceholderText("Host Port");

        port->containerPort = new QLineEdit;
        port->containerPort->setPlaceholderText("Container Port");

        port->protocol = new QComboBox;
        port->protocol->addItems({"TCP", "UDP", "SCTP"});
        ResourceJson::optionalCombo(port->protocol);

        layout->addWidget(port->name);
        layout->addWidget(port->hostIP);
        layout->addWidget(port->hostPort);
        layout->addWidget(port->containerPort);
        layout->addWidget(port->protocol);

        QPushButton *remove = new QPushButton("Remove Port");
        layout->addWidget(remove);

        portsLayout->insertWidget(
            portsLayout->count() - 1,
            port->container
            );

        container->portRows.append(port);

        connect(remove, &QPushButton::clicked,
        this, [container, port]()
        {
            container->portRows.removeOne(port);
            delete port->container;
            delete port;
        });
    });

    // Wspolny kreator prostych, dynamicznych wierszy.
    // Pola tekstowe i listy wyboru sa przechowywane w DynamicFieldsRow.
    auto addDynamicSection = [this, container, mainLayout](
        const QString &title,
        QList<DynamicFieldsRow*> *rows,
        const QStringList &textNames,
        const QMap<QString, QStringList> &comboOptions)
    {
        auto *group = new QGroupBox(title);
        auto *groupLayout = new QVBoxLayout(group);
        auto *addButton = new QPushButton("+ Add");
        groupLayout->addWidget(addButton);
        mainLayout->addWidget(group);

        connect(addButton, &QPushButton::clicked, this,
                [this, rows, groupLayout, textNames, comboOptions]()
        {
            auto *item = new DynamicFieldsRow;
            item->container = new QWidget;
            auto *rowLayout = new QVBoxLayout(item->container);

            for (const QString &fieldName : textNames)
            {
                auto *edit = new QLineEdit;
                edit->setPlaceholderText(fieldName);
                item->textFields.insert(fieldName, edit);
                rowLayout->addWidget(edit);
            }
            for (auto it = comboOptions.cbegin(); it != comboOptions.cend(); ++it)
            {
                auto *line = new QHBoxLayout;
                line->addWidget(new QLabel(it.key() + ":"));
                auto *combo = new QComboBox;
                combo->addItems(it.value());
                if(it.key()!="restartPolicy") ResourceJson::optionalCombo(combo);
                item->comboFields.insert(it.key(), combo);
                line->addWidget(combo);
                rowLayout->addLayout(line);
            }

            auto *removeButton = new QPushButton("Remove");
            rowLayout->addWidget(removeButton);
            groupLayout->insertWidget(groupLayout->count() - 1, item->container);
            rows->append(item);
            connect(removeButton, &QPushButton::clicked, this, [rows, item]()
            {
                rows->removeOne(item);
                delete item->container;
                delete item;
            });
        });
    };

    // LIFECYCLE: osobne handlery postStart i preStop.
    auto *lifecycleGroup = new QGroupBox("Lifecycle");
    auto *lifecycleGroupLayout = new QVBoxLayout(lifecycleGroup);
    mainLayout->addWidget(lifecycleGroup);
    auto addHookToLifecycle = [this, container, lifecycleGroupLayout](const QString &name)
    {
        auto *hook = new QGroupBox(name);
        auto *hookLayout = new QVBoxLayout(hook);
        auto *type = new QComboBox; type->addItems({"exec", "httpGet", "sleep"});
        hookLayout->addWidget(type);
        auto *execBox = new QWidget; auto *execLayout = new QVBoxLayout(execBox);
        auto *commands = new QVBoxLayout; execLayout->addLayout(commands);
        auto *addCmd = new QPushButton("+ Command"); execLayout->addWidget(addCmd);
        hookLayout->addWidget(execBox);
        connect(addCmd, &QPushButton::clicked, this, [commands]()
        {
            auto *r = new QWidget; auto *l = new QHBoxLayout(r);
            auto *v = new QLineEdit; v->setPlaceholderText("Command");
            auto *x = new QPushButton("x"); x->setFixedWidth(30);
            l->addWidget(v); l->addWidget(x); commands->addWidget(r);
            QObject::connect(x, &QPushButton::clicked, r, &QWidget::deleteLater);
        });
        auto *httpBox = new QWidget; auto *httpLayout = new QVBoxLayout(httpBox);
        auto *host = new QLineEdit; host->setPlaceholderText("Host");
        auto *path = new QLineEdit; path->setPlaceholderText("Path");
        auto *port = new QLineEdit; port->setPlaceholderText("Port");
        auto *scheme = new QComboBox; scheme->addItems({"HTTP", "HTTPS"});
        httpLayout->addWidget(host); httpLayout->addWidget(path);
        httpLayout->addWidget(port); httpLayout->addWidget(scheme);
        auto *headers = new QGroupBox("HTTP Headers"); auto *headersLayout = new QVBoxLayout(headers);
        auto *addHeader = new QPushButton("+ Header"); headersLayout->addWidget(addHeader);
        httpLayout->addWidget(headers); hookLayout->addWidget(httpBox);
        connect(addHeader, &QPushButton::clicked, this, [headersLayout]()
        {
            auto *r = new QWidget; auto *l = new QHBoxLayout(r);
            auto *n = new QLineEdit; n->setPlaceholderText("Header Name");
            auto *v = new QLineEdit; v->setPlaceholderText("Header Value");
            auto *x = new QPushButton("x"); x->setFixedWidth(30);
            l->addWidget(n); l->addWidget(v); l->addWidget(x);
            headersLayout->insertWidget(headersLayout->count()-1, r);
            QObject::connect(x, &QPushButton::clicked, r, &QWidget::deleteLater);
        });
        auto *sleepBox = new QWidget; auto *sleepLayout = new QVBoxLayout(sleepBox);
        auto *seconds = new QLineEdit; seconds->setPlaceholderText("Sleep Duration (seconds)");
        sleepLayout->addWidget(seconds); hookLayout->addWidget(sleepBox);
        auto update = [execBox, httpBox, sleepBox](const QString &v)
        { execBox->setVisible(v == "exec"); httpBox->setVisible(v == "httpGet"); sleepBox->setVisible(v == "sleep"); };
        QObject::connect(type, &QComboBox::currentTextChanged, hook, update);
        update(type->currentText());
        auto *data = new DynamicFieldsRow; data->container = hook;
        data->comboFields.insert("handler", type); data->textFields.insert("host", host);
        data->textFields.insert("path", path); data->textFields.insert("port", port);
        data->textFields.insert("seconds", seconds); data->comboFields.insert("scheme", scheme);
        container->lifecycleRows.append(data);
        lifecycleGroupLayout->addWidget(hook);
    };
    addHookToLifecycle("postStart");
    addHookToLifecycle("preStop");

    // Probes: trzy identyczne formularze z wyborem jednego handlera.
    auto addProbe = [this, container, mainLayout](const QString &probeName)
    {
        auto *group = new QGroupBox(probeName);
        auto *layout = new QVBoxLayout(group);
        auto *data = new DynamicFieldsRow; data->container = group;
        const QStringList numericFields = {"failureThreshold", "initialDelaySeconds", "periodSeconds",
            "successThreshold", "terminationGracePeriodSeconds", "timeoutSeconds"};
        for (const QString &field : numericFields)
        {
            auto *edit = new QLineEdit; edit->setPlaceholderText(field);
            layout->addWidget(edit); data->textFields.insert(field, edit);
        }
        auto *handler = new QComboBox; handler->addItems({"exec", "grpc", "httpGet", "tcpSocket"});
        layout->addWidget(handler); data->comboFields.insert("handler", handler);
        auto *execBox = new QWidget; auto *execLayout = new QVBoxLayout(execBox);
        auto *commands = new QVBoxLayout; execLayout->addLayout(commands);
        auto *addCommand = new QPushButton("+ Command"); execLayout->addWidget(addCommand);
        layout->addWidget(execBox);
        connect(addCommand, &QPushButton::clicked, this, [commands]()
        {
            auto *r = new QWidget; auto *l = new QHBoxLayout(r);
            auto *v = new QLineEdit; v->setPlaceholderText("Command");
            auto *x = new QPushButton("x"); x->setFixedWidth(30);
            l->addWidget(v); l->addWidget(x); commands->addWidget(r);
            QObject::connect(x, &QPushButton::clicked, r, &QWidget::deleteLater);
        });
        auto *grpcBox = new QWidget; auto *grpcLayout = new QVBoxLayout(grpcBox);
        auto *grpcPort = new QLineEdit; grpcPort->setPlaceholderText("gRPC Port");
        auto *service = new QLineEdit; service->setPlaceholderText("Service");
        grpcLayout->addWidget(grpcPort); grpcLayout->addWidget(service); layout->addWidget(grpcBox);
        data->textFields.insert("grpcPort", grpcPort); data->textFields.insert("service", service);
        auto *httpBox = new QWidget; auto *httpLayout = new QVBoxLayout(httpBox);
        auto *httpHost = new QLineEdit; httpHost->setPlaceholderText("Host");
        auto *httpPath = new QLineEdit; httpPath->setPlaceholderText("Path");
        auto *httpPort = new QLineEdit; httpPort->setPlaceholderText("Port");
        auto *scheme = new QComboBox; scheme->addItems({"HTTP", "HTTPS"});
        httpLayout->addWidget(httpHost); httpLayout->addWidget(httpPath);
        httpLayout->addWidget(httpPort); httpLayout->addWidget(scheme);
        auto *headers = new QGroupBox("HTTP Headers"); auto *headersLayout = new QVBoxLayout(headers);
        auto *addHeader = new QPushButton("+ Header"); headersLayout->addWidget(addHeader);
        httpLayout->addWidget(headers); layout->addWidget(httpBox);
        data->textFields.insert("httpHost", httpHost);
        data->textFields.insert("httpPath", httpPath); data->textFields.insert("httpPort", httpPort);
        data->comboFields.insert("scheme", scheme);
        connect(addHeader, &QPushButton::clicked, this, [headersLayout]()
        {
            auto *r = new QWidget; auto *l = new QHBoxLayout(r);
            auto *n = new QLineEdit; n->setPlaceholderText("Header Name");
            auto *v = new QLineEdit; v->setPlaceholderText("Header Value");
            auto *x = new QPushButton("x"); x->setFixedWidth(30);
            l->addWidget(n); l->addWidget(v); l->addWidget(x);
            headersLayout->insertWidget(headersLayout->count()-1, r);
            QObject::connect(x, &QPushButton::clicked, r, &QWidget::deleteLater);
        });
        auto *tcpBox = new QWidget; auto *tcpLayout = new QVBoxLayout(tcpBox);
        auto *tcpHost = new QLineEdit; tcpHost->setPlaceholderText("TCP Host");
        auto *tcpPort = new QLineEdit; tcpPort->setPlaceholderText("TCP Port");
        tcpLayout->addWidget(tcpHost); tcpLayout->addWidget(tcpPort); layout->addWidget(tcpBox);
        data->textFields.insert("tcpHost", tcpHost); data->textFields.insert("tcpPort", tcpPort);
        auto update = [execBox, grpcBox, httpBox, tcpBox](const QString &v)
        { execBox->setVisible(v == "exec"); grpcBox->setVisible(v == "grpc");
          httpBox->setVisible(v == "httpGet"); tcpBox->setVisible(v == "tcpSocket"); };
        connect(handler, &QComboBox::currentTextChanged, this, update); update(handler->currentText());
        container->probeRows.append(data); mainLayout->addWidget(group);
    };
    addProbe("startupProbe");
    addProbe("livenessProbe");
    addProbe("readinessProbe");

    // Pozostale sekcje powtarzalne.
    addDynamicSection("Volume Mounts", &container->volumeMountRows,
        {"name", "mountPath", "subPath", "subPathExpr"},
        {{"mountPropagation", {"None", "HostToContainer", "Bidirectional"}},
         {"readOnly", {"false", "true"}}, {"recursiveReadOnly", {"Disabled", "IfPossible", "Enabled"}}});
    addDynamicSection("Volume Devices", &container->volumeDeviceRows,
        {"name", "devicePath"}, {});
    addDynamicSection("Resize Policy", &container->resizePolicyRows,
        {"resourceName"}, {{"restartPolicy", {"NotRequired", "RestartContainer"}}});

    // Resources: limits i requests mają taki sam zestaw pól.
    auto *resourcesGroup = new QGroupBox("Resources");
    auto *resourcesLayout = new QVBoxLayout(resourcesGroup);
    container->resources = new DynamicFieldsRow;
    container->resources->container = resourcesGroup;
    for (const QString &resourceType : {QString("limits"), QString("requests")})
    {
        auto *subGroup = new QGroupBox(resourceType);
        auto *subLayout = new QVBoxLayout(subGroup);
        for (const QString &resourceName : {QString("memory"), QString("cpu"), QString("ephemeral-storage"), QString("storage")})
        {
            auto *edit = new QLineEdit; edit->setPlaceholderText(resourceName);
            subLayout->addWidget(edit);
            container->resources->textFields.insert(resourceType + "." + resourceName, edit);
        }
        resourcesLayout->addWidget(subGroup);
    }
    mainLayout->addWidget(resourcesGroup);

    // restartPolicyRules + exitCodes.
    auto *rulesGroup = new QGroupBox("Restart Policy Rules");
    auto *rulesLayout = new QVBoxLayout(rulesGroup);
    auto *addRule = new QPushButton("+ Rule");
    rulesLayout->addWidget(addRule);
    mainLayout->addWidget(rulesGroup);
    connect(addRule, &QPushButton::clicked, this, [this, container, rulesLayout]()
    {
        auto *rule = new DynamicFieldsRow;
        rule->container = new QWidget;
        auto *ruleLayout = new QVBoxLayout(rule->container);
        auto *action = new QComboBox; action->addItems({"Restart"});
        auto *op = new QComboBox; op->addItems({"In", "NotIn"});
        ruleLayout->addWidget(new QLabel("Action:")); ruleLayout->addWidget(action);
        ruleLayout->addWidget(new QLabel("Exit Codes Operator:")); ruleLayout->addWidget(op);
        rule->comboFields.insert("action", action);
        rule->comboFields.insert("exitCodes.operator", op);
        auto *valuesLayout = new QVBoxLayout; ruleLayout->addLayout(valuesLayout);
        auto *addValue = new QPushButton("+ Exit Code Value"); ruleLayout->addWidget(addValue);
        connect(addValue, &QPushButton::clicked, this, [rule, valuesLayout]()
        {
            auto *line = new QWidget; auto *lineLayout = new QHBoxLayout(line);
            auto *value = new QLineEdit; value->setPlaceholderText("Exit Code");
            auto *removeValue = new QPushButton("x"); removeValue->setFixedWidth(30);
            lineLayout->addWidget(value); lineLayout->addWidget(removeValue);
            valuesLayout->addWidget(line); rule->values.append(value);
            QObject::connect(removeValue, &QPushButton::clicked, line, [rule, value, line]()
            { rule->values.removeOne(value); line->deleteLater(); });
        });
        auto *removeRule = new QPushButton("Remove Rule"); ruleLayout->addWidget(removeRule);
        rulesLayout->insertWidget(rulesLayout->count() - 1, rule->container);
        container->restartRuleRows.append(rule);
        connect(removeRule, &QPushButton::clicked, this, [container, rule]()
        { container->restartRuleRows.removeOne(rule); delete rule->container; delete rule; });
    });

    // Security Context.
    auto *securityGroup = new QGroupBox("Security Context");
    auto *securityLayout = new QVBoxLayout(securityGroup);
    container->securityContext = new DynamicFieldsRow;
    container->securityContext->container = securityGroup;
    const QStringList securityText = {"runAsGroup", "runAsUser",
        "seLinuxOptions.level", "seLinuxOptions.role", "seLinuxOptions.type", "seLinuxOptions.user",
        "appArmorProfile.localhostProfile", "seccompProfile.localhostProfile"};
    for (const QString &field : securityText)
    {
        auto *edit = new QLineEdit; edit->setPlaceholderText(field);
        securityLayout->addWidget(edit); container->securityContext->textFields.insert(field, edit);
    }
    const QMap<QString, QStringList> securityChoices = {
        {"procMount", {"Default", "Unmasked"}},
        {"runAsNonRoot", {"false", "true"}},
        {"privileged", {"false", "true"}},
        {"readOnlyRootFilesystem", {"false", "true"}},
        {"allowPrivilegeEscalation", {"false", "true"}},
        {"appArmorProfile.type", {"RuntimeDefault", "Localhost", "Unconfined"}},
        {"seccompProfile.type", {"RuntimeDefault", "Localhost", "Unconfined"}}
    };
    for (auto it = securityChoices.cbegin(); it != securityChoices.cend(); ++it)
    {
        auto *line = new QHBoxLayout; line->addWidget(new QLabel(it.key() + ":"));
        auto *combo = new QComboBox; combo->addItems(it.value()); line->addWidget(combo);
        securityLayout->addLayout(line); container->securityContext->comboFields.insert(it.key(), combo);
        ResourceJson::optionalCombo(combo);
    }
    auto addCapabilities = [this, securityLayout](
        const QString &title, QList<QLineEdit*> *storedValues)
    {
        auto *box = new QGroupBox(title); auto *boxLayout = new QVBoxLayout(box);
        auto *add = new QPushButton("+ Capability"); boxLayout->addWidget(add);
        securityLayout->addWidget(box);
        connect(add, &QPushButton::clicked, this, [boxLayout, storedValues]()
        {
            auto *r = new QWidget; auto *l = new QHBoxLayout(r);
            auto *v = new QLineEdit; v->setPlaceholderText("Capability");
            auto *x = new QPushButton("x"); x->setFixedWidth(30);
            l->addWidget(v); l->addWidget(x); boxLayout->insertWidget(boxLayout->count()-1, r);
            storedValues->append(v);
            QObject::connect(x, &QPushButton::clicked, r, [storedValues, v, r]()
            { storedValues->removeOne(v); r->deleteLater(); });
        });
    };
    addCapabilities("Capabilities Add", &container->securityContext->capabilityAdd);
    addCapabilities("Capabilities Drop", &container->securityContext->capabilityDrop);
    mainLayout->addWidget(securityGroup);

    // Przycisk usuwania na końcu formularza.
    mainLayout->addWidget(remove);
}



void PodConfig::on_BaddVolume_clicked()
{
    VolumeRow *volume = new VolumeRow{};
    volume->container = new QWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout(volume->container);

    QHBoxLayout *topLayout = new QHBoxLayout;
    volume->name = new QLineEdit;
    volume->name->setPlaceholderText("Volume Name");
    volume->type = new QComboBox;
    volume->type->addItems({"configMap", "emptyDir", "ephemeral", "hostPath", "persistentVolumeClaim", "secret"});
    topLayout->addWidget(volume->name);
    topLayout->addWidget(volume->type);
    mainLayout->addLayout(topLayout);

    auto addField = [](QVBoxLayout *layout, const QString &placeholder) -> QLineEdit*
    {
        QLineEdit *edit = new QLineEdit;
        edit->setPlaceholderText(placeholder);
        layout->addWidget(edit);
        return edit;
    };

    auto createItems = [this](QVBoxLayout *layout, QList<VolumeItemRow*> *items, const QString &buttonText)
    {
        QPushButton *add = new QPushButton(buttonText);
        layout->addWidget(add);

        connect(add, &QPushButton::clicked, this, [this, layout, items]()
        {
            VolumeItemRow *item = new VolumeItemRow{};
            item->container = new QWidget;

            QHBoxLayout *row = new QHBoxLayout(item->container);

            item->key = new QLineEdit;
            item->key->setPlaceholderText("Key");

            item->path = new QLineEdit;
            item->path->setPlaceholderText("Path");

            item->mode = new QLineEdit;
            item->mode->setPlaceholderText("Mode (optional)");

            QPushButton *remove = new QPushButton("x");
            remove->setFixedWidth(30);

            row->addWidget(item->key);
            row->addWidget(item->path);
            row->addWidget(item->mode);
            row->addWidget(remove);

            layout->insertWidget(layout->count() - 1, item->container);
            items->append(item);

            connect(remove, &QPushButton::clicked, this, [items, item]()
            {
                items->removeOne(item);
                delete item->container;
                delete item;
            });
        });
    };
    // configMap
    volume->configMapGroup = new QGroupBox("configMap");
    QVBoxLayout *configLayout = new QVBoxLayout(volume->configMapGroup);
    volume->configMapName = addField(configLayout, "ConfigMap Name");
    volume->configMapDefaultMode = addField(configLayout, "Default Mode (optional)");
    volume->configMapItemsLayout = new QVBoxLayout;
    QLabel *configItemsLabel = new QLabel("Items:");
    configItemsLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    configItemsLabel->setFixedHeight(21);
    configLayout->addWidget(configItemsLabel);
    configLayout->addLayout(volume->configMapItemsLayout);
    createItems(volume->configMapItemsLayout, &volume->configMapItems, "+ Item");
    mainLayout->addWidget(volume->configMapGroup);

    // emptyDir
    volume->emptyDirGroup = new QGroupBox("emptyDir");
    QVBoxLayout *emptyLayout = new QVBoxLayout(volume->emptyDirGroup);
    volume->emptyDirMedium = addField(emptyLayout, "Medium");
    volume->emptyDirSizeLimit = addField(emptyLayout, "Size Limit");
    mainLayout->addWidget(volume->emptyDirGroup);

    // ephemeral / volumeClaimTemplate
    volume->ephemeralGroup = new QGroupBox("ephemeral - volumeClaimTemplate");
    QVBoxLayout *ephemeralLayout = new QVBoxLayout(volume->ephemeralGroup);
    volume->metadataName = addField(ephemeralLayout, "Metadata Name (optional)");
    volume->metadataNamespace = addField(ephemeralLayout, "Metadata Namespace (optional)");
    ephemeralLayout->addWidget(new QLabel("Metadata Labels:"));
    volume->metadataLabelsLayout = new QVBoxLayout;
    ephemeralLayout->addLayout(volume->metadataLabelsLayout);
    QPushButton *addMetadataLabel = new QPushButton("+ Metadata Label");
    ephemeralLayout->addWidget(addMetadataLabel);
    connect(addMetadataLabel, &QPushButton::clicked, this, [this, volume]()
    {
        addMatchLabel(volume->metadataLabelsLayout, &volume->metadataLabels);
    });
    ephemeralLayout->addWidget(new QLabel("Metadata Annotations:"));
    volume->metadataAnnotationsLayout = new QVBoxLayout;
    ephemeralLayout->addLayout(volume->metadataAnnotationsLayout);
    QPushButton *addMetadataAnnotation = new QPushButton("+ Metadata Annotation");
    ephemeralLayout->addWidget(addMetadataAnnotation);
    connect(addMetadataAnnotation, &QPushButton::clicked, this, [this, volume]()
    {
        addMatchLabel(volume->metadataAnnotationsLayout, &volume->metadataAnnotations);
    });

    volume->volumeMode = addField(ephemeralLayout, "Volume Mode");
    volume->volumeName = addField(ephemeralLayout, "Volume Name");
    volume->storageClassName = addField(ephemeralLayout, "Storage Class Name");
    volume->volumeAttributesClassName = addField(ephemeralLayout, "Volume Attributes Class Name");

    ephemeralLayout->addWidget(new QLabel("Access Modes:"));
    volume->accessModes.valuesLayout = new QVBoxLayout;
    ephemeralLayout->addLayout(volume->accessModes.valuesLayout);
    QPushButton *addAccessMode = new QPushButton("+ Access Mode");
    ephemeralLayout->addWidget(addAccessMode);
    connect(addAccessMode, &QPushButton::clicked, this, [this, volume]()
    {
        addExpressionValue(&volume->accessModes);
    });

    QGroupBox *dataSourceGroup = new QGroupBox("dataSource");
    QVBoxLayout *dataSourceLayout = new QVBoxLayout(dataSourceGroup);
    volume->dataSourceName = addField(dataSourceLayout, "Name");
    volume->dataSourceApiGroup = addField(dataSourceLayout, "API Group");
    volume->dataSourceKind = addField(dataSourceLayout, "Kind");
    ephemeralLayout->addWidget(dataSourceGroup);

    QGroupBox *dataSourceRefGroup = new QGroupBox("dataSourceRef");
    QVBoxLayout *dataSourceRefLayout = new QVBoxLayout(dataSourceRefGroup);
    volume->dataSourceRefName = addField(dataSourceRefLayout, "Name");
    volume->dataSourceRefNamespace = addField(dataSourceRefLayout, "Namespace");
    volume->dataSourceRefApiGroup = addField(dataSourceRefLayout, "API Group");
    volume->dataSourceRefKind = addField(dataSourceRefLayout, "Kind");
    ephemeralLayout->addWidget(dataSourceRefGroup);

    QGroupBox *resourcesGroup = new QGroupBox("resources");
    QVBoxLayout *resourcesLayout = new QVBoxLayout(resourcesGroup);
    volume->limitsStorage = addField(resourcesLayout, "limits.storage");
    volume->requestsStorage = addField(resourcesLayout, "requests.storage");
    ephemeralLayout->addWidget(resourcesGroup);

    QGroupBox *selectorGroup = new QGroupBox("selector");
    QVBoxLayout *selectorLayout = new QVBoxLayout(selectorGroup);
    selectorLayout->addWidget(new QLabel("Match Expressions:"));
    volume->selectorExpressionsLayout = new QVBoxLayout;
    selectorLayout->addLayout(volume->selectorExpressionsLayout);
    QPushButton *addSelectorExpression = new QPushButton("+ Match Expression");
    selectorLayout->addWidget(addSelectorExpression);
    connect(addSelectorExpression, &QPushButton::clicked, this, [this, volume]()
    {
        addMatchExpression(volume->selectorExpressionsLayout, &volume->selectorExpressions);
    });
    selectorLayout->addWidget(new QLabel("Match Labels:"));
    volume->selectorLabelsLayout = new QVBoxLayout;
    selectorLayout->addLayout(volume->selectorLabelsLayout);
    QPushButton *addSelectorLabel = new QPushButton("+ Match Label");
    selectorLayout->addWidget(addSelectorLabel);
    connect(addSelectorLabel, &QPushButton::clicked, this, [this, volume]()
    {
        addMatchLabel(volume->selectorLabelsLayout, &volume->selectorLabels);
    });
    ephemeralLayout->addWidget(selectorGroup);
    mainLayout->addWidget(volume->ephemeralGroup);

    // hostPath
    volume->hostPathGroup = new QGroupBox("hostPath");
    QVBoxLayout *hostPathLayout = new QVBoxLayout(volume->hostPathGroup);
    volume->hostPathPath = addField(hostPathLayout, "Path");
    volume->hostPathType = new QComboBox;
    volume->hostPathType->addItems({"(unset)", "DirectoryOrCreate", "Directory", "FileOrCreate", "File", "Socket", "CharDevice", "BlockDevice"});
    QLabel *hostPathTypeLabel = new QLabel("Type:");
    hostPathTypeLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    hostPathTypeLabel->setFixedHeight(21);
    hostPathLayout->addWidget(hostPathTypeLabel);
    hostPathLayout->addWidget(volume->hostPathType);
    mainLayout->addWidget(volume->hostPathGroup);

    // persistentVolumeClaim
    volume->pvcGroup = new QGroupBox("persistentVolumeClaim");
    QVBoxLayout *pvcLayout = new QVBoxLayout(volume->pvcGroup);
    volume->claimName = addField(pvcLayout, "Claim Name");
    volume->readOnly = new QComboBox;
    volume->readOnly->addItems({"false", "true"});
    ResourceJson::optionalCombo(volume->readOnly);
    QLabel *pvcReadOnlyLabel = new QLabel("Read Only:");
    pvcReadOnlyLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    pvcReadOnlyLabel->setFixedHeight(21);
    pvcLayout->addWidget(pvcReadOnlyLabel);
    pvcLayout->addWidget(volume->readOnly);
    mainLayout->addWidget(volume->pvcGroup);

    // secret
    volume->secretGroup = new QGroupBox("secret");
    QVBoxLayout *secretLayout = new QVBoxLayout(volume->secretGroup);
    volume->secretName = addField(secretLayout, "Secret Name");
    volume->secretDefaultMode = addField(secretLayout, "Default Mode (optional)");
    volume->secretItemsLayout = new QVBoxLayout;
    QLabel *secretItemsLabel = new QLabel("Items:");
    secretItemsLabel->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    secretItemsLabel->setFixedHeight(21);
    secretLayout->addWidget(secretItemsLabel);
    secretLayout->addLayout(volume->secretItemsLayout);
    createItems(volume->secretItemsLayout, &volume->secretItems, "+ Item");
    mainLayout->addWidget(volume->secretGroup);

    auto updateType = [volume](const QString &type)
    {
        volume->configMapGroup->setVisible(type == "configMap");
        volume->emptyDirGroup->setVisible(type == "emptyDir");
        volume->ephemeralGroup->setVisible(type == "ephemeral");
        volume->hostPathGroup->setVisible(type == "hostPath");
        volume->pvcGroup->setVisible(type == "persistentVolumeClaim");
        volume->secretGroup->setVisible(type == "secret");
    };
    connect(volume->type, &QComboBox::currentTextChanged, this, updateType);
    updateType(volume->type->currentText());

    QPushButton *remove = new QPushButton("Remove Volume");
    mainLayout->addWidget(remove);
    ui->volumeVer->addWidget(volume->container);
    volumeRows.append(volume);

    connect(remove, &QPushButton::clicked, this, [this, volume]()
    {
        volumeRows.removeOne(volume);
        qDeleteAll(volume->configMapItems);
        qDeleteAll(volume->secretItems);
        qDeleteAll(volume->metadataLabels);
        qDeleteAll(volume->metadataAnnotations);
        qDeleteAll(volume->selectorExpressions);
        qDeleteAll(volume->selectorLabels);
        delete volume->container;
        delete volume;
    });
}

void PodConfig::on_hidePod_clicked()
{
    ui->podWidget->setVisible(!ui->podWidget->isVisible());
    adjustSize();
}

void PodConfig::setNamespace(const QString &namespaceName)
{
    ui->metaNamespace->setText(namespaceName);
}

void PodConfig::setResourceName(const QString &name)
{
    ui->metaName->setText(name);
    on_metaName_editingFinished();
}
void PodConfig::on_metaName_editingFinished()
{
    ui->hidePod->setText("Pod ("+ui->metaName->text()+")");
}


void PodConfig::setDeploymentTemplateMode(const QString &deploymentName)
{
    // Template metadata contains labels/annotations, not the identity of a live Pod.
    ui->metaName->clear();
    ui->metaName->setPlaceholderText(tr("Generated by Kubernetes"));
    ui->metaName->setReadOnly(true);
    ui->metaNamespace->setReadOnly(true);
    ui->metaNamespace->setToolTip(tr("Inherited from the Deployment"));
    ui->metaDeletionGrace->clear();
    ui->metaDeletionGrace->setEnabled(false);
    ui->metaOwnerName->clear();
    ui->metaOwnerKind->clear();
    ui->metaOwnerUID->clear();
    ui->metaOwnerAPIver->clear();
    ui->metaOwnerController->setChecked(false);
    ui->metaOwnerBlockOwner->setChecked(false);
    for (QWidget *field : QList<QWidget*>{ui->metaOwnerName, ui->metaOwnerKind,
         ui->metaOwnerUID, ui->metaOwnerAPIver, ui->metaOwnerController,
         ui->metaOwnerBlockOwner}) {
        field->setEnabled(false);
        field->setToolTip(tr("Owner references are assigned by Kubernetes controllers."));
    }
    ui->restartPolicy->setCurrentText(QStringLiteral("Always"));
    ui->restartPolicy->setEnabled(false);
    ui->podDeathTime->clear();
    ui->podDeathTime->setEnabled(false);
    ui->podDeathTime->setToolTip(tr("Deployment Pod templates do not support activeDeadlineSeconds."));
    ui->hidePod->setText(tr("Pod template (%1)").arg(deploymentName));
}

void PodConfig::setTemplateDisplayName(const QString &name)
{
    ui->hidePod->setText(tr("Pod template (%1)").arg(name));
}
void PodConfig::setJobTemplateMode(const QString &name)
{
    setDeploymentTemplateMode(name);
    ui->restartPolicy->clear();
    ui->restartPolicy->addItems({QStringLiteral("(unset)"),QStringLiteral("Never"),QStringLiteral("OnFailure")});
    ui->restartPolicy->setEnabled(true);
    ui->restartPolicy->setToolTip(tr("Jobs require Never or OnFailure."));
    ui->podDeathTime->setEnabled(true);
    ui->podDeathTime->setToolTip(tr("Pod active deadline; prefer Job activeDeadlineSeconds for the entire Job."));
    ui->metaNamespace->setToolTip(tr("Inherited from the Job/CronJob"));
}

QJsonObject PodConfig::podTemplateJson() const
{
    using namespace ResourceJson;
    QJsonObject spec, pod;
    require(!containerRows.isEmpty(),tr("Add at least one container."));
    comboField(spec,"restartPolicy",ui->restartPolicy);
    intField(spec,"activeDeadlineSeconds",ui->podDeathTime,1,std::numeric_limits<qint64>::max());
    intField(spec,"terminationGracePeriodSeconds",ui->terminationGracePeriod,0,std::numeric_limits<qint64>::max());
    intField(spec,"priority",ui->priority,-2147483648LL);
    boolField(spec,"automountServiceAccountToken",ui->automountServiceAccountToken);
    stringField(spec,"serviceAccountName",ui->serviceAccountName);
    stringField(spec,"nodeName",ui->nodeName);stringField(spec,"priorityClassName",ui->priorityClassName);
    stringField(spec,"hostname",ui->lineEdit);stringField(spec,"subdomain",ui->lineEdit_2);
    stringField(spec,"dnsPolicy",ui->lineEdit_3);stringField(spec,"runtimeClassName",ui->runtimeClassName);
    boolField(spec,"enableServiceLinks",ui->checkBox);boolField(spec,"hostNetwork",ui->checkBox_2);
    boolField(spec,"hostUsers",ui->checkBox_3);boolField(spec,"hostIPC",ui->checkBox_4);
    boolField(spec,"hostPID",ui->checkBox_5);boolField(spec,"shareProcessNamespace",ui->checkBox_6);
    QJsonObject dns;QJsonArray nameservers,searches,options;
    for(const auto &r:resourceRowsNameServer)nameservers.append(r.value->text());
    for(const auto &r:resourceRowsSearches)searches.append(r.value->text());
    for(const auto &r:resourceRowsOptions){QJsonObject option{{"name",text(r.key)}};stringField(option,"value",r.value);options.append(option);}
    nonEmpty(dns,"nameservers",nameservers);nonEmpty(dns,"searches",searches);nonEmpty(dns,"options",options);nonEmpty(spec,"dnsConfig",dns);
    QJsonArray aliases;for(const auto *r:ipRows){QJsonObject x{{"ip",text(r->ip)}};QJsonArray hostnames;for(auto *h:r->hostnames)hostnames.append(h->hostname->text());nonEmpty(x,"hostnames",hostnames);aliases.append(x);}nonEmpty(spec,"hostAliases",aliases);
    QJsonArray tolerations;for(const auto &r:tolRow){QJsonObject x;stringField(x,"key",r.key);comboField(x,"effect",r.effect);comboField(x,"operator",r.operato);stringField(x,"value",r.value);intField(x,"tolerationSeconds",r.tolSec,0,std::numeric_limits<qint64>::max());tolerations.append(x);}nonEmpty(spec,"tolerations",tolerations);
    QJsonArray spread;for(const auto *r:topologyRows){QJsonObject x;stringField(x,"topologyKey",r->topologyKey);intField(x,"maxSkew",r->maxSkew,1);intField(x,"minDomains",r->minDomains,1);
        if(r->nodeAffinityPolicy->currentIndex()>0)comboField(x,"nodeAffinityPolicy",r->nodeAffinityPolicy);
        if(r->nodeTaintsPolicy->currentIndex()>0)comboField(x,"nodeTaintsPolicy",r->nodeTaintsPolicy);
        if(r->whenUnsatisfiable->currentIndex()>0)comboField(x,"whenUnsatisfiable",r->whenUnsatisfiable);
        nonEmpty(x,"labelSelector",selector(r->expressions,r->labels));spread.append(x);}nonEmpty(spec,"topologySpreadConstraints",spread);
    QJsonObject affinity,nodeAffinity,requiredNode;
    // The existing required-node GUI has one shared group: its match
    // expressions and match fields are combined in one AND term.
    QJsonArray requiredExpr,requiredFields;
    for(auto *r:nodeAffinityRows){for(auto v:expressions(r->expressions))requiredExpr.append(v);for(auto v:expressions(r->fields))requiredFields.append(v);}
    nonEmpty(requiredNode,"matchExpressions",requiredExpr);nonEmpty(requiredNode,"matchFields",requiredFields);
    if(!requiredNode.isEmpty())nodeAffinity.insert("requiredDuringSchedulingIgnoredDuringExecution",QJsonObject{{"nodeSelectorTerms",QJsonArray{requiredNode}}});
    QJsonArray preferredNodes;
    for(const auto *r:weightNodeRows){QJsonObject x,preference;intField(x,"weight",r->weight,1,100);nonEmpty(preference,"matchExpressions",expressions(r->expressions));nonEmpty(preference,"matchFields",expressions(r->fields));x.insert("preference",preference);preferredNodes.append(x);}
    nonEmpty(nodeAffinity,"preferredDuringSchedulingIgnoredDuringExecution",preferredNodes);nonEmpty(affinity,"nodeAffinity",nodeAffinity);
    auto requiredPodTerm=[&](const QList<PodSelectorRow*> &rows,QLineEdit *ns,QLineEdit *topology,QLineEdit *match,QLineEdit *mismatch){
        QJsonObject term;stringField(term,"topologyKey",topology);nonEmpty(term,"namespaces",csv(ns));nonEmpty(term,"matchLabelKeys",csv(match));nonEmpty(term,"mismatchLabelKeys",csv(mismatch));
        for(bool namespaceSelector:{false,true}){QJsonArray expr;QJsonObject lab;bool present=false;
            for(const auto *r:rows){if(r->namespaceSelector!=namespaceSelector)continue;present=true;for(auto v:expressions(r->expressions))expr.append(v);const auto values=labelPairs(r->labels);for(auto it=values.constBegin();it!=values.constEnd();++it){require(!lab.contains(it.key()),tr("Duplicate affinity selector key: %1").arg(it.key()));lab.insert(it.key(),it.value());}}
            if(present){QJsonObject selected;nonEmpty(selected,"matchExpressions",expr);nonEmpty(selected,"matchLabels",lab);term.insert(namespaceSelector?"namespaceSelector":"labelSelector",selected);}}
        return term;};
    auto preferredPodTerms=[&](const auto &rows){QJsonArray result;for(const auto *r:rows){QJsonObject x,term;intField(x,"weight",r->weight,1,100);stringField(term,"topologyKey",r->topologyKey);nonEmpty(term,"namespaces",strings(r->namespaces.values));nonEmpty(term,"matchLabelKeys",strings(r->matchLabelKeys.values));nonEmpty(term,"mismatchLabelKeys",strings(r->mismatchLabelKeys.values));nonEmpty(term,"labelSelector",selector(r->labelSelector.expressions,r->labelSelector.labels));nonEmpty(term,"namespaceSelector",selector(r->namespaceSelector.expressions,r->namespaceSelector.labels));x.insert("podAffinityTerm",term);result.append(x);}return result;};
    QJsonObject podAffinity,antiAffinity;
    QJsonObject reqPod=requiredPodTerm(podSelectorRows,ui->namespacesPod,ui->topolKeyPod,ui->matchLabelKeysPod,ui->mismatchLabelKeysPod);
    QJsonObject reqAnti=requiredPodTerm(antiSelectorRows,ui->namespacesAnti,ui->topolKeyAnti,ui->matchLabelKeysAnti,ui->mismatchLabelKeysAnti);
    if(!reqPod.isEmpty())podAffinity.insert("requiredDuringSchedulingIgnoredDuringExecution",QJsonArray{reqPod});
    if(!reqAnti.isEmpty())antiAffinity.insert("requiredDuringSchedulingIgnoredDuringExecution",QJsonArray{reqAnti});
    nonEmpty(podAffinity,"preferredDuringSchedulingIgnoredDuringExecution",preferredPodTerms(weightPodRows));nonEmpty(antiAffinity,"preferredDuringSchedulingIgnoredDuringExecution",preferredPodTerms(weightAntiRows));
    nonEmpty(affinity,"podAffinity",podAffinity);nonEmpty(affinity,"podAntiAffinity",antiAffinity);nonEmpty(spec,"affinity",affinity);
    QJsonObject psc;
    boolField(psc,"runAsNonRoot",ui->checkBox_8);
    intField(psc,"runAsUser",ui->runAsUser,0,std::numeric_limits<qint64>::max());intField(psc,"runAsGroup",ui->runAsGroup,0,std::numeric_limits<qint64>::max());intField(psc,"fsGroup",ui->fsGroup,0,std::numeric_limits<qint64>::max());
    if(!text(ui->supplementalGroups).isEmpty()){
        QJsonArray groups;for(const QString &g:text(ui->supplementalGroups).split(','))groups.append(QJsonValue(number(g.trimmed(),"supplementalGroups",0,std::numeric_limits<qint64>::max())));psc.insert("supplementalGroups",groups);
    }
    if(ui->comboBox->currentIndex()>0)psc.insert("fsGroupChangePolicy",ui->comboBox->currentText());
    if(ui->supplementalGroupsPolicy->currentIndex()>0)psc.insert("supplementalGroupsPolicy",ui->supplementalGroupsPolicy->currentText());
    QJsonObject selinux;stringField(selinux,"user",ui->seUser);stringField(selinux,"role",ui->seRole);stringField(selinux,"type",ui->seType);stringField(selinux,"level",ui->seLevel);nonEmpty(psc,"seLinuxOptions",selinux);stringField(psc,"seLinuxChangePolicy",ui->seLinuxChangePolicy);
    QJsonObject apparmor,seccomp;
    if(ui->appArmorType->currentIndex()>0)apparmor.insert("type",ui->appArmorType->currentText());
    stringField(apparmor,"localhostProfile",ui->localHostProfile);nonEmpty(psc,"appArmorProfile",apparmor);
    if(ui->seccompType->currentIndex()>0)seccomp.insert("type",ui->seccompType->currentText());
    stringField(seccomp,"localhostProfile",ui->localhostProfile);nonEmpty(psc,"seccompProfile",seccomp);
    QJsonArray sysctls;for(const auto *r:sysctlRows)sysctls.append(QJsonObject{{"name",text(r->key)},{"value",r->value->text()}});nonEmpty(psc,"sysctls",sysctls);
    nonEmpty(spec,"securityContext",psc);
    QJsonArray secrets;for(const auto *r:secretRows){require(!text(r->key).isEmpty(),tr("Image pull secret name required."));secrets.append(QJsonObject{{"name",text(r->key)}});}nonEmpty(spec,"imagePullSecrets",secrets);
    QJsonArray containers,inits;
    // These controls are generated dynamically. Read only the active handler's
    // fields; command/header inputs are tracked by their parent widgets.
    auto handlerObject=[&](const DynamicFieldsRow *r,bool probe)->QJsonObject{
        const QString type=r->comboFields.value("handler")->currentText();
        auto val=[r](const QString &k){auto *e=r->textFields.value(k,nullptr);return e?text(e):QString();};
        QJsonObject h;
        if(type=="exec"){
            QJsonArray cmd;for(auto *e:r->container->findChildren<QLineEdit*>())if(e->placeholderText()=="Command")cmd.append(e->text());
            if(!cmd.isEmpty())h.insert("exec",QJsonObject{{"command",cmd}});
        }else if(type=="httpGet"){
            const QString host=val(probe?"httpHost":"host"),path=val(probe?"httpPath":"path"),p=val(probe?"httpPort":"port");
            QJsonArray headers;
            for(auto *e:r->container->findChildren<QLineEdit*>())if(e->placeholderText()=="Header Name"){
                auto siblings=e->parentWidget()->findChildren<QLineEdit*>(QString(),Qt::FindDirectChildrenOnly);QString v;for(auto *s:siblings)if(s->placeholderText()=="Header Value")v=s->text();
                require(!text(e).isEmpty(),tr("HTTP header name required."));headers.append(QJsonObject{{"name",text(e)},{"value",v}});
            }
            if(!host.isEmpty()||!path.isEmpty()||!p.isEmpty()||!headers.isEmpty()){
                QJsonObject http{{"port",port(p,"HTTP port")},{"scheme",r->comboFields.value("scheme")->currentText()}};
                if(!host.isEmpty())http.insert("host",host);if(!path.isEmpty())http.insert("path",path);nonEmpty(http,"httpHeaders",headers);h.insert("httpGet",http);
            }
        }else if(type=="tcpSocket"){
            const QString host=val("tcpHost"),p=val("tcpPort");if(!host.isEmpty()||!p.isEmpty()){QJsonObject tcp{{"port",port(p,"TCP port")}};if(!host.isEmpty())tcp.insert("host",host);h.insert("tcpSocket",tcp);}
        }else if(type=="grpc"){
            const QString p=val("grpcPort"),service=val("service");if(!p.isEmpty()||!service.isEmpty()){QJsonObject g{{"port",QJsonValue(number(p,"gRPC port",1,65535))}};if(!service.isEmpty())g.insert("service",service);h.insert("grpc",g);}
        }else if(type=="sleep"){
            const QString s=val("seconds");if(!s.isEmpty())h.insert("sleep",QJsonObject{{"seconds",QJsonValue(number(s,"sleep seconds"))}});
        }
        if(probe){const QStringList keys{"failureThreshold","initialDelaySeconds","periodSeconds","successThreshold","terminationGracePeriodSeconds","timeoutSeconds"};for(const QString &key:keys){const QString t=val(key);if(!t.isEmpty()){require(!h.isEmpty(),tr("Probe settings need a handler."));h.insert(key,QJsonValue(number(t,key,key=="initialDelaySeconds"?0:1)));}}}
        return h;
    };
    for(const auto *c:containerRows){
        require(!text(c->name).isEmpty()&&!text(c->image).isEmpty(),tr("Container name and image are required."));
        QJsonObject o{{"name",text(c->name)},{"image",text(c->image)}};
        comboField(o,"imagePullPolicy",c->imagePullPolicy);comboField(o,"stdin",c->stdinEnabled);comboField(o,"stdinOnce",c->stdinOnce);comboField(o,"tty",c->tty);comboField(o,"terminationMessagePolicy",c->terminationMessagePolicy);comboField(o,"restartPolicy",c->restartPolicy);
        stringField(o,"workingDir",c->workingDir);stringField(o,"terminationMessagePath",c->terminationMessagePath);nonEmpty(o,"command",strings(c->command.values));nonEmpty(o,"args",strings(c->args.values));
        QJsonArray env,envFrom,ports,mounts;
        for(const auto *r:c->envRows){QJsonObject e{{"name",text(r->name)}};require(!text(r->name).isEmpty(),tr("Environment variable name required."));const QString t=r->valueFromType->currentText();if(t=="None")e.insert("value",r->value->text());else{QJsonObject ref;if(t=="configMapKeyRef"||t=="secretKeyRef"){stringField(ref,"name",r->refName);stringField(ref,"key",r->refKey);}else if(t=="fieldRef"){stringField(ref,"apiVersion",r->apiVersion);stringField(ref,"fieldPath",r->fieldPath);}else if(t=="resourceFieldRef"){stringField(ref,"containerName",r->resourceContainerName);stringField(ref,"resource",r->resource);stringField(ref,"divisor",r->divisor);}e.insert("valueFrom",QJsonObject{{t,ref}});}env.append(e);}
        for(const auto *r:c->envFromRows){require(!text(r->name).isEmpty(),tr("Environment source name required."));QJsonObject e{{r->type->currentText(),QJsonObject{{"name",text(r->name)}}}};stringField(e,"prefix",r->prefix);envFrom.append(e);}
        for(const auto *r:c->portRows){QJsonObject p{{"containerPort",QJsonValue(number(text(r->containerPort),"containerPort",1,65535))}};comboField(p,"protocol",r->protocol);stringField(p,"name",r->name);stringField(p,"hostIP",r->hostIP);intField(p,"hostPort",r->hostPort,0,65535);ports.append(p);}
        auto dynamicRows=[&](const QList<DynamicFieldsRow*> &rows){QJsonArray result;for(const auto *r:rows){QJsonObject m;for(auto it=r->textFields.cbegin();it!=r->textFields.cend();++it)stringField(m,it.key(),it.value());for(auto it=r->comboFields.cbegin();it!=r->comboFields.cend();++it)comboField(m,it.key(),it.value());result.append(m);}return result;};
        mounts=dynamicRows(c->volumeMountRows);
        nonEmpty(o,"env",env);nonEmpty(o,"envFrom",envFrom);nonEmpty(o,"ports",ports);nonEmpty(o,"volumeMounts",mounts);
        nonEmpty(o,"volumeDevices",dynamicRows(c->volumeDeviceRows));nonEmpty(o,"resizePolicy",dynamicRows(c->resizePolicyRows));
        QJsonArray rules;for(const auto *r:c->restartRuleRows){QJsonObject rule,exit;comboField(rule,"action",r->comboFields.value("action"));comboField(exit,"operator",r->comboFields.value("exitCodes.operator"));QJsonArray values;for(auto *e:r->values)values.append(QJsonValue(number(text(e),"exit code",0,2147483647)));nonEmpty(exit,"values",values);rule.insert("exitCodes",exit);rules.append(rule);}nonEmpty(o,"restartPolicyRules",rules);
        QJsonObject resources;for(const QString &type:QStringList{"requests","limits"}){QJsonObject group;for(const QString &key:QStringList{"cpu","memory","ephemeral-storage","storage"}){auto *field=c->resources->textFields.value(type+"."+key);stringField(group,key,field);}nonEmpty(resources,type,group);}nonEmpty(o,"resources",resources);
        QJsonObject sc;const auto fields=c->securityContext->textFields;
        for(auto it=fields.cbegin();it!=fields.cend();++it){if(it.value()->text().isEmpty())continue;if(it.key()=="runAsUser"||it.key()=="runAsGroup")nestedField(sc,it.key(),QJsonValue(number(text(it.value()),it.key(),0,std::numeric_limits<qint64>::max())));else nestedField(sc,it.key(),it.value()->text());}
        const auto combos=c->securityContext->comboFields;
        for(auto it=combos.cbegin();it!=combos.cend();++it){QJsonObject value;comboField(value,"v",it.value());if(value.contains("v"))nestedField(sc,it.key(),value.value("v"));}
        QJsonObject capabilities;nonEmpty(capabilities,"add",strings(c->securityContext->capabilityAdd));nonEmpty(capabilities,"drop",strings(c->securityContext->capabilityDrop));nonEmpty(sc,"capabilities",capabilities);nonEmpty(o,"securityContext",sc);
        QJsonObject life;for(const auto *r:c->lifecycleRows){const QJsonObject h=handlerObject(r,false);if(!h.isEmpty())life.insert(qobject_cast<QGroupBox*>(r->container)->title(),h);}nonEmpty(o,"lifecycle",life);
        for(const auto *r:c->probeRows){const QJsonObject h=handlerObject(r,true);if(!h.isEmpty())o.insert(qobject_cast<QGroupBox*>(r->container)->title(),h);}
        if(c->containerType->currentText()=="initContainers")inits.append(o);else containers.append(o);
    }
    require(!containers.isEmpty(),tr("At least one regular container is required."));spec.insert("containers",containers);nonEmpty(spec,"initContainers",inits);
    QJsonArray volumes;
    auto mode=[](QJsonObject &o,const QString &key,const QLineEdit *e){const QString t=ResourceJson::text(e);if(t.isEmpty())return;bool ok=false;int v=t.toInt(&ok,t.startsWith('0')?8:10);ResourceJson::require(ok&&v>=0&&v<=511,QStringLiteral("Invalid volume mode"));o.insert(key,v);};
    auto items=[&](const QList<VolumeItemRow*> &rows){QJsonArray a;for(auto *r:rows){require(!text(r->key).isEmpty()&&!text(r->path).isEmpty(),tr("Volume item needs key and path."));QJsonObject o{{"key",text(r->key)},{"path",text(r->path)}};mode(o,"mode",r->mode);a.append(o);}return a;};
    for(const auto *r:volumeRows){const QString type=r->type->currentText();require(!text(r->name).isEmpty(),tr("Volume name required."));QJsonObject v{{"name",text(r->name)}},data;
        if(type=="configMap"){stringField(data,"name",r->configMapName);require(data.contains("name"),tr("ConfigMap name required."));mode(data,"defaultMode",r->configMapDefaultMode);nonEmpty(data,"items",items(r->configMapItems));}
        else if(type=="secret"){stringField(data,"secretName",r->secretName);require(data.contains("secretName"),tr("Secret name required."));mode(data,"defaultMode",r->secretDefaultMode);nonEmpty(data,"items",items(r->secretItems));}
        else if(type=="emptyDir"){stringField(data,"medium",r->emptyDirMedium);stringField(data,"sizeLimit",r->emptyDirSizeLimit);}
        else if(type=="persistentVolumeClaim"){stringField(data,"claimName",r->claimName);require(data.contains("claimName"),tr("PVC claim name required."));comboField(data,"readOnly",r->readOnly);}
        else if(type=="hostPath"){stringField(data,"path",r->hostPathPath);comboField(data,"type",r->hostPathType);}
        else if(type=="ephemeral"){
            QJsonObject meta,claim,source,sourceRef,resources,limits,requests;
            stringField(meta,"name",r->metadataName);stringField(meta,"namespace",r->metadataNamespace);nonEmpty(meta,"labels",labelPairs(r->metadataLabels));nonEmpty(meta,"annotations",labelPairs(r->metadataAnnotations));
            stringField(claim,"volumeMode",r->volumeMode);stringField(claim,"volumeName",r->volumeName);stringField(claim,"storageClassName",r->storageClassName);stringField(claim,"volumeAttributesClassName",r->volumeAttributesClassName);nonEmpty(claim,"accessModes",strings(r->accessModes.values));
            stringField(source,"name",r->dataSourceName);stringField(source,"apiGroup",r->dataSourceApiGroup);stringField(source,"kind",r->dataSourceKind);nonEmpty(claim,"dataSource",source);
            stringField(sourceRef,"name",r->dataSourceRefName);stringField(sourceRef,"namespace",r->dataSourceRefNamespace);stringField(sourceRef,"apiGroup",r->dataSourceRefApiGroup);stringField(sourceRef,"kind",r->dataSourceRefKind);nonEmpty(claim,"dataSourceRef",sourceRef);
            stringField(limits,"storage",r->limitsStorage);stringField(requests,"storage",r->requestsStorage);nonEmpty(resources,"limits",limits);nonEmpty(resources,"requests",requests);nonEmpty(claim,"resources",resources);
            nonEmpty(claim,"selector",selector(r->selectorExpressions,r->selectorLabels));QJsonObject tpl{{"spec",claim}};nonEmpty(tpl,"metadata",meta);data.insert("volumeClaimTemplate",tpl);
        }
        else throw tr("Unsupported volume type: %1").arg(type);
        v.insert(type,data);volumes.append(v);
    }
    nonEmpty(spec,"volumes",volumes);pod.insert("spec",spec);nonEmpty(pod,"labels",pairs(resourceRowsLab));nonEmpty(pod,"annotations",pairs(resourceRows));return pod;
}

QJsonObject PodConfig::toJson() const
{
    using namespace ResourceJson;
    const QString name=text(ui->metaName);nameCheck(name);
    QJsonObject pod=podTemplateJson();QJsonObject labels=pod.take("labels").toObject();QJsonObject annotations=pod.take("annotations").toObject();
    QJsonObject out{{"kind","Pod"},{"name",name},{"namespace",text(ui->metaNamespace)},{"pod",pod}};
    nonEmpty(out,"labels",labels);nonEmpty(out,"annotations",annotations);
    nonEmpty(out,"ownerReferences",ownerReferences(ui->metaOwnerName,ui->metaOwnerKind,ui->metaOwnerUID,ui->metaOwnerAPIver,ui->metaOwnerController,ui->metaOwnerBlockOwner));return out;
}
