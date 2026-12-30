#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/DoorTeleportData.h"
#include "types/TBO_InstanceData.h"
#include "types/MiddleLowProcessData.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (pObject != arOther.pObject) {
            T* pOld = pObject;
            if (arOther.pObject)
                arOther.pObject->IncRefCount();
            pObject = arOther.pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

static __forceinline bool ResolveRef(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveRefConst(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveActor(const ActorHandle& arHandle, NiPointer<Actor>& arOut)
{
    arOut.pObject = 0;
    return ActorHandleManager::GetSmartPointer(arHandle, arOut);
}

class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESForm {};
class TESNPC : public TESActorBase {};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    TESActorBase* GetLevCreaOriginalBase() const;
    void SetOwnership(TESForm* apOwner, bool abForce);
    void GetUniqueID(unsigned short& ausUniqueID, unsigned int& auiContainerID) const;
};

class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;        // 0x0
    TESBoundObject* pObject;     // 0x8
    int iamount;                 // 0x10
    int iWantValue;              // 0x14
    ExtraDataList* spExtra;      // 0x18
    int eType;                   // 0x20
    bool bSteal;                 // 0x24
    bool bKill;                  // 0x25
};

ObjectstoAcquire* ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire* apObject, unsigned int auiFlags);

class TESPackage : public TESForm
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual bool unresolved_vfunc_76(Actor* apActor, bool abA);
};

class ProcessLists
{
public:
    ActorHandle GetActorRefInHigh(TESNPC* apNPC, bool abFlag);
};

struct SmallAllocFields
{
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeap;
        unsigned char cLocal[16];
    };
};

void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* apAlloc);

__declspec(align(16)) struct RemoveItemData
{
    BSTSmallArrayHeapAllocator<16> Allocator; // 0x00
    BSTArrayBase Base;                        // 0x18
    TESBoundObject* pItem;                    // 0x20
    int iCount;                               // 0x28
    int eReason;                              // 0x2c
    TESObjectREFR* pTarget;                   // 0x30
    NiPoint3* pDropLoc;                       // 0x38
    NiPoint3* pDropRot;                       // 0x40

    RemoveItemData(TESBoundObject* apItem, int aiCount, int aeReason, TESObjectREFR* apTarget)
    {
        SmallAllocFields* pA = reinterpret_cast<SmallAllocFields*>(&Allocator);
        pA->uiCapacity = 0;
        pA->bLocal = 1;
        BSTArrayBase_ctor(&Base);
        pItem = apItem;
        iCount = aiCount;
        eReason = aeReason;
        pTarget = apTarget;
        pDropLoc = 0;
        pDropRot = 0;
    }

    ~RemoveItemData()
    {
        SmallAllocFields* pA = reinterpret_cast<SmallAllocFields*>(&Allocator);
        if (pA->bLocal || pA->pHeap) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&Allocator);
            Base.size = 0;
        }
        BSTArrayBase_dtor(&Base);
    }

    void PushIndex(unsigned int auiVal)
    {
        SmallAllocFields* pA = reinterpret_cast<SmallAllocFields*>(&Allocator);
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > kFunctor(&Allocator);
        unsigned int uiIdx = Base.AddUninitialized(kFunctor, pA->uiCapacity, sizeof(unsigned int));
        if (uiIdx != 0xffffffffu) {
            unsigned int* pBuf = pA->bLocal ? reinterpret_cast<unsigned int*>(pA->cLocal) : reinterpret_cast<unsigned int*>(pA->pHeap);
            if (&pBuf[uiIdx])
                pBuf[uiIdx] = auiVal;
        }
    }
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern float fAIDistanceRadiusMinLocation_uValue_str;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* apRef);
const NiPoint3* TESObjectREFR_GetLinkedDoorTeleportPosition(const TESObjectREFR* apRef);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* apRef);
TESForm* TESObjectREFR_GetOwner(const TESObjectREFR* apRef);
bool TESObjectREFR_ActivateRef(TESObjectREFR* apRef, TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abA, bool abB, bool abC);
ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* apRef, ObjectRefHandle* apOut);
void TESObjectREFR_PayGoldToContainer(TESObjectREFR* apRef, TESObjectREFR* apContainer, int aiGold);
bool Actor_SetPathfindingGoal_NiPoint3(Actor* apActor, const NiPoint3& arLoc, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid);
bool Actor_IsPathingComplete(Actor* apActor);
bool Actor_DidPathingFail(Actor* apActor);

