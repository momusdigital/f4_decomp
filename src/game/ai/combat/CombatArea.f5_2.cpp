// Functions of game/ai/combat/CombatArea in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "NiPointer.h"
#include <math.h>
#include <string.h>
#include "types/CombatGroup.h"
#include "TESForm.h"

// @f4 0x140ffc1a0  game/ai/combat/CombatArea.cpp:389
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// GetSmartPointer reads the handle by reference and assigns the owning actor pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(static_cast<BSHandleRefObject *>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else {
        out = 0;
    }
    return out != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(const NiPointer<Actor> &cached, ActorHandle fallback) : direct(cached) {
        handle.iBits = (cached ? BSUntypedPointerHandle_21_5_hNull : fallback).iBits;
    }
};

struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held;
        } else {
            actor = source.direct;
        }
    }
};
class CombatController {
public:
    char controllerState[0x40];
    CombatGroup *pCombatGroup;
    char combatState[0x68 - 0x48];
    ActorHandle hAttacker, hTarget;
    char behaviorState[0x108];
    NiPointer<Actor> spCachedAttacker, spCachedTarget;
    bool IsFleeing() const;
};
class CombatUtilities {
public:
    struct CheckDistanceProxy {
        float fDistanceSquared, fOffsetDistance;
        CheckDistanceProxy(float distance, float extent) : fDistanceSquared(distance), fOffsetDistance(extent) {}
        bool operator<(float range) const {
            range += fOffsetDistance;
            return fDistanceSquared < range * range;
        }
    };
    static CheckDistanceProxy CheckRange(const TESObjectREFR *attacker, const TESObjectREFR *target) {
        return CheckDistanceProxy(CalculateDistanceSquared(attacker, target),
                                  GetAttackerTargetExtents(attacker, target));
    }

    static float GetAttackerTargetExtents(const TESObjectREFR *apAttacker, const TESObjectREFR *apTarget);
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
};
// Interpolate shares the five-float entry point with MapRangeClamped.
float MapRangeClamped(float value, float inputMin, float inputMax, float outputMin, float outputMax);
// These direct calls take the actor or reference first. The shared classes omit the members.
extern float Actor_CalculateViewDelta(const Actor *self, const NiPoint3 &arPoint); // CalculateViewDelta
extern TESForm *TESObjectREFR_GetSpace(const TESObjectREFR *self);               // GetSpace
// The process level is compared with zero as a 32-bit enumeration.
extern int Actor_GetProcessLevel(const Actor *self);                            // GetProcessLevel
extern const float fCombatAreaStandardAttackedUpdateTime_uValue_str;
extern const float fCombatAreaStandardCheckViewConeDistanceMax_uValue_str;
extern const float fCombatAreaStandardCheckViewConeDistanceMin_uValue_str;
extern const float fCombatAreaStandardAttackedTime_uValue_str;
extern const float fCombatAreaStandardAttackedBufferDistance_uValue_str;
extern const float fCombatAreaStandardBufferDistance_uValue_str;
extern const float fCombatAreaStandardMinimumRadius_uValue_str;
extern const float fCombatAreaStandardFlyingRadiusMult_uValue_str;
extern const float real_3f800000;
extern const float fCombatAreaStandardUpdateTime_uValue_str;
extern float DEG_30_CombatArea;
extern float AITimer_fTimer;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
namespace CombatMathUtilities {
struct DebugSphere {
    unsigned short flags;
    unsigned char type, reserved;
    NiPoint3 center;
    float radius;
};
class GenericShape {
public:
    unsigned short flags;
    unsigned char group, mode;
    NiPoint3 center;
    float radius;
    unsigned char shapeData[0x8c];
    GenericShape(const DebugSphere &sphere) { memcpy_s(this, sizeof(*this), &sphere, sizeof(sphere)); }
};
} // namespace CombatMathUtilities
using CombatMathUtilities::DebugSphere;
using CombatMathUtilities::GenericShape;
class CombatAreaShape {
public:
    virtual ~CombatAreaShape();
    virtual void Update();
    void *bookkeeping;
    CombatController *pCombatController;
    TESForm* areaState;
    AITimer UpdateTimer;
    unsigned areaType;
    bool bActive, bTracking;
    char areaFlags[2];
    GenericShape Shape;
    TESForm *pSpace;

protected:
    void SetShape(const GenericShape &arShape);
};
class CombatAreaStandard : public CombatAreaShape {
public:
    float fBaseRadius;
    CombatGroup *GetGroup() const { return pCombatController->pCombatGroup; }
    virtual void Update();
};

// src: PC_PDB_2019 0x140ffc1a0
void CombatAreaStandard::Update() {
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, pCombatController->hAttacker));
    ActorRef sptarget(ActorSource(pCombatController->spCachedTarget, pCombatController->hTarget));
    const bool bWasTracking = bTracking;
    bTracking = Actor_GetProcessLevel(spattacker.actor) == 0 && !pCombatController->IsFleeing();

    if (bTracking) {
        bool bRecalculate = false;
        const float fLastAttackTime = GetGroup()->GetTargetLastAttackTime(sptarget.actor);
        if (fLastAttackTime < fCombatAreaStandardAttackedUpdateTime_uValue_str || bWasTracking != bTracking || fBaseRadius <= 0.0f) {
            bRecalculate = true;
        } else {
            float delta = Actor_CalculateViewDelta(sptarget.actor, spattacker.actor->data.Location);
            if (delta < DEG_30_CombatArea) {
                float range = MapRangeClamped(delta, 0.0f, DEG_30_CombatArea, fCombatAreaStandardCheckViewConeDistanceMax_uValue_str, fCombatAreaStandardCheckViewConeDistanceMin_uValue_str);
                if (CombatUtilities::CheckRange(sptarget.actor, spattacker.actor) < range)
                    bRecalculate = true;
            }
        }
        NiPoint3 center = Shape.center;
        if (bRecalculate) {
            center = spattacker.actor->data.Location;
            pSpace = TESObjectREFR_GetSpace(spattacker.actor);
            if (TESObjectREFR_GetSpace(sptarget.actor) == pSpace) {
                const unsigned flyState = spattacker.actor->nFlyState;
                if (flyState != 0 && flyState != 5 && TESObjectREFR_GetSpace(sptarget.actor) == pSpace)
                    center.z = sptarget.actor->data.Location.z;
                fBaseRadius = (center - sptarget.actor->data.Location).Length();
            }
        }
        float fRadius = (fLastAttackTime < fCombatAreaStandardAttackedTime_uValue_str ? fCombatAreaStandardAttackedBufferDistance_uValue_str : fCombatAreaStandardBufferDistance_uValue_str) + fBaseRadius;
        if (!(fRadius > fCombatAreaStandardMinimumRadius_uValue_str))
            fRadius = fCombatAreaStandardMinimumRadius_uValue_str;
        const unsigned flyState = spattacker.actor->nFlyState;
        fRadius *= (flyState == 0 || flyState == 5) ? real_3f800000 : fCombatAreaStandardFlyingRadiusMult_uValue_str;
        if (center != Shape.center || fRadius != Shape.radius) {
            DebugSphere sphere = {0, CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0, center, fRadius};
            SetShape(GenericShape(sphere));
        }
    }
    float interval = fCombatAreaStandardUpdateTime_uValue_str;
    UpdateTimer.fStartTime = AITimer_fTimer;
    UpdateTimer.fTargetTime = interval;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
