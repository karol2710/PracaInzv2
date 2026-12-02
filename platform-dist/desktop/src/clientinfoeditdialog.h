#ifndef CLIENTINFOEDITDIALOG_H
#define CLIENTINFOEDITDIALOG_H
#include <QDialog>
#include <QJsonObject>
namespace Ui { class ClientInfoEditDialog; }
class ClientInfoEditDialog : public QDialog {
public:
    explicit ClientInfoEditDialog(const QJsonObject &info, QWidget *parent=nullptr);
    ~ClientInfoEditDialog() override;
    QJsonObject information() const;
private:
    Ui::ClientInfoEditDialog *ui;
    QString revision;
};
#endif
