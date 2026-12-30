// FOCollisionListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

class TESObjectREFR;
class bhkNPCollisionObject;
struct hknpEvent;
struct hknpEventHandlerInput;

class NiPoint3A;
struct hknpContactImpulseEvent;
class FOCollisionListener : public BSTSingletonSDM<FOCollisionListener,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~FOCollisionListener();
    void OnContactImpulseEvent(const hknpEventHandlerInput &, const hknpEvent &);
    void DealObjectDamage();
    void StoreObjectDamage(float, bhkNPCollisionObject *, bhkNPCollisionObject *, TESObjectREFR *, TESObjectREFR *);
    void StoreObjectDamageHelper(float, bhkNPCollisionObject *, bhkNPCollisionObject *, TESObjectREFR *, TESObjectREFR *);

    __declspec(align(8)) uint8_t DamageImpactA[0x18];   // BSTArray<FOCollisionListener::ObjectDamageImpactData,BSTArrayHeapAllocator>, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearDamageImpacts();
    void ReportProjectileImpact(TESObjectREFR *, const hknpContactImpulseEvent &, const NiPoint3A &, const NiPoint3A &);
};   // 0x28
