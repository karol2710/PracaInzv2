#include "resourceformbase.h"
#include "resourcejson.h"
#include "podconfig.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QToolButton>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QLabel>
#include <QRegularExpressionValidator>
#include <QJsonDocument>
#include <QJsonArray>
#include <QSizePolicy>
#include <memory>
#include <limits>

namespace {
QJsonValue omitted() { return QJsonValue(QJsonValue::Undefined); }
bool isChoice(const QJsonValue &s) {
    return s.isArray() && s.toArray().size() > 0 && s.toArray().at(0).toString() == "enum";
}
bool isMap(const QJsonValue &s) { return s.toString() == "map" || s.toString() == "multimap"; }
bool isCollection(const QJsonValue &s) { return isMap(s) || (s.isArray() && !isChoice(s)); }
void compact(QLayout *l) { l->setContentsMargins(2, 2, 2, 2); l->setSpacing(4); }
QString lastName(const QString &path) { return path.section('.', -1); }
}

ResourceFormBase::ResourceFormBase(const QString &kind, QWidget *parent)
    : QWidget(parent), m_kind(kind) {}

bool ResourceFormBase::isGlobal(const QString &kind) {
    return kind == "PersistentVolume" || kind == "RuntimeClass" || kind == "VolumeAttributesClass";
}
bool ResourceFormBase::hasPodTemplate(const QString &kind) {
    return kind == "Job" || kind == "CronJob" || kind == "ReplicaSet" || kind == "StatefulSet";
}
QStringList ResourceFormBase::kinds() {
    return {"Pod","Deployment","Job","CronJob","ReplicaSet","StatefulSet","ConfigMap",
        "GRPCRoute","HTTPRoute","LimitRange","PersistentVolume","PersistentVolumeClaim",
        "RuntimeClass","Secret","Service","VolumeAttributesClass","VerticalPodAutoscaler",
        "HorizontalPodAutoscaler"};
}
void ResourceFormBase::setupForm(QLineEdit *name, QLineEdit *ns, QToolButton *heading, QWidget *body) {
    m_name=name; m_ns=ns; m_heading=heading; m_body=body;
    setMaximumHeight(QWIDGETSIZE_MAX);
    m_ns->setReadOnly(true);
    if (layout()) { layout()->setContentsMargins(0,0,0,0); layout()->setAlignment(Qt::AlignTop); }
    m_heading->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);
    connect(m_heading,&QToolButton::clicked,this,[this]() {
        m_body->setVisible(m_body->isHidden()); updateGeometry(); adjustSize();
    });
    connect(m_name,&QLineEdit::textChanged,this,[this](){ updateTitle(); });
    updateTitle();
}
void ResourceFormBase::setNamespace(const QString &ns) {
    m_namespace=isGlobal(m_kind)?QString():ns;
    m_ns->setText(isGlobal(m_kind)?tr("Cluster-scoped (no namespace)"):m_namespace);
    if(m_pod) m_pod->setNamespace(m_namespace);
}
void ResourceFormBase::setResourceName(const QString &name) { m_name->setText(name); }
void ResourceFormBase::updateTitle() {
    m_heading->setText(m_kind+QStringLiteral(" (")+m_name->text()+QStringLiteral(")"));
    if(m_pod) m_pod->setTemplateDisplayName(m_name->text());
}
void ResourceFormBase::setupPod(QPushButton *add, QWidget *panel, QVBoxLayout *layout) {
    m_addPod=add; m_podPanel=panel; m_podLayout=layout;
    m_podLayout->setContentsMargins(0,0,0,0); m_podPanel->hide();
    m_addPod->setToolTip(tr("Add the single Pod template used by this workload."));
    connect(m_addPod,&QPushButton::clicked,this,[this](){addPod();});
}
void ResourceFormBase::addPod() {
    if(m_pod) return;
    m_pod=new PodConfig(m_podPanel); m_pod->setNamespace(m_namespace);
    if(m_kind=="Job" || m_kind=="CronJob") m_pod->setJobTemplateMode(m_name->text());
    else m_pod->setDeploymentTemplateMode(m_name->text());
    m_podLayout->addWidget(m_pod);
    auto *remove=new QPushButton(tr("Remove Pod template"),m_podPanel);
    m_podLayout->addWidget(remove,0,Qt::AlignHCenter);
    m_podPanel->show();m_addPod->setEnabled(false);m_addPod->setText(tr("Pod template added"));
    connect(remove,&QPushButton::clicked,this,[this,remove](){
        auto *old=m_pod; m_pod=nullptr;
        m_podLayout->removeWidget(old);old->hide();old->deleteLater();
        m_podLayout->removeWidget(remove);remove->hide();remove->deleteLater();
        m_podPanel->hide();m_addPod->setEnabled(true);m_addPod->setText(tr("Add Pod"));
        updateGeometry();adjustSize();
    });
    updateGeometry();adjustSize();
}

