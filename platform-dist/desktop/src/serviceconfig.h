#pragma once
#include "resourceformbase.h"
namespace Ui { class ServiceConfig; }
class ServiceConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit ServiceConfig(QWidget *parent = nullptr);
    ~ServiceConfig() override;
private:
    Ui::ServiceConfig *ui;
};
