#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include <math.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "types/DoorTeleportData.h"
#include "types/ObjectstoAcquire.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(nullptr)
    {
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object)
    {
        if (m_pObject != object)
        {
            T *old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *m_pObject;
};

struct HandleEntry
{
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class TESWorldSpace;
class BSPathingAvoidNodeArray;
class PlayerCharacter : public Actor
{
  public:
    bool IsSleepingorResting();
    void InterruptSleep();
    unsigned char playerState[0xdfc - 0x490];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
};

class TESPackage : public TESForm
{
  public:
    virtual bool IsActorAtLocation(Actor *, bool);
    virtual bool IsActorAtSecondLocation(Actor *, bool);
    virtual bool IsActorAtRefTarget(Actor *, int);
    virtual bool IsTargetAtLocation(Actor *, int);
    void SetNeverRun(TESObjectREFR *, bool);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    unsigned iPackFlags;
    char cPackType;
    unsigned char packageData[0x58 - 0x25];
    int iDuration;
    unsigned char conditionsAndActions[0xc0 - 0x5c];
    int ePROCEDURE_TYPE;
};

class ExtraDataList;

// The reference dispatches the death query through primary virtual slot 192.
static inline bool IsDead(TESObjectREFR *ref, bool excludeEssential)
{
    struct Methods
    {
        void *preceding[192];
        bool (*IsDead)(TESObjectREFR *, bool);
    };
    return (*reinterpret_cast<Methods **>(ref))->IsDead(ref, excludeEssential);
}

struct ActorStateDispatch
{
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState state;
};

// The state query returns an integer in the secondary actor interface's slot 36.
static inline int GetSitSleepState(ActorState &actorState)
{
    ActorState *state = &actorState;
    struct Methods
    {
        void *preceding[36];
        int (*GetSitSleepState)(ActorState *);
    };
    return (*reinterpret_cast<Methods **>(state))->GetSitSleepState(state);
}
extern PlayerCharacter *pPlayer_2;
extern float fAIDistanceRadiusMinLocation_uValue_str;
static inline bool HasFlag(unsigned flags, unsigned bit)
{
    return (flags >> bit) & 1;
}
static inline Actor *AsActor(TESObjectREFR *ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool Actor_IsPathingComplete(Actor const *self);
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor *apActor, int ainumb);
extern class DoorTeleportData *TESObjectREFR_GetTeleport(TESObjectREFR const *self);
extern class NiPoint3 const &TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *self);
extern bool Actor_DidPathingFail(Actor const *self);
extern void AIProcess_ProcessGetUpOneHour(AIProcess *self, class Actor *apActor);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern bool Actor_SetPathfindingGoal_NiPoint3(Actor *self, class NiPoint3 const &aGoalLocation, class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace, float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes);
extern int Actor_GetCurrentProcessType(Actor const *self);
extern void AIProcess_SetTargetActivated(AIProcess *self, bool abFlag);
extern bool TESObjectREFR_ActivateRef(TESObjectREFR *self, class TESObjectREFR *apActionRef,
                          class TESBoundObject *apObjecttoGet, int aiCount, bool abDefaultProcessingOnly,
                          bool abFromScript, bool abLooping);
extern void *ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire *self, unsigned int deleteFlags);
extern void AIProcess_ClearTarget(AIProcess *self);
extern bool AIProcess_EnterCombat(AIProcess *self, class Actor *apActor, class Actor *apTarget, class Actor *apAlly);
static __forceinline float DistanceSquaredToDoor(TESObjectREFR *target, Actor *actor)
{
    const NiPoint3 &door = TESObjectREFR_GetLinkedDoorTeleportPosition(target);
    float dx = door.x - actor->data.Location.x;
    float dy = door.y - actor->data.Location.y;
    float dz = door.z - actor->data.Location.z;
    return dx * dx + dy * dy + dz * dz;
}
static __forceinline float DistanceToDoor(TESObjectREFR *target, Actor *actor)
{
    return sqrtf(DistanceSquaredToDoor(target, actor));
}