ResourceFormBase::Reader ResourceFormBase::bindScalar(QWidget *control,const QJsonValue &schema,
                                                      const QString &path,QCheckBox *explicitEmpty) {
    using namespace ResourceJson;
    if(isChoice(schema)) {
        auto *c=qobject_cast<QComboBox*>(control);
        Q_ASSERT(c);
        return [c]()->QJsonValue {return c->currentIndex()<=0?omitted():QJsonValue(c->currentText());};
    }
    const QString type=schema.toString();
    if(type=="b") {
        auto *c=qobject_cast<QCheckBox*>(control);Q_ASSERT(c);optionalCheck(c);
        return [c]()->QJsonValue {return c->checkState()==Qt::PartiallyChecked?omitted():QJsonValue(c->isChecked());};
    }
    auto *e=qobject_cast<QLineEdit*>(control);Q_ASSERT(e);
    if(type=="i") e->setValidator(new QRegularExpressionValidator(QRegularExpression("-?[0-9]{0,19}"),e));
    if(type=="x") e->setToolTip(tr("Integer or string (e.g. named port or percentage)."));
    if(explicitEmpty) connect(explicitEmpty,&QCheckBox::toggled,e,[e](bool checked){ e->setEnabled(!checked); });
    return [e,type,path,explicitEmpty]()->QJsonValue {
        if(explicitEmpty&&explicitEmpty->isChecked()) return QString();
        const QString raw=e->text();
        if(raw.isEmpty())return omitted();
        if(type=="i") return QJsonValue(number(raw.trimmed(),path,std::numeric_limits<qint64>::min(),std::numeric_limits<qint64>::max()));
        if(type=="x") {
            bool ok=false;const qint64 v=raw.trimmed().toLongLong(&ok);
            return ok?QJsonValue(v):QJsonValue(raw);
        }
        return raw;
    };
}

