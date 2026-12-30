// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "Actor.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTSingletonSDM.h"
#include "types/RangeFollowerInfo.h"

// @f4 0x140017bb0  shared/ai/BGSProcedureRange.cpp:1597
namespace ns_BGSProcedureRangeExecState_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~BSTSmartPointer();
    T* pointer;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct ExecArray {
    ExecArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A BSTArray with room for a few items inside it.  src: PC_PDB_2019 (class name BSTSmallArray); layout src: reasoned
struct SmallArray {
    SmallArray() : capacity(0x80000000) { BSTArrayBase_ctor(&base); }
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[0x18];
    };
    BSTArrayBase base;
};
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// A value that is -1 until set.  src: reasoned (the first parameter is built by its own constructor)
struct DefaultFloat {
    DefaultFloat() : value(-1.0f) {}
    float value;
};
// The speeds and rotation rates an actor moves with (-1: the default).  src: PC_PDB_2019 (class name); layout src:
// reasoned
class MovementParameters : public BSIntrusiveRefCounted {
public:
    MovementParameters() : speedRun(-1.0f), speedSprint(-1.0f), speedSneak(-1.0f),
                           rotateWalk(-1.0f), rotateRun(-1.0f), rotateSprint(-1.0f) {}
    virtual ~MovementParameters();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t padC;
    DefaultFloat speedWalk;
    float speedRun, speedSprint, speedSneak, rotateWalk, rotateRun, rotateSprint;
};
// An actor's queue of pathing messages, with its lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    SmallArray messages;     // +08
    BSReadWriteLock lock;    // +30
};

// A place a path can start or end.  src: PC_PDB_2019 (class name); size src: reasoned
class BSPathingLocation {
public:
    // src: PC_PDB_2019 (bound name)
    BSPathingLocation();
    ~BSPathingLocation();
    void* data00;
    uint8_t pad08[0x28];
};
// Moves a companion next to the player when it falls too far behind.  src: PC_PDB_2019 (class name); size src:
// reasoned
class CompanionWarpUtil {
public:
    // src: PC_PDB_2019 (bound names)
    CompanionWarpUtil();
    void Initialize(uint32_t a, float b, uint32_t c, bool d);
    uint8_t pad00[0xC];
};
namespace BSRandom {
    // A random number between low and high.  src: PC_PDB_2019 (bound name)
    float Float(float low, float high);
}
// A setting and constants the range procedure reads.  src: reasoned
extern float AITimer_fTimer;
extern const uint32_t uRangingCompanionFailsBeforeWarpAttempt_uValue_str;
extern const float fRangingCompanionFailsAtDistanceRatio_uValue_str;

// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class MovementMessageUpdateRequestImmediate;

class NiNode;
class TESObjectREFR;
class BSPathingRequest;
class BSPathingSolution;
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
// A handle to an actor.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct ActorHandle {
    ActorHandle() : iHandle(0) {}
    uint32_t iHandle;
};
// A point in AI time; -FLT_MAX when unset.  src: PC_PDB_2019 (class name); layout src: reasoned
struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38f) {}
    float fTime;
};
// A point on the navmesh.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSNavmeshWaypoint {
    uint8_t pad00[0xC];
    uint16_t usTriangle;
    uint8_t pad0E[6];
};

// The state of a running Range procedure.  src: PC_PDB_2019 (class name, bases and layout)
class BGSProcedureRangeExecState : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureRangeExecState();
    virtual ~BGSProcedureRangeExecState();

    // What the actor is doing.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum RANGE_STATE {
        kRangeState_0 = 0
    };
    // Where the actor is heading.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum DESTINATION_MODE {
        kDestination_2 = 2
    };

    NiPointer<NiNode> spWaypointGeometry;                               // +10
    BSPathingLocation CurrentTargetLocation;                            // +18
    ExecArray ValidWaypoints;                                           // +48
    ExecArray InvalidWaypoints;                                         // +60
    BSNavmeshWaypoint CurrentWaypoint;                                  // +78
    CompanionWarpUtil WarpUtil;                                         // +8C
    float fLastWaypointEvalTime;                                        // +98
    ActorHandle hActor;                                                 // +9C
    BSTSmartPointer<BSPathingRequest> spRequest;                        // +A0
    BSTSmartPointer<MovementParameters> spParameters;                   // +A8
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;                      // +B0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;    // +B8
    RANGE_STATE eState;                                                 // +C0
    DESTINATION_MODE eDestination;                                      // +C4
    BSTSmartPointer<BSPathingSolution> spSolution;                      // +C8
    int32_t iSpliceStartIndex;                                          // +D0
    int32_t iSpliceEndIndex;                                            // +D4
    AITimeStamp MovementTimer;                                          // +D8
    AITimeStamp GoToLeaderCooldown;                                     // +DC
    AITimeStamp SideSwitchCooldown;                                     // +E0
    NiPoint3 IdleWanderPoint;                                           // +E4
    bool bDoSplice;                                                     // +F0
    bool bPreferRightSide;                                              // +F1
    bool RequiresDirectPathFromLeader;                                  // +F2
    bool IsVisible;                                                     // +F3
    NiPointer<TESObjectREFR> spLeaderRef;                               // +F8
};

