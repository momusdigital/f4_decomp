// FlameProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/Projectile.h"

class BGSLoadFormBuffer;
class NiAVObject;

class FlameProjectile : public Projectile
{
public:
    virtual ~FlameProjectile();
    void ResetExpirationTimer();
    static float FindFlameConeAngle(NiAVObject *);
    virtual void Process3D();
    virtual void UpdateImpl(float);
    virtual bool RunTargetPick();
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);

    float fExpirationTimer;   // 0x270
    float fConeAngle;   // 0x274
};   // 0x280
