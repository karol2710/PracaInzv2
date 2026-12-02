#include "mainwindow.h"
#include "clientinfoeditdialog.h"
#include "ui_mainwindow.h"
#include "podconfig.h"
#include "resourcejson.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QPlainTextEdit>
#include "deploymentconfig.h"
#include "resourceformfactory.h"

#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QList>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QHttpMultiPart>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QUrl>
#include <QUuid>
#include <QCryptographicHash>
#include <QIntValidator>
#include <QDir>
#include <QFormLayout>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QStringList>
#include <QJsonValue>
#include <QTimer>
#include <QSignalBlocker>
#include <QCheckBox>
#include <QVariant>
#include <climits>
#include <QComboBox>
#include <QTabWidget>
#include <QLayout>
#include <QDebug>
#include <QAction>
#include <QMenuBar>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : MainWindow(QString(), parent)
{
}

MainWindow::MainWindow(
    const QString &accessToken,
    QWidget *parent)
    : MainWindow(accessToken, QString(), parent)
{
}

MainWindow::MainWindow(const QString &accessToken, const QString &refreshToken,
                       QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_accessToken(accessToken)
    , m_refreshToken(refreshToken)
{
    ui->setupUi(this);
    ui->creationSuccess->setVisible(false);
    ui->label_38->setVisible(false);
    ui->label_39->setVisible(false);
    ui->YAMLURL->setVisible(false);
    ui->YAMLfilepath->setVisible(false);
    ui->browseYAMLfile->setVisible(false);
    ui->HkeyvaluesArea->setVisible(false);
    auto *telval = new QRegularExpressionValidator(QRegularExpression("[0-9]{0,15}"),this);
    ui->tel1->setValidator(telval);
    ui->tel2->setValidator(telval);
    ui->tel3->setValidator(telval);
    ui->memoryLimit->setValidator(telval);
    ui->CPULimit->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]+(\\.[0-9]{1,3})?"), this));
    ui->PVLimit->setValidator(telval);
    ui->storageLimit->setValidator(telval);
    ui->deployGrid->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    ui->deployGrid->setSpacing(8);
    ui->scrollArea->setWidgetResizable(true);
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    connect(ui->BaddkeyvaluesHelm, &QPushButton::clicked, this, &MainWindow::addFields);
    m_network = new QNetworkAccessManager(this);
    if (auto *rate = ui->clientCreation->findChild<QLineEdit *>("rateLimit"))
        rate->setValidator(new QIntValidator(1, INT_MAX, rate));
    connect(ui->createClient, &QPushButton::clicked, this, &MainWindow::createClientRequest);
    connect(ui->browseYAMLfile, &QPushButton::clicked, this, &MainWindow::browseValuesFile, Qt::UniqueConnection);
    connect(ui->HYAMLval, &QCheckBox::toggled, this, [this](bool checked) {
        if (checked) { const QSignalBlocker blocker(ui->HcommandVal); ui->HcommandVal->setChecked(false); }
        invalidateHelmPreview();
        updateHelmControls();
    });
    connect(ui->HcommandVal, &QCheckBox::toggled, this, [this](bool checked) {
        if (checked) { const QSignalBlocker blocker(ui->HYAMLval); ui->HYAMLval->setChecked(false); }
        invalidateHelmPreview();
        updateHelmControls();
    });
    ui->namespace_3->setPlaceholderText(tr("Optional, e.g. client-a.test"));
    connect(ui->helmCheck, &QCheckBox::toggled, this, [this](bool) {
        invalidateHelmPreview();
        updateHelmControls();
    });
    ui->YAMLURL->setEnabled(false);
    ui->YAMLURL->setToolTip(tr("Remote values URLs are not supported. Select a local file."));
    setupHelmScan();
    for (auto *edit : ui->clientCreation->findChildren<QLineEdit *>())
        connect(edit, &QLineEdit::textChanged, this, [this]() { invalidateHelmPreview(); });
    updateHelmControls();
    setupAdminManagement();
    setupResourceCreation();
    setupClientManagement();
    setupSessionMenu();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addFields()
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
    connect(key, &QLineEdit::textChanged, this, [this]() { invalidateHelmPreview(); });
    connect(value, &QLineEdit::textChanged, this, [this]() { invalidateHelmPreview(); });
    invalidateHelmPreview();

    ui->verticalLayoutValues->addLayout(row);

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

        ui->verticalLayoutValues->removeItem(row);

        delete key;
        delete value;
        delete remove;
        delete row;
        invalidateHelmPreview();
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

void MainWindow::updateHelmControls()
{
    const bool helm = ui->helmCheck->isChecked();
    const bool file = helm && ui->HYAMLval->isChecked();
    ui->helmRepoAddress->setEnabled(helm);
    ui->helmRepoName->setEnabled(helm);
    ui->helmRepoVer->setEnabled(helm);
    ui->HcommandVal->setEnabled(helm);
    ui->HYAMLval->setEnabled(helm);
    ui->label_38->hide();
    ui->YAMLURL->hide();
    ui->label_39->setVisible(file);
    ui->YAMLfilepath->setVisible(file);
    ui->browseYAMLfile->setVisible(file);
    ui->browseYAMLfile->setEnabled(file);
    ui->YAMLfilepath->setEnabled(file);
    ui->HkeyvaluesArea->setVisible(helm && ui->HcommandVal->isChecked());
    if (m_helmPanel) m_helmPanel->setVisible(helm);
    if (m_scanButton) m_scanButton->setEnabled(helm && !m_creationPending);
}

void MainWindow::browseValuesFile()
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Select Helm values"),
        QDir::homePath(), tr("YAML files (*.yaml *.yml);;All files (*)"),
        nullptr, QFileDialog::DontUseNativeDialog);
    if (!path.isEmpty()) ui->YAMLfilepath->setText(path);
}

void MainWindow::on_BaddResource_clicked()
{
    const QString resourceType = ui->choseRes->currentText();
    const bool global=ResourceFormBase::isGlobal(resourceType);
    const QString namespaceName = global ? QString() : ui->namespacesCombo->currentText();
    const QString namespaceUID = global ? QString() : ui->namespacesCombo->currentData().toString();
    if (!global && (namespaceName.isEmpty() || namespaceUID.isEmpty())) {
        QMessageBox::warning(this,tr("Resource Creation"),tr("Select an active client namespace first."));return;
    }
    if (!ResourceFormBase::kinds().contains(resourceType)) return;

    auto *resourceContainer = new QWidget(ui->deployGrid->parentWidget());
    resourceContainer->setFixedWidth(540);
    resourceContainer->setProperty("clientNamespaceUid",namespaceUID);
    auto *resourceLayout = new QVBoxLayout(resourceContainer);
    resourceLayout->setContentsMargins(0, 0, 0, 0);
    resourceLayout->setSpacing(4);

    if (resourceType == "Pod") {
        auto *pod = new PodConfig(resourceContainer);
        pod->setFixedWidth(540);
        pod->setResourceName("pod-" + QString::number(++podCount));
        pod->setNamespace(namespaceName);
        resourceLayout->addWidget(pod);
    } else if (resourceType == "Deployment") {
        auto *deployment = new deploymentconfig(resourceContainer);
        deployment->setFixedWidth(540);
        deployment->setResourceName("deployment-" + QString::number(++deploymentCount));
        deployment->setNamespace(namespaceName);
        resourceLayout->addWidget(deployment);
    } else {
        auto *editor=createResourceForm(resourceType,resourceType.toLower()+"-"+QString::number(++resourceCount),namespaceName,resourceContainer);
        if (!editor) { resourceContainer->deleteLater(); return; }
        editor->setFixedWidth(540);
        resourceLayout->addWidget(editor);
    }

    auto *remove = new QPushButton(tr("Remove"), resourceContainer);
    remove->setFixedSize(80, 28);
    resourceLayout->addWidget(remove, 0, Qt::AlignHCenter);
    resourceContainers.append(resourceContainer);

    connect(remove, &QPushButton::clicked, this, [this, resourceContainer]() {
        resourceContainers.removeOne(resourceContainer);
        ui->deployGrid->removeWidget(resourceContainer);
        resourceContainer->hide();
        resourceContainer->deleteLater();
        updateResourceGrid();
    });
    updateResourceGrid();
}

void MainWindow::updateResourceGrid()
{
    const int resourceWidth = 540;
    const int spacing = 8;

    int availableWidth = ui->scrollArea->viewport()->width();

    int columns = qMax(1, (availableWidth + spacing) / (resourceWidth + spacing));

    for (QWidget *resource : resourceContainers)
    {
        ui->deployGrid->removeWidget(resource);
    }

    for (int i = 0; i < resourceContainers.size(); i++)
    {
        int row = i / columns;
        int column = i % columns;

        ui->deployGrid->addWidget(
            resourceContainers[i],
            row,
            column,
            Qt::AlignHCenter | Qt::AlignTop
            );
    }

    ui->deployGrid->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateResourceGrid();
}

QString MainWindow::accessToken() const
{
    return m_accessToken;
}

