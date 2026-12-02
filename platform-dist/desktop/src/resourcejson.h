#pragma once
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QLineEdit>
#include <QStringList>
#include <QRegularExpression>
#include <QComboBox>
#include <QCheckBox>
#include <QList>
#include <limits>

namespace ResourceJson {
inline QString text(const QLineEdit *e) { return e->text().trimmed(); }
inline void require(bool ok, const QString &msg) { if (!ok) throw msg; }
inline void stringField(QJsonObject &o, const QString &k, const QLineEdit *e) { if (!e->text().isEmpty()) o.insert(k,e->text()); }
inline qint64 number(const QString &s, const QString &k, qint64 min=0, qint64 max=2147483647) {
    bool ok=false; const qint64 v=s.toLongLong(&ok);
    require(ok && QRegularExpression(QStringLiteral("^-?[0-9]+$")).match(s).hasMatch() && v>=min && v<=max, QStringLiteral("Invalid number: %1").arg(k)); return v;
}
inline void intField(QJsonObject &o,const QString &k,const QLineEdit *e,qint64 min=0,qint64 max=2147483647) {
    if (!text(e).isEmpty()) o.insert(k,QJsonValue(number(text(e),k,min,max)));
}
inline QJsonValue intOrPercent(const QString &s,const QString &k) {
    if(s.endsWith('%')) { number(s.chopped(1),k); return s; }
    return QJsonValue(number(s,k));
}
inline QJsonValue port(const QString &s,const QString &k) {
    if(QRegularExpression(QStringLiteral("^[0-9]+$")).match(s).hasMatch()) return QJsonValue(number(s,k,1,65535));
    require(!s.isEmpty(),QStringLiteral("Missing %1").arg(k)); return s;
}
inline void optionalCheck(QCheckBox *c) {
    c->setTristate(true); c->setCheckState(Qt::PartiallyChecked);
    c->setToolTip(QStringLiteral("Mixed = omitted (Kubernetes default); checked = true; unchecked = false."));
}
inline void boolField(QJsonObject &o,const QString &k,const QCheckBox *c) {
    if(c->checkState()!=Qt::PartiallyChecked) o.insert(k,c->checkState()==Qt::Checked);
}
inline void optionalCombo(QComboBox *c) { c->insertItem(0,QStringLiteral("(unset)")); c->setCurrentIndex(0); }
inline void comboField(QJsonObject &o,const QString &k,const QComboBox *c) {
    const QString v=c->currentText(); if(v.isEmpty()||v==QStringLiteral("(unset)")) return;
    if(v==QStringLiteral("true")||v==QStringLiteral("false")) o.insert(k,v==QStringLiteral("true")); else o.insert(k,v);
}
inline void nestedField(QJsonObject &o,const QString &key,const QJsonValue &value) {
    const int dot=key.indexOf('.'); if(dot<0){o.insert(key,value);return;}
    const QString first=key.left(dot); QJsonObject child=o.value(first).toObject(); nestedField(child,key.mid(dot+1),value);o.insert(first,child);
}
inline QJsonArray csv(const QLineEdit *e) {
    QJsonArray a; if(text(e).isEmpty()) return a;
    for(const QString &part:e->text().split(',')){const QString v=part.trimmed();require(!v.isEmpty(),QStringLiteral("Empty value in comma-separated field"));a.append(v);}return a;
}
template<class Rows> QJsonArray expressions(const Rows &rows) {
    QJsonArray a;for(const auto *r:rows){require(!text(r->key).isEmpty(),QStringLiteral("Selector expression needs a key"));QJsonObject x{{"key",text(r->key)},{"operator",r->operato->currentText()}};if(!r->values.isEmpty()){QJsonArray v;for(auto *e:r->values)v.append(e->text());x.insert("values",v);}a.append(x);}return a;
}
template<class Rows> QJsonObject labelPairs(const Rows &rows) {
    QJsonObject o;for(const auto *r:rows){const QString k=text(r->key);require(!k.isEmpty()&&!o.contains(k),QStringLiteral("Empty or duplicate label key: %1").arg(k));o.insert(k,r->value->text());}return o;
}
template<class Expr,class Lab> QJsonObject selector(const Expr &expr,const Lab &lab) {
    QJsonObject o;const auto a=expressions(expr);const auto l=labelPairs(lab);if(!a.isEmpty())o.insert("matchExpressions",a);if(!l.isEmpty())o.insert("matchLabels",l);return o;
}
inline QJsonArray ownerReferences(const QLineEdit *name,const QLineEdit *kind,const QLineEdit *uid,const QLineEdit *api,const QCheckBox *controller,const QCheckBox *block) {
    QJsonObject ref;stringField(ref,"name",name);stringField(ref,"kind",kind);stringField(ref,"uid",uid);stringField(ref,"apiVersion",api);boolField(ref,"controller",controller);boolField(ref,"blockOwnerDeletion",block);
    if(ref.isEmpty())return {};
    require(ref.contains("name")&&ref.contains("kind")&&ref.contains("uid")&&ref.contains("apiVersion"),QStringLiteral("Owner reference requires name, kind, UID and apiVersion."));return QJsonArray{ref};
}
inline QJsonArray strings(const QList<QLineEdit*> &fields) { QJsonArray a; for(auto *e:fields) a.append(e->text()); return a; }
template<class Rows> QJsonObject pairs(const Rows &rows) {
    QJsonObject o; for(const auto &r:rows){const QString k=text(r.key);require(!k.isEmpty()&&!o.contains(k),QStringLiteral("Empty or duplicate metadata key: %1").arg(k));o.insert(k,r.value->text());}return o;
}
inline void nonEmpty(QJsonObject &o,const QString &k,const QJsonObject &v){if(!v.isEmpty())o.insert(k,v);}
inline void nonEmpty(QJsonObject &o,const QString &k,const QJsonArray &v){if(!v.isEmpty())o.insert(k,v);}
inline void nameCheck(const QString &name){require(name.size()<=253&&QRegularExpression(QStringLiteral("^[a-z0-9]([a-z0-9.-]*[a-z0-9])?$")).match(name).hasMatch(),QStringLiteral("Invalid Kubernetes resource name: %1").arg(name));}
}
