#pragma once
#include "resourceformbase.h"
namespace Ui { class HorizontalPodAutoscalerConfig; }
class HorizontalPodAutoscalerConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit HorizontalPodAutoscalerConfig(QWidget *parent = nullptr);
    ~HorizontalPodAutoscalerConfig() override;
private:
    Ui::HorizontalPodAutoscalerConfig *ui;
};