ResourceFormBase::Reader ResourceFormBase::makeInput(QVBoxLayout *layout,const QString &title,
                                                     const QJsonValue &schema,const QString &path) {
    if (schema.isObject() && schema.toObject().contains("$const")) {
        const QJsonValue value = schema.toObject().value("$const");
        layout->addWidget(new QLabel(title));
        auto *fixed = new QLineEdit(value.toString());
        fixed->setReadOnly(true); layout->addWidget(fixed);
        return [value](){ return value; };
    }
    // Object groups and array rows follow the same Add/Remove pattern as PodConfig.
    // They never accept an arbitrary field name or raw JSON object.
    if(schema.isObject() || isCollection(schema)) {
        auto *outer=new QWidget; auto *stack=new QVBoxLayout(outer);compact(stack);
        auto *toggle=new QToolButton(outer);toggle->setText(title);toggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        toggle->setArrowType(Qt::RightArrow);toggle->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);stack->addWidget(toggle);
        auto *body=new QWidget(outer);auto *l=new QVBoxLayout(body);compact(l);stack->addWidget(body);body->hide();
        connect(toggle,&QToolButton::clicked,body,[toggle,body](){bool show=body->isHidden();body->setVisible(show);toggle->setArrowType(show?Qt::DownArrow:Qt::RightArrow);});
        layout->addWidget(outer);
        if(isCollection(schema)) {
            auto *add=new QPushButton(tr("Add %1").arg(title),body);l->addWidget(add);
            auto *rows=new QVBoxLayout;compact(rows);l->addLayout(rows);
            auto *empty=new QCheckBox(tr("Include empty collection"),body);l->addWidget(empty);
            return bindCollection(add,rows,empty,schema,path);
        }
        QList<Field> children;
        const QJsonObject obj=schema.toObject();
        for(auto it=obj.constBegin();it!=obj.constEnd();++it) children.append({it.key(),makeInput(l,it.key(),it.value(),path+"."+it.key())});
        auto *empty=new QCheckBox(tr("Include empty object"),body);l->addWidget(empty);
        return [children,empty]()->QJsonValue {
            QJsonObject result;for(const auto &f:children){const auto v=f.read();if(!v.isUndefined())result.insert(f.path,v);}
            if(result.isEmpty()&&!empty->isChecked()) return omitted();return result;
        };
    }
    if(schema.toString()=="b") {
        auto *c=new QCheckBox(title);layout->addWidget(c);return bindScalar(c,schema,path);
    }
    auto *label=new QLabel(title);label->setWordWrap(true);layout->addWidget(label);
    if(isChoice(schema)) {
        auto *combo=new QComboBox;combo->addItem("(unset)");
        const auto a=schema.toArray();for(int i=1;i<a.size();++i)combo->addItem(a.at(i).toString());
        layout->addWidget(combo);return bindScalar(combo,schema,path);
    }
    auto *e=new QLineEdit; e->setPlaceholderText(title);layout->addWidget(e);
    QCheckBox *empty=nullptr;
    if(schema.toString()=="s") {empty=new QCheckBox(tr("Explicit empty string"));layout->addWidget(empty);}
    return bindScalar(e,schema,path,empty);
}

ResourceFormBase::Reader ResourceFormBase::bindCollection(QPushButton *add,QVBoxLayout *rows,QCheckBox *empty,
                                                           const QJsonValue &schema,const QString &path) {
    struct Row { QWidget *widget; QLineEdit *key; Reader read; };
    auto entries=std::make_shared<QList<Row>>();
    const bool map=isMap(schema), multiline=schema.toString()=="multimap";
    connect(add,&QPushButton::clicked,this,[this,rows,entries,schema,path,map,multiline](){
        auto *container=new QGroupBox(tr("%1 entry").arg(lastName(path)));auto *l=new QVBoxLayout(container);compact(l);
        QLineEdit *key=nullptr;Reader read;
        if(map) {
            key=new QLineEdit(container);key->setPlaceholderText(tr("Key"));l->addWidget(key);
            if(multiline) {
                auto *value=new QPlainTextEdit(container);value->setPlaceholderText((path=="binaryData" || (m_kind=="Secret" && path=="data")) ? tr("Base64-encoded value") : tr("Value"));value->setMaximumHeight(100);l->addWidget(value);
                read=[value](){return QJsonValue(value->toPlainText());};
            }else{
                auto *value=new QLineEdit(container);value->setPlaceholderText(tr("Value"));l->addWidget(value);
                read=[value](){return QJsonValue(value->text());};
            }
        }else{
            const auto element=schema.toArray().at(0);
            // Display fields directly in a newly added object row rather than hiding them all behind an extra layer.
            if(element.isObject()) {
                QList<Field> children;const auto o=element.toObject();
                for(auto it=o.constBegin();it!=o.constEnd();++it)children.append({it.key(),makeInput(l,it.key(),it.value(),path+"[]."+it.key())});
                auto *includeEmpty=new QCheckBox(tr("Include empty object"));l->addWidget(includeEmpty);
                read=[children,includeEmpty]()->QJsonValue{QJsonObject o;for(const auto &f:children){auto v=f.read();if(!v.isUndefined())o.insert(f.path,v);}if(o.isEmpty()&&!includeEmpty->isChecked())return omitted();return o;};
            } else read=makeInput(l,tr("Value"),element,path+"[]");
        }
        auto *remove=new QPushButton(tr("Remove"),container);l->addWidget(remove,0,Qt::AlignHCenter);
        rows->addWidget(container);entries->append({container,key,read});
        connect(remove,&QPushButton::clicked,container,[rows,entries,container](){
            for(int i=0;i<entries->size();++i)if(entries->at(i).widget==container){entries->removeAt(i);break;}
            rows->removeWidget(container);container->hide();container->deleteLater();
        });
    });
    return [entries,empty,path,map]()->QJsonValue {
        using namespace ResourceJson;
        if(map){
            QJsonObject result;
            for(const auto &row:*entries){const auto key=row.key->text().trimmed();require(!key.isEmpty()&&!result.contains(key),QStringLiteral("Empty or duplicate key in %1").arg(path));result.insert(key,row.read());}
            if(result.isEmpty()&&!empty->isChecked())return omitted();return result;
        }
        QJsonArray result;
        for(const auto &row:*entries){auto v=row.read();require(!v.isUndefined(),QStringLiteral("Empty entry in %1; fill it or remove it.").arg(path));result.append(v);}
        if(result.isEmpty()&&!empty->isChecked())return omitted();return result;
    };
}

