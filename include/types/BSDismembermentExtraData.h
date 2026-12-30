// BSDismembermentExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiPointer.h"

class NiRTTI;

class NiAVObject;
class BSDismembermentExtraData : public NiExtraData
{
public:
    virtual ~BSDismembermentExtraData();
    virtual const NiRTTI *GetRTTI() const;
    bool AnySeveredLimbObjectsForBodyPart(int);

    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> LimbObjectsA[16];   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddObjectForBodyPart(int, NiAVObject *);
    void ClearAndDetachAllObjectsForBodyPart(int);
};   // 0x198
