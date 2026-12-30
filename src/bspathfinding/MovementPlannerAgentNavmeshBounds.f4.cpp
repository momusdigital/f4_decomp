// Functions of bspathfinding/MovementPlannerAgentNavmeshBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <type_traits>
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/BSPathingSolution.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"
#include "types/MovementPathManagerUpdateData.h"
#include "shared/IMovementPlannerAgent.h"

// @f4 0x142549480  bspathfinding/MovementPlannerAgentNavmeshBounds.cpp:224
namespace ns_MovementPlannerAgentNavmeshBounds_PathManagerUpdate {
// src: RTTI and reasoned field names from the point operations
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        NiPoint3 result = {x - rhs.x, y - rhs.y, z - rhs.z};
        return result;
    }

    float SqrLength() const { return y * y + x * x + z * z; }

    void operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
    }
};


// src: PC_PDB_2019 0x142488da0, with reasoned names for the location data
class BSPathingLocation {
public:
    BSPathingLocation() throw();
    ~BSPathingLocation() throw();

    NiPoint3 position;
    unsigned int flags;
    BSPathingCell* cell;
    const BSNavmeshInfo* navmeshInfo;
    BSNavmesh* navmesh;
    unsigned short triangleIndex;
};


// src: reasoned from the write-lock operations
template <class T>
struct BSWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};


// src: PC_PDB_2019, MovementPathManagerAgentReturnData layout
struct MovementPathManagerAgentReturnData {
    enum AGENT_RESULT {
        kContinue = 0,
        kBlocked = 3
    };

    AGENT_RESULT eResult;
    BSPathingLocation FailureLocation;
    float fFailureRadius;
};

// src: RTTI and reasoned names for the relevant virtual slots
struct IMovementState {
    virtual ~IMovementState();
    virtual void GetPosition(NiPoint3&) const = 0;
    virtual void GetPathingLocation(BSPathingLocation&) const throw() = 0;

    void GetDirectionVector(NiPoint3&, bool) const throw();
    float DenormalizeSpeed(float) const throw();
    float DenormalizeAcceleration(float) const throw();
};


// src: RTTI and the virtual interface lookup
struct IMovementInterface {
    virtual ~IMovementInterface();
    virtual const BSFixedString& GetInterfaceName() const = 0;
};

class IMovementQueryPathingState : public IMovementInterface {
public:
    virtual bool HasPath() const = 0;
    virtual bool HasPendingPath() const = 0;
    virtual bool HasFailedPath() const = 0;
    virtual bool IsPathing() const throw() = 0;
};

// src: RTTI and the controller's interface lookup
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(IMovementInterface&) = 0;
    virtual void UnregisterInterface(IMovementInterface&) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const throw() = 0;
};

// src: PC_PDB_2019, MovementPlannerAgentNavmeshBounds bases
class MovementAgent {
public:
    virtual ~MovementAgent();

protected:
    unsigned int refCount;
    const IMovementState* pMovementState;
};


struct IMovementPathManagerAgent {
    virtual ~IMovementPathManagerAgent();
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData&,
                                   MovementPathManagerAgentReturnData&) = 0;
};

namespace VelocityObstacle {
class ObstaclePolygon;
}

// src: PC_PDB_2019, obstacle array Adopt specialization and inline allocator capacity
template <class T, unsigned int Count>
class BSTSmallArray;

template <>
class BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> {
public:
    template <unsigned int Count>
    void Adopt(BSTSmallArray<VelocityObstacle::ObstaclePolygon, Count>& source) throw();

private:
    unsigned int capacity;
    union {
        std::aligned_storage<0x2A0, 8>::type inlineStorage;
        VelocityObstacle::ObstaclePolygon* heapStorage;
    };
    unsigned int size;
};

// src: PC_PDB_2019, intrusive smart pointers in the agent layout
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019, operation type, with reasoned names from the completed obstacle set
class NavmeshBoundsBuildObstacleOperation {
public:
    enum RESULT {
        kComplete = 0,
        kFailed = 1
    };

    unsigned int refCount;
    BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> obstacles;
    RESULT result;
    BSPathingLocation origin;
};

namespace MovementUtils {
bool ComputeTimeAndDistanceToStop(float speed, float deceleration, float& time, float& distance) throw();
}

// src: reasoned from the interface lookup and obstacle refresh thresholds
extern const BSFixedString IMovementQueryPathFollowing_TypeString;
extern const float real_40a00000;
extern const float real_3e800000;
extern const float fNavmeshBoundsMinTimeOfImpactSC_uValue_str;

// src: PC_PDB_2019 0x142549480
class MovementPlannerAgentNavmeshBounds : public MovementAgent,
                                         public IMovementPlannerAgent,
                                         public IMovementPathManagerAgent {
public:
    virtual void PathManagerUpdate(const MovementPathManagerUpdateData& arUpdateData,
                                   MovementPathManagerAgentReturnData& arReturnData);

private:
    enum OBSTACLE_STATE {
        kNoObstacles = -1,
        kWaitingForObstacles = 0,
        kHaveObstacles = 1
    };

    bool RequestObstacleSet(BSPathingLocation& location, float distanceToStop) throw();
    bool CheckVelocity(BSPathingLocation& location, const NiPoint3& velocity, float deceleration,
                       float distanceToStop, float clearance) throw();

    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    OBSTACLE_STATE eState;
    float fNormalizedDeceleration;
    float fTimeSinceLastRequest;
    BSTSmartPointer<NavmeshBoundsBuildObstacleOperation, BSTSmartPointerIntrusiveRefCount>
        spPendingObstacles;
    BSTSmallArray<VelocityObstacle::ObstaclePolygon, 4> CurrentObstacles;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fNormalizedPathSpeed;
};

