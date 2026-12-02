#pragma once
#include "resourceformbase.h"
namespace Ui { class RuntimeClassConfig; }
class RuntimeClassConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit RuntimeClassConfig(QWidget *parent = nullptr);
    ~RuntimeClassConfig() override;
private:
    Ui::RuntimeClassConfig *ui;
};