void MainWindow::setupHelmScan()
{
    auto *grid = ui->clientCreation->findChild<QGridLayout *>(QStringLiteral("scannedGrid"));
    if (!grid) {
        // Do not silently restore removed manually entered backend controls.
        ui->helmCheck->setToolTip(tr("Missing QGridLayout named scannedGrid in Client Creation."));
        return;
    }
    m_helmPanel = new QWidget(ui->clientCreation);
    auto *layout = new QVBoxLayout(m_helmPanel);
    layout->setContentsMargins(0,0,0,0);
    auto *form = new QFormLayout;
    m_chartName = new QLineEdit(m_helmPanel);
    m_releaseName = new QLineEdit(m_helmPanel);
    m_chartName->setPlaceholderText(tr("Exact chart name from repository"));
    m_releaseName->setPlaceholderText(tr("Optional: namespace is used by default"));
    form->addRow(tr("Chart name:"),m_chartName);
    form->addRow(tr("Release name:"),m_releaseName);
    layout->addLayout(form);
    m_scanButton = new QPushButton(tr("Scan Helm Chart"),m_helmPanel);
    layout->addWidget(m_scanButton);
    m_previewStatus = new QLabel(tr("Scan the chart before creating the client."),m_helmPanel);
    m_previewStatus->setTextFormat(Qt::PlainText);
    m_previewStatus->setWordWrap(true);
    layout->addWidget(m_previewStatus);
    m_previewTable = new QTableWidget(0,6,m_helmPanel);
    m_previewTable->setHorizontalHeaderLabels(QStringList{tr("Expose HTTP"),tr("Resource"),tr("Port"),tr("Target"),tr("Host name"),tr("Status")});
    m_previewTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_previewTable->setSelectionMode(QAbstractItemView::NoSelection);
    m_previewTable->setMinimumHeight(140);
    m_previewTable->verticalHeader()->setVisible(false);
    m_previewTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    m_previewTable->horizontalHeader()->setStretchLastSection(true);
    m_previewTable->setColumnWidth(0,95);
    m_previewTable->setColumnWidth(1,145);
    m_previewTable->setColumnWidth(2,65);
    m_previewTable->setColumnWidth(3,80);
    m_previewTable->setColumnWidth(4,240);
    layout->addWidget(m_previewTable);
    grid->addWidget(m_helmPanel,grid->count()==0 ? 0 : grid->rowCount(),0,1,qMax(1,grid->columnCount()));
    connect(m_scanButton,&QPushButton::clicked,this,&MainWindow::scanHelmRequest);
}

void MainWindow::invalidateHelmPreview()
{
    ++m_previewGeneration;
    m_previewId.clear();
    m_previewFingerprint.clear();
    if (m_previewTable) m_previewTable->setRowCount(0);
    if (m_previewStatus) m_previewStatus->setText(tr("Scan the chart before creating the client."));
}

void MainWindow::showHelmPreview(const QJsonObject &obj)
{
    const QJsonArray rows = obj.value("backends").toArray();
    m_previewTable->setRowCount(rows.size());
    for (int i=0;i<rows.size();++i) {
        const QJsonObject row = rows.at(i).toObject();
        const bool selectable = row.value("selectable").toBool();
        auto *check = new QTableWidgetItem;
        check->setData(Qt::UserRole,row.value("id").toString());
        if (selectable) {
            check->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
            check->setCheckState(Qt::Unchecked);
        } else {
            check->setFlags(Qt::NoItemFlags);
        }
        m_previewTable->setItem(i,0,check);
        const bool generated = row.value("source").toString()==QStringLiteral("container");
        const QString resource = (generated ? tr("Container: ") : tr("Service: ")) + row.value("name").toString();
        const QString port = QString::number(row.value("port").toInt()) + QStringLiteral("/") + row.value("protocol").toString();
        QStringList workloads;
        for (const auto value : row.value("workloads").toArray()) workloads.append(value.toString());
        const QString info = selectable ? (generated ? tr("Create ClusterIP :80") : tr("Use chart Service")) : row.value("reason").toString();
        const QStringList cells{resource,port,row.value("targetPort").toString(),row.value("domain").toString(),info};
        for (int j=0;j<cells.size();++j) {
            auto *item=new QTableWidgetItem(cells.at(j));
            item->setFlags(Qt::ItemIsEnabled);
            item->setToolTip(info + QStringLiteral("\n") + workloads.join(QStringLiteral(", ")));
            m_previewTable->setItem(i,j+1,item);
        }
    }
    m_maxSelectedBackends = qBound(1,obj.value("maxSelectedBackends").toInt(16),16);
    m_previewStatus->setText(rows.isEmpty() ? tr("Security scan passed. No exposed backend detected; chart can remain internal.") :
        tr("Security scan passed. Select only backends that serve HTTP (max %1). Unchecked ports remain internal. Preview expires in 10 minutes.").arg(m_maxSelectedBackends));
}

void MainWindow::createClientRequest() { submitClientRequest(false); }
void MainWindow::scanHelmRequest() { submitClientRequest(true); }

