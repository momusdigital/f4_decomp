// BaseLoadedInventoryModel: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint2.h"
#include "NiPointer.h"

class TESBoundObject;

struct BaseLoadedInventoryModel
{
public:
    void Update();

    __declspec(align(8)) uint8_t spItemBase[0x8];   // BSTSmartPointer<TESForm,BGSCreatedObjectManager::BSTCreatedObjectSmartPointerPolicy>, 0x0
    TESBoundObject *pModelObj;   // 0x8
    NiPointer<NiAVObject> spModel;   // 0x10
    NiPoint2 PanMinima;   // 0x18
    NiPoint2 PanMaxima;   // 0x20
    float fInitialDistance;   // 0x28
    float fBoundRadius;   // 0x2c
    float HorizontalBound;   // 0x30
    float VerticalBound;   // 0x34
    float VerticalBoundOffset;   // 0x38
};   // 0x40
