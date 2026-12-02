#include "clientinfoeditdialog.h"
#include "ui_clientinfoeditdialog.h"
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QLineEdit>
ClientInfoEditDialog::ClientInfoEditDialog(const QJsonObject &info,QWidget *parent)
    : QDialog(parent),ui(new Ui::ClientInfoEditDialog),revision(info.value("revision").toString()) {
    ui->setupUi(this);
    const auto physical=info.value("physicalAddress").toObject();
    const auto mailing=info.value("mailingAddress").toObject();
    ui->contact_clientName->setText(info.value("clientName").toString());
    ui->contact_businessNumber->setText(info.value("businessNumber").toString());
    ui->contact_emailAddress->setText(info.value("emailAddress").toString());
    ui->contact_phoneNumber1->setText(info.value("phoneNumber1").toString());
    ui->contact_phoneNumber2->setText(info.value("phoneNumber2").toString());
    ui->contact_phoneNumber3->setText(info.value("phoneNumber3").toString());
    ui->physical_country->setText(physical.value("country").toString());
    ui->physical_city->setText(physical.value("city").toString());
    ui->physical_street->setText(physical.value("street").toString());
    ui->physical_buildingNumber->setText(physical.value("buildingNumber").toString());
    ui->physical_apartmentNumber->setText(physical.value("apartmentNumber").toString());
    ui->physical_postalCode->setText(physical.value("postalCode").toString());
    ui->mailing_mailingName->setText(mailing.value("mailingName").toString());
    ui->mailing_country->setText(mailing.value("country").toString());
    ui->mailing_city->setText(mailing.value("city").toString());
    ui->mailing_street->setText(mailing.value("street").toString());
    ui->mailing_buildingNumber->setText(mailing.value("buildingNumber").toString());
    ui->mailing_apartmentNumber->setText(mailing.value("apartmentNumber").toString());
    ui->mailing_postalCode->setText(mailing.value("postalCode").toString());
    connect(ui->buttonBox,&QDialogButtonBox::rejected,this,&QDialog::reject);
    connect(ui->buttonBox,&QDialogButtonBox::accepted,this,[this](){
        if(ui->contact_clientName->text().trimmed().isEmpty()){
            QMessageBox::warning(this,tr("Client information"),tr("Client name is required."));return;
        }
        accept();
    });
}
ClientInfoEditDialog::~ClientInfoEditDialog(){delete ui;}
QJsonObject ClientInfoEditDialog::information() const {
    QJsonObject info, physical, mailing;
    info.insert("clientName",ui->contact_clientName->text());
    info.insert("businessNumber",ui->contact_businessNumber->text());
    info.insert("emailAddress",ui->contact_emailAddress->text());
    info.insert("phoneNumber1",ui->contact_phoneNumber1->text());
    info.insert("phoneNumber2",ui->contact_phoneNumber2->text());
    info.insert("phoneNumber3",ui->contact_phoneNumber3->text());
    physical.insert("country",ui->physical_country->text());
    physical.insert("city",ui->physical_city->text());
    physical.insert("street",ui->physical_street->text());
    physical.insert("buildingNumber",ui->physical_buildingNumber->text());
    physical.insert("apartmentNumber",ui->physical_apartmentNumber->text());
    physical.insert("postalCode",ui->physical_postalCode->text());
    mailing.insert("mailingName",ui->mailing_mailingName->text());
    mailing.insert("country",ui->mailing_country->text());
    mailing.insert("city",ui->mailing_city->text());
    mailing.insert("street",ui->mailing_street->text());
    mailing.insert("buildingNumber",ui->mailing_buildingNumber->text());
    mailing.insert("apartmentNumber",ui->mailing_apartmentNumber->text());
    mailing.insert("postalCode",ui->mailing_postalCode->text());
    info.insert("physicalAddress",physical);
    info.insert("mailingAddress",mailing);
    info.insert("revision",revision);
    return info;
}
