// ConeProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "hknpCollisionTypes.h"
#include "types/Projectile.h"

class BGSSaveFormBuffer;
class NiPoint3;
class TESObjectREFR;
class bhkPickData;
class bhkWorld;
class hknpAllHitsCollector;
class hknpShape;

class ConeProjectile : public Projectile
{
public:
    // src: PC_PDB_2019
    enum ImpactResult
    {
        IR_NONE,
        IR_DESTROY,
    };

    virtual ~ConeProjectile();
    virtual void UpdateImpl(float);
    virtual bool ProcessImpacts();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual hknpShape *GetCollisionShape();
    virtual bool HandleHits(const hknpAllHitsCollector &, const NiPoint3 &, const NiPoint3 &);
    virtual void Handle3DLoaded();
    bool CheckLOS(TESObjectREFR *, bhkWorld *, const NiPoint3 &);
    bool DoPick(TESObjectREFR *, bhkWorld *, bhkPickData &);
    void CheckEnvironment(float);

    int eImpactResult;   // 0x270
    float fEnvironmentTimer;   // 0x274
    float fConeAngleTangent;   // 0x278
    float fInitialCollisionSphereRadius;   // 0x27c
    NiPoint3 Origin;   // 0x280
    __declspec(align(8)) uint8_t spCollisionShape[0x8];   // hkRefPtr<hknpSphereShape>, 0x290
    BSTArray<hknpBodyId,BSTArrayHeapAllocator> Collisions;   // 0x298

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitializeCollisionRadiusData();
};   // 0x2b0
