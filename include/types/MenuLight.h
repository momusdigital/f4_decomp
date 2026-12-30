// MenuLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/NiColor.h"

class BSLight;
class NiNode;

class MenuLight
{
public:
    void ClearLights();
    void AttachLightsToNode(NiNode *);
    void DeleteChildren();

    NiColor Color;   // 0x0
    NiPoint3 Location;   // 0xc
    float fRadius;   // 0x18
    float fDimmerValue;   // 0x1c
    NiPointer<BSLight> spLight;   // 0x20
    MenuLight *pNext;   // 0x28
    NiNode *pNode;   // 0x30
    bool bAttachedToNode;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetLast(MenuLight *);
};   // 0x40
