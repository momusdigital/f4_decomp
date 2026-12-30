// HUDCompassMarkerBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGFxShaderFXTarget.h"

class HUDCompassMarkerBase : public BSGFxShaderFXTarget
{
public:
    virtual ~HUDCompassMarkerBase();
    virtual bool CanBeVisible() const;
    virtual float QHeading() const;
    virtual bool CanStickToSides() const;
    virtual bool IsDirectionMarker() const;
    void UpdateCompassMarkerDisplay(float, float, float);

    bool bShowHUDWarningColor;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetCompassMarkerColor();
};   // 0xb8
