#pragma once
#include "resourceformbase.h"
namespace Ui { class CronJobConfig; }
class CronJobConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit CronJobConfig(QWidget *parent = nullptr);
    ~CronJobConfig() override;
private:
    Ui::CronJobConfig *ui;
};
