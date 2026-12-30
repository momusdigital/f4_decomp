// Functions of shared/ai/BGSProcedureLockUnlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include "Actor.h"
#include <string.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/IProcedureTreeExecState.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x1406e8a40  shared/ai/BGSProcedureLockUnlock.cpp:295
namespace ns_BGSProcedureLockUnlockExecState_Process {
class Actor;
class AIProcess;
class TESObjectCELL;

class BSFixedString
{
public:
    ~BSFixedString();
    void ClearFlagBits() { uiBits &= ~3ull; }

    union
    {
        const char* pData;
        uint64_t uiBits;
    };
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle() {}
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual const NiPoint3& GetLocation() const;
    virtual TESObjectCELL* GetCell() const;
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    ~BGSNamedPackageData() { name.ClearFlagBits(); }

    BSFixedString name;
};

class PackageLocation
{
public:
    virtual ~PackageLocation();
    void SetLocCell(TESForm* apObject);
};

template <class T, class D, const BSFixedString& NAME>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataPointerTemplate();
    ~BGSPackageDataPointerTemplate()
    {
        if (pPointer)
            delete pPointer;
    }

    D* pPointer;
};

extern const BSFixedString kPackageDataLocationTypeName;

class BGSPackageDataLocation : public BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>
{
public:
    BGSPackageDataLocation() {}
    virtual const NiPoint3& GetLocation() const;
};

namespace AIProcessUtils
{
    bool LockDoorsatLocation(TESObjectREFR* apRef, __int64 aData);
    bool UnLockDoorsatLocation(TESObjectREFR* apRef, __int64 aData);
}

namespace LockUtils
{
    struct FindActorToWarn
    {
        FindActorToWarn(Actor* apActor) : pActor(apActor), pActorToWarn(0), bWait(false) {}

        Actor* pActor;
        Actor* pActorToWarn;
        bool bWait;
    };
}

class AIProcess
{
public:
    template <class F>
    __declspec(noalias) void ForEachActorKnowledge(F& arFunctor);
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return bInterior; }
    bool GetFlag9() const { return bFlag9; }
    bool GetFlag5() const { return bFlag5; }

    bool EnumReferencesCloseToPoint(const NiPoint3& arPoint, float afRadius, const NiPoint3& arPoint2, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aData);
    void SetWarnToLeave(bool abWarn);

    char pad00[0x40];
    uint16_t bInterior : 1;
    uint16_t bFlag1 : 1;
    uint16_t bFlag2 : 1;
    uint16_t bFlag3 : 1;
    uint16_t bFlag4 : 1;
    uint16_t bFlag5 : 1;
    uint16_t bFlag6 : 1;
    uint16_t bFlag7 : 1;
    uint16_t bFlag8 : 1;
    uint16_t bFlag9 : 1;
    uint16_t bFlags10 : 6;
    char pad42[2];
    uint8_t cCellState;
};

class Actor
{
public:
    void InitiateWarnToLeavePackage(Actor* apActor, const IPackageDataAIWorldLocationHandle* apLocation);

    char pad00[0x300];
    AIProcess* currentProcess;
};

struct BGSProcessParams
{
    Actor* pActor;
    char pad08[0x2c - 0x08];
    int iCount;
};


class BGSProcessContext
{
public:
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureLockUnlockExecState
{
public:
    void Process(BGSProcessContext& arContext);

    void* pVTable;
    const IAIWorldLocationHandle* pLocation;
    bool bLock;
    bool bDone;
    bool bWarnBeforeLocking;
};

void BGSProcedureLockUnlockExecState::Process(BGSProcessContext& arContext)
{
    if (!bDone)
    {
        TESObjectCELL* pCell = pLocation->GetCell();
        if (!pCell || !pCell->IsInterior())
        {
            bDone = true;
        }
        else if ((uint8_t)(pCell->cCellState - 1) > 2)
        {
            bool bDoLock = bLock;
            bDone = true;
            Actor* pActor = arContext.rParams.pActor;
            int iCount = arContext.rParams.iCount;
            AIProcess* pProcess = pActor->currentProcess;
            const NiPoint3& rLocation = pLocation->GetLocation();
            Actor* pActorToWarn = 0;
            if (bLock)
            {
                if (pCell->GetFlag9())
                    goto done;
                if (!pCell->GetFlag5() && bWarnBeforeLocking && !iCount)
                {
                    LockUtils::FindActorToWarn functor(pActor);
                    pProcess->ForEachActorKnowledge(functor);
                    if (functor.pActorToWarn)
                    {
                        bDoLock = false;
                        pActorToWarn = functor.pActorToWarn;
                        bDone = false;
                    }
                    else if (functor.bWait)
                    {
                        bDone = false;
                        goto done;
                    }
                }
            }
            pCell->EnumReferencesCloseToPoint(rLocation, FLT_MAX, rLocation, FLT_MAX, bDoLock ? AIProcessUtils::LockDoorsatLocation : AIProcessUtils::UnLockDoorsatLocation, (__int64)pActor);
            if (pActorToWarn)
            {
                BGSPackageDataLocation whileWithinCell;
                whileWithinCell.pPointer->SetLocCell((TESForm*)pCell);
                pCell->SetWarnToLeave(true);
                pActor->InitiateWarnToLeavePackage(pActorToWarn, &whileWithinCell);
            }
        }
    }
done:
    if (bDone)
        arContext.SetNodeSucceeded();
}
}   // namespace ns_BGSProcedureLockUnlockExecState_Process

