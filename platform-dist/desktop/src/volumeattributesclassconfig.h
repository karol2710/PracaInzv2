#pragma once
#include "resourceformbase.h"
namespace Ui { class VolumeAttributesClassConfig; }
class VolumeAttributesClassConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit VolumeAttributesClassConfig(QWidget *parent = nullptr);
    ~VolumeAttributesClassConfig() override;
private:
    Ui::VolumeAttributesClassConfig *ui;
};
