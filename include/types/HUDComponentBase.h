// HUDComponentBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/HUDModes.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/CountdownTimer.h"

class HUDDataBase;
class HUDModeType;

class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    // src: PC_PDB_2019
    enum FADE_STATE
    {
        FS_IN,
        FS_OUT,
        FS_FADING_IN,
        FS_FADING_OUT,
    };

    virtual ~HUDComponentBase();
    virtual bool ProcessHUDMessage(const HUDDataBase &);
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode(const BSTArray<HUDModeType,BSTArrayHeapAllocator> &);
    virtual void SetColor();
    virtual bool CanBeVisible() const;
    virtual bool IsValidHUDMode() const;
    void EnableWidgetDisplay();
    void DisableWidgetDisplay();
    void EnableWidgetDisplayMS(unsigned int);
    void SetWidgetDisplayEnabled(bool);
    bool IsWidgetDisplayEnabled() const;
    void SetDisplayWarningColor(bool);

    CountdownTimer FadeOutTimer;   // 0xb0
    HUDModes ValidHUDModes;   // 0xc8
    float fFadePerSecond;   // 0xe8
    int eFadeState;   // 0xec
    bool bFlashElementsRegistered;   // 0xf0
    bool bWidgetDisplayEnabled;   // 0xf1
    bool DisplayWarningColor;   // 0xf2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void OnRegisterFlashElements();
};   // 0xf8
