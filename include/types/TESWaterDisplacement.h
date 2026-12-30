// TESWaterDisplacement: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class TESWaterForm;

class NiPoint3;
class TESWaterDisplacement : public NiRefObject
{
public:
    virtual ~TESWaterDisplacement();
    unsigned int SetStencilBit();

    __declspec(align(8)) uint8_t spWaterMaterial[0x8];   // BSTSmartPointer<BSWaterShaderMaterial,BSTSmartPointerIntrusiveRefCount>, 0x10
    TESWaterForm *pWaterType;   // 0x18
    float fHeight;   // 0x20
    unsigned int uiStencilBit;   // 0x24
    unsigned char ucFlags;   // 0x28
    NiPointer<NiAVObject> spDisplacementGeometry;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPosition(const NiPoint3 &);
};   // 0x38
