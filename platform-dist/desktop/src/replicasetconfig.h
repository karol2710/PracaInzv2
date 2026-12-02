#pragma once
#include "resourceformbase.h"
namespace Ui { class ReplicaSetConfig; }
class ReplicaSetConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit ReplicaSetConfig(QWidget *parent = nullptr);
    ~ReplicaSetConfig() override;
private:
    Ui::ReplicaSetConfig *ui;
};
