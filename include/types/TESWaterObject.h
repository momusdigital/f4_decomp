// TESWaterObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/NiPlane.h"

class BSMultiBoundAABB;
class TESWaterDisplacement;
class TESWaterForm;
class TESWaterNormals;
class TESWaterReflections;

class NiPoint3;
class TESWaterObject : public NiRefObject
{
public:
    virtual ~TESWaterObject();

    NiPlane kWaterPlane;   // 0x10
    NiPointer<NiAVObject> spWaterObject;   // 0x20
    NiPointer<NiAVObject> spWaterRipplesObject;   // 0x28
    TESWaterForm *pWaterType;   // 0x30
    NiPointer<TESWaterReflections> spWaterReflections;   // 0x38
    NiPointer<TESWaterNormals> spWaterNormals;   // 0x40
    NiPointer<TESWaterDisplacement> spWaterDisplacement;   // 0x48
    BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator> MultiBoundShapeA;   // 0x50
    unsigned char ucFlags;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetPosition(const NiPoint3 &);
};   // 0x70