// AIProcess::ProcessActivateOneHour takes the process in the first argument register.
// The shared class declares only data members, so the receiver is explicit.
// src: PC_PDB_2019 0x140e360d0
bool ProcessActivateOneHour(AIProcess *process, Actor *apActor)
{
    if (process->pHigh)
    {
        TESPackage *pPackage = AIProcess_GetPackageThatIsRunning_2(process);
        if (pPackage)
        {
            Actor_IsPathingComplete(apActor);
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, sptarget);
            if (!sptarget.m_pObject)
            {
                AIProcess_SetTargetForPackage(process, apActor);
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, sptarget);
            }
            if (!sptarget.m_pObject)
            {
                AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
            }
            else
            {

                TESObjectREFR *target = sptarget.m_pObject;
                if (IsDead(target, true) && !process->pAcquireObject)
                {
                    pPackage->SetNeverRun(target, true);
                    return false;
                }
                bool deleted = HasFlag(target->iFormFlags, 5);
                if (deleted || HasFlag(target->iFormFlags, 11))
                {
                    if (HasFlag(target->iFormFlags, 5))
                        pPackage->SetNeverRun(target, true);
                    AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
                    return false;
                }
                if (pPackage->cPackType == 9 && !pPackage->IsTargetAtLocation(apActor, 300))
                    AIProcess_AddToProcedureIndexRunning(process, apActor, -1);
                DoorTeleportData *teleport = TESObjectREFR_GetTeleport(target);
                if (teleport)
                {
                    float d2 = DistanceSquaredToDoor(target, apActor);
                    float t2 = fAIDistanceRadiusMinLocation_uValue_str * fAIDistanceRadiusMinLocation_uValue_str;
                    if (d2 < t2)
                        goto near1; // Continue at the shared activation test.
                    if (d2 > t2)
                        goto far1; // The actor must approach the target first.
                    goto near1;    // Continue at the shared activation test.
                }
                else if (pPackage->IsActorAtRefTarget(apActor, false))
                    goto near1; // Continue at the shared activation test.
            far1: {
                if (Actor_DidPathingFail(apActor))
                    goto done; // Leave the activation scope and release the target.
                if (GetSitSleepState(reinterpret_cast<ActorStateDispatch &>(*apActor).state))
                    AIProcess_ProcessGetUpOneHour(process, apActor);
                NiPoint3 dest;
                if (!teleport)
                    dest = sptarget.m_pObject->data.Location;
                else
                    dest = TESObjectREFR_GetLinkedDoorTeleportPosition(target);
                TESObjectCELL *cell = sptarget.m_pObject->pParentCell;
                float radius = pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
                Actor_SetPathfindingGoal_NiPoint3(apActor, dest, cell, TESObjectREFR_GetWorldSpace(target), radius, 0);
                if (Actor_GetCurrentProcessType(apActor) != 0)
                    return false;
                if (teleport)
                {
                    float d2 = DistanceSquaredToDoor(target, apActor);
                    float t2 = fAIDistanceRadiusMinLocation_uValue_str * fAIDistanceRadiusMinLocation_uValue_str;
                    if (d2 < t2)
                        goto near1; // Continue at the shared activation test.
                    if (d2 > t2)
                        goto done; // Leave the activation scope and release the target.
                    goto near1;    // Continue at the shared activation test.
                }
                else if (!pPackage->IsActorAtRefTarget(apActor, false))
                    goto done; // Leave the activation scope and release the target.
            }
            near1: {
                if (Actor_DidPathingFail(apActor) && HasFlag(pPackage->iPackFlags, 2))
                    goto done; // Leave the activation scope and release the target.
                Actor *targetActor = AsActor(target);
                if (!targetActor)
                {
                    AIProcess_SetTargetActivated(process, true);
                    if (process->pAcquireObject)
                    {
                        TESObjectREFR_ActivateRef(target, apActor, process->pAcquireObject->pObject,
                                      process->pAcquireObject->iamount, false, false, false);
                        --process->iNumberItemsActivate;
                        if (process->pAcquireObject)
                            ObjectstoAcquire_scalar_deleting_dtor(process->pAcquireObject, 1);
                        process->pAcquireObject = 0;
                        AIProcess_ClearTarget(process);
                        if (process->iNumberItemsActivate >= 1)
                            goto done; // Leave the activation scope and release the target.
                        if (pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC && pPackage->iDuration == 0)
                            AIProcess_AddToProcedureIndexRunning(process, apActor, 2);
                        else
                            AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
                        return true;
                    }
                    TESObjectREFR_ActivateRef(target, apActor, 0, 1, false, false, false);
                    AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
                    return true;
                }
                Actor *attacker = AsActor(sptarget.m_pObject);
                if (target == pPlayer_2 && pPlayer_2->IsSleepingorResting() &&
                    !pPlayer_2->bTransporting)
                {
                    pPlayer_2->InterruptSleep();
                    AIProcess_AddToProcedureIndexRunning(process, apActor, -2);
                    return false;
                }
                if (process->pAcquireObject)
                {
                    if (IsDead(target, false) || process->pAcquireObject->bSteal)
                    {
                        TESObjectREFR_ActivateRef(target, apActor, process->pAcquireObject->pObject,
                                      process->pAcquireObject->iamount, false, false, false);
                        --process->iNumberItemsActivate;
                        if (process->pAcquireObject)
                            ObjectstoAcquire_scalar_deleting_dtor(process->pAcquireObject, 1);
                        process->pAcquireObject = 0;
                        AIProcess_ClearTarget(process);
                    }
                    else if (process->pAcquireObject->bKill)

                        AIProcess_EnterCombat(process, apActor, attacker, 0);

                    if (process->iNumberItemsActivate <= 0)
                        AIProcess_AddToProcedureIndexRunning(process, apActor, 2);
                }
                else if (target != pPlayer_2)
                {
                    AIProcess_AddToProcedureIndexRunning(process, apActor, 2);
                    return false;
                }
            }

            done:;
            }
        }
    }
    else if (process->pMiddleHigh)
    {
        TESPackage *pPackage = AIProcess_GetPackageThatIsRunning_2(process);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, sptarget);
        if (!sptarget.m_pObject)
        {
            AIProcess_SetTargetForPackage(process, apActor);
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, sptarget);
        }

        TESObjectREFR *target = sptarget.m_pObject;
        if (target && !HasFlag(target->iFormFlags, 5))
        {
            if (pPackage->cPackType == 9 && !pPackage->IsTargetAtLocation(apActor, 300))
                AIProcess_AddToProcedureIndexRunning(process, apActor, -1);
            DoorTeleportData *teleport = TESObjectREFR_GetTeleport(sptarget.m_pObject);
            if (teleport)
            {
                if (DistanceToDoor(sptarget.m_pObject, apActor) > 128.0f)
                    goto far2; // Use the same travel path for both location checks.
            }
            else if (!process->CurrentPackage.pPackage->IsActorAtRefTarget(apActor, false))
                goto far2; // Use the same travel path for both location checks.
            if (sptarget.m_pObject == pPlayer_2 && pPlayer_2->IsSleepingorResting() &&
                !pPlayer_2->bTransporting)
            {
                pPlayer_2->InterruptSleep();
                AIProcess_AddToProcedureIndexRunning(process, apActor, -2);
                return false;
            }
            {
                Actor *targetActor = AsActor(sptarget.m_pObject);
                if (!targetActor)
                {
                    AIProcess_SetTargetActivated(process, true);
                    TESObjectREFR_ActivateRef(sptarget.m_pObject, apActor, 0, 1, false, false, false);
                }
                else
                {
                    if (sptarget.m_pObject == pPlayer_2 && pPlayer_2->IsSleepingorResting() &&
                        !pPlayer_2->bTransporting)
                    {
                        pPlayer_2->InterruptSleep();
                        AIProcess_AddToProcedureIndexRunning(process, apActor, -1);
                        return false;
                    }
                    AIProcess_SetTargetActivated(process, true);
                }
                AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
                return true;
            }
        far2: {
            if (GetSitSleepState(reinterpret_cast<ActorStateDispatch &>(*apActor).state))
                AIProcess_ProcessGetUpOneHour(process, apActor);
            NiPoint3 dest;
            if (TESObjectREFR_GetTeleport(sptarget.m_pObject))
                dest = TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget.m_pObject);
            else
                dest = sptarget.m_pObject->data.Location;
        }
        }
        else
        {
            AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
        }
    }
    return false;
}
