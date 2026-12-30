// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingSolution.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/MovementAgent.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingDoor.h"
#include "types/MovementAvoidBoxManager.h"
#include "shared/IMovementControllerRegisterInterface.h"

// @f4 0x14254b210  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:79
namespace ns_MovementPathManagerAgentAvoidBox_ctor {

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BSReadWriteLock, bscore/bsreadwritelock.h; uiLock is volatile-qualified in the PDB)
class BSReadWriteLock
{
public:
    BSReadWriteLock();   // 0x141b10910

    unsigned int uiWriterThread;     // 0x0
    volatile unsigned int uiLock;    // 0x4
};

// src: PC_PDB_2019 (BSPathingLocation, bspathfinding/bspathinglocation.h, 0x30)
class BSPathingLocation
{
public:
    BSPathingLocation();   // 0x142488da0

    NiPoint3 Location;                                                    // 0x00
    const BSNavmeshInfo* pNavMesh;                                        // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;  // 0x18
    BSTSmartPointer<BSPathingCell> spCell;                                // 0x20
    unsigned short usTriangle;                                            // 0x28
    unsigned char uiFlags;                                                // 0x2a
    unsigned char uiClientData;                                           // 0x2b
};

// src: PC_PDB_2019 (MovementAvoidBoxQuery, 0x40); member names after the location: reasoned
class MovementAvoidBoxQuery
{
public:
    MovementAvoidBoxQuery() : fMaxX(FLT_MAX), fMaxY(FLT_MAX), fMaxZ(FLT_MAX) {}

    BSPathingLocation Location;   // 0x00
    float fMaxX;                  // 0x30
    float fMaxY;                  // 0x34
    float fMaxZ;                  // 0x38
};

// src: PC_PDB_2019 (MovementAvoidBoxResultSignal, 0x18; Set 0x142531d00); member names reasoned
class MovementAvoidBoxResultSignal
{
public:
    enum RESULT_TYPE
    {
        RT_NONE = -1   // src: reasoned name
    };

    // src: PC_PDB_2019 (MovementAvoidBoxResultSignal::Result)
    struct Result
    {
        Result() : eResult(RT_NONE) {}

        RESULT_TYPE eResult;          // 0x00
        BSTSmartPointer<void> spData; // 0x08
    };

    MovementAvoidBoxResultSignal() : iState(0) {}

    Result kResult;         // 0x00
    volatile long iState;   // 0x10; Set (0x142531d00) works on it with lock cmpxchg / xchg. volatile: no PDB citation found yet
};

// src: PC_PDB_2019 (MovementAgent, 0x18)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiAgentData[4];   // 0x08
};

// src: PC_PDB_2019 (IMovementPathManagerAgent)
struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

// src: PC_PDB_2019 (MovementPathManagerAgent, 0x20)
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent
{
public:
    MovementPathManagerAgent();   // 0x1424fee40
};

// src: PC_PDB_2019 (MovementPathManagerAgentAvoidBox, 0xb8)
class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent
{
public:
    enum STATE
    {
        S_NONE = 0   // src: reasoned name
    };

    MovementPathManagerAgentAvoidBox();
    virtual ~MovementPathManagerAgentAvoidBox();
    virtual void Activate();
    virtual void ClearPath();

    unsigned int MyID;                                           // 0x20
    IMovementControllerRegisterInterface* pRegisterInterface;    // 0x28
    STATE eState;                                                // 0x30
    float fNormalizedDeceleration;                               // 0x34
    MovementAvoidBoxQuery AvoidBoxQuery;                         // 0x38
    MovementAvoidBoxResultSignal AvoidBoxResult;                 // 0x78
    BSReadWriteLock Lock;                                        // 0x90
    BSTSmartPointer<BSPathingDoor> spLastDoor;                   // 0x98
    BSTSmartPointer<BSPathingLockData> spLockData;               // 0xa0
    BSTSmartPointer<BSPathingSolution> spPathingSolution;        // 0xa8
    bool bCanOpenDoors;                                          // 0xb0
};

// src: PC_PDB_2019 0x14254b210
MovementPathManagerAgentAvoidBox::MovementPathManagerAgentAvoidBox()
    : MyID(0)
    , pRegisterInterface(0)
    , eState(S_NONE)
    , fNormalizedDeceleration(0.0f)
{
}
}   // namespace ns_MovementPathManagerAgentAvoidBox_ctor

// @f4 0x14254b6d0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:882
namespace ns_MovementPathManagerAgentAvoidBox_ClearPath {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pointer, bool aligned);
};

class BSPathingSolution {
public:
    ~BSPathingSolution();
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    volatile long refCount;
};

