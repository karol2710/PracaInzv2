#include "resourceeditdialog.h"
#include "ui_resourceeditdialog.h"
#include <QTreeWidget>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QtAlgorithms>
#include <QVariant>
#include <QComboBox>
#include <QLineEdit>
#include <QLabel>
namespace {
constexpr int ValueRole=Qt::UserRole;
QString typeOf(const QJsonValue &v){
    if(v.isObject())return "Object";
    if(v.isArray())return "Array";
    if(v.isBool())return "Boolean";
    if(v.isDouble())return "Number";
    if(v.isString())return "String";
    return "Null";
}
QString scalarText(const QJsonValue &v){
    if(v.isString())return v.toString();
    if(v.isObject()||v.isArray())return {};
    QJsonArray a;a.append(v);auto data=QJsonDocument(a).toJson(QJsonDocument::Compact);return QString::fromUtf8(data.mid(1,data.size()-2));
}
}
ResourceEditDialog::ResourceEditDialog(const QJsonObject &object,QWidget *parent):QDialog(parent),ui(new Ui::ResourceEditDialog),m_original(object),m_result(object){
    ui->setupUi(this);m_secret=object.value("kind").toString()=="Secret";
    const auto meta=object.value("metadata").toObject();
    ui->resourceTitle->setText(object.value("kind").toString()+" / "+meta.value("name").toString()+"  —  "+meta.value("namespace").toString());
    ui->resourceTitle->setTextFormat(Qt::PlainText);
    ui->fieldTree->header()->setSectionResizeMode(0,QHeaderView::Stretch);ui->fieldTree->header()->setSectionResizeMode(1,QHeaderView::ResizeToContents);ui->fieldTree->header()->setSectionResizeMode(2,QHeaderView::Stretch);
    m_root=new QTreeWidgetItem(ui->fieldTree,QStringList{tr("Resource")});populate(m_root,object);m_root->setExpanded(true);
    ui->fieldTree->setCurrentItem(m_root);
    connect(ui->fieldTree,&QTreeWidget::currentItemChanged,this,[this](){refreshSelection();});
    connect(ui->BapplyField,&QPushButton::clicked,this,&ResourceEditDialog::setValue);
    connect(ui->BaddChild,&QPushButton::clicked,this,&ResourceEditDialog::addChild);
    connect(ui->BremoveField,&QPushButton::clicked,this,&ResourceEditDialog::removeField);
    connect(ui->Bpreview,&QPushButton::clicked,this,[this](){preview(false);});
    connect(ui->Bsave,&QPushButton::clicked,this,[this](){preview(true);});
    connect(ui->Bcancel,&QPushButton::clicked,this,&QDialog::reject);
    refreshSelection();
}
ResourceEditDialog::~ResourceEditDialog(){delete ui;}
QTreeWidgetItem *ResourceEditDialog::appendNode(QTreeWidgetItem *parent,const QString &key,const QJsonValue &value){
    auto *item=new QTreeWidgetItem(parent,QStringList{key});populate(item,value);return item;
}
void ResourceEditDialog::populate(QTreeWidgetItem *item,const QJsonValue &value){
    qDeleteAll(item->takeChildren());item->setData(0,ValueRole,QVariant::fromValue(value));item->setText(1,typeOf(value));
    if(value.isObject()){const auto obj=value.toObject();for(auto it=obj.constBegin();it!=obj.constEnd();++it)appendNode(item,it.key(),it.value());item->setText(2,tr("%1 fields").arg(obj.size()));}
    else if(value.isArray()){const auto arr=value.toArray();for(int i=0;i<arr.size();++i)appendNode(item,QString::number(i),arr.at(i));item->setText(2,tr("%1 items").arg(arr.size()));}
    else{QString display=scalarText(value);if(m_secret && item->parent() && (item->parent()->text(0)=="data"||item->parent()->text(0)=="stringData"))display=tr("[secret]");display.replace('\n',QStringLiteral(" ↵ "));item->setText(2,display.left(180));}
}
bool ResourceEditDialog::protectedNode(QTreeWidgetItem *item) const{
    if(!item||item==m_root)return true;
    auto *top=item;while(top->parent()&&top->parent()!=m_root)top=top->parent();
    if(top->text(0)=="apiVersion"||top->text(0)=="kind"||top->text(0)=="status")return true;
    if(top->text(0)!="metadata")return false;
    if(item==top)return true;
    auto *field=item;while(field->parent()!=top)field=field->parent();
    const QString key=field->text(0);
    return key!="labels"&&key!="annotations"&&key!="ownerReferences"&&key!="finalizers";
}
void ResourceEditDialog::refreshSelection(){
    auto *item=ui->fieldTree->currentItem();const bool valid=item!=nullptr;const bool editable=valid&&!protectedNode(item);
    auto v=valid?item->data(0,ValueRole).value<QJsonValue>():QJsonValue();
    ui->fieldName->setText(valid&&item!=m_root?item->text(0):QString());ui->fieldType->setCurrentText(typeOf(v));ui->fieldValue->setPlainText(scalarText(v));
    const bool isScalar=!(v.isArray()||v.isObject());
    ui->fieldName->setEnabled(true);ui->fieldType->setEnabled(true);ui->fieldValue->setEnabled(true);
    ui->BapplyField->setEnabled(editable&&isScalar);ui->BremoveField->setEnabled(editable);
    // Root and metadata can accept additional editable fields, but identity is protected.
    ui->BaddChild->setEnabled(valid&&(v.isObject()||v.isArray())&&(editable||item==m_root||(item->parent()==m_root&&item->text(0)=="metadata")));
    ui->fieldHelp->setText(editable?tr("Edit a scalar with Apply value; select a group to Add child. New child uses the field name/type/value below. Remove deletes the selected field."):tr("Identity and server-managed fields are read-only. You may add editable metadata or resource fields to a group."));
}
QJsonValue ResourceEditDialog::inputValue() const{
    const auto t=ui->fieldType->currentText(),s=ui->fieldValue->toPlainText();
    if(t=="Object")return QJsonObject{};if(t=="Array")return QJsonArray{};if(t=="String")return s;if(t=="Null")return QJsonValue(QJsonValue::Null);
    if(t=="Boolean"){if(s.trimmed()=="true")return true;if(s.trimmed()=="false")return false;throw tr("Boolean must be true or false.");}
    if(t=="Number"){
        QJsonParseError err;auto doc=QJsonDocument::fromJson("["+s.trimmed().toUtf8()+"]",&err);
        if(err.error!=QJsonParseError::NoError||!doc.isArray()||doc.array().size()!=1||!doc.array().at(0).isDouble())throw tr("Enter one valid JSON number.");return doc.array().at(0);
    }
    throw tr("Select a field type.");
}
void ResourceEditDialog::setValue(){
    auto *item=ui->fieldTree->currentItem();if(protectedNode(item))return;
    auto old=item->data(0,ValueRole).value<QJsonValue>();if(old.isObject()||old.isArray())return;
    try{auto v=inputValue();populate(item,v);refreshSelection();}catch(const QString &e){QMessageBox::warning(this,tr("Invalid value"),e);}
}
void ResourceEditDialog::refreshIndices(QTreeWidgetItem *item){if(!item)return;auto v=item->data(0,ValueRole).value<QJsonValue>();if(v.isArray())for(int i=0;i<item->childCount();++i)item->child(i)->setText(0,QString::number(i));item->setText(2,tr("%1 %2").arg(item->childCount()).arg(v.isArray()?tr("items"):tr("fields")));}
void ResourceEditDialog::addChild(){
    auto *parent=ui->fieldTree->currentItem();if(!parent)return;auto pv=parent->data(0,ValueRole).value<QJsonValue>();if(!pv.isArray()&&!pv.isObject())return;
    const bool metadata=parent->parent()==m_root&&parent->text(0)=="metadata";if(protectedNode(parent)&&parent!=m_root&&!metadata)return;
    const QString key=pv.isArray()?QString::number(parent->childCount()):ui->fieldName->text();
    if(key.isEmpty()){QMessageBox::warning(this,tr("Add field"),tr("Enter a field name."));return;}
    if(parent==m_root&&(key=="apiVersion"||key=="kind"||key=="metadata"||key=="status")){QMessageBox::warning(this,tr("Add field"),tr("Server-owned field."));return;}
    if(metadata&&key!="labels"&&key!="annotations"&&key!="ownerReferences"&&key!="finalizers"){QMessageBox::warning(this,tr("Add field"),tr("Only editable metadata fields can be added."));return;}
    for(int i=0;i<parent->childCount();++i)if(parent->child(i)->text(0)==key){QMessageBox::warning(this,tr("Add field"),tr("Field already exists."));return;}
    try{auto *node=appendNode(parent,key,inputValue());refreshIndices(parent);parent->setExpanded(true);ui->fieldTree->setCurrentItem(node);}catch(const QString &e){QMessageBox::warning(this,tr("Invalid value"),e);}
}
void ResourceEditDialog::removeField(){auto *item=ui->fieldTree->currentItem();if(protectedNode(item))return;auto *parent=item->parent();if(QMessageBox::question(this,tr("Remove field"),tr("Remove selected field and all children?"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;ui->fieldTree->setCurrentItem(parent);delete item;refreshIndices(parent);}
QJsonValue ResourceEditDialog::readNode(QTreeWidgetItem *item) const{
    auto v=item->data(0,ValueRole).value<QJsonValue>();if(v.isObject()){QJsonObject o;for(int i=0;i<item->childCount();++i){auto *c=item->child(i);o.insert(c->text(0),readNode(c));}return o;}if(v.isArray()){QJsonArray a;for(int i=0;i<item->childCount();++i)a.append(readNode(item->child(i)));return a;}return v;
}
void ResourceEditDialog::preview(bool save){
    auto result=readNode(m_root).toObject();
    // No implicit serialization defaults, and no loss of unknown fields.
    QDialog d(this);d.setWindowTitle(tr("Manifest preview"));d.resize(850,650);auto *l=new QVBoxLayout(&d);auto *edit=new QPlainTextEdit(QString::fromUtf8(QJsonDocument(result).toJson(QJsonDocument::Indented)),&d);edit->setReadOnly(true);edit->setLineWrapMode(QPlainTextEdit::NoWrap);l->addWidget(edit);const QDialogButtonBox::StandardButtons choices=save?QDialogButtonBox::StandardButtons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel):QDialogButtonBox::StandardButtons(QDialogButtonBox::Close);auto *buttons=new QDialogButtonBox(choices,&d);l->addWidget(buttons);connect(buttons,&QDialogButtonBox::accepted,&d,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,&d,&QDialog::reject);if(save){buttons->button(QDialogButtonBox::Ok)->setText(tr("Confirm update"));buttons->button(QDialogButtonBox::Cancel)->setDefault(true);}if(d.exec()==QDialog::Accepted&&save){m_result=result;accept();}
}