namespace TESObjectREFR_Events {
    void SendSellEvent(const NiPointer<TESObjectREFR>& arSeller, unsigned int auiContainerID, unsigned short ausUniqueID);
}

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static inline bool TestFlagBit(const unsigned int& auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

static inline int GetSitSleepState(Actor* apActor)
{
    __assume(apActor != 0);
    ActorState* pState = apActor;
    typedef int (__fastcall *Fn)(ActorState*);
    return (*reinterpret_cast<Fn**>(pState))[0x120 / 8](pState);
}

static inline void InitiateDoNothingPackage(Actor* apActor)
{
    typedef void (__fastcall *Fn)(Actor*);
    (*reinterpret_cast<Fn**>(apActor))[0x7c8 / 8](apActor);
}

static inline ObjectRefHandle RemoveItemVirtual(Actor* apActor, const RemoveItemData& arData)
{
    typedef ObjectRefHandle* (__fastcall *Fn)(Actor*, ObjectRefHandle*, const RemoveItemData&);
    ObjectRefHandle hOut;
    (*reinterpret_cast<Fn**>(apActor))[0x368 / 8](apActor, &hOut, arData);
    return hOut;
}

class MiddleHighProcessData;
class HighProcessData;
class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    void ClearTarget();
    void SetActorsAnimation(Actor* apActor, int aiAnim, bool abFlag);
    TESBoundObject* GetAcquireItem() const { return pAcquireObject->pObject; }

private:
    void ProcessBuyObject_High(Actor* apActor);

public:
    MiddleLowProcessData* pMiddleLow;                  // 0x0
    MiddleHighProcessData* pMiddleHigh;                 // 0x8
    HighProcessData* pHigh;                       // 0x10
    ActorPackage CurrentPackage;       // 0x18
    unsigned char pad_048[0x40];
    ObjectstoAcquire* pAcquireObject;  // 0x88
    unsigned char pad_090[0x2c];
    ObjectRefHandle hTarget;           // 0xbc
};

