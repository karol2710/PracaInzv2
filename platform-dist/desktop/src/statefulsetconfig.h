#pragma once
#include "resourceformbase.h"
namespace Ui { class StatefulSetConfig; }
class StatefulSetConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit StatefulSetConfig(QWidget *parent = nullptr);
    ~StatefulSetConfig() override;
private:
    Ui::StatefulSetConfig *ui;
};
