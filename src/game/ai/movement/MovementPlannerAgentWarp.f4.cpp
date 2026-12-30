// Functions of game/ai/movement/MovementPlannerAgentWarp in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/IMovementPlannerAgent.h"
#include "BSHandleRefObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BSActorPathingMessage.h"
#include "types/MovementAgent.h"

// @f4 0x140f3d7e0  game/ai/movement/MovementPlannerAgentWarp.cpp:507
namespace ns_MovementPlannerAgentWarp_OnPathFailed {
extern SettingT<INISettingCollection> bWarpOnConsecutiveFailuresSC; // bWarpOnConsecutiveFailures:Pathfinding
extern SettingT<INISettingCollection> iWarpMaxPathFailureCountSC; // iWarpMaxPathFailureCount:Pathfinding
extern SettingT<INISettingCollection> fMinFailureDistanceSC; // fMinFailureDistance:Pathfinding

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BSIntrusiveRefCounted {
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& aOther);
    bool IsCloseTo(const BSPathingLocation& aOther, float afDistance) const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart : public BSPathingLocation {
public:
    unsigned int uiUnknown30; // meaning unknown
};

class BSPathingGoal {
public:
    NiPoint3 ptUnknown00;      // meaning unknown
    float fUnknown0C;          // meaning unknown
    BSPathingLocation Unknown10; // meaning unknown
    unsigned int uiUnknown40, uiUnknown44, uiUnknown48; // meaning unknown
};

class BSPathingAvoidNodeArray;
class BSPathingRestrictions {
public:
    BSPathingAvoidNodeArray* pUnknown00; // meaning unknown
    unsigned int uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14; // meaning unknown
};

class BSPathingSearchParameters {
public:
    unsigned int uiUnknown00, uiUnknown04;     // meaning unknown
    unsigned short uiUnknown08, uiUnknown0A;   // meaning unknown
};

class BSPathingLockData;
class BSPathingActorAttributes {
public:
    float fUnknown00; // meaning unknown
    unsigned int uiUnknown04, uiUnknown08; // meaning unknown
    BSPathingLockData* pUnknown10;          // meaning unknown
    unsigned int uiUnknown18;  // meaning unknown; bit 10 allows warping (guess)
    unsigned char uiUnknown1C; // meaning unknown
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
};

class BSActorPathingMessageQueue;

class BSPathManager {
public:
    static BSPathManager* QInstance();
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                   const BSTSmartPointer<BSActorPathingMessageQueue>& aspQueue, bool abFlag);
};

// Actor, only as far as its ActorState base.
class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };

class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};


template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};



template <class Event>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA, pPendingRegistersA, pPendingUnregistersA;
    unsigned char cNotifying;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR {
    unsigned long long uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28; // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


class IMovementState {
public:
    virtual ~IMovementState();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10(BSPathingLocation& arLocation) const; // fills the pathing location
    void GetPathingLocation(BSPathingLocation& arLocation) const { UnknownVirtual10(arLocation); }
};

class ActorState : public IMovementState {
public:
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiUnknown0C; // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {};

// The movement planner classes.
class MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned int uiUnknown08;       // meaning unknown
    IMovementState* pMovementState; // inferred from the default movement state
};

class MovementPlannerAgent : public MovementAgent, public IMovementPlannerAgent {};

class IMovementInterface {
public:
    virtual ~IMovementInterface();
};

class IMovementSetWarp : public IMovementInterface {
public:
    virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                              const BSTSmartPointer<BSPathingSolution>& aspPath) = 0;
    // Slots 0x10-0x28: not used here.
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void ResetStateToIdle() = 0;
};

class IMovementControllerRegisterInterface;

class MovementPlannerAgentWarp : public MovementPlannerAgent, public IMovementSetWarp {
public:
    virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                              const BSTSmartPointer<BSPathingSolution>& aspPath);
    virtual void ResetStateToIdle();

private:
    enum STATE { Idle = 0, State1 = 1, State2 = 2, State3 = 3, State4 = 4 }; // names other than Idle unknown

    bool BuildBackwardRequest(BSTSmartPointer<BSPathingRequest>& aspOutRequest,
                              const BSPathingRequest& arPreviousRequest,
                              BSTSmartPointer<BSPathingSolution> aspPath);
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest>& aspOutRequest,
                             const BSPathingRequest& arPreviousRequest);

    BSPathingLocation LastFailureLocation;
    BSPathingLocation WarpLocation;
    float fWarpTimer;
    Actor* pActor;
    BSTSmartPointer<BSActorPathingMessageQueue> spBackwardPathQueue;
    BSTSmartPointer<BSActorPathingMessageQueue> spForwardPathQueue;
    IMovementControllerRegisterInterface* pRegisterInterface;
    STATE eState;
    unsigned int uiPathFailureCount;
    BSSpinLock Lock;
    bool ForceWarpBehavior;
    bool DisableWarping;
};

