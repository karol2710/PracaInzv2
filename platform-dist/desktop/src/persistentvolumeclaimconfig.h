#pragma once
#include "resourceformbase.h"
namespace Ui { class PersistentVolumeClaimConfig; }
class PersistentVolumeClaimConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit PersistentVolumeClaimConfig(QWidget *parent = nullptr);
    ~PersistentVolumeClaimConfig() override;
private:
    Ui::PersistentVolumeClaimConfig *ui;
};