#pragma comment(linker, "/alternatename:??1BSPathingSolution@@QEAA@XZ=??1Container@@QEAA@XZ")

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long refCount;
};

class MovementAvoidBoxPath {
public:
    virtual ~MovementAvoidBoxPath();
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
    template <class T> static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer()
    {
        if (pointer)
            Policy::Release(pointer);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pointer;
        T* previous = pointer;
        if (next != previous) {
            if (next)
                Policy::Acquire(next);
            pointer = next;
            if (previous)
                Policy::Release(previous);
        }
        return *this;
    }

    void reset()
    {
        T* previous = pointer;
        if (previous) {
            pointer = nullptr;
            Policy::Release(previous);
        }
    }

private:
    T* pointer;
};

class MovementAvoidBoxResultSignal {
public:
    enum RESULT_TYPE { kNoResult = 0 };

    struct Result {
        RESULT_TYPE type;
        BSTSmartPointer<MovementAvoidBoxPath> path;
    };

    bool TakeResult(Result& output)
    {
        const bool ready = _InterlockedCompareExchange(&signalState, kReading, kComplete) == kComplete;
        if (ready) {
            output = result;
            _InterlockedExchange(&signalState, kEmpty);
        }
        return ready;
    }

private:
    enum { kReading = -1, kEmpty = 0, kComplete = 1 };
    Result result;
    volatile long signalState;
};




extern "C" bool bUseActorAvoidBox_uValue_str;
extern "C" MovementAvoidBoxManager* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;


struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual void ClearPath() = 0;
};

class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {
protected:
    unsigned int agentId;
    void* movementController;
};

class MovementPathManagerAgentAvoidBox : public MovementPathManagerAgent {
public:
    virtual void ClearPath();

private:
    enum QueryState { kIdle, kPending };
    QueryState queryState;
    float queryTime;
    unsigned char avoidanceLocation[0x30];
    float stopDistance;
    float stopTime;
    float avoidanceAngle;
    MovementAvoidBoxResultSignal resultSignal;
    BSReadWriteLock pathLock;
    BSTSmartPointer<BSPathingDoor> currentDoor;
    BSTSmartPointer<BSPathingDoor> pendingDoor;
    BSTSmartPointer<BSPathingSolution> alternatePath;
};

// src: PC_PDB_2019 0x14254b6d0
void MovementPathManagerAgentAvoidBox::ClearPath()
{
    if (!bUseActorAvoidBox_uValue_str)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(pathLock);
    if (queryState == kPending) {
        MovementAvoidBoxManager* manager = BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
        if (manager && !manager->RemoveOperation(agentId)) {
            MovementAvoidBoxResultSignal::Result dummy;
            resultSignal.TakeResult(dummy);
        }
    }
    queryState = kIdle;
    currentDoor.reset();
    alternatePath.reset();
}
}   // namespace ns_MovementPathManagerAgentAvoidBox_ClearPath

// @f4 0x14254c130  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:508
#pragma push_macro("CurrentlyMoving")
#pragma push_macro("FindClosestPointOnPathXY")
#pragma push_macro("GetClosedDoorClosestToPoint")
#pragma push_macro("ValidateDoorBetweenPoints")
namespace ns_MovementPathManagerAgentAvoidBox_DoMinimalDoorUpdate {
extern const __m128 DirectX_g_XMInfinity;
extern float fMaxDistanceToOpenDoor_uValue_str;

static inline __m128 Dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, 0x99);
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