// Builds the state with the default movement parameters and an empty message queue, then picks a random first
// movement time and sets up the companion warp.
// src: PC_PDB_2019 0x140017bb0
BGSProcedureRangeExecState::BGSProcedureRangeExecState()
    : spParameters(new MovementParameters), spMessageQueue(new BSActorPathingMessageQueue), eState(kRangeState_0),
      eDestination(kDestination_2), bPreferRightSide(true), RequiresDirectPathFromLeader(false), IsVisible(true)
{
    CurrentWaypoint.usTriangle = 0xffff;
    fLastWaypointEvalTime = -3.402823466e+38f;
    float delay = BSRandom::Float(1.0f, 3.0f);
    MovementTimer.fTime = AITimer_fTimer + delay;
    WarpUtil.Initialize(uRangingCompanionFailsBeforeWarpAttempt_uValue_str, fRangingCompanionFailsAtDistanceRatio_uValue_str, 2, true);
}
}   // namespace ns_BGSProcedureRangeExecState_ctor

// @f4 0x1400189c0  shared/ai/BGSProcedureRange.cpp:1923
namespace ns_BGSProcedureRangeExecState_UpdateInvalidWaypoints {
// A 3-float point with member-wise copy.  src: PC_PDB_2019 (NiPoint3)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 (BSNavmeshWaypoint)
struct BSNavmeshWaypoint {
    NiPoint3 Position;
    uint16_t usTriangleIndex;
    uint32_t uiFlags;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

extern float real_41700000;

// src: PC_PDB_2019 0x1400189c0
class BGSProcedureRangeExecState {
public:
    // A waypoint and when it was found invalid.  src: PC_PDB_2019 (BGSProcedureRangeExecState::WaypointRecord)
    struct WaypointRecord {
        float fHeuristicScore;
        float fTime;
        BSNavmeshWaypoint Waypoint;
    };

    // A position in a waypoint array.
    class Iterator {
    public:
        explicit Iterator(WaypointRecord* item) : item(item) {}
        WaypointRecord& operator*() const { return *item; }
        Iterator& operator++()
        {
            ++item;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return item != other.item; }

        WaypointRecord* item;
    };

    // A BSTArray<WaypointRecord>.
    struct WaypointArray {
        WaypointArray()
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
        }
        explicit WaypointArray(uint32_t count)
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
            Reserve(count);
        }
        ~WaypointArray()
        {
            if (allocator.data) {
                allocator.Deallocate();
                base.size = 0;
            }
            BSTArrayBase_dtor(&base);
            BSTArrayHeapAllocator_dtor(&allocator);
        }

        WaypointRecord* Data() const { return static_cast<WaypointRecord*>(allocator.data); }

        Iterator begin() const
        {
            WaypointRecord* first;
            if (base.size == 0) {
                first = nullptr;
            } else {
                first = Data();
            }
            return Iterator(first);
        }
        Iterator end() const
        {
            WaypointRecord* last;
            if (base.size == 0) {
                last = nullptr;
            } else {
                last = Data() + base.size;
            }
            return Iterator(last);
        }

        void Reserve(uint32_t count)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            BSTArrayBase_InitialReserve(&base, functor, count, sizeof(WaypointRecord));
        }

