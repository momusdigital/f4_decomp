#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <math.h>
#include "Actor.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "shared/ProcessLists.h"
#include "shared/HandleManager.h"
#include "shared/SmartPtr.h"
#include "types/DoorTeleportData.h"
#include "types/PackageLocation.h"

class TESWorldSpace;
class TESObjectCELL;
class ExtraDataList;
class TESPackage;


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T> class NiPointer
{
  public:
    T *ptr;
    NiPointer() : ptr(nullptr)
    {
    }
    void Swap(NiPointer &other)
    {
        T *old = ptr;
        ptr = other.ptr;
        other.ptr = old;
    }
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
    NiPointer &operator=(const NiPointer &other)
    {
        if (ptr != other.ptr)
        {
            T *previous = ptr;
            if (other.ptr)
                other.ptr->IncRefCount();
            ptr = other.ptr;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer &operator=(T *incoming)
    {
        T *previous = ptr;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            ptr = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

  private:
    NiPointer(const NiPointer &);
};

template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    static bool GetSmartPointer(Handle &handle, NiPointer<T> &reference);
    static bool GetSmartPointer(const Handle &handle, NiPointer<T> &reference);
};
// src: inferred from the handle lookup at 0x14000ab60.
struct HandleTableEntry
{
    unsigned int state;
    BSHandleRefObject *object;
};
static_assert(sizeof(HandleTableEntry) == 16, "handle entry size");
extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(Handle &handle, NiPointer<T> &reference)
{
    const unsigned int bits = handle.iBits;
    if (bits)
    {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int generation = bits & 0x3e00000;
        const HandleTableEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        reference = static_cast<T *>(entry.object);
        if (!(entry.state & (1u << 26)) ||
            (entry.state & 0x3e00000) != generation ||
            (reference.ptr->BSHandleRefObject::m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            reference = nullptr;
        }
    }
    else
    {
        reference = nullptr;
    }
    return reference.ptr != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

bool ResolveHandle(const unsigned int*, SmartPtr&);
struct Owner;

class TESBoundObject : public TESForm {};
struct Owner;
Owner* ReleaseOwner(Owner*, unsigned int);
bool AIProcess_ProcessEscortOneHour_MiddleHigh(AIProcess* apProcess, Actor* apActor);
class PackageTarget
{
    friend bool AIProcess_ProcessEscortOneHour_MiddleHigh(AIProcess* apProcess, Actor* apActor);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};
class TESPackage : public TESForm
{
public:
    unsigned char pad20[0x4];
    unsigned char ucPackType;    // 0x24
    unsigned char pad25[0x13];
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;    // 0x40

    bool GetIsCreated();
    int GetInitialTargetCount();
    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool abUseRefTarget);
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
};

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long iRefCount;
};

struct BGSObjectInstance
{
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    inline ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            pData->DeleteThis(1);
    }
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

struct ObjectstoAcquire {
    ObjectRefHandle hObject;      // 0x0
    TESBoundObject* pObject;      // 0x8
    int iCount;                   // 0x10
    ExtraDataList* pExtraList;    // 0x18
};

struct ActorVirtuals {
    void* otherFunctions[0x758 / 8];
    ObjectRefHandle* (*AddObjectToContainer)(Actor*, ObjectRefHandle*, BGSObjectInstance&, ExtraDataList*, int, const NiPoint3*, const NiPoint3*);   // 0x758
};

struct PackageVirtuals {
    void* otherFunctions[0x250 / 8];
    bool (*IsActorAtLocation)(TESPackage*, Actor*, bool, float, bool);   // 0x250
};

extern Actor* pPlayer_2;
extern TESBoundObject* pXMarker;
extern const float fAIEscortWaitDistanceInterior_uValue_str;
extern const float fAIEscortWaitDistanceExterior_uValue_str;
extern const float real_bf800000;

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);
TESBoundObject* Actor_GetObjectBeingEscorted(Actor*, unsigned int*);
bool TESObjectREFR_HasObjectId(const TESObjectREFR*, unsigned int, bool);
bool AIProcess_SetTargetForPackage(AIProcess*, Actor*);
unsigned int TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR*, const TESBoundObject*);
bool TESPackage_GetIsCreated(TESPackage*);
void AIProcess_SetProcedureIndexRunning(AIProcess*, int);
void AIProcess_AddToProcedureIndexRunning(AIProcess*, Actor*, int);
int PackageTarget_GetTargValue(const PackageTarget*);
TESObjectREFR* PackageLocation_GetLocReference(const PackageLocation*);
int TESPackage_GetInitialTargetCount(TESPackage*);
void Actor_PutItemInReference(Actor*, TESBoundObject*, TESObjectREFR*, int, unsigned int);
int PackageTarget_GetTargObjectType(const PackageTarget*);
void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire*>*, ObjectstoAcquire* const&, void (*)(BSSimpleList<ObjectstoAcquire*>*, void*), void*);
void AIProcess_SetTarget(AIProcess*, Actor*, ObjectRefHandle*);
void TESObjectREFR_InitDefaultWorn(TESObjectREFR*, bool, bool);
void AIProcess_SetCurrentActionComplete(AIProcess*, bool);
void AIProcess_ClearCurrentPackage(AIProcess*, Actor&);
bool AIProcess_CheckforNewPackage(AIProcess*, Actor*, bool);
float TESPackage_GetPackageRadiusActorToRefTarget(TESPackage*, Actor*, bool);
void Actor_StopMoving(Actor*, float);
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool);
TESWorldSpace* TESPackage_GetLocationWorld(TESPackage*, Actor*);
TESObjectCELL* TESPackage_GetLocationCell(TESPackage*, Actor*);
const NiPoint3 TESPackage_GetLocationCoord(TESPackage*, Actor*);
bool Actor_SetPathfindingGoal_NiPoint3(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*);
void* TESObjectREFR_HasContainer(TESObjectREFR*);
bool Actor_IsPathingComplete(Actor*);

