// TESWaterNormals: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class TESWaterForm;

class TESWaterNormals : public NiRefObject
{
public:
    virtual ~TESWaterNormals();
    void Update();

    unsigned char ucFlags;   // 0x10
    TESWaterForm *pWaterType;   // 0x18
    float fNoiseScale;   // 0x20
    __declspec(align(8)) uint8_t spWaterMaterial[0x8];   // BSTSmartPointer<BSWaterShaderMaterial,BSTSmartPointerIntrusiveRefCount>, 0x28
    __declspec(align(8)) uint8_t hNormalMap01[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x30
    __declspec(align(8)) uint8_t hNormalMap02[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x38
    __declspec(align(8)) uint8_t hNormalMap03[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x40
};   // 0x48
