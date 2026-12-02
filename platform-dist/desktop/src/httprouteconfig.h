#pragma once
#include "resourceformbase.h"
namespace Ui { class HTTPRouteConfig; }
class HTTPRouteConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit HTTPRouteConfig(QWidget *parent = nullptr);
    ~HTTPRouteConfig() override;
private:
    Ui::HTTPRouteConfig *ui;
};