        void Add(const WaypointRecord& item)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(WaypointRecord));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (Data() + index) WaypointRecord(item);
            }
        }

        bool BSTArray_CopyTo_BGSProcedureRangeExecState(WaypointArray& arDestArray) const;

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    void UpdateInvalidWaypoints(float afCurrentTime);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t spWaypointGeometry;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t CurrentTargetLocation_pNavMesh;
    uint64_t CurrentTargetLocation_pNavMeshes;
    uint64_t CurrentTargetLocation_spCell_pPtr;
    uint64_t unk40;
    WaypointArray ValidWaypoints;
    WaypointArray InvalidWaypoints;
};

// Drops the invalid waypoints that have been invalid long enough to try again.
// src: PC_PDB_2019 0x1400189c0
void BGSProcedureRangeExecState::UpdateInvalidWaypoints(float afCurrentTime)
{
    WaypointArray temp(InvalidWaypoints.base.size);
    for (auto& record : InvalidWaypoints) {
        if (!(afCurrentTime - record.fTime >= real_41700000)) {
            temp.Add(record);
        }
    }
    temp.BSTArray_CopyTo_BGSProcedureRangeExecState(InvalidWaypoints);
}
}   // namespace ns_BGSProcedureRangeExecState_UpdateInvalidWaypoints

// @f4 0x14001a3b0  shared/ai/BGSProcedureRange.cpp:2300
namespace ns_BGSRangeFormationsSingleton_AddFollower {
// src: PC_PDB_2019 0x14001a3b0 (Shared/AI/BGSProcedureRange.cpp)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}


// Holds a write lock for its scope.
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};


template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    bool operator==(const BSPointerHandle& aRhs) const { return this->uiHandle == aRhs.uiHandle; }
};

typedef BSPointerHandle<Actor> ActorHandle;

// The allocator part of a BSTArray, built by its out-of-line constructor.
struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

// The count part of a BSTArray, built by its out-of-line constructor.
struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocatorPart, BSTArrayBasePart {
};


class RangeLeaderInfo {
public:
    RangeLeaderInfo() : fMaxDistance(-FLT_MAX) {}

    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing);

    float fMaxDistance;                       // 00
    BSTArray<RangeFollowerInfo*> Followers;   // 08
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
};


template <class Key, class Value>
class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(Entry* apTable, unsigned int aHashValue, const Key& aKey, const Value& aValue, const NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_RangeLeaderInfo();

    uint32_t unk00;        // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0C
    Entry* pTerminator;    // 10
    uint64_t unk18;        // 18
    Entry* pTable;         // 20
};

// The value-level operations of a scatter table.
template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<Key, Value> {
public:
    typedef BSTScatterTableKernel<Key, Value> Kernel;

    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey.uiHandle, 0);
        return hash;
    }
    bool GetAt(const Key& aKey, Value& arValue) const
    {
        unsigned int hash = CalculateHash(aKey);
        const typename Kernel::Entry* entry = Kernel::GetAt(this->pTable, hash, aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    __forceinline void SetAt(const Key& aKey, Value aValue)
    {
        unsigned int hash = CalculateHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSProcedureRange_2(this->pTable, hash, aKey, aValue, functor))
            this->BSTScatterTableBase_Rehash_RangeLeaderInfo();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};



class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing);

    BSReadWriteLock MapsLock;                                      // 04
    uint32_t unk0c;
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

// src: PC_PDB_2019 0x14001a3b0
void BGSRangeFormationsSingleton::AddFollower(ActorHandle ahFollower, ActorHandle ahLeader, int aiGroup, float afRowSpacing)
{
    MemoryContextScope context(0x6d);
    BSAutoWriteLock lock(&MapsLock);
    RangeLeaderInfo* pinfo = 0;
    LeaderInfoMap.GetAt(ahLeader, pinfo);
    if (!pinfo) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(RangeLeaderInfo), 0, false);
        pinfo = memory ? new (memory) RangeLeaderInfo : 0;
        LeaderInfoMap.SetAt(ahLeader, pinfo);
    }
    pinfo->AddFollower(ahFollower, ahLeader, aiGroup, afRowSpacing);
}
}   // namespace ns_BGSRangeFormationsSingleton_AddFollower

// @f4 0x140022920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Create {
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

class BGSProcedureRange : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureRange();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureRange_IProcedure_Create()
{
    return new BGSProcedureRange();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureRange_IProcedure_Create
