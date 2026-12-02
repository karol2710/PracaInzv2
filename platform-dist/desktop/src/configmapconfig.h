#pragma once
#include "resourceformbase.h"
namespace Ui { class ConfigMapConfig; }
class ConfigMapConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit ConfigMapConfig(QWidget *parent = nullptr);
    ~ConfigMapConfig() override;
private:
    Ui::ConfigMapConfig *ui;
};
