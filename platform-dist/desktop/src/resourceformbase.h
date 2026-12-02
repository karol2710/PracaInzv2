#pragma once

#include <QWidget>
#include <QJsonObject>
#include <QJsonValue>
#include <QStringList>
#include <QList>
#include <functional>

class QLineEdit;
class QCheckBox;
class QToolButton;
class QPushButton;
class QVBoxLayout;
class PodConfig;

// Common behavior only: each concrete resource owns its own Designer form.
class ResourceFormBase : public QWidget
{
    Q_OBJECT
public:
    explicit ResourceFormBase(const QString &kind, QWidget *parent = nullptr);
    ~ResourceFormBase() override = default;
    static bool isGlobal(const QString &kind);
    static bool hasPodTemplate(const QString &kind);
    static QStringList kinds();
    void setNamespace(const QString &ns);
    void setResourceName(const QString &name);
    virtual QJsonObject toJson() const;

protected:
    void setupForm(QLineEdit *name, QLineEdit *ns, QToolButton *heading, QWidget *body);
    void bindField(const QString &path, QWidget *control, const char *typeSchema,
                   QCheckBox *explicitEmpty = nullptr);
    void bindGatewayParent(QLineEdit *sectionName);
    void setupPod(QPushButton *add, QWidget *panel, QVBoxLayout *layout);

private:
    using Reader = std::function<QJsonValue()>;
    struct Field { QString path; Reader read; };
    QString m_kind, m_namespace;
    QList<Field> m_fields;
    QLineEdit *m_name = nullptr, *m_ns = nullptr;
    QToolButton *m_heading = nullptr;
    QWidget *m_body = nullptr;
    PodConfig *m_pod = nullptr;
    QWidget *m_podPanel = nullptr;
    QPushButton *m_addPod = nullptr;
    QVBoxLayout *m_podLayout = nullptr;
    void updateTitle();
    void addPod();
    Reader bindScalar(QWidget *control, const QJsonValue &schema, const QString &path,
                      QCheckBox *explicitEmpty = nullptr);
    Reader makeInput(QVBoxLayout *layout, const QString &title, const QJsonValue &schema,
                     const QString &path);
    Reader bindCollection(QPushButton *add, QVBoxLayout *rows, QCheckBox *empty,
                          const QJsonValue &schema, const QString &path);
};
