// Functions of game/interface/hud/HUDMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a4e680  game/interface/hud/HUDMeterBase.cpp:116
// src: reasoned name unknown; kept as the placeholder.
// A HUD meter's percent update: recompute it and, when it changed (or when forced), push it to the movie clip
// and show the widget for its display time.

struct DisplayObject
{
    void BSGFxObject_SetMemberFloat(const char* member, float value);
};

class HUDMeter
{
public:
    virtual void v00();
    virtual void AppendShaderFXInfos();
    virtual void ProcessHUDMessage();
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode();
    virtual void SetColor();
    virtual void CanBeVisible();
    virtual void IsValidHUDMode();
    virtual void SetPercent();
    virtual void SetForceVisible();
    virtual float CalculatePercent();

    void HUDComponentBase_EnableWidgetDisplayMS(uint32_t displayTime);
    void HUDMeter_SetPercent(bool force);

    uint8_t unk008[0x1b0 - 0x08];
    DisplayObject clip;
    uint8_t unk1b1[0x320 - 0x1b1];
    float fOldPercent;
    uint32_t uiDisplayTime;
};

void HUDMeter::HUDMeter_SetPercent(bool abForce)
{
    float percent = CalculatePercent();
    if (percent != fOldPercent || abForce)
    {
        fOldPercent = percent;
        clip.BSGFxObject_SetMemberFloat("Percent", percent / 100.0f);
        HUDComponentBase_EnableWidgetDisplayMS(uiDisplayTime);
    }
}
