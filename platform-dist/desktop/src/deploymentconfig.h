#ifndef DEPLOYMENTCONFIG_H
#define DEPLOYMENTCONFIG_H

#include <QWidget>
#include <QJsonObject>
#include <QLineEdit>
#include <QBoxLayout>
#include <QComboBox>
#include <QMap>


class PodConfig;

namespace Ui {
class deploymentconfig;
}

class deploymentconfig : public QWidget
{
    Q_OBJECT

public:
    explicit deploymentconfig(QWidget *parent = nullptr);
    ~deploymentconfig();
    void setNamespace(const QString &namespaceName);
    QJsonObject toJson() const;
    void setResourceName(const QString &name);
    PodConfig *podTemplate() const { return m_podTemplate; }

private slots:
    void on_BaddAnnotation_clicked();

    void on_Baddlabel_clicked();

    void on_hidePod_clicked();

    void on_BaddMatchExp_clicked();

    void on_BaddMatchLab_clicked();

    void on_BaddPod_clicked();

    void on_metaName_editingFinished();

private:
    Ui::deploymentconfig *ui;
    struct resourceRow
    {
        QLineEdit *key;
        QLineEdit *value;
    };
    struct resourceRowSingle
    {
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

    QList<ExpressionRow*> m_selectorExpressions;
    QList<LabelRow*> m_selectorLabels;
    PodConfig *m_podTemplate = nullptr;
    QWidget *m_templatePanel = nullptr;
    void updatePodTemplateContext();
    QList<resourceRow> resourceRows;
    QList<resourceRow> resourceRowsLab;
    void addMatchExpression(QVBoxLayout *layout, QList<ExpressionRow*> *expressions);
    void addMatchLabel(QVBoxLayout *layout, QList<LabelRow*> *labels);
    void addExpressionValue(ExpressionRow *expression);
};

#endif // DEPLOYMENTCONFIG_H
