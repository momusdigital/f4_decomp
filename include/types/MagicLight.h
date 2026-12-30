// MagicLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/REFR_LIGHT.h"

class NiAVObject;
class NiNode;
class TESObjectLIGH;

class TESObjectREFR;
class MagicLight
{
public:
    void Update(float);
    void Init(unsigned int, NiAVObject *);

    NiPointer<NiNode> pParent;   // 0x0
    TESObjectLIGH *pLightObject;   // 0x8
    REFR_LIGHT LightData;   // 0x10
    float fFadeTimer;   // 0x28
    float fFadeTargetTime;   // 0x2c
    bool bFadeIn;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Transfer(NiAVObject *);
    void Transfer(TESObjectREFR *);
};   // 0x38
