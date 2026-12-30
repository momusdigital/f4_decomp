// bhkNPCollisionProxyObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "types/bhkNPCollisionObjectBase.h"

class NiUpdateData;
class bhkNPCollisionObject;

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase
{
public:
    virtual ~bhkNPCollisionProxyObject();
    virtual void UpdateWorldData(NiUpdateData &);
    virtual void LockMotionImpl();

    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 0x20
    NiTransform OffsetTransf;   // 0x30
};   // 0x70