void MainWindow::submitClientRequest(bool scanOnly)
{
    if (m_sessionBusy || m_allowClose) return;
    if (m_creationPending) return;
    ui->creationSuccess->hide();
    auto warn = [this](const QString &message) {
        QMessageBox::warning(this, tr("Client Creation"), message);
    };
    auto text = [](QLineEdit *field) { return field->text().trimmed(); };
    auto *rate = ui->clientCreation->findChild<QLineEdit *>("rateLimit");
    bool rateOK = false, pvOK = false;
    const int rps = rate ? text(rate).toInt(&rateOK) : 0;
    const int pv = text(ui->PVLimit).toInt(&pvOK);
    const QString ns = text(ui->namespace_2);
    const QString domain = text(ui->namespace_3).toLower();
    const QRegularExpression dnsLabel("^[a-z0-9]([a-z0-9-]*[a-z0-9])?$");
    if (m_accessToken.isEmpty() || m_accessToken.contains('\r') || m_accessToken.contains('\n')) {
        warn(tr("Please log in again.")); return;
    }
    if (text(ui->clientName).isEmpty() || !dnsLabel.match(ns).hasMatch() || ns.size() > 42 ||
        (!domain.isEmpty() && !domain.contains('.')) || !rateOK || rps < 1 || !pvOK || pv < 0 ||
        !ui->CPULimit->hasAcceptableInput() || text(ui->CPULimit).toDouble() <= 0 ||
        !ui->memoryLimit->hasAcceptableInput() || text(ui->memoryLimit).toULongLong() == 0 ||
        !ui->storageLimit->hasAcceptableInput() || text(ui->storageLimit).toULongLong() == 0) {
        warn(tr("Enter client name, namespace (max 42 characters), optional domain, positive CPU/RAM/storage/rate limit and PVC count (0 or more).")); return;
    }
    const bool helm = ui->helmCheck->isChecked();
    if (scanOnly && !helm) return;
    if (helm && !m_previewTable) { warn(tr("Client Creation requires a QGridLayout named scannedGrid.")); return; }
    QByteArray values;
    if (helm && ui->HYAMLval->isChecked()) {
        QFile file(text(ui->YAMLfilepath));
        if (!file.open(QIODevice::ReadOnly) || file.size() > 5 * 1024 * 1024) {
            warn(tr("Cannot open values.yaml or file exceeds 5 MiB.")); return;
        }
        values = file.read(5 * 1024 * 1024 + 1);
        if (file.error() != QFileDevice::NoError || values.isEmpty() || values.size() > 5 * 1024 * 1024) {
            warn(tr("Invalid or empty values file.")); return;
        }
    } else if (helm && ui->HcommandVal->isChecked()) {
        QJsonObject overrides;
        for (const auto &row : resourceRows) {
            const QString key = text(row.key);
            if (key.isEmpty() || key.contains('.') || overrides.contains(key)) {
                warn(tr("Use unique, non-empty top-level keys without dots. For nested or typed values use YAML.")); return;
            }
            overrides.insert(key, row.value->text());
        }
        values = QJsonDocument(overrides).toJson(QJsonDocument::Compact);
    }
    if (values.size() > 5 * 1024 * 1024) { warn(tr("Values exceed 5 MiB.")); return; }
    QSettings settings("PracaInz", "KubernetesManager");
    QUrl base(settings.value("api/baseUrl", "https://api.twoja-domena.local/").toString());
    if (!base.isValid() || base.scheme() != "https" || base.host().isEmpty() ||
        !base.userInfo().isEmpty() || base.hasQuery() || base.hasFragment()) {
        warn(tr("API base URL must be a valid HTTPS address.")); return;
    }
    if (!base.path().endsWith('/')) base.setPath(base.path() + '/');
    QString chartName, releaseName = ns;
    if (helm) {
        chartName = text(m_chartName);
        if (!text(m_releaseName).isEmpty()) releaseName = text(m_releaseName);
    }
    QJsonArray repositories, releases;
    if (helm) {
        const QUrl repo(text(ui->helmRepoAddress));
        if (!repo.isValid() || repo.scheme() != "https" || repo.host().isEmpty() ||
            !repo.userInfo().isEmpty() || text(ui->helmRepoName).isEmpty() ||
            text(ui->helmRepoVer).isEmpty() || chartName.isEmpty() ||
            !dnsLabel.match(releaseName).hasMatch() || releaseName.size() > 53) {
            warn(tr("Enter HTTPS repository, repository name, chart version, chart name and valid release name.")); return;
        }
        repositories.append(QJsonObject{{"repositoryName",text(ui->helmRepoName)}, {"repositoryUrl",repo.toString()}});
        releases.append(QJsonObject{{"namespaceName",ns},{"repositoryName",text(ui->helmRepoName)},
            {"helmName",chartName},{"chartName",chartName},{"chartVersion",text(ui->helmRepoVer)}, {"releaseName",releaseName}});
    }
    QJsonObject body{{"clientName",text(ui->clientName)}, {"businessNumber",text(ui->businessNumber)},
        {"emailAddress",text(ui->email)}, {"phoneNumber1",text(ui->tel1)}, {"phoneNumber2",text(ui->tel2)},
        {"phoneNumber3",text(ui->tel3)}, {"rateLimitRps",rps},
        {"namespaces",QJsonArray{QJsonObject{{"name",ns},{"cpuLimit",text(ui->CPULimit)},
            {"memoryLimit",text(ui->memoryLimit)+"Mi"},{"pvLimit",pv},{"storageLimit",text(ui->storageLimit)+"Gi"}}}},
        {"domains",domain.isEmpty() ? QJsonArray{} : QJsonArray{QJsonObject{{"domainName",domain}}}}, {"helmRepositories",repositories},{"helmReleases",releases}};
    QJsonObject physical{{"country",text(ui->Pcountry)},{"city",text(ui->Pcity)},{"street",text(ui->Pstreet)},
        {"buildingNumber",text(ui->Pbuilding)},{"apartmentNumber",text(ui->Papartment)},{"postalCode",text(ui->Ppostal)}};
    QJsonObject mailing{{"country",text(ui->Mcountry)},{"city",text(ui->Mcity)},{"street",text(ui->Mstreet)},
        {"buildingNumber",text(ui->Mbuilding)},{"apartmentNumber",text(ui->Mapartment)},{"postalCode",text(ui->Mpostal)}, {"mailingName",text(ui->Mname)}};
    auto addAddress = [&body](const QString &key, const QJsonObject &address) {
        for (auto it = address.constBegin(); it != address.constEnd(); ++it) {
            if (!it.value().toString().isEmpty()) { body.insert(key,address); return; }
        }
    };
    addAddress("physicalAddress",physical); addAddress("mailingAddress",mailing);
    const QByteArray baseJson = QJsonDocument(body).toJson(QJsonDocument::Compact);
    const QByteArray fingerprint = QCryptographicHash::hash(base.toEncoded()+"\n"+baseJson+"\n"+values,QCryptographicHash::Sha256);
    QByteArray key;
    if (scanOnly) {
        invalidateHelmPreview();
    } else {
        if (helm) {
            if (m_previewId.isEmpty() || m_previewFingerprint != fingerprint) {
                invalidateHelmPreview();
                warn(tr("Scan Helm Chart again before creating this client.")); return;
            }
            QJsonArray expose;
            for (int i=0;i<m_previewTable->rowCount();++i) {
                auto *item=m_previewTable->item(i,0);
                if (item && (item->flags() & Qt::ItemIsUserCheckable) && item->checkState()==Qt::Checked)
                    expose.append(item->data(Qt::UserRole).toString());
            }
            if (expose.size()>m_maxSelectedBackends) { warn(tr("Too many backends selected.")); return; }
            body.insert("expose",expose);
            // Key covers requested data and selections, not the ephemeral preview ID.
        }
        const QByteArray requestFingerprint=QCryptographicHash::hash(base.toEncoded()+"\n"+QJsonDocument(body).toJson(QJsonDocument::Compact)+"\n"+values,QCryptographicHash::Sha256);
        if (!m_requestKeys.contains(requestFingerprint)) m_requestKeys.insert(requestFingerprint,QUuid::createUuid().toString(QUuid::WithoutBraces).toLatin1());
        key=m_requestKeys.value(requestFingerprint);
        if (helm) body.insert("previewId",m_previewId);
    }
    const QByteArray json=QJsonDocument(body).toJson(QJsonDocument::Compact);
    if (json.size()>2*1024*1024) {warn(tr("Client data exceeds 2 MiB."));return;}
    const QUrl endpoint=base.resolved(QUrl(scanOnly ? QStringLiteral("api/v1/helm/preview") : QStringLiteral("api/v1/clients")));
    const quint64 generation=m_previewGeneration;
    QNetworkRequest request(endpoint);
    request.setRawHeader("Authorization","Bearer "+m_accessToken.toUtf8());
    if (!scanOnly) request.setRawHeader("Idempotency-Key",key);
    request.setRawHeader("Accept","application/json");
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
    QNetworkReply *reply = nullptr;
    if (values.isEmpty()) {
        request.setHeader(QNetworkRequest::ContentTypeHeader,QStringLiteral("application/json"));
        reply = m_network->post(request,json);
    } else {
        auto *multipart = new QHttpMultiPart(QHttpMultiPart::FormDataType);
        QHttpPart metadata, file;
        metadata.setHeader(QNetworkRequest::ContentDispositionHeader,QStringLiteral("form-data; name=\"client\""));
        metadata.setHeader(QNetworkRequest::ContentTypeHeader,QStringLiteral("application/json")); metadata.setBody(json);
        file.setHeader(QNetworkRequest::ContentDispositionHeader,QStringLiteral("form-data; name=\"values\"; filename=\"values.yaml\""));
        file.setHeader(QNetworkRequest::ContentTypeHeader,QStringLiteral("application/yaml")); file.setBody(values);
        multipart->append(metadata); multipart->append(file);
        reply = m_network->post(request,multipart); multipart->setParent(reply);
    }
    m_creationPending = true;
    ui->createClient->setEnabled(false);
    ui->createClient->setText(scanOnly ? tr("Scanning...") : tr("Creating..."));
    if (m_scanButton) m_scanButton->setEnabled(false);
    if (m_previewTable) m_previewTable->setEnabled(false);
    if (scanOnly && m_previewStatus) m_previewStatus->setText(tr("Downloading and validating chart..."));
    QTimer::singleShot(scanOnly ? 130*1000 : 16*60*1000, reply, [reply]() { if (!reply->isFinished()) reply->abort(); });
    connect(reply,&QNetworkReply::finished,this,[this,reply,key,scanOnly,fingerprint,generation]() {
        m_creationPending=false;
        ui->createClient->setEnabled(true);
        ui->createClient->setText(tr("Create"));
        if (m_previewTable) m_previewTable->setEnabled(true);
        updateHelmControls();
        const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray response=reply->readAll();
        const QJsonObject obj=QJsonDocument::fromJson(response).object();
        const bool transportOK=reply->error()==QNetworkReply::NoError;
        reply->deleteLater();
        if (scanOnly && transportOK && status==200 && obj.value("previewId").toString().size()==64 && obj.value("backends").isArray()) {
            if (generation!=m_previewGeneration || !ui->helmCheck->isChecked()) return;
            m_previewId=obj.value("previewId").toString();
            m_previewFingerprint=fingerprint;
            showHelmPreview(obj);
            return;
        }
        if (!scanOnly && transportOK && status==201 && obj.value("status").toString()==QStringLiteral("active")) {
            ui->creationSuccess->show();
            QString msg=tr("Client created successfully. Client ID: %1").arg(obj.value("clientId").toVariant().toString());
            msg+=tr("\nBase domain: %1").arg(obj.value("domain").toString());
            const QJsonArray backends=obj.value("backends").toArray();
            for (const auto v : backends) msg+=QStringLiteral("\nhttps://")+v.toObject().value("domain").toString();
            QMessageBox box(QMessageBox::Information,tr("Client Creation"),msg,QMessageBox::Ok,this);
            box.setTextFormat(Qt::PlainText);box.exec();
            invalidateHelmPreview();
            return;
        }
        if (scanOnly && generation!=m_previewGeneration) return;
        QString msg=tr("HTTP %1. %2").arg(status).arg(obj.value("error").toString());
        if (obj.value("error").toString().isEmpty() && !response.isEmpty()) msg+=QString::fromUtf8(response.left(500)).trimmed();
        if (status==0) msg=scanOnly ? tr("Preview connection failed or timed out.") : tr("Connection failed or timed out. The outcome may be unknown.");
        else if (status==401) msg=tr("Session expired. Use Refresh in the menu before another operation.");
        else if (status==403) msg=tr("Administrator permission required.");
        if (scanOnly) {
            invalidateHelmPreview();
            if (m_previewStatus) m_previewStatus->setText(tr("Scan failed. No client resources were created by preview."));
        } else {
            if (obj.contains("clientId")) msg+=tr("\nClient ID: %1").arg(obj.value("clientId").toVariant().toString());
            if (obj.contains("jobId")) msg+=tr("\nJob ID: %1").arg(obj.value("jobId").toVariant().toString());
            if (obj.contains("jobStatus")) msg+=tr("\nJob status: %1").arg(obj.value("jobStatus").toString());
            msg+=tr("\nRequest ID: %1\nVerify the operation before retrying or changing the form.").arg(QString::fromLatin1(key));
        }
        QMessageBox box(QMessageBox::Warning,scanOnly ? tr("Helm Preview") : tr("Client Creation"),msg,QMessageBox::Ok,this);
        box.setTextFormat(Qt::PlainText);box.exec();
    });
}

