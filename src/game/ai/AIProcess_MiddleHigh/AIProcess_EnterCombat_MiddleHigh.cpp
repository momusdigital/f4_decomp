#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include "NiPointer.h"
#include <intrin.h>
#include "enums/DETECTION_PRIORITY.h"

class RefrInteraction
{
public:
    virtual ~RefrInteraction();
    long iRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    T* pPtr;
};

template <class T, class Allocator>
struct ArrayIterTraits
{
    static __forceinline T* getBegin(T* data, uint32_t size) { T* p = 0; if (size) p = data; return p; }
    template <class A> static __forceinline T* getEnd(A* a) { if (!a->size) return 0; return static_cast<T*>(a->data) + a->size; }
};
template <class T>
struct ArrayIterTraits<T, BSScrapArrayAllocator>
{
    static __forceinline T* getBegin(T* data, uint32_t size) { T* p = data; if (!size) p = 0; return p; }
    template <class A> static __forceinline T* getEnd(A* a) { if (!a->size) return 0; return static_cast<T*>(a->data) + a->size; }
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase
{
public:
    __forceinline BSTArrayT(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }
    __forceinline ~BSTArrayT()
    {
        if (Allocator::QBuffer()) {
            uint32_t n = size;
            T* p = static_cast<T*>(Allocator::data);
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    struct iterator
    {
        T* p;
        bool operator!=(const iterator& o) const { return p != o.p; }
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
    };
    iterator begin() { iterator it; it.p = ArrayIterTraits<T, Allocator>::getBegin(static_cast<T*>(Allocator::data), size); return it; }
    iterator end() { iterator it; it.p = ArrayIterTraits<T, Allocator>::getEnd(this); return it; }
};

class ExtraInteraction : public BSExtraData
{
public:
    BSTArrayT<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator> InteractionsA; // 0x18
};

class ExtraDataList;
class TESActorBase;
class TESNPC;
class TESPackage;
class CombatController;
class PlayerCharacter : public Actor {};

enum PROCESS_TYPE {};

struct CollectRidersFunctor
{
    BSTArrayT<NiPointer<Actor>, BSScrapArrayAllocator>* pRiderArray;
    unsigned int operator()(BSTSmartPointer<RefrInteraction> aspInteraction) const;
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ObjectstoAcquire;
class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apAlly);
    bool GetIgnoringCombat() const;
    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage, TESObjectREFR* apTarget);
    void ClearMovementStopped();
private:
    bool EnterCombat_MiddleHigh(Actor* apActor, Actor* apTarget, Actor* apAlly);
    bool EnterCombat_Low(Actor* apActor, Actor* apTarget, Actor* apAlly);
    void ProcessCustom(Actor* apActor, bool abA, bool abB, float afValue);
public:
    MiddleLowProcessData* pMiddleLow;                   // 0x0
    MiddleHighProcessData* pMiddleHigh;                  // 0x8
    HighProcessData* pHigh;                        // 0x10
    ActorPackage CurrentPackage;        // 0x18
    unsigned char pad_048[0x40];
    ObjectstoAcquire* pAcquireObject;               // 0x88
    ObjectstoAcquire* pSavedAcquireObject;          // 0x90
};

struct PackageTypeView
{
    unsigned char pad_000[0x24];
    unsigned char cType; // 0x24
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern int iNumberActorsInCombatPlayer_uValue_str;
extern BSSpinLock ExtraInteraction_Lock;

bool Actor_GetRider(const Actor* apActor, NiPointer<Actor>& arRider);
bool Actor_IsPassengerOnMount(const Actor* apActor);
TESActorBase* Actor_GetActorBase(const Actor* apActor);
TESPackage* TESNPC_ComputeEnterCombatOverrideInteruptPackage(TESNPC* apNPC, Actor* apActor);
bool CombatController_IsActoraCombatTarget(const CombatController* apController, Actor* apTarget);
PROCESS_TYPE Actor_GetCurrentProcessType(const Actor* apActor);
int PlayerCharacter_GetNumberActorsInCombat(PlayerCharacter* apPlayer);
bool ActorState_DoGetMoveModeBits(const ActorState* apState, unsigned short ausBits);
bool Actor_FightsInWater(const Actor* apActor);
bool Actor_GoesOverWater(const Actor* apActor);
bool Actor_SwimsOnly(const Actor* apActor);
bool Actor_StartCombat(Actor* apActor, Actor* apTarget, Actor* apAlly);
void AIProcess_SetDetectAlert(AIProcess* apProcess, bool abFlag);
BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* apList, unsigned char acType);
int Actor_RequestDetectionLevel(PlayerCharacter* apPlayer, Actor* apActor, int aiPriority);
void PlayerCharacter_AddActorToPlayerCombatList(PlayerCharacter* apPlayer, Actor* apActor);

static inline void* Get3D(Actor* apActor)
{
    typedef void* (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x460 / 8](apActor);
}

static inline void StopDialogue(Actor* apActor)
{
    typedef void (__fastcall *Fn)(Actor*);
    (*reinterpret_cast<Fn**>(apActor))[0x7b0 / 8](apActor);
}

static inline bool IsInCombat(Actor* apActor)
{
    typedef bool (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x7f0 / 8](apActor);
}

struct EnterCombatFunctor
{
    EnterCombatFunctor(Actor*& arTarget, Actor*& arAlly) : rTarget(arTarget), rAlly(arAlly) {}
    void operator()(const NiPointer<Actor>& arRider) const
    {
        Actor* pRider = arRider;
        if (pRider->pCurrentProcess)
            pRider->pCurrentProcess->EnterCombat(pRider, rTarget, rAlly);
    }
    Actor*& rTarget;
    Actor*& rAlly;
};

// src: PC_PDB_2019 0x140e80120
bool AIProcess::EnterCombat_MiddleHigh(Actor* apActor, Actor* apTarget, Actor* apAlly)
{
    if (!apActor)
        return false;
    unsigned int uiLifeState = apActor->nLifeState;
    if (uiLifeState == 6 || uiLifeState == 3)
        return false;

    bool bStarted = false;
    NiPointer<Actor> sprider;
    if (Actor_GetRider(apActor, sprider) && sprider && sprider != TESObjectREFR_pPlayerRefr && !Actor_IsPassengerOnMount(sprider)) {
        if (sprider->pCurrentProcess)
            bStarted = sprider->pCurrentProcess->EnterCombat(sprider, apTarget, apAlly);
    } else {
        bool bInterrupt = false;
        TESActorBase* pBase = Actor_GetActorBase(apActor);
        if (pBase && !GetIgnoringCombat() && (!pHigh || Get3D(apActor))) {
            TESPackage* pPackage = TESNPC_ComputeEnterCombatOverrideInteruptPackage(reinterpret_cast<TESNPC*>(pBase), apActor);
            if (pPackage && pPackage != CurrentPackage.pPackage) {
                InitiateCombatInterruptOverridePackage_MiddleHigh(*apActor, *pPackage, apTarget);
                bInterrupt = true;
            }
        }

        if (apTarget || apAlly) {
            if (apTarget) {
                PROCESS_TYPE eType = Actor_GetCurrentProcessType(apActor);
                if (Actor_GetCurrentProcessType(apTarget) != eType && !Get3D(apActor))
                    return EnterCombat_Low(apActor, apTarget, apAlly);
            }

            if (apActor->pCombatController && apTarget && !apAlly && CombatController_IsActoraCombatTarget(apActor->pCombatController, apTarget))
                return true;

            PlayerCharacter* pPlayer = pPlayer_2;
            if (apTarget == pPlayer) {
                int iMax = iNumberActorsInCombatPlayer_uValue_str;
                if (PlayerCharacter_GetNumberActorsInCombat(pPlayer) >= iMax)
                    return false;
            }

            if (apTarget) {
                bool bSwimming = ActorState_DoGetMoveModeBits(apTarget, 0x400);
                if (!Actor_FightsInWater(apActor) && !Actor_GoesOverWater(apActor) && bSwimming)
                    return false;
                if (Actor_SwimsOnly(apActor) && !bSwimming)
                    return false;
            }

            ClearMovementStopped();
            bool bWasInCombat = apActor->pCombatController != 0;
            if (!bWasInCombat) {
                StopDialogue(apActor);
                pSavedAcquireObject = pAcquireObject;
                pAcquireObject = 0;
            }
            bStarted = Actor_StartCombat(apActor, apTarget, apAlly);
            if (!bWasInCombat && !GetIgnoringCombat()) {
                AIProcess_SetDetectAlert(this, false);
                if ((bool)((apActor->uiFlags >> 1) & 1)) {
                    ExtraInteraction* pExtra = static_cast<ExtraInteraction*>(ExtraDataList_GetExtraData(apActor->spExtraList.pPtr, 0xa9));
                    if (pExtra) {
                        BSTArrayT<NiPointer<Actor>, BSScrapArrayAllocator> riderArray(pExtra->InteractionsA.size);
                        CollectRidersFunctor kFunctor;
                        kFunctor.pRiderArray = &riderArray;
                        ExtraInteraction_Lock.Lock(0);
                        typedef BSTArrayT<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::iterator IIt;
                        IIt it = pExtra->InteractionsA.begin();
                        IIt* pIt = &it;
                        IIt e = pExtra->InteractionsA.end();
                        for (; *pIt != e; ++*pIt) {
                            if (kFunctor(**pIt) != 1)
                                break;
                        }
                        ExtraInteraction_Lock.Unlock();
                        EnterCombatFunctor kEnter(apTarget, apAlly);
                        typedef BSTArrayT<NiPointer<Actor>, BSScrapArrayAllocator>::iterator RIt;
                        RIt rit = riderArray.begin();
                        RIt* pRit = &rit;
                        RIt re = riderArray.end();
                        for (; *pRit != re; ++*pRit)
                            kEnter(**pRit);
                    }
                }
            }

            if (bStarted && bInterrupt) {
                TESPackage* pPackage = CurrentPackage.pPackage;
                if (pPackage && reinterpret_cast<PackageTypeView*>(pPackage)->cType == 0x12)
                    ProcessCustom(apActor, true, false, 0.0f);
            }

            if (apTarget == pPlayer_2 && IsInCombat(apActor) && Actor_RequestDetectionLevel(pPlayer_2, apActor, DETECTION_PRIORITY_NORMAL) > 0)
                PlayerCharacter_AddActorToPlayerCombatList(pPlayer_2, apActor);
        }
    }

    return bStarted;
}