static inline __m128 Normalize(__m128 v) {
        __m128 dot = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(dot, dot, 0x99);
        dot = _mm_add_ss(dot, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        dot = _mm_add_ss(dot, yz);
        dot = _mm_shuffle_ps(dot, dot, 0);
        __m128 length = _mm_sqrt_ps(dot);
        __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        return _mm_and_ps(_mm_and_ps(_mm_div_ps(v, length), nonzero), finite);
}

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    __m128 Load() const { return _mm_load_ps(&x); }
    void Unitize() { _mm_store_ps(&x, Normalize(Load())); }

    NiPoint3A operator-(const NiPoint3A& other) const { NiPoint3A delta; _mm_store_ps(&delta.x, _mm_sub_ps(Load(), other.Load())); return delta; }
    float Dot(const NiPoint3A& other) const { return _mm_cvtss_f32(Dot3(Load(), other.Load())); }
    float w;
};
class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void GetType(); virtual void Write(); virtual void Read(); virtual void FixupNumericID();
    virtual void IsEqual(); virtual void GetSpace(); virtual void GetBhkWorld(); virtual void QValid();
    virtual bool HasDoors() const;
    long uiRefCount;
};
class BSNavmesh { public: virtual ~BSNavmesh(); long uiRefCount; };
class BSPathingDoor { public: virtual ~BSPathingDoor(); long uiRefCount; };
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && !_InterlockedDecrement(&old->uiRefCount)) delete old;
    }
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>&) const;
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class IMovementState {
public:
    virtual void Slot00(); virtual void DoGetNumericID();
    virtual void GetLocation(BSPathingLocation&) const;
    void GetDirectionVector(NiPoint3&, bool) const;
};
class BSPathingSolution {
public:
    bool IsValid() const;
    bool FindPointOnPath(float, float, bool, float&, NiPoint3A&, float) const;
};
class MovementPathManagerAgentAvoidBox {
    char movementBase[16];
    IMovementState* pMovementState;
    char agentData[144];
    BSPathingSolution* spPathingSolution;
    bool ProcessDoorOnPath(BSTSmartPointer<BSPathingDoor>&, const IMovementQueryPathFollowing*);
    bool DoMinimalDoorUpdate();
};
#define CurrentlyMoving IMovementState_RequestedMoving
#define FindClosestPointOnPathXY BSPathingSolution_FindClosestPointOnPath
#define GetClosedDoorClosestToPoint BSNavmesh_GetClosedDoorClosestToPoint
#define ValidateDoorBetweenPoints IsClosedDoorOnPath_ValidateDoorBetweenPoints
extern bool CurrentlyMoving(const IMovementState*);
extern void FindClosestPointOnPathXY(BSPathingSolution*, const NiPoint3&, float, float&, NiPoint3&);
extern bool GetClosedDoorClosestToPoint(BSNavmesh*, const NiPoint3A&, float, BSTSmartPointer<BSPathingDoor>&, NiPoint3&);
extern bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>&, const NiPoint3A&, const NiPoint3A&);

// src: PC_PDB_2019 0x14254c130
bool MovementPathManagerAgentAvoidBox::DoMinimalDoorUpdate()
{
    bool result = false;
    BSPathingLocation currentLocation;
    pMovementState->GetLocation(currentLocation);
    BSTSmartPointer<BSPathingCell> spCell = currentLocation.GetCell();
    BSTSmartPointer<BSNavmesh> spnavmesh;
    if (spCell.ptr && spCell.ptr->HasDoors() && currentLocation.GetNavMesh(spnavmesh) && CurrentlyMoving(pMovementState)) {
        NiPoint3A currentPoint(currentLocation.Location);
        if (spPathingSolution && spPathingSolution->IsValid()) {
            float distance = fMaxDistanceToOpenDoor_uValue_str;
            NiPoint3A forwardPoint, forwardDirection;
            pMovementState->GetDirectionVector(forwardDirection, true);
            forwardDirection.Unitize();
            float retParam;
            FindClosestPointOnPathXY(spPathingSolution, currentPoint, 0.0f, retParam, forwardPoint);
            spPathingSolution->FindPointOnPath(retParam, distance, true, retParam, forwardPoint, 1.0f);
            if ((currentPoint - forwardPoint).Dot(forwardDirection) > 0.0f) {
                NiPoint3A doorLoc;
                BSTSmartPointer<BSPathingDoor> spdoor;
                if (GetClosedDoorClosestToPoint(spnavmesh.ptr, currentPoint, distance, spdoor, doorLoc) &&
                    ValidateDoorBetweenPoints(spdoor, currentLocation.Location, forwardPoint) &&
                    ProcessDoorOnPath(spdoor, 0))
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_MovementPathManagerAgentAvoidBox_DoMinimalDoorUpdate
#pragma pop_macro("CurrentlyMoving")
#pragma pop_macro("FindClosestPointOnPathXY")
#pragma pop_macro("GetClosedDoorClosestToPoint")
#pragma pop_macro("ValidateDoorBetweenPoints")

// @f4 0x14254cce0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:263
namespace ns_SkipJumpNode_operator_call {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation&);
    unsigned char storage[0x30];
};

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual void Unknown08();
    virtual unsigned int GetMessageType() const;
    long refCount;
};

class MovementMessageJump {
public:
    static unsigned int GetClassType();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* action = ptr;
        if (action && !_InterlockedDecrement(&action->refCount))
            delete action;
    }
    T* ptr;
};

class BSPathingNode {
public:
    bool GetActionAtNode(BSTSmartPointer<MovementMessage>&) const;
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

namespace {
class SkipJumpNode {
public:
    virtual ~SkipJumpNode();
    virtual BSContainer::ForEachResult operator()(const BSPathingNode&, float, float);
    float threshold;
    BSPathingLocation& location;
    NiPoint3& tangent;
    bool skipJump;
};

// src: PC_PDB_2019 0x14254cce0
BSContainer::ForEachResult SkipJumpNode::operator()(const BSPathingNode& arNode, float, float afDistance)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (skipJump) {
        if (afDistance > threshold) {
            location = arNode.Location;
            tangent = arNode.Tangent;
            result = BSContainer::kStop;
        } else {
            skipJump = false;
        }
    } else if (afDistance > threshold) {
        result = BSContainer::kStop;
    } else {
        BSTSmartPointer<MovementMessage> spactionAtNode;
        skipJump = arNode.GetActionAtNode(spactionAtNode) &&
                   spactionAtNode.ptr->GetMessageType() == MovementMessageJump::GetClassType();
    }
    return result;
}
}
}   // namespace ns_SkipJumpNode_operator_call

