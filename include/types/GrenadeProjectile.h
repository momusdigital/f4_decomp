// GrenadeProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/Projectile.h"

class Actor;
class BGSDecalGroup;
class NiPoint3A;
struct hknpContactImpulseEvent;

class GrenadeProjectile : public Projectile
{
public:
    virtual ~GrenadeProjectile();
    virtual void InitHavok();
    virtual void UpdateImpl(float);
    virtual void OnKill();
    void ReportCollision(Actor *, const NiPoint3A &, const NiPoint3A &);
    void ReportCollision(const hknpContactImpulseEvent &, const NiPoint3A &, const NiPoint3A &);
    bool ProcessBounce();
    virtual bool IsMine() const;
    virtual unsigned int GetCollisionGroup() const;
    virtual void AddInitialVelocity();
    virtual void OnEnterTrigger();
    void Track();
    virtual void Handle3DLoaded();
    void SetVelocityDamping(float, float);

    BGSDecalGroup *pDecalGroup;   // 0x270
    bool bCollisionGroupReset;   // 0x278

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void HitBackToShooter();
    void KillDecalGroup();
};   // 0x280
