// Functions of bspathfinding/MovementAgentPathFollowerFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementQueryFlight.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementQueryState.h"
#include "shared/IMovementSetState.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "BSPathingLocation.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BSPathingNode.h"
#include "types/BSBezierCurve.h"
#include "types/ScrapHeap.h"

// @f4 0x14253fb90  bspathfinding/MovementAgentPathFollowerFlight.cpp:79
namespace ns_MovementAgentPathFollowerFlight_ctor {
class IMovementState;
class MovementAgent {
public:
    MovementAgent();
    virtual ~MovementAgent();

private:
    unsigned int agentFlags;
    const IMovementState* movementState;
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

private:
    T* pointer;
};

class BSBezierCurve {
public:
    BSBezierCurve();

private:
    struct CurveArray : BSTArrayHeapAllocator, BSTArrayBase {};
    CurveArray controlPoints;
    CurveArray arcLengths;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern "C" const NiPoint3 NiPoint3_INFINITY_POINT3;

struct BSPathingFaceTarget {
    unsigned int mode;
    NiPoint3 target;
    float angle;
    float angleTolerance;
    float distanceTolerance;

    BSPathingFaceTarget()
        : mode(0), target(NiPoint3_INFINITY_POINT3), angle(0.0f), angleTolerance(FLT_MAX), distanceTolerance(FLT_MAX)
    {}
};

class MovementAgentPathFollowerFlight : public MovementAgent,
                                       public IMovementSetState,
                                       public IMovementQueryState,
                                       public IMovementPlannerAgent,
                                       public IMovementPathManagerAgent,
                                       public IMovementHandlerAgent,
                                       public IMovementQueryPathFollowing,
                                       public IMovementQueryFlight {
public:
    MovementAgentPathFollowerFlight();
    ~MovementAgentPathFollowerFlight();

private:
    struct StateData {
        unsigned long long flags;
        StateData() : flags(0) {}
    } State;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fApproximateSolutionDistance, fSolutionDistanceTraveled;
    unsigned int uiCurPathNodeIndex, uiLastPathNodeIndex;
    BSBezierCurve Curve;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    BSPathingFaceTarget CurrentFaceTarget;
};

// src: PC_PDB_2019 0x14253fb90
MovementAgentPathFollowerFlight::MovementAgentPathFollowerFlight()
    : State(), fApproximateSolutionDistance(0.0f),
      fSolutionDistanceTraveled(0.0f), uiCurPathNodeIndex(0), uiLastPathNodeIndex(0),
      MyID(0), pRegisterInterface(nullptr), Lock(BSReadWriteLock())
{}
}   // namespace ns_MovementAgentPathFollowerFlight_ctor

// @f4 0x142540450  bspathfinding/MovementAgentPathFollowerFlight.cpp:343
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// src: modding community
template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// Reference-counted object with a virtual destructor; the count sits after the vtable.
class UnkRefCounted28 {
public:
    virtual ~UnkRefCounted28();

    uint32_t refCount;
};

// Reference-counted container kept on the engine heap; the count is its first field.
class Container {
public:
    ~Container();

    static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

    uint32_t refCount;
};

// Counted reference; the object is deleted when its count drops to zero.
template <class T>
class UnkSmartPointer {
public:
    UnkSmartPointer& operator=(T* rhs)
    {
        T* old = object;
        if (old != rhs) {
            object = rhs;
            if (old) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount)) == 0)
                    delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct ArrayPair {
    void Clear();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class Unk {
public:
    void MovementAgentPathFollowerFlight_ClearPath();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    UnkSmartPointer<UnkRefCounted28> unk28;
    UnkSmartPointer<Container> unk30;
    uint64_t unk38;
    uint64_t unk40;
    ArrayPair unk48;
    BSReadWriteLock lock;
};

// Under the write lock, releases both held objects and empties the containers.
void Unk::MovementAgentPathFollowerFlight_ClearPath()
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> guard(lock);
    unk28 = 0;
    unk30 = 0;
    unk20 = 0;
    unk48.Clear();
    unk38 = 0;
    unk24 = 0;
}

// @f4 0x142540a00  bspathfinding/MovementAgentPathFollowerFlight.cpp:433
namespace ns_MovementAgentPathFollowerFlight_CalculateAnticipatedLocation {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class IMovementState
{
public:
    virtual void v0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual float GetScale();   // 0x38
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Path
{
    char pad00[0xa0];
    uint32_t count;             // 0xa0
};

bool BSPathingSolution_ComputeApproxLocationForDistance(Path* path, float a, float b, float* out, void* extra) throw();

struct Segment
{
    float BSBezierCurve_QApproximateLength() throw();
    void BSBezierCurve_GetPositionAtDistance(float v, void* extra) throw();
    char pad[8];
};

struct MovementAgentPathFollowerFlight
{
    char pad00[0x10];
    uint32_t state;                     // 0x10
    float base;                         // 0x14
    char pad18[0x20 - 0x18];
    Path* path;               // 0x20
    char pad28[0x30 - 0x28];
    uint32_t numPoints;                 // 0x30
    char pad34[0x38 - 0x34];
    Segment segment;          // 0x38
    char pad40[0x78 - 0x40];
    BSReadWriteLock Curve;     // 0x78

