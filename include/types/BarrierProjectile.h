// BarrierProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/Projectile.h"

class NiAVObject;

class BarrierProjectile : public Projectile
{
public:
    virtual ~BarrierProjectile();
    virtual NiAVObject *Load3D(bool);
    virtual void InitHavok();
    virtual bool ProcessImpacts();
    void OnLeaveBarrier(unsigned int);

    float fWidth;   // 0x270
    __declspec(align(8)) uint8_t CollisionDataA[0x18];   // BSTArray<BarrierProjectile::CollisionData,BSTArrayHeapAllocator>, 0x278
};   // 0x290