// src: PC_PDB_2019 0x140e59b50
void AIProcess::ProcessBuyObject_High(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    NiPointer<TESObjectREFR> sptarget;
    ResolveRef(hTarget, sptarget);
    if (!sptarget) {
        SetTargetForPackage(apActor);
        RefHandleManager::GetSmartPointer(hTarget, sptarget);
    }
    if (!sptarget || TestFlagBit(sptarget->iFormFlags, 5) || TestFlagBit(sptarget->iFormFlags, 11)) {
        AddToProcedureIndexRunning(apActor, 1);
        return;
    }
    if (pAcquireObject) {
        TBO_InstanceData* pInst;
        if (pAcquireObject->spExtra)
            pInst = pAcquireObject->spExtra->GetInstanceData();
        else
            pInst = 0;
        int iCost = TESValueForm::GetFormValue(GetAcquireItem(), pInst) * pAcquireObject->iamount;

        NiPointer<TESObjectREFR> spref;
        ResolveRef(pAcquireObject->hRef, spref);

        DoorTeleportData* pTeleport = TESObjectREFR_GetTeleport(sptarget);
        bool bAtLocation = false;
        if (pTeleport) {
            const NiPoint3* pPos = TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget);
            float dx = pPos->x - apActor->data.Location.x;
            float dy = pPos->y - apActor->data.Location.y;
            float dz = pPos->z - apActor->data.Location.z;
            float fDistSq = (dy * dy + dx * dx) + dz * dz;
            float fThresh = fAIDistanceRadiusMinLocation_uValue_str * fAIDistanceRadiusMinLocation_uValue_str;
            if (fDistSq < fThresh || !(fDistSq > fThresh))
                bAtLocation = true;
        } else {
            bAtLocation = pPackage->unresolved_vfunc_76(apActor, false);
        }

        if (bAtLocation || Actor_DidPathingFail(apActor)) {
            Actor_IsPathingComplete(apActor);
            if (Actor_DidPathingFail(apActor) && !bAtLocation) {
                ClearTarget();
            } else {
                NiPointer<TESObjectREFR> spref2;
                ResolveRef(pAcquireObject->hRef, spref2);
                ActorHandle hInvalid;
                hInvalid.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
                NiPointer<Actor> spact;
                ResolveActor(hInvalid, spact);

                if (spref2 && AsActor(spref2)) {
                    spact = AsActor(sptarget);
                    if (spact) {
                        RemoveItemData data(pAcquireObject->pObject, 1, 2, apActor);
                        data.PushIndex(0);
                        RemoveItemVirtual(spact, data);
                    }
                } else {
                    TESForm* pOwner = TESObjectREFR_GetOwner(spref2);
                    if (pOwner && pOwner->cFormType == 0x2d) {
                        TESForm* pOwner2 = TESObjectREFR_GetOwner(spref2);
                        if (pOwner2) {
                            NiPointer<Actor> spOwner;
                            ResolveActor(
                                BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(static_cast<TESNPC*>(pOwner2), false),
                                spOwner
                            );
                            spact = spOwner;
                        }
                    }
                    TESForm* pBase = apActor->spExtraList.pPtr->GetLevCreaOriginalBase();
                    if (!pBase)
                        pBase = apActor->data.pObjectReference;
                    spref2->spExtraList.pPtr->SetOwnership(pBase, false);
                    TESObjectREFR_ActivateRef(spref2, apActor, pAcquireObject->pObject, 1, false, false, false);
                    if (spact) {
                        if (pAcquireObject->spExtra) {
                            unsigned int uicontainerID = 0;
                            unsigned short usuniqueID = 0;
                            pAcquireObject->spExtra->GetUniqueID(usuniqueID, uicontainerID);
                            if (usuniqueID != 0) {
                                NiPointer<TESObjectREFR> spSellRef;
                                ObjectRefHandle hTmp;
                                ResolveRefConst(*TESObjectREFR_GetHandle(spact, &hTmp), spSellRef);
                                TESObjectREFR_Events::SendSellEvent(spSellRef, uicontainerID, usuniqueID);
                            }
                        }
                    }
                }
                if (spact && spact != apActor)
                    TESObjectREFR_PayGoldToContainer(apActor, spact, iCost);
            }
            if (pAcquireObject)
                ObjectstoAcquire_scalar_deleting_dtor(pAcquireObject, 1);
            pAcquireObject = 0;
        } else {
            if (GetSitSleepState(apActor) != 0) {
                InitiateDoNothingPackage(apActor);
                return;
            }
            if (Actor_IsPathingComplete(apActor)) {
                bool bOk;
                if (!pTeleport) {
                    TESObjectCELL* pCell = sptarget->pParentCell;
                    bOk = Actor_SetPathfindingGoal_NiPoint3(apActor, sptarget->data.Location, pCell, TESObjectREFR_GetWorldSpace(sptarget), 0.0f, 0);
                } else {
                    TESObjectCELL* pCell = sptarget->pParentCell;
                    bOk = Actor_SetPathfindingGoal_NiPoint3(apActor, *TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget), pCell, TESObjectREFR_GetWorldSpace(sptarget), 0.0f, 0);
                }
                if (!bOk)
                    return;
            }
            if (!Actor_IsPathingComplete(apActor))
                if (pTeleport) SetActorsAnimation(apActor, 0x41, true); else SetActorsAnimation(apActor, 0x41, true);
        }
    }
}
