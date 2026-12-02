#pragma once
#include "resourceformbase.h"
#include "jobconfig.h"
#include "cronjobconfig.h"
#include "replicasetconfig.h"
#include "statefulsetconfig.h"
#include "configmapconfig.h"
#include "grpcrouteconfig.h"
#include "httprouteconfig.h"
#include "limitrangeconfig.h"
#include "persistentvolumeconfig.h"
#include "persistentvolumeclaimconfig.h"
#include "runtimeclassconfig.h"
#include "secretconfig.h"
#include "serviceconfig.h"
#include "volumeattributesclassconfig.h"
#include "verticalpodautoscalerconfig.h"
#include "horizontalpodautoscalerconfig.h"
inline ResourceFormBase *createResourceForm(const QString &kind, const QString &name, const QString &ns, QWidget *parent)
{
    ResourceFormBase *form = nullptr;
    if (kind == "Job") form = new JobConfig(parent);
    else if (kind == "CronJob") form = new CronJobConfig(parent);
    else if (kind == "ReplicaSet") form = new ReplicaSetConfig(parent);
    else if (kind == "StatefulSet") form = new StatefulSetConfig(parent);
    else if (kind == "ConfigMap") form = new ConfigMapConfig(parent);
    else if (kind == "GRPCRoute") form = new GRPCRouteConfig(parent);
    else if (kind == "HTTPRoute") form = new HTTPRouteConfig(parent);
    else if (kind == "LimitRange") form = new LimitRangeConfig(parent);
    else if (kind == "PersistentVolume") form = new PersistentVolumeConfig(parent);
    else if (kind == "PersistentVolumeClaim") form = new PersistentVolumeClaimConfig(parent);
    else if (kind == "RuntimeClass") form = new RuntimeClassConfig(parent);
    else if (kind == "Secret") form = new SecretConfig(parent);
    else if (kind == "Service") form = new ServiceConfig(parent);
    else if (kind == "VolumeAttributesClass") form = new VolumeAttributesClassConfig(parent);
    else if (kind == "VerticalPodAutoscaler") form = new VerticalPodAutoscalerConfig(parent);
    else if (kind == "HorizontalPodAutoscaler") form = new HorizontalPodAutoscalerConfig(parent);
    if (form) { form->setResourceName(name); form->setNamespace(ns); }
    return form;
}
