#pragma once
#include "resourceformbase.h"
namespace Ui { class VerticalPodAutoscalerConfig; }
class VerticalPodAutoscalerConfig : public ResourceFormBase
{
    Q_OBJECT
public:
    explicit VerticalPodAutoscalerConfig(QWidget *parent = nullptr);
    ~VerticalPodAutoscalerConfig() override;
private:
    Ui::VerticalPodAutoscalerConfig *ui;
};
