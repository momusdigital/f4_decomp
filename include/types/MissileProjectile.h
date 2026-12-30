// MissileProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/Projectile.h"

class BGSLoadFormBuffer;
class bhkNPCollisionObject;

class MissileProjectile : public Projectile
{
public:
    virtual ~MissileProjectile();
    virtual bool ShouldReorient() const;
    virtual void UpdateImpl(float);
    virtual bool ProcessImpacts();
    virtual void InitHavok();
    virtual void Handle3DLoaded();
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    void MakeClutter(bhkNPCollisionObject *);
    void Initialize3D();
    bool ProcessBounce();
    void ProcessImpale();
    void ProcessStick();

    NiMatrix3 DismemberedLimbRotation;   // 0x270
    NiPoint3 DismemberedLimbOffset;   // 0x2a0
    NiPointer<bhkNPCollisionObject> spModelCollision;   // 0x2b0
    int eImpactResult;   // 0x2b8
    bool bWaitingToInitialize3D;   // 0x2bc
    bool bDeferProcessImpale;   // 0x2bd
};   // 0x2c0