// @f4 0x1406e9810  shared/ai/bgsailockutils.h:45
namespace ns_LockUtils_FindActorToWarn_operator_call {
class PlayerCharacter;
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern float AITimer_fTimer;
extern const float fAILockDoorsSeenRecentlySeconds_uValue_str;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class ActorKnowledge : public NiRefObject {
public:
    ActorHandle hOwner, hTarget;
};
class DetectionLevels {
public:
    short sVisualLevel, sSoundLevel;
};
class DetectionState : public NiRefObject {
public:
    NiPoint3 Last360LOSLocation, LastVisibleLocation, LastDetectedLocation, DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp, fLastDetectedTimeStamp, fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned nDetectionType : 2;
    unsigned bLOS : 1;
    unsigned b360LOS : 1;
    short GetHighest() const {
        return DetectionLevel.sVisualLevel > DetectionLevel.sSoundLevel
            ? DetectionLevel.sVisualLevel : DetectionLevel.sSoundLevel;
    }
    bool Get360LOS() const { return b360LOS != 0; }
};
template<class T> class NiPointer {
public:
    T* m_pObject;
};
template<> class NiPointer<Actor> {
public:
    Actor* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    NiPointer& operator=(Actor* actor) {
        Actor* previous = m_pObject;
        if (previous != actor) {
            if (actor) actor->BSHandleRefObject::IncRefCount();
            m_pObject = actor;
            if (previous) previous->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    void Reset() {
        if (m_pObject) {
            NiPointer previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle resolver takes the handle by const reference and writes the smart pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, NiPointer<Actor>& smartPointerOut) {
    const unsigned bits = handle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointerOut = static_cast<Actor*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (smartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
            smartPointerOut = 0;
    } else {
        smartPointerOut.Reset();
    }
    return smartPointerOut.m_pObject != 0;
}
// These calls pass the receiver in the first argument register.
extern bool Actor_IsKnockedOut(const Actor*);
extern bool TESObjectCELL_IsActorCellOwner(TESObjectCELL*, TESObjectREFR*);
extern DetectionState* ActorKnowledge_RequestDetectionState(ActorKnowledge*, int);
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter*);
extern bool Actor_GetShouldAttackActor(Actor*, Actor*, char);

struct ActorMethods {
    void (*referenceOperations[192])();
    bool (*IsDead)(const Actor*, bool);
};
// The primary virtual table supplies IsDead in slot 192.
static inline bool IsDead(const Actor* actor) {
    return (*reinterpret_cast<const ActorMethods* const*>(actor))->IsDead(actor, false);
}
static inline bool HasHighActorFlag(const Actor* actor) {
    unsigned flags;
    memcpy(&flags, actor->m_uFlags, sizeof(flags));
    return ((flags >> 31) & 1) != 0;
}
static inline float Elapsed(AITimeStamp stamp) {
    return AITimer_fTimer - stamp.fTimeStamp;
}
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
namespace LockUtils {
class FindActorToWarn {
    Actor* pActor;
    Actor* pActorToWarn;
    bool bNeedToRepeat;
public:
    BSContainer::ForEachResult operator()(unsigned, const NiPointer<ActorKnowledge>&);
};

// src: PC_PDB_2019 0x1406e9810
BSContainer::ForEachResult FindActorToWarn::operator()(unsigned, const NiPointer<ActorKnowledge>& arspKnowledge) {
    BSContainer::ForEachResult result = BSContainer::Continue;
    const ActorHandle handle = arspKnowledge.m_pObject->hTarget;
    NiPointer<Actor> sptargActor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, sptargActor);
    Actor* target = sptargActor.m_pObject;
    if (target && target != pActor) {
        TESObjectCELL* cell = pActor->pParentCell;
        if (cell && !IsDead(target) && target->nLifeState != 1 &&
            !Actor_IsKnockedOut(target) && !HasHighActorFlag(target) &&
            target->nLifeState != 3 && target->pParentCell == cell &&
            !TESObjectCELL_IsActorCellOwner(cell, target)) {
            DetectionState* state = ActorKnowledge_RequestDetectionState(arspKnowledge.m_pObject, DETECTION_PRIORITY_NORMAL);
            if (state) {
                if ((state->GetHighest() > 0 || state->Get360LOS() ||
                     (target == TESObjectREFR_pPlayerRefr && PlayerCharacter_IsSleepingorResting(pPlayer_2)) ||
                     !(Elapsed(state->fLastDetectedTimeStamp) >= fAILockDoorsSeenRecentlySeconds_uValue_str)) &&
                    Actor_GetShouldAttackActor(pActor, target, 1)) {
                    pActorToWarn = target;
                    result = BSContainer::Stop;
                }
            } else {
                bNeedToRepeat = true;
                result = BSContainer::Stop;
            }
        }
    }
    return result;
}
}
}   // namespace ns_LockUtils_FindActorToWarn_operator_call

// @f4 0x1406e9de0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureLock_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureLock : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureLock();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureLock_IProcedure_Create()
{
    return new BGSProcedureLock();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureLock_IProcedure_Create

// @f4 0x1406e9e80  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureUnlock_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureUnlock : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureUnlock();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureUnlock_IProcedure_Create()
{
    return new BGSProcedureUnlock();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureUnlock_IProcedure_Create
