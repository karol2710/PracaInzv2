#pragma once
#include "resourceformbase.h"
namespace Ui { class LimitRangeConfig; }
class LimitRangeConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit LimitRangeConfig(QWidget *parent = nullptr);
    ~LimitRangeConfig() override;
private:
    Ui::LimitRangeConfig *ui;
};
