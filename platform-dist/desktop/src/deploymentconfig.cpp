#include "deploymentconfig.h"
#include "ui_deploymentconfig.h"
#include "podconfig.h"
#include "resourcejson.h"
#include <QCheckBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QPushButton>
#include <QLabel>
#include <QtAlgorithms>

deploymentconfig::deploymentconfig(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::deploymentconfig)
{
    ui->setupUi(this);
    // The original .ui limits the entire form to 520 px in height.
    setMaximumHeight(QWIDGETSIZE_MAX);
    ui->verticalLayout->setContentsMargins(0, 0, 0, 0);
    ui->verticalLayout->setAlignment(Qt::AlignTop);
    ui->BaddPod->setToolTip(tr("Add the single Pod template used by all replicas."));
    connect(ui->metaName, &QLineEdit::textChanged, this, [this]() {
        on_metaName_editingFinished();
        updatePodTemplateContext();
    });
    connect(ui->metaNamespace, &QLineEdit::textChanged, this, [this]() {
        updatePodTemplateContext();
    });
    auto *intval = new QRegularExpressionValidator(QRegularExpression("[0-9]{0,15}"),this);
    ui->metaDeletionGrace->setValidator(intval);
    ui->metaNamespace->setReadOnly(true);
    ui->metaDeletionGrace->setEnabled(false);
    ui->metaDeletionGrace->setToolTip(tr("Server-managed metadata, not a CREATE option."));
    ResourceJson::optionalCheck(ui->metaOwnerController);
    ResourceJson::optionalCheck(ui->metaOwnerBlockOwner);
    ResourceJson::optionalCombo(ui->stratType);
    connect(ui->stratType,&QComboBox::currentTextChanged,this,[this](const QString &type){
        const bool rolling=type!=QStringLiteral("Recreate");ui->specMaxSurge->setEnabled(rolling);ui->specMaxUn->setEnabled(rolling);
        if(!rolling){ui->specMaxSurge->clear();ui->specMaxUn->clear();}
    });
}

deploymentconfig::~deploymentconfig()
{
    qDeleteAll(m_selectorExpressions);
    qDeleteAll(m_selectorLabels);
    delete ui;
}

void deploymentconfig::on_BaddAnnotation_clicked()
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


void deploymentconfig::on_Baddlabel_clicked()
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


void deploymentconfig::on_hidePod_clicked()
{
    const bool expanded = ui->deployWidget->isHidden();
    ui->deployWidget->setVisible(expanded);
    if (m_templatePanel)
        m_templatePanel->setVisible(expanded);
    updateGeometry();
    adjustSize();
}


void deploymentconfig::addMatchExpression(QVBoxLayout *layout, QList<ExpressionRow*> *expressions)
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

void deploymentconfig::addExpressionValue(ExpressionRow *expression)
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

void deploymentconfig::addMatchLabel(QVBoxLayout *layout, QList<LabelRow*> *labels)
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

void deploymentconfig::on_BaddMatchExp_clicked()
{
    addMatchExpression(ui->selecVer, &m_selectorExpressions);
}

void deploymentconfig::on_BaddMatchLab_clicked()
{
    addMatchLabel(ui->selecVer, &m_selectorLabels);
}

void deploymentconfig::setNamespace(const QString &namespaceName)
{
    ui->metaNamespace->setText(namespaceName);
}

void deploymentconfig::setResourceName(const QString &name)
{
    ui->metaName->setText(name);
}

void deploymentconfig::on_metaName_editingFinished()
{
    ui->hidePod->setText(tr("Deployment (%1)").arg(ui->metaName->text()));
}

void deploymentconfig::updatePodTemplateContext()
{
    if (m_podTemplate) {
        m_podTemplate->setNamespace(ui->metaNamespace->text());
        m_podTemplate->setDeploymentTemplateMode(ui->metaName->text());
    }
}