// src: PC_PDB_2019 0x140f3d7e0
void MovementPlannerAgentWarp::OnPathFailed(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                            const BSTSmartPointer<BSPathingSolution>& aspPath)
{
    BSAutoLock<BSSpinLock> lock(Lock);
    if (pActor && bWarpOnConsecutiveFailuresSC.uValue.b && !DisableWarping) {
        bool bWarpAllowed = (aspRequest->ActorAttributes.uiUnknown18 >> 10) & 1; // name guessed
        if (!bWarpAllowed) {
            ResetStateToIdle();
            return;
        }
        switch (eState) {
        case Idle:
            eState = State1;
            uiPathFailureCount = 0;
            break;
        case State1:
            break;
        case State2:
            return;
        case State3:
            return;
        case State4:
            eState = State3;
            return;
        default:
            return;
        }
        BSPathingLocation actorLoc;
        pActor->GetPathingLocation(actorLoc);
        if (uiPathFailureCount > 0 && !actorLoc.IsCloseTo(LastFailureLocation, fMinFailureDistanceSC.uValue.f))
            uiPathFailureCount = 0;
        LastFailureLocation = actorLoc;
        ++uiPathFailureCount;
        if (uiPathFailureCount >= iWarpMaxPathFailureCountSC.uValue.u || ForceWarpBehavior) {
            BSTSmartPointer<BSPathingRequest> spbackwardPathRequest;
            BSTSmartPointer<BSPathingRequest> spforwardPathRequest;
            if (BuildBackwardRequest(spbackwardPathRequest, *aspRequest, aspPath)
                && BuildForwardRequest(spforwardPathRequest, *aspRequest)) {
                BSPathManager::QInstance()->BuildPath(spbackwardPathRequest, spBackwardPathQueue, true);
                BSPathManager::QInstance()->BuildPath(spforwardPathRequest, spForwardPathQueue, true);
                eState = State2;
            }
        }
    }
}
}   // namespace ns_MovementPlannerAgentWarp_OnPathFailed

// @f4 0x140f3dd00  game/ai/movement/MovementPlannerAgentWarp.cpp:665
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementPlannerAgentWarp_ResetStateToIdle {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The part of a BSTSmallArray allocator shared by every buffer size.  src: PDB (class name, Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity;   // the top bit is set while the items live in the local buffer
};

// src: PDB (class name and template argument)
template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator() { uiCapacity = 0x80000000; }
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? cLocalBuffer : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::GetBuffer())
        {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                RefManager::Acquire(apObject);
            pObject = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};


class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > kMessages;   // +0x08
    InitializedSpinLock kLock;                                                    // +0x30
};

class MovementPlannerAgentWarp
{
public:
    virtual ~MovementPlannerAgentWarp();
    virtual void ResetStateToIdle();

    char cUnk08[0x70];
    BSTSmartPointer<BSActorPathingMessageQueue> spIncomingQueue;   // +0x78
    BSTSmartPointer<BSActorPathingMessageQueue> spOutgoingQueue;   // +0x80
    char cUnk88[0x8];
    unsigned int eState;                                           // +0x90
    char cUnk94[0xC];
    bool bUnkA0;
};

// src: PC_PDB_2019 0x140f3dd00
void MovementPlannerAgentWarp::ResetStateToIdle()
{
    if (eState == 2)
    {
        spIncomingQueue = new BSActorPathingMessageQueue;
        spOutgoingQueue = new BSActorPathingMessageQueue;
    }
    bUnkA0 = false;
    eState = 0;
}
}   // namespace ns_MovementPlannerAgentWarp_ResetStateToIdle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142aaf970  game/ai/movement/MovementPlannerAgentWarp.cpp:48
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S19_MovementPlannerAgentWarp;
extern BSFixedString typeString_MovementPlannerAgentWarp;
extern void* autoRegisterMovementPathManagerAgentFailSafeWarp;
extern const void* AutoRegisterFactory_vftable_MovementPlannerAgentWarp;
extern const void* AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_vftable;
void atexit_MovementPlannerAgentWarp_QClassAgentType_typeString();
void atexit_autoRegisterMovementPathManagerAgentFailSafeWarp();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>.
// src: PC_PDB_2019 0x142aaf970
int InitMovementPlannerAgentWarpCreator() {
    {
        if ((S19_MovementPlannerAgentWarp & 1) == 0) {
            S19_MovementPlannerAgentWarp |= 1;
            new (&typeString_MovementPlannerAgentWarp) BSFixedString("FailSafe Warp");
            atexit(atexit_MovementPlannerAgentWarp_QClassAgentType_typeString);
        }
        autoRegisterMovementPathManagerAgentFailSafeWarp = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPlannerAgentWarp));
        void* creator = &autoRegisterMovementPathManagerAgentFailSafeWarp;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementPlannerAgentWarp, creator);
        autoRegisterMovementPathManagerAgentFailSafeWarp = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementPlannerAgentWarp_vftable));
        MovementAgent::RegisterSaveType(139, typeString_MovementPlannerAgentWarp);
    }
    return atexit(atexit_autoRegisterMovementPathManagerAgentFailSafeWarp);
}
