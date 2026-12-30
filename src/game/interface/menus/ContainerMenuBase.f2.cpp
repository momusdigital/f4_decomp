// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x140b0aa80  game/interface/menus/ContainerMenuBase.cpp:823
// src: PC_PDB_2019 0x140b0aa80
extern const float fContainerMenu_ThumbstickAxisMin_uValue_str; // thumbstick dead zone (0.35)
extern const float fContainerMenu_MaxZoomDistance_uValue_str; // maximum zoom (40.0)
extern const float fContainerMenu_ThumbstickToZoomSpeed_uValue_str; // zoom speed (35.0)
extern const float fContainerMenu_MinZoomDistance_uValue_str; // minimum zoom (-40.0)
extern float nsContainerMenuBase_CurrentZoom;       // current zoom
extern float nsContainerMenuBase_FrameTimeDelta;       // frame time

class IDEvent
{
public:
    char pad00[0x24];
    int iHandled;          // +0x24
    char pad28[0x8];
    unsigned int uiIDCode; // +0x30
    unsigned int pad34;
};

class ThumbstickEvent : public IDEvent
{
public:
    float fXValue;         // +0x38
    float fYValue;         // +0x3c
};

class Inventory3DManager
{
public:
    bool GetModelAvailable() const;
    void Zoom(float afDelta);
};

class ContainerMenuBase
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    char pad008[0x290 - 0x8];
    Inventory3DManager kInventory3D; // +0x290
};

void ContainerMenuBase::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->uiIDCode == 0xc && kInventory3D.GetModelAvailable())
    {
        float fY = apEvent->fYValue;
        if (fabsf(fY) > fContainerMenu_ThumbstickAxisMin_uValue_str)
        {
            float fZoom = nsContainerMenuBase_CurrentZoom - nsContainerMenuBase_FrameTimeDelta * fY * fContainerMenu_ThumbstickToZoomSpeed_uValue_str;
            if (fZoom > fContainerMenu_MaxZoomDistance_uValue_str)
                fZoom = fContainerMenu_MaxZoomDistance_uValue_str;
            else if (fZoom < fContainerMenu_MinZoomDistance_uValue_str)
                fZoom = fContainerMenu_MinZoomDistance_uValue_str;
            float fDelta = fZoom - nsContainerMenuBase_CurrentZoom;
            if (fabsf(fDelta) > 0.0f)
            {
                nsContainerMenuBase_CurrentZoom = fZoom;
                kInventory3D.Zoom(fDelta);
            }
            const_cast<ThumbstickEvent*>(apEvent)->iHandled = 2;
        }
    }
}
