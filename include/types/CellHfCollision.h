// CellHfCollision: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class bhkNPCollisionObject;
class bhkWorld;
class hkAabb;

class CellHfCollision : public NiRefObject
{
public:
    virtual ~CellHfCollision();
    void Kill();
    bool Add(bhkWorld *);
    void Remove();
    void CalcAabb(hkAabb &) const;

    BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> CollisionA;   // 0x10
};   // 0x28