void ResourceFormBase::bindGatewayParent(QLineEdit *sectionName) {
    m_fields.append({QStringLiteral("spec.parentRefs"), [sectionName]()->QJsonValue {
        QJsonObject parent{{"name", "platform-gateway"}, {"namespace", "envoy-gateway-system"}};
        if (!sectionName->text().isEmpty()) parent.insert("sectionName", sectionName->text());
        return QJsonArray{parent};
    }});
}

void ResourceFormBase::bindField(const QString &path,QWidget *control,const char *typeSchema,QCheckBox *explicitEmpty) {
    // Internal, fixed type descriptor compiled into the concrete form. Not user data.
    const QByteArray wrapper=QByteArray("[")+typeSchema+"]";
    const auto parsed=QJsonDocument::fromJson(wrapper);
    Q_ASSERT(parsed.isArray()&&parsed.array().size()==1);
    const QJsonValue schema=parsed.array().at(0);
    Reader read;
    if(isCollection(schema)) {
        const QString n=control->objectName();
        auto *add=control->findChild<QPushButton*>(n+"Add");
        auto *rows=control->findChild<QVBoxLayout*>(n+"RowsLayout");
        auto *empty=control->findChild<QCheckBox*>(n+"Empty");
        Q_ASSERT(add&&rows&&empty);compact(rows);rows->setAlignment(Qt::AlignTop);
        read=bindCollection(add,rows,empty,schema,path);
    }else read=bindScalar(control,schema,path,explicitEmpty);
    m_fields.append({path,read});
}
QJsonObject ResourceFormBase::toJson() const {
    using namespace ResourceJson;
    const QString name=text(m_name);nameCheck(name);
    QJsonObject all;
    for(const auto &f:m_fields){const auto v=f.read();if(!v.isUndefined())nestedField(all,f.path,v);}
    QJsonObject out{{"kind",m_kind},{"name",name}};
    if(!isGlobal(m_kind)){require(!m_namespace.isEmpty(),tr("Missing client namespace."));out.insert("namespace",m_namespace);}
    for(const auto &key:QStringList{"labels","annotations","ownerReferences","finalizers"})if(all.contains(key))out.insert(key,all.take(key));
    if(m_kind!="ConfigMap"&&m_kind!="Secret"&&m_kind!="RuntimeClass"&&m_kind!="VolumeAttributesClass"&&!all.contains("spec"))all.insert("spec",QJsonObject{});
    if(hasPodTemplate(m_kind)){
        require(m_pod!=nullptr,tr("%1 requires a Pod template.").arg(m_kind));
        QJsonObject pod=m_pod->podTemplateJson();
        if(m_kind=="Job"||m_kind=="CronJob"){
            const auto policy=pod.value("spec").toObject().value("restartPolicy").toString();
            require(policy=="Never"||policy=="OnFailure",tr("Choose Never or OnFailure in the Job Pod template restart policy."));
        }
        out.insert("pod",pod);
    }
    out.insert("fields",all);return out;
}
