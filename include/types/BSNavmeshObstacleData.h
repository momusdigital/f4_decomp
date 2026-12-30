// BSNavmeshObstacleData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/hkQuaternionf.h"

class BSDynamicTriShape;
class BSNavmeshInfo;
class BSNavmeshObstacleCoverData;
class bhkNPCollisionObject;

class BSNavmeshObstacleData : public NiRefObject
{
public:
    virtual ~BSNavmeshObstacleData();
    bool CheckMoved() const;

    NiPointer<bhkNPCollisionObject> pColObj;   // 0x10
    NiPointer<BSNavmeshObstacleCoverData> spCoverData;   // 0x18
    NiPoint3A Center;   // 0x20
    hkQuaternionf hkRot;   // 0x30
    NiMatrix3 OriginalOrientation;   // 0x40
    NiMatrix3 Orientation;   // 0x70
    NiPoint3A OriginalMin;   // 0xa0
    NiPoint3A OriginalMax;   // 0xb0
    NiPoint3A BoxMin;   // 0xc0
    NiPoint3A BoxMax;   // 0xd0
    NiPoint3A aabbMin;   // 0xe0
    NiPoint3A aabbMax;   // 0xf0
    NiPoint3A Rotation;   // 0x100
    unsigned __int64 iLastUpdateTime;   // 0x110
    unsigned int SourceFormID;   // 0x118
    float SourceScale;   // 0x11c
    bool bActive;   // 0x120
    bool bExterior;   // 0x121
    bool bExternallyControlled;   // 0x122
    BSTArray<BSNavmeshInfo *,BSTArrayHeapAllocator> Navmeshes;   // 0x128
    NiPointer<BSDynamicTriShape> sp3DNode;   // 0x140
};   // 0x150
