// CombatSuppressiveFireRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatEventT.h"

class Actor;
class CombatController;
class CombatSuppressiveFireBehavior;
class NiPoint3;

class CombatSuppressiveFireRequest : public CombatEventT<CombatSuppressiveFireRequest>
{
public:
    float CalculateSuppressorScore(Actor *, const NiPoint3 &) const;
    void AddSuppressor(float, CombatController *);
    const NiPointer<CombatSuppressiveFireBehavior> &CreateSuppressiveFireBehavior(Actor *);
    bool QFlag(int) const;

    __declspec(align(8)) uint8_t SuppressorArray[0x18];   // BSTArray<BSTTuple<float,CombatController *>,BSTArrayHeapAllocator>, 0x0
    Actor *pActor;   // 0x18
    NiPoint3 ActorLocation;   // 0x20
    NiPoint3 ThreatLocation;   // 0x2c
    float fActorThreatAngle;   // 0x38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;   // 0x40
    int eType;   // 0x48
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x4c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &QThreatLocation() const;
    const NiPointer<CombatSuppressiveFireBehavior> &QSuppressiveFireBehavior() const;
};   // 0x50