// src: PC_PDB_2019 0x142549480
void MovementPlannerAgentNavmeshBounds::PathManagerUpdate(
    const MovementPathManagerUpdateData& arUpdateData,
    MovementPathManagerAgentReturnData& arReturnData)
{
    BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> lock(Lock);
    arReturnData.eResult = MovementPathManagerAgentReturnData::kContinue;
    fTimeSinceLastRequest += arUpdateData.fTimeDelta;

    const IMovementQueryPathingState* pathingState = static_cast<const IMovementQueryPathingState*>(
        pRegisterInterface->GetInterface(IMovementQueryPathFollowing_TypeString));
    if (pathingState && pathingState->IsPathing()) {
        BSPathingLocation currentLoc;
        pMovementState->GetPathingLocation(currentLoc);
        const float speed = pMovementState->DenormalizeSpeed(fNormalizedPathSpeed);
        const float deceleration = pMovementState->DenormalizeAcceleration(fNormalizedDeceleration);

        float ftimeToStop = 0.0f;
        float fdistanceToStop = 0.0f;
        if (deceleration >= real_40a00000)
            MovementUtils::ComputeTimeAndDistanceToStop(speed, deceleration, ftimeToStop,
                                                       fdistanceToStop);

        switch (eState) {
        case kNoObstacles:
            RequestObstacleSet(currentLoc, fdistanceToStop);
            break;
        case kHaveObstacles: {
            const NiPoint3 movementSinceRequest = spPendingObstacles->origin.position - currentLoc.position;
            if (speed > 0.0f &&
                (movementSinceRequest.SqrLength() > fdistanceToStop * fdistanceToStop * real_3e800000 ||
                 !(fdistanceToStop / speed >= fTimeSinceLastRequest)))
                RequestObstacleSet(currentLoc, fdistanceToStop);
            break;
        }
        case kWaitingForObstacles:
            switch (spPendingObstacles->result) {
            case NavmeshBoundsBuildObstacleOperation::kComplete:
                CurrentObstacles.Adopt(spPendingObstacles->obstacles);
                eState = kHaveObstacles;
                break;
            case NavmeshBoundsBuildObstacleOperation::kFailed:
                RequestObstacleSet(currentLoc, fdistanceToStop);
                break;
            }
            break;
        }

        NiPoint3 movementVector;
        pMovementState->GetDirectionVector(movementVector, true);
        movementVector *= speed;
        if (!CheckVelocity(currentLoc, movementVector, deceleration, fdistanceToStop, fNavmeshBoundsMinTimeOfImpactSC_uValue_str))
            arReturnData.eResult = MovementPathManagerAgentReturnData::kBlocked;
    }
}
}   // namespace ns_MovementPlannerAgentNavmeshBounds_PathManagerUpdate

// @f4 0x142b3e880  bspathfinding/MovementPlannerAgentNavmeshBounds.cpp:45
namespace ns_init_autoRegisterMovementPlannerAgentNavmeshBounds {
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
extern uint32_t S4_MovementPlannerAgentNavmeshBounds;
extern BSFixedString typeString_MovementPlannerAgentNavmeshBounds;
extern void* autoRegisterMovementPlannerAgentNavmeshBounds;
extern const void* AutoRegisterFactory_vftable_MovementPlannerAgentNavmeshBounds;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentNavmeshBounds;
void atexit_MovementPlannerAgentNavmeshBounds_QClassAgentType_typeString();
void atexit_autoRegisterMovementPlannerAgentNavmeshBounds();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentNavmeshBounds>.
// src: PC_PDB_2019 0x142b3e880
int InitMovementPlannerAgentNavmeshBoundsCreator() {
    {
        if ((S4_MovementPlannerAgentNavmeshBounds & 1) == 0) {
            S4_MovementPlannerAgentNavmeshBounds |= 1;
            new (&typeString_MovementPlannerAgentNavmeshBounds) BSFixedString("NavMesh Bounds");
            atexit(atexit_MovementPlannerAgentNavmeshBounds_QClassAgentType_typeString);
        }
        autoRegisterMovementPlannerAgentNavmeshBounds = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPlannerAgentNavmeshBounds));
        void* creator = &autoRegisterMovementPlannerAgentNavmeshBounds;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementPlannerAgentNavmeshBounds, creator);
        autoRegisterMovementPlannerAgentNavmeshBounds = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentNavmeshBounds));
        MovementAgent::RegisterSaveType(15, typeString_MovementPlannerAgentNavmeshBounds);
    }
    return atexit(atexit_autoRegisterMovementPlannerAgentNavmeshBounds);
}
}   // namespace ns_init_autoRegisterMovementPlannerAgentNavmeshBounds

// @f4 0x142c03ab0
// src: PC_PDB_2019 0x142b3ea30: fNavmeshBoundsMinTimeOfImpactSC. One definition, two functions: its dynamic initializer 0x142b3ea30 and its atexit
// destructor 0x142c03ab0.
SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);
