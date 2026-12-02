#pragma once
#include "resourceformbase.h"
namespace Ui { class PersistentVolumeConfig; }
class PersistentVolumeConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit PersistentVolumeConfig(QWidget *parent = nullptr);
    ~PersistentVolumeConfig() override;
private:
    Ui::PersistentVolumeConfig *ui;
};
