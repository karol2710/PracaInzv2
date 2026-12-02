#pragma once
#include <QDialog>
#include <QJsonObject>
#include <QJsonValue>
class QTreeWidgetItem;
namespace Ui { class ResourceEditDialog; }
class ResourceEditDialog : public QDialog {
    Q_OBJECT
public:
    explicit ResourceEditDialog(const QJsonObject &object, QWidget *parent=nullptr);
    ~ResourceEditDialog() override;
    QJsonObject manifest() const { return m_result; }
private:
    Ui::ResourceEditDialog *ui;
    QJsonObject m_original, m_result;
    QTreeWidgetItem *m_root=nullptr;
    bool m_secret=false;
    QTreeWidgetItem *appendNode(QTreeWidgetItem *parent,const QString &key,const QJsonValue &value);
    void populate(QTreeWidgetItem *item,const QJsonValue &value);
    void refreshSelection();
    void refreshIndices(QTreeWidgetItem *item);
    bool protectedNode(QTreeWidgetItem *item) const;
    QJsonValue readNode(QTreeWidgetItem *item) const;
    QJsonValue inputValue() const;
    void setValue();
    void addChild();
    void removeField();
    void preview(bool save);
};