// @f4 0x142b3eb80  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:62
namespace ns_init_autoRegisterMovementPathManagerAgentAvoidBox {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};


extern "C" {
extern uint32_t S4_MovementPathManagerAgentAvoidBox;
extern BSFixedString typeString_MovementPathManagerAgentAvoidBox;
extern void* autoRegisterMovementPathManagerAgentAvoidBox;
extern const void* AutoRegisterFactory_vftable_MovementPathManagerAgentAvoidBox;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentAvoidBox;
void atexit_MovementPathManagerAgentAvoidBox_QClassAgentType_typeString();
void atexit_autoRegisterMovementPathManagerAgentAvoidBox();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentAvoidBox>.
// src: PC_PDB_2019 0x142b3eb80
int InitMovementPathManagerAgentAvoidBoxCreator() {
    {
        if ((S4_MovementPathManagerAgentAvoidBox & 1) == 0) {
            S4_MovementPathManagerAgentAvoidBox |= 1;
            new (&typeString_MovementPathManagerAgentAvoidBox) BSFixedString("Avoid Box");
            atexit(atexit_MovementPathManagerAgentAvoidBox_QClassAgentType_typeString);
        }
        autoRegisterMovementPathManagerAgentAvoidBox = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPathManagerAgentAvoidBox));
        void* creator = &autoRegisterMovementPathManagerAgentAvoidBox;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementPathManagerAgentAvoidBox, creator);
        autoRegisterMovementPathManagerAgentAvoidBox = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentAvoidBox));
        MovementAgent::RegisterSaveType(16, typeString_MovementPathManagerAgentAvoidBox);
    }
    return atexit(atexit_autoRegisterMovementPathManagerAgentAvoidBox);
}
}   // namespace ns_init_autoRegisterMovementPathManagerAgentAvoidBox

// @f4 0x142b3eca0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:69
namespace ns_init_bAvoidBoxTriggersFailure {
// src: PC_PDB_2019 0x142b3eca0: bAvoidBoxTriggersFailure. One definition, two functions: its dynamic initializer 0x142b3eca0 and its atexit
// destructor 0x142c03b10.
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
}   // namespace ns_init_bAvoidBoxTriggersFailure

// @f4 0x142b3ed00  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:67
namespace ns_init_bUseActorAvoidBox {
// src: PC_PDB_2019 0x142b3ed00: bUseActorAvoidBox. One definition, two functions: its dynamic initializer 0x142b3ed00 and its atexit
// destructor 0x142c03b50.
SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
}   // namespace ns_init_bUseActorAvoidBox

// @f4 0x142c03b10
namespace ns_atexit_bAvoidBoxTriggersFailure {
// src: PC_PDB_2019 0x142b3eca0: bAvoidBoxTriggersFailure. One definition, two functions: its dynamic initializer 0x142b3eca0 and its atexit
// destructor 0x142c03b10.
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
}   // namespace ns_atexit_bAvoidBoxTriggersFailure

// @f4 0x142c03b50
// src: PC_PDB_2019 0x142b3ed00: bUseActorAvoidBox. One definition, two functions: its dynamic initializer 0x142b3ed00 and its atexit
// destructor 0x142c03b50.
SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);

// @f4 0x142c03b90
// src: PC_PDB_2019 0x142b3ed60: fDefaultAvoidBoxAvoidNodeRadiusSC. One definition, two functions: its dynamic initializer 0x142b3ed60 and its atexit
// destructor 0x142c03b90.
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);

// @f4 0x142c03bd0
// src: PC_PDB_2019 0x142b3edf0: fMaxDistanceToOpenDoor. One definition, two functions: its dynamic initializer 0x142b3edf0 and its atexit
// destructor 0x142c03bd0.
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);