void deploymentconfig::on_BaddPod_clicked()
{
    // A Kubernetes Deployment has one PodTemplateSpec, not a list of Pods.
    if (m_podTemplate)
        return;

    m_templatePanel = new QWidget(this);
    auto *layout = new QVBoxLayout(m_templatePanel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    auto *heading = new QLabel(tr("Pod template (shared by all replicas)"), m_templatePanel);
    heading->setAlignment(Qt::AlignCenter);
    layout->addWidget(heading);

    m_podTemplate = new PodConfig(m_templatePanel);
    updatePodTemplateContext();
    layout->addWidget(m_podTemplate);

    auto *remove = new QPushButton(tr("Remove Pod template"), m_templatePanel);
    layout->addWidget(remove, 0, Qt::AlignHCenter);
    ui->verticalLayout->addWidget(m_templatePanel);
    ui->BaddPod->setEnabled(false);
    ui->BaddPod->setText(tr("Pod template added"));

    connect(remove, &QPushButton::clicked, this, [this]() {
        QWidget *panel = m_templatePanel;
        m_templatePanel = nullptr;
        m_podTemplate = nullptr;
        ui->verticalLayout->removeWidget(panel);
        panel->hide();
        panel->deleteLater();
        ui->BaddPod->setEnabled(true);
        ui->BaddPod->setText(tr("Add Pod"));
        updateGeometry();
        adjustSize();
    });
    updateGeometry();
    adjustSize();
}

QJsonObject deploymentconfig::toJson() const
{
    using namespace ResourceJson;
    const QString name=text(ui->metaName);nameCheck(name);
    require(m_podTemplate!=nullptr,tr("Deployment %1 needs a Pod template.").arg(name));
    QJsonObject deployment, matchLabels;
    QJsonArray expressions;
    for(const auto *r:m_selectorLabels){const QString key=text(r->key);require(!key.isEmpty()&&!matchLabels.contains(key),tr("Empty or duplicate selector key."));matchLabels.insert(key,r->value->text());}
    for(const auto *r:m_selectorExpressions){const QString key=text(r->key),op=r->operato->currentText();require(!key.isEmpty(),tr("Selector expression needs a key."));QJsonArray values=strings(r->values);require((op=="In"||op=="NotIn")?!values.isEmpty():values.isEmpty(),tr("Incorrect selector expression values."));QJsonObject e{{"key",key},{"operator",op}};nonEmpty(e,"values",values);expressions.append(e);}
    QJsonObject selector;nonEmpty(selector,"matchLabels",matchLabels);nonEmpty(selector,"matchExpressions",expressions);
    require(!selector.isEmpty(),tr("Set a Deployment selector and matching Pod template labels."));
    deployment.insert("selector",selector);
    intField(deployment,"replicas",ui->specRepl);
    intField(deployment,"minReadySeconds",ui->specMinRdy);
    intField(deployment,"progressDeadlineSeconds",ui->specProgDead,1);
    intField(deployment,"revisionHistoryLimit",ui->specRevision);
    comboField(deployment,"strategy",ui->stratType);
    if(ui->stratType->currentText()!="Recreate"){
        if(!text(ui->specMaxSurge).isEmpty())deployment.insert("maxSurge",intOrPercent(text(ui->specMaxSurge),"maxSurge"));
        if(!text(ui->specMaxUn).isEmpty())deployment.insert("maxUnavailable",intOrPercent(text(ui->specMaxUn),"maxUnavailable"));
    }
    QJsonObject out{{"kind","Deployment"},{"name",name},{"namespace",text(ui->metaNamespace)},{"deployment",deployment},{"pod",m_podTemplate->podTemplateJson()}};
    nonEmpty(out,"labels",pairs(resourceRowsLab));nonEmpty(out,"annotations",pairs(resourceRows));
    nonEmpty(out,"ownerReferences",ownerReferences(ui->metaOwnerName,ui->metaOwnerKind,ui->metaOwnerUID,ui->metaOwnerAPIver,ui->metaOwnerController,ui->metaOwnerBlockOwner));return out;
}