    bool MovementAgentPathFollowerFlight_CalculateAnticipatedLocation(float step, void* extra);
};

bool MovementAgentPathFollowerFlight::MovementAgentPathFollowerFlight_CalculateAnticipatedLocation(float afTime, void* arRetPoint)
{
    BSAutoWriteLock guard(&Curve);
    bool result = false;
    if (state == 1 && path && path->count > 0)
    {
        IMovementState* owner = *(IMovementState**)((char*)this - 0x30);
        float desired = owner->GetScale() * afTime + base;
        float limit = segment.BSBezierCurve_QApproximateLength();
        if (!(desired >= limit))
        {
            segment.BSBezierCurve_GetPositionAtDistance(desired, arRetPoint);
        }
        else
        {
            float fignore = 0.0f;
            BSPathingSolution_ComputeApproxLocationForDistance(path, (float)(numPoints - 1), desired - limit, &fignore, arRetPoint);
        }
        result = true;
    }
    return result;
}
}   // namespace ns_MovementAgentPathFollowerFlight_CalculateAnticipatedLocation

// @f4 0x142540b00  bspathfinding/MovementAgentPathFollowerFlight.cpp:472
namespace ns_MovementAgentPathFollowerFlight_CalculateAnticipatedLocationAndDirection {

class IMovementState {
public:
    float GetCurrentSpeed() const { return DoGetCurrentSpeed(); }

    virtual ~IMovementState();
    virtual uint32_t DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation& location) const = 0;
    virtual void DoGetLocation(NiPoint3& location) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& angles) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
};

class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    uint32_t refCount;
    const IMovementState* movementState;
};

class IMovementQueryPathFollowing {
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                          NiPoint3& direction) const = 0;
};



struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution {
public:
    bool HasPath() const { return nodes.size > 0; }
    void ComputeApproxLocationForDistance(float start, float distance, float& parameter, NiPoint3& location) const;
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;

private:
    unsigned char pathState[0x90];
    BSTArray<BSPathingNode> nodes;
};


class MovementAgentPathFollowerFlight : public MovementAgent,
                                       public IMovementSetState,
                                       public IMovementQueryState,
                                       public IMovementPlannerAgent,
                                       public IMovementPathManagerAgent,
                                       public IMovementHandlerAgent,
                                       public IMovementQueryPathFollowing,
                                       public IMovementQueryFlight {
public:
    virtual bool CalculateAnticipatedLocationAndDirection(float seconds, NiPoint3& location,
                                                          NiPoint3& direction) const;

private:
    enum State { kFollowingPath = 1 };
    State state;
    float curveDistance;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> path;
    float approximateSolutionDistance;
    float solutionDistanceTraveled;
    uint32_t currentPathNodeIndex;
    uint32_t lastPathNodeIndex;
    BSBezierCurve curve;
    uint32_t id;
    IMovementControllerRegisterInterface* registerInterface;
    mutable BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x142540b00
bool MovementAgentPathFollowerFlight::CalculateAnticipatedLocationAndDirection(float afTime, NiPoint3& arRetPoint,
                                                                                NiPoint3& arRetDirection) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(lock);
    bool found = false;
    if (state == kFollowingPath && path && path->HasPath()) {
        const float distance = movementState->GetCurrentSpeed() * afTime + curveDistance;
        const float length = curve.QApproximateLength();
        if (!(distance >= length)) {
            curve.GetPositionAtDistance(distance, arRetPoint);
            curve.GetTangentAtDistance(distance, arRetDirection);
            found = true;
        } else {
            float fnewParameter = 0.0f;
            path->ComputeApproxLocationForDistance(static_cast<float>(currentPathNodeIndex - 1), distance - length,
                                                   fnewParameter, arRetPoint);
            found = path->FindTangentOnPath(fnewParameter, arRetDirection);
        }
    }
    return found;
}
}   // namespace ns_MovementAgentPathFollowerFlight_CalculateAnticipatedLocationAndDirection