static __forceinline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : nullptr;
}

static __forceinline bool IsEscortTarget(Actor* apActor, TESObjectREFR* apTarget)
{
    return AsActor(apTarget) || TESObjectREFR_HasObjectId(apActor, apTarget->iFormID, false);
}

static __forceinline const NiPoint3* GetDropLocation(PackageLocation* apLocation, TESObjectREFR* apGeneric)
{
    const NiPoint3* pDropLoc = nullptr;
    if (apLocation) {
        TESObjectREFR* pRef = PackageLocation_GetLocReference(apLocation);
        if (!pRef)
            pRef = apGeneric;
        if (pRef) {
            TESBoundObject* pBase = pRef->data.pObjectReference;
            if (pBase == pXMarker || pBase->IsHeadingMarker())
                pDropLoc = &pRef->data.Location;
        }
    }
    return pDropLoc;
}

static __forceinline bool IsBitSet(unsigned int auiFlags, int aiBit)
{
    return (auiFlags >> aiBit) & 1;
}

static __forceinline bool IsListEmpty(const BSSimpleList<ObjectstoAcquire*>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

static __forceinline bool IsInteriorCell(TESObjectCELL* apCell)
{
    return (reinterpret_cast<const unsigned char*>(apCell)[0x40] & 1) != 0;
}

// src: PC_PDB_2019 0x140e81f30 AIProcess::ProcessEscortOneHour_MiddleHigh
bool AIProcess_ProcessEscortOneHour_MiddleHigh(AIProcess* apProcess, Actor* apActor)
{
    TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(apProcess);
    if (!pPackage)
        return false;
    unsigned int id = 0;
    TESBoundObject* pObject = Actor_GetObjectBeingEscorted(apActor, &id);
    NiPointer<TESObjectREFR> sptarget;
    RefHandles::GetSmartPointer(apProcess->hTarget, sptarget);
    NiPointer<TESObjectREFR> spgenericloc;
    RefHandles::GetSmartPointer(apProcess->hGenericLocation, spgenericloc);
    if (!pObject) {
        if (!sptarget || !IsEscortTarget(apActor, sptarget)) {
            AIProcess_SetTargetForPackage(apProcess, apActor);
            RefHandles::GetSmartPointer(apProcess->hTarget, sptarget);
            if (!sptarget || !IsEscortTarget(apActor, sptarget)) {
                AIProcess_AddToProcedureIndexRunning(apProcess, apActor, 1);
                Actor_IsPathingComplete(apActor);
                return false;
            }
        }
        if (apProcess->pAcquireObject) {
            NiPointer<TESObjectREFR> spref;
            RefHandles::GetSmartPointer(apProcess->pAcquireObject->hObject, spref);
            if (spref == apActor && TESObjectREFR_GetInventoryObjectCount(apActor, apProcess->pAcquireObject->pObject))
                pObject = apProcess->pAcquireObject->pObject;
        }
    }

    Actor* pTargetActor = nullptr;
    if (sptarget)
        pTargetActor = AsActor(sptarget);
    if (pTargetActor && sptarget != apActor) {
        TESPackage* pTargetPackage = pTargetActor->pCurrentProcess->CurrentPackage.pPackage;
        if (pTargetActor != pPlayer_2 && (!pTargetPackage || (pTargetPackage->ucPackType != 1 && !TESPackage_GetIsCreated(pTargetPackage)))) {
            AIProcess_SetProcedureIndexRunning(apProcess, 0);
            return false;
        }
    }

    NiPoint3 kDelta = apActor->data.Location;
    if (pTargetActor) {
        __declspec(align(16)) NiPoint3A kDiff;
        kDiff = apActor->data.Location - pTargetActor->data.Location;
        kDelta.y = kDiff.y;
        kDelta.x = kDiff.x;
        kDelta.z = kDiff.z;
    }
    float fRadius = 0.0f;
    if (pTargetActor) {
        int iRadius = PackageTarget_GetTargValue(pPackage->pPackTarg);
        if (iRadius <= 0)
            iRadius = 200;
        if (sptarget == pPlayer_2)
            fRadius = static_cast<float>(iRadius);
        else if (IsInteriorCell(apActor->pParentCell))
            fRadius = fAIEscortWaitDistanceInterior_uValue_str;
        else
            fRadius = static_cast<float>(iRadius) * fAIEscortWaitDistanceExterior_uValue_str;
    }

    if (pPackage->pPackLoc && (*reinterpret_cast<const PackageVirtuals* const*>(pPackage))->IsActorAtLocation(pPackage, apActor, false, real_bf800000, false)) {
        if (!pTargetActor) {
            PackageLocation* pLocation = pPackage->pPackLoc;
            PackageTarget* pTarget = pPackage->pPackTarg;
            if (pObject) {
                NiPointer<TESObjectREFR> spgeneric;
                RefHandles::GetSmartPointer(apProcess->hGenericLocation, spgeneric);
                TESObjectREFR* pDest = PackageLocation_GetLocReference(pPackage->pPackLoc);
                if (!pDest)
                    pDest = spgeneric;
                if (pDest && TESObjectREFR_HasContainer(pDest)) {
                    Actor_PutItemInReference(apActor, pObject, pDest, TESPackage_GetInitialTargetCount(pPackage), id);
                } else {
                    const NiPoint3* pDropLoc = GetDropLocation(pLocation, spgeneric);
                    int iCount = 1;
                    if (!pTarget->GetTargReference().iBits)
                        iCount = TESPackage_GetInitialTargetCount(pPackage);
                    BGSObjectInstance kInstance(pObject, nullptr);
                    ObjectRefHandle hDropped;
                    (*reinterpret_cast<const ActorVirtuals* const*>(apActor))->AddObjectToContainer(apActor, &hDropped, kInstance, nullptr, iCount, pDropLoc, nullptr);
                }
                if (PackageTarget_GetTargObjectType(pTarget) == 0xb || (PackageTarget_GetTargObjectType(pTarget) >= 0x10 && PackageTarget_GetTargObjectType(pTarget) <= 0x14)) {
                    while (!IsListEmpty(&apProcess->ObjectList)) {
                        apProcess->pAcquireObject = apProcess->ObjectList.m_item;
                        BSSimpleList_ObjectstoAcquire_Remove(&apProcess->ObjectList, apProcess->pAcquireObject, nullptr, nullptr);
                        ObjectRefHandle hObject = apProcess->pAcquireObject->hObject;
                        AIProcess_SetTarget(apProcess, apActor, &hObject);
                        TESBoundObject* pItem = TESObjectREFR_GetInventoryObjectCount(apActor, apProcess->pAcquireObject->pObject) ? apProcess->pAcquireObject->pObject : nullptr;
                        if (apProcess->pAcquireObject)
                            ReleaseOwner(reinterpret_cast<Owner*>(apProcess->pAcquireObject), 1);
                        apProcess->pAcquireObject = nullptr;
                        if (pDest && TESObjectREFR_HasContainer(pDest)) {
                            Actor_PutItemInReference(apActor, pItem, pDest, TESPackage_GetInitialTargetCount(pPackage), id);
                        } else {
                            const NiPoint3* pDropLoc = GetDropLocation(pLocation, spgenericloc);
                            int iCount = 1;
                            if (!pTarget->GetTargReference().iBits)
                                iCount = TESPackage_GetInitialTargetCount(pPackage);
                            BGSObjectInstance kInstance(pItem, nullptr);
                            ObjectRefHandle hDropped;
                            (*reinterpret_cast<const ActorVirtuals* const*>(apActor))->AddObjectToContainer(apActor, &hDropped, kInstance, nullptr, iCount, pDropLoc, nullptr);
                        }
                    }
                    ActorPackage* pActorPackage = apProcess->CurrentPackage.pPackage ? &apProcess->CurrentPackage : nullptr;
                    TESObjectREFR_InitDefaultWorn(apActor, !(pActorPackage && IsBitSet(pActorPackage->iModifiedPackageFlag, 21)), true);
                }
                AIProcess_SetCurrentActionComplete(apProcess, true);
            }
            AIProcess_AddToProcedureIndexRunning(apProcess, apActor, 1);
            Actor_IsPathingComplete(apActor);
        } else {
            NiPoint3 kSpeedA;
            NiPoint3 kSpeedB;
            float fSpeedA = kSpeedA.Length();
            if (sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z) <= fRadius && !(fSpeedA > kSpeedB.Length())) {
                AIProcess_AddToProcedureIndexRunning(apProcess, apActor, 1);
                if (AIProcess_GetPackageThatIsRunning_2(pTargetActor->pCurrentProcess)) {
                    AIProcess_AddToProcedureIndexRunning(pTargetActor->pCurrentProcess, apActor, 1);
                    if (TESPackage_GetIsCreated(AIProcess_GetPackageThatIsRunning_2(pTargetActor->pCurrentProcess))) {
                        AIProcess_ClearCurrentPackage(pTargetActor->pCurrentProcess, *apActor);
                        AIProcess_SetCurrentActionComplete(apProcess, true);
                        AIProcess_CheckforNewPackage(apProcess, apActor, false);
                        return false;
                    }
                }
            }
            Actor_IsPathingComplete(apActor);
        }
    }
    return false;
}
