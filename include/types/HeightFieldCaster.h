// HeightFieldCaster: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectCELL;
struct hknpBSMaterialProperties;

class HeightFieldCaster
{
public:
    __declspec(align(8)) uint8_t WarnedRef[0x20];   // BSTScrapSet<TESObjectREFR *>, 0x0
    TESObjectCELL *pCell;   // 0x20
    TESObjectCELL *pSkyCell;   // 0x28
    hknpBSMaterialProperties *pMaterialProperties;   // 0x30
    __declspec(align(8)) uint8_t spShape[0x8];   // hkRefPtr<hknpSphereShape>, 0x38
    float fCastLen;   // 0x40
    float fRadius;   // 0x44
    float fMaxHeight;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QCastLen() const;
};   // 0x50