// @f4 0x142541ff0  bspathfinding/MovementAgentPathFollowerFlight.cpp:1241
namespace ns_ReadBezierCurve {
// The out-of-line constructor and destructor of the array base (see BSTArray.h).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
// BSTArrayBase::InitialReserve
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t initialCapacity, uint32_t initialSize)
    {
        BSTArrayBase_ctor(this);
        size = 0;
        uint32_t reserveCount = initialSize > initialCapacity ? initialSize : initialCapacity;
        if (InitialReserve(reserveCount)) {
            if (initialSize) {
                size = initialSize;
            }
        }
    }

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool InitialReserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase_InitialReserve(this, functor, count, sizeof(T));
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A source of saved values read one at a time.
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void ReadValue(uint32_t* value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void ReadCount(uint32_t* count);
};

// One saved record of three values.
struct Unknown_Record {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

class Unknown_Target;

void BSBezierCurve_GenerateCurve_BSScrapArray(Unknown_Target* target, BSTArray<Unknown_Record, BSScrapArrayAllocator>& records, uint32_t value);

// Reads a counted list of three-value records and a trailing value, then hands them to the target.
void ReadBezierCurve(BSPathingStreamRead* reader, Unknown_Target* arCurve)
{
    uint32_t count = 0;
    reader->ReadCount(&count);
    BSTArray<Unknown_Record, BSScrapArrayAllocator> points(count, count);
    for (uint32_t i = 0; i < count; ++i) {
        Unknown_Record& record = points[i];
        reader->ReadValue(&record.first);
        reader->ReadValue(&record.second);
        reader->ReadValue(&record.third);
    }
    uint32_t isampleCount = 0;
    reader->ReadCount(&isampleCount);
    if (count > 0) {
        BSBezierCurve_GenerateCurve_BSScrapArray(arCurve, points, isampleCount);
    }
}
}   // namespace ns_ReadBezierCurve

// @f4 0x142c03460
// src: PC_PDB_2019 0x142b3d2d0: fFlightBankScaleC. One definition, two functions: its dynamic initializer 0x142b3d2d0 and its atexit
// destructor 0x142c03460.
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);

// @f4 0x142c034a0
// src: PC_PDB_2019 0x142b3d340: fFlightDistToStopGoalForEaseInC. One definition, two functions: its dynamic initializer 0x142b3d340 and its atexit
// destructor 0x142c034a0.
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);

// @f4 0x142c034e0
// src: PC_PDB_2019 0x142b3d3b0: fFlightPathFaceTargetDistScaleC. One definition, two functions: its dynamic initializer 0x142b3d3b0 and its atexit
// destructor 0x142c034e0.
SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);

// @f4 0x142c03520
// src: PC_PDB_2019 0x142b3d420: fFlightSpeedGainC. One definition, two functions: its dynamic initializer 0x142b3d420 and its atexit
// destructor 0x142c03520.
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);

// @f4 0x142c03560
// src: PC_PDB_2019 0x142b3d490: fFlightStopGoalEaseInGainC. One definition, two functions: its dynamic initializer 0x142b3d490 and its atexit
// destructor 0x142c03560.
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);

// @f4 0x142c035a0
// src: PC_PDB_2019 0x142b3d500: fFlightStopGoalEaseInScaleC. One definition, two functions: its dynamic initializer 0x142b3d500 and its atexit
// destructor 0x142c035a0.
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);

// @f4 0x142c035e0
// src: PC_PDB_2019 0x142b3d570: fFlightTweenGainC. One definition, two functions: its dynamic initializer 0x142b3d570 and its atexit
// destructor 0x142c035e0.
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
