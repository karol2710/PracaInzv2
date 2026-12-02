#pragma once
#include "resourceformbase.h"
namespace Ui { class GRPCRouteConfig; }
class GRPCRouteConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit GRPCRouteConfig(QWidget *parent = nullptr);
    ~GRPCRouteConfig() override;
private:
    Ui::GRPCRouteConfig *ui;
};
