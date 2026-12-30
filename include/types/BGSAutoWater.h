// BGSAutoWater: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class BSMultiBoundAABB;
class BSTriShape;
class NiAVObject;
class TESObjectCELL;

class BGSAutoWater : public BSTSingletonSDM<BGSAutoWater,BSTSingletonSDMOpStaticBuffer>
{
public:
    void GeneratePlaceableWaterForCell(TESObjectCELL *);
    static BSTriShape *CreateQuad(float, float, unsigned int, bool, bool);
    NiAVObject *CloneWaterRipples();
    void GenerateMultibounds(TESObjectCELL *);
    void GeneratePlaceableWater(TESObjectCELL *, NiAVObject *);

    BSTArray<NiPointer<BSMultiBoundAABB>,BSTArrayHeapAllocator> MultiBoundsA;   // 0x8
    NiPointer<NiAVObject> spDefaultCellWaterObject;   // 0x20
    NiPointer<NiAVObject> spDefaultCellWaterRipplesObject;   // 0x28
};   // 0x30
