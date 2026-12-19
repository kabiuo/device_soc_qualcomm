/*
 * Copyright (c) 2026 OpenHarmony Lenovo wt86528 port
 * Licensed under the Apache License, Version 2.0 (the "License");
 *
 * Minimal OpenMAX IL core stub for msm8916.
 *
 * The generic OpenHarmony codec HDI service dlopens libOMX_Core.z.so and
 * expects the standard OMX core entry points.  MSM8916 has no OMX component
 * package in this port yet, so this stub reports no available components
 * instead of failing to load the codec service.
 */

#include <OMX_Core.h>

extern "C" {
OMX_ERRORTYPE OMX_Init(void)
{
    return OMX_ErrorNone;
}

OMX_ERRORTYPE OMX_Deinit(void)
{
    return OMX_ErrorNone;
}

OMX_ERRORTYPE OMX_GetHandle(OMX_HANDLETYPE *pHandle, OMX_STRING cComponentName,
    OMX_PTR pAppData, OMX_CALLBACKTYPE *pCallBacks)
{
    if (pHandle == nullptr) {
        return OMX_ErrorBadParameter;
    }
    *pHandle = nullptr;
    (void)cComponentName;
    (void)pAppData;
    (void)pCallBacks;
    return OMX_ErrorInvalidComponent;
}

OMX_ERRORTYPE OMX_FreeHandle(OMX_HANDLETYPE hComponent)
{
    (void)hComponent;
    return OMX_ErrorNone;
}

OMX_ERRORTYPE OMX_ComponentNameEnum(OMX_STRING cComponentName, OMX_U32 nNameLength, OMX_U32 nIndex)
{
    (void)cComponentName;
    (void)nNameLength;
    (void)nIndex;
    return OMX_ErrorNoMore;
}

OMX_ERRORTYPE OMX_GetRolesOfComponent(OMX_STRING compName, OMX_U32 *pNumRoles, OMX_U8 **roles)
{
    (void)roles;
    if (compName == nullptr || pNumRoles == nullptr) {
        return OMX_ErrorBadParameter;
    }
    *pNumRoles = 0;
    return OMX_ErrorInvalidComponent;
}

OMX_ERRORTYPE OMX_GetComponentsOfRole(OMX_STRING role, OMX_U32 *pNumComps, OMX_U8 **compNames)
{
    (void)role;
    (void)compNames;
    if (pNumComps == nullptr) {
        return OMX_ErrorBadParameter;
    }
    *pNumComps = 0;
    return OMX_ErrorNone;
}

int32_t QueryIfDecoderSupportThisXPS(const char *mime, uint8_t *xps, uint32_t len, bool *isSupport)
{
    (void)mime;
    (void)xps;
    (void)len;
    if (isSupport != nullptr) {
        *isSupport = false;
    }
    return 0;
}
}