void MainWindow::setupAdminManagement()
{
    auto *grid = findChild<QLayout *>("adminGrid");
    auto *modGrid = findChild<QLayout *>("modAdminGrid");
    m_adminLogin = findChild<QLineEdit *>("adminLogin");
    m_adminPassword = findChild<QLineEdit *>("adminPassword");
    m_adminConfirmation = findChild<QLineEdit *>("adminPasswordCOnf");
    m_adminCreateButton = findChild<QPushButton *>("BadminCreate");
    m_adminDeleteButton = findChild<QPushButton *>("BadminDelete");
    m_adminDelete = findChild<QComboBox *>("adminListDelete");
    m_adminMod = findChild<QComboBox *>("adminListMod");
    if (!grid || !modGrid || !m_adminLogin || !m_adminPassword || !m_adminConfirmation ||
        !m_adminCreateButton || !m_adminDeleteButton || !m_adminDelete || !m_adminMod) {
        qWarning() << "Admin Management: missing UI objects; check objectName and types.";
        if (m_adminCreateButton) m_adminCreateButton->setEnabled(false);
        if (m_adminDeleteButton) m_adminDeleteButton->setEnabled(false);
        return;
    }
    auto *listPanel = new QWidget;
    auto *listLayout = new QVBoxLayout(listPanel);
    listLayout->setContentsMargins(0,0,0,0);
    m_adminTable = new QTableWidget(0,3,listPanel);
    m_adminTable->setHorizontalHeaderLabels({tr("ID"),tr("Login"),tr("Status")});
    m_adminTable->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Stretch);
    m_adminTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_adminTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_adminTable->setSortingEnabled(false);
    m_adminRefreshButton = new QPushButton(tr("Refresh"),listPanel);
    listLayout->addWidget(m_adminTable);
    listLayout->addWidget(m_adminRefreshButton);
    grid->addWidget(listPanel);
    auto *editor = new QWidget;
    auto *form = new QFormLayout(editor);
    m_modLogin = new QLineEdit(editor);
    m_modPassword = new QLineEdit(editor);
    m_modConfirmation = new QLineEdit(editor);
    m_adminSaveButton = new QPushButton(tr("Save changes"),editor);
    m_modPassword->setPlaceholderText(tr("Leave blank to keep current password"));
    form->addRow(tr("Login"),m_modLogin);
    form->addRow(tr("New password"),m_modPassword);
    form->addRow(tr("Confirm password"),m_modConfirmation);
    form->addRow(m_adminSaveButton);
    modGrid->addWidget(editor);
    for (auto *edit : {m_adminPassword,m_adminConfirmation,m_modPassword,m_modConfirmation}) {
        edit->setEchoMode(QLineEdit::Password);
        edit->setMaxLength(1024);
    }
    m_adminLogin->setMaxLength(100);
    m_modLogin->setMaxLength(100);
    connect(m_adminRefreshButton,&QPushButton::clicked,this,&MainWindow::refreshAdmins);
    connect(m_adminMod,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int){updateAdminEditor();});
    connect(m_adminDelete,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int){setAdminBusy(m_adminBusy);});
    auto valid = [this](QLineEdit *login,QLineEdit *password,QLineEdit *confirmation,bool create) {
        const QString pass=password->text();
        if (login->text().trimmed().isEmpty() || (create && pass.isEmpty()) ||
            (!pass.isEmpty() && (pass.toUcs4().size()<12 || pass.toUtf8().size()>1024)) || pass!=confirmation->text()) {
            QMessageBox::warning(this,tr("Admin Management"),tr("Enter a login and matching password of at least 12 characters (max. 1024 bytes). For editing, both password fields may be empty."));
            return false;
        }
        return true;
    };
    connect(m_adminCreateButton,&QPushButton::clicked,this,[this,valid](){
        if (!m_adminBusy && valid(m_adminLogin,m_adminPassword,m_adminConfirmation,true))
            adminRequest("POST",{},QJsonObject{{"login",m_adminLogin->text().trimmed()},{"password",m_adminPassword->text()}});
    });
    connect(m_adminDeleteButton,&QPushButton::clicked,this,[this](){
        const QString id=m_adminDelete->currentData().toString();
        if (m_adminBusy || id.isEmpty() || id==m_currentAdminId) return;
        QMessageBox confirm(QMessageBox::Question,tr("Delete administrator"),tr("Delete administrator %1 permanently?").arg(m_adminDelete->currentText()),QMessageBox::Yes|QMessageBox::No,this);
        confirm.setTextFormat(Qt::PlainText); confirm.setDefaultButton(QMessageBox::No);
        if (confirm.exec()==QMessageBox::Yes) adminRequest("DELETE",id,QJsonObject{});
    });
    connect(m_adminSaveButton,&QPushButton::clicked,this,[this,valid](){
        const QString id=m_adminMod->currentData().toString();
        if (m_adminBusy || id.isEmpty() || !valid(m_modLogin,m_modPassword,m_modConfirmation,false)) return;
        if (id==m_currentAdminId && !m_modPassword->text().isEmpty() && QMessageBox::question(this,tr("Change password"),tr("Changing your password will end your session. Continue?"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes) return;
        adminRequest("PUT",id,QJsonObject{{"login",m_modLogin->text().trimmed()},{"password",m_modPassword->text()}});
    });
    // Refresh on entry without assuming the tab's objectName.
    for (auto *tabs : findChildren<QTabWidget *>()) {
        for (int i=0;i<tabs->count();++i) {
            QWidget *page=tabs->widget(i);
            if (page && page->isAncestorOf(m_adminCreateButton)) {
                connect(tabs,&QTabWidget::currentChanged,this,[this,tabs,page](int){if(tabs->currentWidget()==page) refreshAdmins();});
                if (tabs->currentWidget()==page && !m_accessToken.isEmpty()) QTimer::singleShot(0,this,[this](){refreshAdmins();});
                break;
            }
        }
    }
    updateAdminEditor();
}

void MainWindow::setAdminBusy(bool busy)
{
    m_adminBusy=busy;
    const bool ready=!busy && !m_currentAdminId.isEmpty() && !m_accessToken.isEmpty();
    m_adminRefreshButton->setEnabled(!busy && !m_accessToken.isEmpty());
    m_adminCreateButton->setEnabled(ready);
    m_adminDelete->setEnabled(ready);
    m_adminMod->setEnabled(ready);
    m_adminDeleteButton->setEnabled(ready && !m_adminDelete->currentData().toString().isEmpty());
    const bool editing=ready && !m_adminMod->currentData().toString().isEmpty();
    m_adminSaveButton->setEnabled(editing);
    for(auto *edit:{m_modLogin,m_modPassword,m_modConfirmation}) edit->setEnabled(editing);
    for(auto *edit:{m_adminLogin,m_adminPassword,m_adminConfirmation}) edit->setEnabled(ready);
}

void MainWindow::updateAdminEditor()
{
    m_modLogin->setText(m_adminMod->currentData(Qt::UserRole+1).toString());
    m_modPassword->clear();
    m_modConfirmation->clear();
    setAdminBusy(m_adminBusy);
}

void MainWindow::refreshAdmins()
{
    if (m_sessionBusy || m_allowClose) return;
    if (!m_adminTable || m_adminBusy || m_accessToken.isEmpty()) return;
    adminRequest("GET",{},QJsonObject{});
}

void MainWindow::adminRequest(const QByteArray &method,const QString &id,const QJsonObject &body)
{
    if (m_sessionBusy || m_allowClose) return;
    if (m_adminBusy || m_accessToken.isEmpty()) return;
    QSettings settings("PracaInz","KubernetesManager");
    QUrl base(settings.value("api/baseUrl","https://api.twoja-domena.local/").toString());
    if (!base.isValid() || base.scheme()!="https" || base.host().isEmpty() || !base.userInfo().isEmpty() || base.hasQuery() || base.hasFragment()) {
        QMessageBox::warning(this,tr("Admin Management"),tr("Invalid HTTPS API address."));return;
    }
    if (!base.path().endsWith('/')) base.setPath(base.path()+'/');
    QString path=QStringLiteral("api/v1/admins");
    if (!id.isEmpty()) path+=QStringLiteral("/")+id;
    QNetworkRequest req(base.resolved(QUrl(path)));
    req.setRawHeader("Authorization","Bearer "+m_accessToken.toUtf8());
    req.setRawHeader("Accept","application/json");
    req.setHeader(QNetworkRequest::ContentTypeHeader,QStringLiteral("application/json"));
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
    QNetworkReply *reply=nullptr;
    if (method=="GET") reply=m_network->get(req);
    else if (method=="DELETE") reply=m_network->deleteResource(req);
    else if (method=="POST") reply=m_network->post(req,QJsonDocument(body).toJson(QJsonDocument::Compact));
    else reply=m_network->put(req,QJsonDocument(body).toJson(QJsonDocument::Compact));
    setAdminBusy(true);
    QTimer::singleShot(30000,reply,[reply](){if(!reply->isFinished()) reply->abort();});
    connect(reply,&QNetworkReply::finished,this,[this,reply,method](){
        const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QByteArray raw=reply->readAll();
        const auto obj=QJsonDocument::fromJson(raw).object();
        const bool ok=reply->error()==QNetworkReply::NoError && status==(method=="POST"?201:200);
        reply->deleteLater();
        setAdminBusy(false);
        if (!ok) {
            if (status==401 || status==403 || status==0 || method=="GET") {m_currentAdminId.clear();m_adminTable->setRowCount(0);m_adminDelete->clear();m_adminMod->clear();setAdminBusy(false);}
            QString msg=status==401?tr("Session expired. Use Refresh in the menu or log in again."):status==403?tr("Access denied."):status==0?tr("Connection failed or timed out. Refresh the list before retrying; the operation may have been committed."):tr("HTTP %1: %2").arg(status).arg(QString::fromUtf8(raw.left(500)).trimmed());
            QMessageBox box(QMessageBox::Warning,tr("Admin Management"),msg,QMessageBox::Ok,this);box.setTextFormat(Qt::PlainText);box.exec();return;
        }
        if (method=="GET") {
            if (!obj.value("admins").isArray() || obj.value("currentUserId").toString().isEmpty()) {m_currentAdminId.clear();setAdminBusy(false);QMessageBox::warning(this,tr("Admin Management"),tr("Invalid server response."));return;}
            m_currentAdminId=obj.value("currentUserId").toString();
            const QString selected=m_adminMod->currentData().toString();
            const QSignalBlocker b1(m_adminDelete),b2(m_adminMod);
            m_adminDelete->clear();m_adminMod->clear();m_adminTable->setRowCount(0);
            m_adminDelete->addItem(tr("Select administrator"),QString());
            m_adminMod->addItem(tr("Select administrator"),QString());
            for (const auto &v:obj.value("admins").toArray()) {
                const auto a=v.toObject();const QString id=a.value("id").toString(),login=a.value("login").toString();
                if (id.isEmpty()) continue;
                const QString label=login+(id==m_currentAdminId?tr(" (you)"):QString());
                const int row=m_adminTable->rowCount();m_adminTable->insertRow(row);
                m_adminTable->setItem(row,0,new QTableWidgetItem(id));
                m_adminTable->setItem(row,1,new QTableWidgetItem(label));
                m_adminTable->setItem(row,2,new QTableWidgetItem(a.value("active").toBool()?tr("Active"):tr("Inactive")));
                if(id!=m_currentAdminId) m_adminDelete->addItem(login,id);
                m_adminMod->addItem(label,id);m_adminMod->setItemData(m_adminMod->count()-1,login,Qt::UserRole+1);
            }
            const int index=m_adminMod->findData(selected);m_adminMod->setCurrentIndex(index>=0?index:0);
            updateAdminEditor();return;
        }
        if (obj.value("status").toString()!=QStringLiteral("ok")) {QMessageBox::warning(this,tr("Admin Management"),tr("Unexpected server response. Refresh the list before retrying."));return;}
        if (method=="POST") {m_adminLogin->clear();m_adminPassword->clear();m_adminConfirmation->clear();}
        if (method=="PUT") {m_modPassword->clear();m_modConfirmation->clear();}
        if (obj.value("reauthenticate").toBool()) {
            m_accessToken.clear();m_currentAdminId.clear();setAdminBusy(false);
            QMessageBox::information(this,tr("Admin Management"),tr("Password changed. Log in again using the new password."));finishSession(true);return;
        }
        QMessageBox::information(this,tr("Admin Management"),method=="POST"?tr("Administrator created."):method=="DELETE"?tr("Administrator deleted."):tr("Administrator updated."));
        refreshAdmins();
    });
}

namespace {
QUrl manualResourceEndpoint(const QString &path)
{
    QSettings settings("PracaInz","KubernetesManager");
    QUrl base(settings.value("api/baseUrl","https://api.twoja-domena.local/").toString());
    if(!base.isValid()||base.scheme()!="https"||base.host().isEmpty()||!base.userInfo().isEmpty()||base.hasQuery()||base.hasFragment())return QUrl();
    if(!base.path().endsWith('/'))base.setPath(base.path()+'/');
    return base.resolved(QUrl(path));
}
QString manualError(int status,const QByteArray &response)
{
    if(status==0)return QObject::tr("Connection failed or timed out.");
    if(status==401)return QObject::tr("Session expired. Use Refresh in the menu or log in again.");
    const QString err=QJsonDocument::fromJson(response).object().value("error").toString();
    return QObject::tr("HTTP %1: %2").arg(status).arg(err.isEmpty()?QString::fromUtf8(response.left(1500)).trimmed():err);
}
void manualMessage(QWidget *parent,QMessageBox::Icon icon,const QString &message)
{
    QMessageBox box(icon,QObject::tr("Resource Creation"),message,QMessageBox::Ok,parent);box.setTextFormat(Qt::PlainText);box.exec();
}
}

void MainWindow::setupResourceCreation()
{
    ui->namespacesCombo->clear();ui->BaddResource->setEnabled(false);
    ui->choseRes->clear();ui->choseRes->addItems(ResourceFormBase::kinds());
    connect(ui->choseRes,&QComboBox::currentTextChanged,this,[this](){updateResourceControls();});
    m_namespaceRefresh=ui->resourceCreation->findChild<QPushButton*>(QStringLiteral("BrefreshNamespaces"));
    if(!m_namespaceRefresh){
        m_namespaceRefresh=new QPushButton(tr("Refresh namespaces"),ui->resourceCreation);
        if(auto *grid=qobject_cast<QGridLayout*>(ui->resourceCreation->layout()))grid->addWidget(m_namespaceRefresh,0,6);
    }
    connect(m_namespaceRefresh,&QPushButton::clicked,this,&MainWindow::refreshClientNamespaces);
    connect(ui->Bdeploy,&QPushButton::clicked,this,&MainWindow::previewResourceDeployment);
    connect(ui->adminManage,&QTabWidget::currentChanged,this,[this](int index){if(ui->adminManage->widget(index)==ui->resourceCreation)refreshClientNamespaces();});
    updateResourceControls();
    if(ui->adminManage->currentWidget()==ui->resourceCreation)QTimer::singleShot(0,this,&MainWindow::refreshClientNamespaces);
}
void MainWindow::updateResourceControls()
{
    const bool global=ResourceFormBase::isGlobal(ui->choseRes->currentText());
    ui->namespacesCombo->setEnabled(!global&&!m_namespaceBusy&&!m_resourceBusy);
    ui->label_29->setText(global?tr("Cluster scope"):tr("Namespace:"));
    ui->BaddResource->setEnabled(!m_namespaceBusy&&!m_resourceBusy&&(global||!ui->namespacesCombo->currentData().toString().isEmpty()));
}

void MainWindow::refreshClientNamespaces()
{
    if (m_sessionBusy || m_allowClose) return;
    if(m_namespaceBusy||m_resourceBusy)return;
    const QUrl endpoint=manualResourceEndpoint(QStringLiteral("api/v1/client-namespaces"));
    if(endpoint.isEmpty()||m_accessToken.isEmpty()||m_accessToken.contains('\r')||m_accessToken.contains('\n')){
        manualMessage(this,QMessageBox::Warning,tr("Valid HTTPS API URL and login required."));return;
    }
    const QString selected=ui->namespacesCombo->currentData().toString();
    ui->namespacesCombo->clear();ui->BaddResource->setEnabled(false);m_namespaceBusy=true;m_namespaceRefresh->setEnabled(false);ui->Bdeploy->setEnabled(false);updateResourceControls();
    QNetworkRequest req(endpoint);req.setRawHeader("Authorization","Bearer "+m_accessToken.toUtf8());req.setRawHeader("Accept","application/json");req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
    auto *reply=m_network->get(req);
    QTimer::singleShot(35000,reply,[reply](){if(!reply->isFinished())reply->abort();});
    connect(reply,&QNetworkReply::finished,this,[this,reply,selected](){
        const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();const QByteArray data=reply->readAll();const bool ok=reply->error()==QNetworkReply::NoError;reply->deleteLater();
        m_namespaceBusy=false;m_namespaceRefresh->setEnabled(true);ui->Bdeploy->setEnabled(true);
        const auto array=QJsonDocument::fromJson(data).object().value("namespaces");
        if(!ok||status!=200||!array.isArray()){updateResourceControls();manualMessage(this,QMessageBox::Warning,manualError(status,data));return;}
        for(const auto &v:array.toArray()){const auto n=v.toObject();const QString name=n.value("name").toString(),uid=n.value("uid").toString();if(name.isEmpty()||uid.isEmpty())continue;ui->namespacesCombo->addItem(name,uid);ui->namespacesCombo->setItemData(ui->namespacesCombo->count()-1,n.value("clientName").toString(),Qt::ToolTipRole);}
        const int previous=ui->namespacesCombo->findData(selected);if(previous>=0)ui->namespacesCombo->setCurrentIndex(previous);
        updateResourceControls();
        if(ui->namespacesCombo->count()==0)ui->namespacesCombo->setToolTip(tr("No active client namespaces found."));else ui->namespacesCombo->setToolTip(tr("Only active, verified client namespaces."));
    });
}

void MainWindow::previewResourceDeployment()
{
    if (m_sessionBusy || m_allowClose) return;
    if(m_resourceBusy||m_namespaceBusy)return;
    QByteArray payload;
    QStringList globalResources;
    try{
        ResourceJson::require(!resourceContainers.isEmpty(),tr("Add at least one resource."));
        ResourceJson::require(resourceContainers.size()<=20,tr("Maximum 20 resources per request."));
        QJsonArray resources;
        for(QWidget *box:resourceContainers){
            QJsonObject data;
            if(auto *deployment=box->findChild<deploymentconfig*>(QString(),Qt::FindDirectChildrenOnly))data=deployment->toJson();
            else if(auto *pod=box->findChild<PodConfig*>(QString(),Qt::FindDirectChildrenOnly))data=pod->toJson();
            else if(auto *extended=dynamic_cast<ResourceFormBase*>(box->layout()->itemAt(0)->widget()))data=extended->toJson();
            else throw tr("Unknown resource editor.");
            const QString kind=data.value("kind").toString();
            if(ResourceFormBase::isGlobal(kind))globalResources.append(kind+QStringLiteral("/")+data.value("name").toString());
            else{
                const QString uid=box->property("clientNamespaceUid").toString();
                ResourceJson::require(!uid.isEmpty(),tr("Missing client namespace identity."));
                data.insert("namespaceUid",uid);
            }
            resources.append(data);
        }
        payload=QJsonDocument(QJsonObject{{"resources",resources}}).toJson(QJsonDocument::Indented);
        ResourceJson::require(payload.size()<=2*1024*1024,tr("JSON exceeds 2 MiB."));
    }catch(const QString &error){manualMessage(this,QMessageBox::Warning,error);return;}
    const QUrl endpoint=manualResourceEndpoint(QStringLiteral("api/v1/cluster/resources/apply"));
    if(endpoint.isEmpty()||m_accessToken.isEmpty()||m_accessToken.contains('\r')||m_accessToken.contains('\n')){manualMessage(this,QMessageBox::Warning,tr("Valid HTTPS API URL and login required."));return;}
    QDialog preview(this);preview.setWindowTitle(tr("Review deployment JSON"));preview.resize(900,650);
    auto *layout=new QVBoxLayout(&preview);auto *description=new QLabel(tr("This is the exact JSON request body. Go validates it, builds Kubernetes objects and performs server-side dry-run before creation. Cancel returns to the editor. The JSON may contain confidential environment values and Secret data. Do not share it or store it in an unprotected file."),&preview);description->setWordWrap(true);layout->addWidget(description);
    auto *editor=new QPlainTextEdit(&preview);editor->setReadOnly(true);editor->setLineWrapMode(QPlainTextEdit::NoWrap);editor->setPlainText(QString::fromUtf8(payload));layout->addWidget(editor);
    auto *buttons=new QDialogButtonBox(QDialogButtonBox::Cancel,&preview);auto *send=buttons->addButton(tr("Confirm and deploy"),QDialogButtonBox::AcceptRole);send->setAutoDefault(false);buttons->button(QDialogButtonBox::Cancel)->setDefault(true);
    connect(buttons,&QDialogButtonBox::accepted,&preview,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,&preview,&QDialog::reject);layout->addWidget(buttons);
    if(preview.exec()!=QDialog::Accepted)return;
    if(!globalResources.isEmpty()){
        QMessageBox confirm(QMessageBox::Warning,tr("Cluster-wide resource creation"),tr("These resources are global to the entire cluster, not a client namespace:\n%1\nProceed with creation?").arg(globalResources.join(QStringLiteral("\n"))),QMessageBox::Yes|QMessageBox::Cancel,this);
        confirm.setTextFormat(Qt::PlainText);confirm.setDefaultButton(QMessageBox::Cancel);if(confirm.exec()!=QMessageBox::Yes)return;
    }
    QNetworkRequest req(endpoint);req.setRawHeader("Authorization","Bearer "+m_accessToken.toUtf8());req.setRawHeader("Accept","application/json");req.setHeader(QNetworkRequest::ContentTypeHeader,QStringLiteral("application/json"));req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
    m_resourceBusy=true;ui->resourceCreation->setEnabled(false);
    auto *reply=m_network->post(req,payload);QTimer::singleShot(195000,reply,[reply](){if(!reply->isFinished())reply->abort();});
    connect(reply,&QNetworkReply::finished,this,[this,reply](){
        m_resourceBusy=false;ui->resourceCreation->setEnabled(true);
        const int status=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();const QByteArray response=reply->readAll();const bool transport=reply->error()==QNetworkReply::NoError;reply->deleteLater();
        const auto result=QJsonDocument::fromJson(response).object();const auto created=result.value("created").toArray();
        QString summary;for(const auto &v:created){auto o=v.toObject();summary+=QStringLiteral("\n%1 / %2 / %3").arg(o.value("namespace").toString(),o.value("kind").toString(),o.value("name").toString());}
        if(transport&&status==201&&result.value("status").toString()=="created"&&created.size()==resourceContainers.size()){
            for(auto *w:resourceContainers){ui->deployGrid->removeWidget(w);w->hide();w->deleteLater();}resourceContainers.clear();updateResourceGrid();
            manualMessage(this,QMessageBox::Information,tr("Kubernetes accepted all resources. This does not mean Pods are Ready yet.")+summary);return;
        }
        QString error=manualError(status,response);if(!created.isEmpty())error+=tr("\nAlready created:")+summary;
        error+=tr("\nDrafts retained. Check Kubernetes before retrying; creation may have partially succeeded.");
        manualMessage(this,QMessageBox::Warning,error);
    });
}
// Included at the end of mainwindow.cpp; uses the existing authenticated network client.
#include "resourceeditdialog.h"
#include <QMenu>
#include <QInputDialog>
#include <QStyle>
#include <QTreeWidget>
#include <QUrlQuery>
#include <functional>

void MainWindow::setupClientManagement()
{
    m_cmTree=ui->clientResourcesTree;
    m_cmTree->setColumnCount(5);
    m_cmTree->setHeaderLabels({tr("Resource / namespace"),tr("Kind"),tr("Status"),tr("Created"),tr("Access")});
    m_cmTree->setRootIsDecorated(true);m_cmTree->setAlternatingRowColors(true);
    m_cmTree->setSelectionMode(QAbstractItemView::SingleSelection);
    m_cmTree->header()->setSectionResizeMode(0,QHeaderView::Stretch);
    for(int i=1;i<5;++i)m_cmTree->header()->setSectionResizeMode(i,QHeaderView::ResizeToContents);
    m_cmStatus=ui->clientManagementStatus;m_cmStatus->setWordWrap(true);m_cmStatus->setTextFormat(Qt::PlainText);
    m_cmTree->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->clientsManageCombo->clear();ui->BdeleteClient->setEnabled(false);
    connect(ui->clientsManageCombo,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int){loadClientResources();});
    connect(ui->BreloadCMan,&QPushButton::clicked,this,&MainWindow::reloadManagedClients);
    // Use the existing Designer button, without replacing the user's .ui file.
    if(auto *editInfo=findChild<QPushButton*>(QStringLiteral("BeditClientInfo"))){
        editInfo->setEnabled(false);
        connect(editInfo,&QPushButton::clicked,this,[this](){
            if(m_cmBusy)return;
            const QString id=ui->clientsManageCombo->currentData().toString();
            if(id.isEmpty())return;
            const QString path="api/v1/client-management/"+id+"/info";
            cmRequest("GET",path,{},[this,path,id](const QByteArray &raw){
                QJsonParseError err;
                const auto doc=QJsonDocument::fromJson(raw,&err);
                const auto info=doc.object();
                if(err.error!=QJsonParseError::NoError||!doc.isObject()||info.value("revision").toString().isEmpty()
                   ||!info.value("physicalAddress").isObject()||!info.value("mailingAddress").isObject()){
                    QMessageBox::warning(this,tr("Client information"),tr("Invalid API response."));return;
                }
                ClientInfoEditDialog dialog(info,this);
                if(dialog.exec()!=QDialog::Accepted)return;
                cmRequest("PUT",path,QJsonDocument(dialog.information()).toJson(QJsonDocument::Compact),[this,id](const QByteArray &data){
                    const auto name=QJsonDocument::fromJson(data).object().value("clientName").toString();
                    const int index=ui->clientsManageCombo->findData(id);
                    if(index>=0&&!name.isEmpty()){
                        QSignalBlocker blocker(ui->clientsManageCombo);
                        const auto status=ui->clientsManageCombo->itemData(index,Qt::UserRole+2).toString();
                        ui->clientsManageCombo->setItemData(index,name,Qt::UserRole+1);
                        ui->clientsManageCombo->setItemText(index,name+" ["+status+"]");
                    }
                    QMessageBox::information(this,tr("Client information"),tr("Client information saved."));
                });
            });
        });
    }else{
        qWarning()<<"BeditClientInfo not found in mainwindow.ui";
    }

    connect(ui->adminManage,&QTabWidget::currentChanged,this,[this](int i){if(ui->adminManage->widget(i)==ui->tab)reloadManagedClients();});
    connect(ui->BdeleteClient,&QPushButton::clicked,this,[this](){
        if(m_cmBusy)return;const QString id=ui->clientsManageCombo->currentData().toString();if(id.isEmpty())return;
        const QString name=ui->clientsManageCombo->currentData(Qt::UserRole+1).toString();bool ok=false;
        const QString confirmation=QInputDialog::getText(this,tr("Delete Client"),tr("Permanently delete namespaces and client database records? Historical backups and retained/shared cluster resources are preserved. Type client name exactly: %1").arg(name),QLineEdit::Normal,QString(),&ok);
        if(!ok||confirmation!=name)return;
        cmRequest("DELETE","api/v1/client-management/"+id,QJsonDocument(QJsonObject{{"confirm",confirmation}}).toJson(QJsonDocument::Compact),[this](const QByteArray&){reloadManagedClients();});
    });
    connect(m_cmTree,&QTreeWidget::customContextMenuRequested,this,[this](const QPoint &p){
        auto *item=m_cmTree->itemAt(p);if(!item||m_cmBusy)return;
        const QJsonObject o=item->data(0,Qt::UserRole).value<QJsonObject>();if(o.isEmpty())return;
        const bool editable=o.value("editable").toBool(), deletable=o.value("deletable").toBool();QMenu menu(this);auto *edit=menu.addAction(tr("Edit Resource"));auto *del=menu.addAction(tr("Delete Resource"));edit->setEnabled(editable);del->setEnabled(deletable);
        QAction *publish=nullptr;
        if(o.value("kind").toString()=="Service" && o.value("apiVersion").toString()=="v1" && ui->clientsManageCombo->currentData(Qt::UserRole+2).toString()=="active") publish=menu.addAction(tr("Publish Service"));
        if(!editable&&!deletable)menu.addAction(tr("Platform / shared / read-only resource"))->setEnabled(false);
        auto *chosen=menu.exec(m_cmTree->viewport()->mapToGlobal(p));if(!chosen)return;
        const QString id=ui->clientsManageCombo->currentData().toString();if(id.isEmpty())return;
        QString path="api/v1/client-management/"+id+"/resources";
        for(const auto &key:{"namespace","kind","name"})path+="/"+QString::fromLatin1(QUrl::toPercentEncoding(o.value(key).toString()));
        QUrlQuery q;for(const auto &key:{"apiVersion","resource","uid","resourceVersion"})q.addQueryItem(key,o.value(key).toString());path+="?"+q.toString(QUrl::FullyEncoded);
        if(publish && chosen==publish){
            cmRequest("GET",path,{},[this,id,o](const QByteArray &raw){
                const auto svc=QJsonDocument::fromJson(raw).object();
                const auto spec=svc.value("spec").toObject();
                const auto meta=svc.value("metadata").toObject();
                if(spec.value("type").toString()!="ClusterIP" || spec.value("clusterIP").toString()=="None" || spec.value("selector").toObject().isEmpty() || meta.value("uid").toString()!=o.value("uid").toString()) { QMessageBox::warning(this,tr("Publish Service"),tr("Select a verified ClusterIP Service with selector."));return; }
                QDialog dialog(this); dialog.setWindowTitle(tr("Publish Service")); dialog.resize(510,280);
                QFormLayout form(&dialog);
                QComboBox port(&dialog), issuer(&dialog);
                QLineEdit domain(&dialog), rate(&dialog);
                for(const auto &v:spec.value("ports").toArray()) {const auto p=v.toObject();if(p.value("protocol").toString()=="TCP") port.addItem(QString::number(p.value("port").toInt())+" / "+p.value("name").toString(),p.value("port").toInt());}
                if(!port.count()){QMessageBox::warning(this,tr("Publish Service"),tr("No TCP Service ports."));return;}
                issuer.addItem(tr("Local CA"),"local");issuer.addItem(tr("Let's Encrypt Staging"),"staging");issuer.addItem(tr("Let's Encrypt Production"),"production");
                domain.setPlaceholderText(tr("app.example.test")); rate.setText("100");rate.setValidator(new QIntValidator(1,INT_MAX,&rate));
                form.addRow(tr("Namespace"),new QLabel(o.value("namespace").toString(),&dialog));form.addRow(tr("Service"),new QLabel(o.value("name").toString(),&dialog));form.addRow(tr("Service port"),&port);form.addRow(tr("Domain"),&domain);form.addRow(tr("Certificate issuer"),&issuer);form.addRow(tr("Rate limit (req/s)"),&rate);
                QLabel note(tr("Select a port serving HTTP. Public certificates require DNS and ACME reachability. Publication is submitted before certificate readiness."),&dialog);note.setWordWrap(true);form.addRow(&note);
                QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog);form.addRow(&buttons);
                connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
                connect(&buttons,&QDialogButtonBox::accepted,&dialog,[&](){if(domain.text().trimmed().isEmpty()||!rate.hasAcceptableInput()){QMessageBox::warning(&dialog,tr("Publish Service"),tr("Enter domain and positive rate limit."));return;}dialog.accept();});
                if(dialog.exec()!=QDialog::Accepted)return;
                QJsonObject body{{"namespace",o.value("namespace")},{"service",o.value("name")},{"uid",o.value("uid")},{"domain",domain.text().trimmed().toLower()},{"issuer",issuer.currentData().toString()},{"port",port.currentData().toInt()},{"rateLimitRps",rate.text().toInt()}};
                cmRequest("POST","api/v1/client-management/"+id+"/publish",QJsonDocument(body).toJson(QJsonDocument::Compact),[this](const QByteArray &data){const auto obj=QJsonDocument::fromJson(data).object();QMessageBox::information(this,tr("Publish Service"),tr("Publication submitted: https://%1\nCertificate and route readiness must still be checked.").arg(obj.value("domain").toString()));loadClientResources();});
            });
        }
        else if(chosen==del){if(QMessageBox::question(this,tr("Delete Resource"),tr("Delete %1/%2 and its dependent resources? Controllers may recreate managed objects.").arg(o.value("kind").toString(),o.value("name").toString()),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;cmRequest("DELETE",path,{},[this](const QByteArray&){loadClientResources();});}
        else if(chosen==edit){
            if(o.value("kind").toString()=="Secret"&&QMessageBox::question(this,tr("Edit Secret"),tr("The editor and manifest preview can display secret values. Continue?"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
            cmRequest("GET",path,{},[this,path](const QByteArray&raw){
                QJsonParseError err;auto doc=QJsonDocument::fromJson(raw,&err);if(err.error!=QJsonParseError::NoError||!doc.isObject())return;
                ResourceEditDialog dialog(doc.object(),this);
                if(dialog.exec()==QDialog::Accepted){const QByteArray payload=QJsonDocument(dialog.manifest()).toJson(QJsonDocument::Compact);cmRequest("PUT",path,payload,[this](const QByteArray&){loadClientResources();});}
            });
        }
    });
    if(ui->adminManage->currentWidget()==ui->tab)QTimer::singleShot(0,this,&MainWindow::reloadManagedClients);
}
void MainWindow::cmRequest(const QByteArray &method,const QString &path,const QByteArray &body,std::function<void(const QByteArray&)> done)
{
    if (m_sessionBusy || m_allowClose) return;
    if(m_cmBusy)return;const auto url=manualResourceEndpoint(path);if(url.isEmpty()||m_accessToken.isEmpty()||m_accessToken.contains('\r')||m_accessToken.contains('\n')){m_cmStatus->setText(tr("HTTPS API and valid login required."));return;}
    m_cmBusy=true;if(auto *b=findChild<QPushButton*>(QStringLiteral("BeditClientInfo")))b->setEnabled(false);ui->clientsManageCombo->setEnabled(false);ui->BreloadCMan->setEnabled(false);ui->BdeleteClient->setEnabled(false);m_cmTree->setEnabled(false);m_cmStatus->setText(tr("Request in progress..."));
    QNetworkRequest req(url);req.setRawHeader("Authorization","Bearer "+m_accessToken.toUtf8());req.setRawHeader("Accept","application/json");req.setHeader(QNetworkRequest::ContentTypeHeader,"application/json");req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
    auto *reply=m_network->sendCustomRequest(req,method,body);QTimer::singleShot(250000,reply,[reply](){if(!reply->isFinished())reply->abort();});
    connect(reply,&QNetworkReply::finished,this,[this,reply,done,method](){const auto data=reply->readAll();int code=reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();const bool ok=reply->error()==QNetworkReply::NoError&&code>=200&&code<300;reply->deleteLater();m_cmBusy=false;if(auto *b=findChild<QPushButton*>(QStringLiteral("BeditClientInfo")))b->setEnabled(!ui->clientsManageCombo->currentData().toString().isEmpty()&&QStringList{"active","suspended","failed","unverified"}.contains(ui->clientsManageCombo->currentData(Qt::UserRole+2).toString()));ui->clientsManageCombo->setEnabled(true);ui->BreloadCMan->setEnabled(true);ui->BdeleteClient->setEnabled(QStringList{"active","suspended","deleting"}.contains(ui->clientsManageCombo->currentData(Qt::UserRole+2).toString()));m_cmTree->setEnabled(true);if(!ok){const auto msg=manualError(code,data);m_cmStatus->setText(msg);if(method!="GET")QMessageBox::warning(this,tr("Client Management"),msg+tr("\nReload before retrying; the operation may be partially complete."));return;}m_cmStatus->clear();done(data);});
}
void MainWindow::reloadManagedClients()
{
    if (m_sessionBusy || m_allowClose) return;
    if(m_cmBusy)return;const auto selected=ui->clientsManageCombo->currentData().toString();m_cmTree->clear();
    cmRequest("GET","api/v1/client-management",{},[this,selected](const QByteArray& data){
        QSignalBlocker blocker(ui->clientsManageCombo);ui->clientsManageCombo->clear();ui->clientsManageCombo->addItem(tr("Select client"),QString());for(const auto &v:QJsonDocument::fromJson(data).object().value("clients").toArray()){const auto o=v.toObject();const auto id=o.value("id").toString(),name=o.value("name").toString();if(id.isEmpty())continue;ui->clientsManageCombo->addItem(name+" ["+o.value("status").toString()+"]",id);ui->clientsManageCombo->setItemData(ui->clientsManageCombo->count()-1,name,Qt::UserRole+1);ui->clientsManageCombo->setItemData(ui->clientsManageCombo->count()-1,o.value("status").toString(),Qt::UserRole+2);}int i=ui->clientsManageCombo->findData(selected);ui->clientsManageCombo->setCurrentIndex(i>=0?i:0);loadClientResources();
    });
}
void MainWindow::loadClientResources()
{
    if (m_sessionBusy || m_allowClose) return;
    if(m_cmBusy)return;m_cmTree->clear();const auto id=ui->clientsManageCombo->currentData().toString();if(auto *b=findChild<QPushButton*>(QStringLiteral("BeditClientInfo")))b->setEnabled(!ui->clientsManageCombo->currentData().toString().isEmpty()&&QStringList{"active","suspended","failed","unverified"}.contains(ui->clientsManageCombo->currentData(Qt::UserRole+2).toString()));ui->BdeleteClient->setEnabled(!id.isEmpty()&&QStringList{"active","suspended","deleting"}.contains(ui->clientsManageCombo->currentData(Qt::UserRole+2).toString()));if(id.isEmpty()){m_cmStatus->setText(tr("Select a client."));return;}
    cmRequest("GET","api/v1/client-management/"+id+"/resources",{},[this](const QByteArray &data){auto obj=QJsonDocument::fromJson(data).object();QHash<QString,QTreeWidgetItem*> groups;int count=0;for(const auto &v:obj.value("resources").toArray()){auto o=v.toObject();const auto ns=o.value("namespace").toString();if(!groups.contains(ns)){auto *root=new QTreeWidgetItem(m_cmTree,QStringList{ns});groups.insert(ns,root);}auto *item=new QTreeWidgetItem(groups[ns],QStringList{o.value("name").toString(),o.value("kind").toString(),o.value("status").toString(),o.value("created").toString(),o.value("editable").toBool()?(o.value("deletable").toBool()?tr("Edit / Delete"):tr("Edit")):(o.value("deletable").toBool()?tr("Delete"):tr("Read-only"))});item->setData(0,Qt::UserRole,QVariant::fromValue(o));item->setToolTip(0,o.value("apiVersion").toString());++count;}m_cmTree->expandAll();QStringList warnings;for(const auto &v:obj.value("warnings").toArray())warnings<<v.toString();m_cmStatus->setToolTip(warnings.join("\n"));const int warningCount=warnings.size();if(warnings.size()>4)warnings=warnings.mid(0,4);m_cmStatus->setText(tr("%1 resources").arg(count)+(warningCount==0?QString():tr(" — %1 inventory warnings (hover for details)\n").arg(warningCount)+warnings.join("\n")));});
}


// Stage 66: session lifecycle and menu actions. Existing resource requests
// continue to read m_accessToken at the time of sending each request.
void MainWindow::setupSessionMenu()
{
    auto bind = [this](const char *name, auto handler) {
        if (auto *action = findChild<QAction *>(QString::fromLatin1(name)))
            connect(action, &QAction::triggered, this, handler);
        else
            qWarning() << "Missing menu action:" << name;
    };
    bind("actionExit", [this]() { close(); });
    bind("actionLog_Out", [this]() { logoutSession(true); });
    bind("actionRefresh", [this]() { refreshSession(); });
    bind("actionKubernetes_API", [this]() {
        if (!QDesktopServices::openUrl(QUrl(QStringLiteral("https://kubernetes.io/docs/reference/kubernetes-api/"))))
            QMessageBox::warning(this, tr("Kubernetes API"), tr("Could not open the default browser."));
    });
}

bool MainWindow::operationPending() const
{
    if (m_creationPending || m_adminBusy || m_resourceBusy || m_namespaceBusy || m_cmBusy)
        return true;
    if (m_network) {
        for (auto *reply : m_network->findChildren<QNetworkReply *>())
            if (!reply->isFinished()) return true;
    }
    return false;
}

void MainWindow::setSessionBusy(bool busy)
{
    m_sessionBusy = busy;
    if (centralWidget()) centralWidget()->setEnabled(!busy);
    if (menuBar()) menuBar()->setEnabled(!busy);
}

void MainWindow::refreshSession()
{
    if (m_sessionBusy || m_allowClose) return;
    if (operationPending()) {
        QMessageBox::information(this, tr("Session"), tr("Finish the current API operation before refreshing the session."));
        return;
    }
    if (m_refreshToken.isEmpty()) {
        QMessageBox::warning(this, tr("Session"), tr("No refresh token. Log out and log in again."));
        return;
    }
    const QUrl endpoint = manualResourceEndpoint(QStringLiteral("api/v1/auth/refresh"));
    if (endpoint.isEmpty()) {
        QMessageBox::warning(this, tr("Session"), tr("Invalid HTTPS API address."));
        return;
    }
    QNetworkRequest req(endpoint);
    req.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    req.setRawHeader("Accept", "application/json");
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    const QByteArray body = QJsonDocument(QJsonObject{{"refreshToken", m_refreshToken}}).toJson(QJsonDocument::Compact);
    setSessionBusy(true);
    auto *reply = m_network->post(req, body);
    QTimer::singleShot(30000, reply, [reply]() { if (!reply->isFinished()) reply->abort(); });
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const bool ok = reply->error() == QNetworkReply::NoError && status == 200;
        QJsonParseError error;
        const auto doc = QJsonDocument::fromJson(reply->readAll(), &error);
        reply->deleteLater();
        const auto obj = doc.object();
        const QString access = obj.value("accessToken").toString();
        const QString refresh = obj.value("refreshToken").toString();
        const auto validToken = [](const QString &token) {
            return !token.isEmpty() && !token.contains('\r') && !token.contains('\n');
        };
        if (ok && error.error == QJsonParseError::NoError && doc.isObject() && validToken(access) && validToken(refresh)) {
            m_accessToken = access;
            m_refreshToken = refresh;
            setSessionBusy(false);
            statusBar()->showMessage(tr("Session refreshed."), 5000);
            return;
        }
        if (status == 401) {
            QMessageBox::warning(this, tr("Session"), tr("The session has expired or was revoked. Log in again."));
            finishSession(true);
            return;
        }
        // A lost response may mean the server already rotated the token.
        setSessionBusy(false);
        QMessageBox::warning(this, tr("Session"), tr("Session refresh failed (HTTP %1). The old token may no longer be valid. Log out and log in again if needed.").arg(status));
    });
}

void MainWindow::logoutSession(bool returnToLogin)
{
    if (m_sessionBusy || m_allowClose) return;
    if (operationPending()) {
        QMessageBox::information(this, tr("Session"), tr("Finish the current API operation before ending the session."));
        return;
    }
    if (m_refreshToken.isEmpty()) {
        finishSession(returnToLogin);
        return;
    }
    const QUrl endpoint = manualResourceEndpoint(QStringLiteral("api/v1/auth/logout"));
    if (endpoint.isEmpty()) {
        QMessageBox::warning(this, tr("Session"), tr("Invalid HTTPS API address. Server-side logout could not be confirmed."));
        finishSession(returnToLogin);
        return;
    }
    QNetworkRequest req(endpoint);
    req.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    req.setRawHeader("Accept", "application/json");
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    const QByteArray body = QJsonDocument(QJsonObject{{"refreshToken", m_refreshToken}}).toJson(QJsonDocument::Compact);
    setSessionBusy(true);
    auto *reply = m_network->post(req, body);
    QTimer::singleShot(15000, reply, [reply]() { if (!reply->isFinished()) reply->abort(); });
    connect(reply, &QNetworkReply::finished, this, [this, reply, returnToLogin]() {
        const bool ok = reply->error() == QNetworkReply::NoError &&
                        reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 200 &&
                        QJsonDocument::fromJson(reply->readAll()).object().value("status").toString() == QStringLiteral("logged_out");
        reply->deleteLater();
        if (!ok) QMessageBox::warning(this, tr("Session"), tr("Local session will end, but server-side token revocation could not be confirmed."));
        finishSession(returnToLogin);
    });
}

void MainWindow::finishSession(bool returnToLogin)
{
    m_accessToken.clear();
    m_refreshToken.clear();
    m_returnToLogin = returnToLogin;
    m_allowClose = true;
    close();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_allowClose) {
        event->accept();
        if (!m_closeNotified) {
            m_closeNotified = true;
            emit sessionClosed(m_returnToLogin);
        }
        return;
    }
    event->ignore();
    // Avoid re-entering closeEvent when the session has no token.
    if (!m_sessionBusy) QTimer::singleShot(0, this, [this]() { logoutSession(false); });
}
