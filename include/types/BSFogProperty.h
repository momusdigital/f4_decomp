// BSFogProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColor.h"
#include "types/NiFogProperty.h"
#include "types/NiPlane.h"

class BSFogProperty : public NiFogProperty
{
public:
    virtual ~BSFogProperty();
    void SetDistance(float, float);
    void SetWaterDistance(float, float);

    float fStartDistance;   // 0x48
    float fEndDistance;   // 0x4c
    float fStartWaterDistance;   // 0x50
    float fEndWaterDistance;   // 0x54
    NiPlane kPlane;   // 0x58
    float fFalloff;   // 0x68
    float fHeight;   // 0x6c
    NiColor kWaterColor;   // 0x70
    float fPower;   // 0x7c
    float fClamp;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDepth(float);
    bool GetFog() const;
};   // 0x88
