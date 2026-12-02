#pragma once
#include "resourceformbase.h"
namespace Ui { class SecretConfig; }
class SecretConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit SecretConfig(QWidget *parent = nullptr);
    ~SecretConfig() override;
private:
    Ui::SecretConfig *ui;
};
