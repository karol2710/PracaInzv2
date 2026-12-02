#pragma once
#include "resourceformbase.h"
namespace Ui { class JobConfig; }
class JobConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit JobConfig(QWidget *parent = nullptr);
    ~JobConfig() override;
private:
    Ui::JobConfig *ui;
};
