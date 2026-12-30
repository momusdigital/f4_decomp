// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"

// @f4 0x141a6c890  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:177
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
namespace ns_hknpCharacterProxy_checkSupportWithCollector {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h, .inl (layout PC_PDB_2019 hkMonitorStream)
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance();

    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime();
    };
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h getInstance
// @f4-second-body 0x1414d41e0
inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl setTime (x64)
// @f4-second-body 0x140254ad0
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
    m_time0 = static_cast<hkUint32>(__rdtsc());
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl HK_TIMER_INTERN / HK_TIMER_BEGIN / HK_TIMER_END
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME, "T", OBJECT); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", "E", HK_NULL); }

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h:22-63 (CPU)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 hkSurfaceConstraintInfo
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

// src: PC_PDB_2019 hkSurfaceConstraintInteraction; Havok 2014.1.0 Common/Internal/SimplexSolver/hkSimplexSolver.h
struct hkSurfaceConstraintInteraction
{
    enum hkStatus
    {
        HK_STATUS_OK = 0,
        HK_STATUS_3D_FAILURE = 1,
        HK_STATUS_2D_FAILURE = 2
    };

    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    hkStatus m_status;
};

// src: PC_PDB_2019 hkSimplexSolverInput
struct hkSimplexSolverInput
{
    // src: Havok 2014.1.0 SDK Common/Internal/SimplexSolver/hkSimplexSolver.h
    inline hkSimplexSolverInput()
    {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

// src: PC_PDB_2019 hkSimplexSolverOutput
struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

extern "C"
{
    void hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);
}

// src: PC_PDB_2019 hknpCharacterSurfaceInfo
struct hknpCharacterSurfaceInfo
{
    enum SupportedState
    {
        UNSUPPORTED = 0,
        SLIDING = 1,
        SUPPORTED = 2
    };

    hkBool m_isSurfaceDynamic;
    hkEnum<SupportedState, hkUint8> m_supportedState;
    hkReal m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

struct hknpBodyIdBaseDiscriminant;

class hknpAllHitsCollector;
class hknpCharacterProxyInternals;

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct Contact
    {
        hkVector4f m_position, m_normal;
        hkReal m_distance, m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkBool m_debugWasBodyBRemoved;
    };

    void refreshManifold(hknpAllHitsCollector& collector);
    void checkSupportWithCollector(const hkVector4f& direction, hknpCharacterSurfaceInfo& ground, hknpAllHitsCollector& startCollector);

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);

public:
    hkArray<Contact> m_manifold;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    class hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    hkReal m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    hkReal m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
    int m_userPlanes;
    hkReal m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
    hkArray<class hknpCharacterProxyListener*> m_listeners;
    hkArray<hknpBodyId> m_overlappingTriggers;
    hkReal m_maxSlopeCosine, m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    void validateManifold();
    void createConstraintsFromManifold(hkReal timeTravelled, hkArray<hkSurfaceConstraintInfo>& constraints) const;
    void fireConstraintsProcessed(const hkArray<Contact>& manifold, hkSimplexSolverInput& input) const;
};

static_assert(sizeof(hknpCharacterProxy) == 304, "proxy size");
static_assert(sizeof(hkSurfaceConstraintInfo) == 64 && sizeof(hkSurfaceConstraintInteraction) == 16, "solver elements");
static_assert(sizeof(hkSimplexSolverInput) == 96 && sizeof(hknpCharacterSurfaceInfo) == 48, "solver input");

// src: PC_PDB_2019 0x141a6c890
void hknpCharacterProxy::checkSupportWithCollector(const hkVector4f& direction, hknpCharacterSurfaceInfo& ground, hknpAllHitsCollector& startCollector)
{
    HK_TIMER_BEGIN("checkSupport", HK_NULL);

    if (m_refreshManifoldInCheckSupport)
    {
        refreshManifold(startCollector);
    }

    if (m_manifold.getSize() == 0)
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::UNSUPPORTED;
        HK_TIMER_END();
        return;
    }

    hknpCharacterProxyInternals* internals = getInternals(this);
    if (!m_refreshManifoldInCheckSupport)
    {
        internals->validateManifold();
    }

    hkLocalArray<hkSurfaceConstraintInfo> constraints(m_manifold.getSize() + m_userPlanes + 10);
    internals->createConstraintsFromManifold(0.0f, constraints);

    hkLocalArray<hkSurfaceConstraintInteraction> interactions(constraints.getSize() + m_userPlanes);
    hkLocalArray<hkVector4f> storedVelocities(constraints.getSize() + m_userPlanes);

    hkSimplexSolverInput input;
    hkSimplexSolverOutput output;
    {
        input.m_position.setZero();
        input.m_constraints = constraints.begin();
        input.m_numConstraints = constraints.getSize();
        input.m_velocity = direction;
        input.m_deltaTime = 1.0f / 60.0f;
        input.m_minDeltaTime = 1.0f / 60.0f;
        input.m_upVector = m_up;
        input.m_maxSurfaceVelocity.setAll(m_maxCharacterSpeedForSolver);

        internals->fireConstraintsProcessed(m_manifold, input);

        storedVelocities.setSize(input.m_numConstraints);
        interactions.setSize(input.m_numConstraints);
        constraints.setSize(input.m_numConstraints);

        for (int i = 0; i < input.m_numConstraints; ++i)
        {
            storedVelocities[i] = constraints[i].m_velocity;
            constraints[i].m_velocity.setZero();
        }

        output.m_planeInteractions = interactions.begin();
        hkSimplexSolverSolve(input, output);
    }

    ground.m_surfaceVelocity.setZero();
    ground.m_surfaceNormal.setZero();
    ground.m_surfaceDistanceExcess = 0.0f;
    const hkSimdReal eps = hkSimdReal::fromFloat(0.001f);
    const hkVector4f dir = direction;

    if (output.m_velocity.allEqual<3>(dir, eps))
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::UNSUPPORTED;
        HK_TIMER_END();
        return;
    }

    if (output.m_velocity.lengthSquared<3>() < eps)
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::SUPPORTED;
    }
    else
    {
        output.m_velocity.normalize<3>();
        // src: Havok 2014.1.0 Common/Base/Math/Vector/Sse/hkSseVector4.inl hkVector4f::dot<3> (SSE body), dir.dot<3>(output.m_velocity)
        const hkQuadFloat32 x2 = _mm_mul_ps(dir.m_quad, output.m_velocity.m_quad);
        const hkQuadFloat32 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0));
        const hkQuadFloat32 z = _mm_shuffle_ps(x2, x2, 0xaa);
        const hkQuadFloat32 result = _mm_add_ps(z, xySum);
        const hkReal angleSin = hkSimdFloat32::convert(result).getReal();
        const hkReal cosSqr = 1.0f - angleSin * angleSin;
        if (cosSqr < m_maxSlopeCosine * m_maxSlopeCosine)
        {
            ground.m_supportedState = hknpCharacterSurfaceInfo::SLIDING;
        }
        else
        {
            ground.m_supportedState = hknpCharacterSurfaceInfo::SUPPORTED;
        }
    }

    int numTouching = 0;
    for (int i = 0; i < input.m_numConstraints; i++)
    {
        if (interactions[i].m_touched && direction.dot<3>(constraints[i].m_plane).getReal() < -0.08f)
        {
            ground.m_surfaceNormal.add(constraints[i].m_plane);
            ground.m_surfaceVelocity.add(storedVelocities[i]);
            numTouching++;
        }
    }

    if (numTouching > 0)
    {
        ground.m_surfaceNormal.normalize<3>();
        ground.m_surfaceVelocity.mul(hkSimdReal::fromFloat(1.0f / numTouching));
    }
    else
    {
        ground.m_supportedState = hknpCharacterSurfaceInfo::UNSUPPORTED;
    }

    HK_TIMER_END();
}
}   // namespace ns_hknpCharacterProxy_checkSupportWithCollector
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")

// @f4 0x141a6d0f0  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:459
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_BEGIN_LIST")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_END_LIST")
#pragma push_macro("HK_TIMER_INTERN")
#pragma push_macro("HK_TIMER_SPLIT_LIST")
namespace ns_hknpCharacterProxy_integrateWithCollectors {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h, .inl (layout PC_PDB_2019 hkMonitorStream)
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance();

    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime();
    };
    struct TimerBeginListCommand : public TimerCommand { const char* m_nameOfFirstSplit; };
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h getInstance
// @f4-second-body 0x1414d41e0
inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl setTime (x64)
// @f4-second-body 0x140254ad0
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
    m_time0 = static_cast<hkUint32>(__rdtsc());
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl HK_TIMER_INTERN / HK_TIMER_BEGIN / HK_TIMER_END
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME, "T", OBJECT); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", "E", HK_NULL); }

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h:22-63 (CPU)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 hkSurfaceConstraintInfo
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

// src: PC_PDB_2019 hkSurfaceConstraintInteraction; Havok 2014.1.0 Common/Internal/SimplexSolver/hkSimplexSolver.h
struct hkSurfaceConstraintInteraction
{
    enum hkStatus
    {
        HK_STATUS_OK = 0,
        HK_STATUS_3D_FAILURE = 1,
        HK_STATUS_2D_FAILURE = 2
    };

    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    hkStatus m_status;
};

// src: PC_PDB_2019 hkSimplexSolverInput
struct hkSimplexSolverInput
{
    // src: Havok 2014.1.0 SDK Common/Internal/SimplexSolver/hkSimplexSolver.h
    inline hkSimplexSolverInput()
    {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

// src: PC_PDB_2019 hkSimplexSolverOutput
struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

extern "C"
{
    void hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);
}

struct hknpBodyIdBaseDiscriminant;

// src: PC_PDB_2019 hknpCollisionQueryCollector, hknpAllHitsCollector
struct hknpCollisionResult;
class hknpMaterialLibrary;
// src: Havok 2014.1.0 Common/Base/Types/Physics/hkStepInfo.h
class hkStepInfo {
public:
    hkPadSpu<hkReal> m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};
// src: PC_PDB_2019 hknpWorld, hknpThreadSafetyCheck
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    // src: PC_PDB_2019 hknpThreadSafetyCheck::Accessor<0> 0x140058280, 0x140058540
    template<int MODE> struct Accessor {
        hknpThreadSafetyCheck& m_check;
        explicit Accessor(hknpThreadSafetyCheck& check);
        ~Accessor();
    };
};

// src: PC_PDB_2019 0x140058540
// @f4-second-body 0x140058540
template<int MODE>
inline hknpThreadSafetyCheck::Accessor<MODE>::~Accessor() { if (MODE == 0) m_check.releaseReadAccess(); else m_check.releaseWriteAccess(); }

// src: PC_PDB_2019 0x140058280
// @f4-second-body 0x140058280
template<int MODE>
inline hknpThreadSafetyCheck::Accessor<MODE>::Accessor(hknpThreadSafetyCheck& check) : m_check(check) { if (MODE == 0) m_check.acquireReadAccess(); else m_check.acquireWriteAccess(); }

// src: PC_PDB_2019 hknpCollisionResult, hknpShapeCastQuery, hknpCollisionQuery, hknpQueryFilterData
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> {
    explicit hknpMaterialId(int value);
};

// src: PC_PDB_2019 0x140237970
// @f4-second-body 0x140237970
inline hknpMaterialId::hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}

struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionResult {
public:
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey, m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };
    hkVector4f m_position, m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo, m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
    hknpQueryFilterData();
};

// src: PC_PDB_2019 0x14001fa30
// @f4-second-body 0x14001fa30
inline hknpQueryFilterData::hknpQueryFilterData() : m_materialId(65535), m_collisionFilterInfo(0), m_userData(0) {}

struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    hknpCollisionQuery();
};

// src: PC_PDB_2019 0x14001f970
// @f4-second-body 0x14001f970
inline hknpCollisionQuery::hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }

// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.inl:10-28
struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction);
};
// src: PC_PDB_2019 0x140027280
// @f4-second-body 0x140027280
__forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
        hkVector4f directionV;
        directionV.setXYZ_W(direction,fraction);
        directionV.zeroIfTrue(directionV.equalZero());
        hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_MAX>(directionV);
        invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray->m_direction = directionV;
        ray->m_invDirection = invDirection;
}
// src: PC_PDB_2019 0x140027460
// @f4-second-body 0x140027460
__forceinline void hkcdRay::setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction) {
        hkVector4f direction; direction.setSub(end,start);
        hkcdRay_setDirection(direction,fraction,this);
        m_origin = start;
    }
// src: PC_PDB_2019 0x140065000 hknpCollisionQuery.inl:210-220
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
    hknpShapeCastQuery(const hknpShape& shape,const hkVector4f& from,const hkVector4f& to);
};

// src: PC_PDB_2019 0x140065000
// @f4-second-body 0x140065000
__forceinline hknpShapeCastQuery::hknpShapeCastQuery(const hknpShape& shape,const hkVector4f& from,const hkVector4f& to)
{
    m_shape = &shape;
    m_body = 0;
    m_accuracy = 0.001f;
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;
    m_ray.setEndPoints(from,to,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
};
class hknpModifierManager {
public:
    unsigned char pad_0000[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
class hknpWorld : public hkReferencedObject {
public:
    unsigned char pad_0010[0x10];
    hkArray<hknpBody> m_bodies;   // src: PC_PDB_2019 hknpWorld::m_bodyManager.m_bodies
    unsigned char pad_0030[0x120];
    hknpModifierManager* m_modifierManager;
    unsigned char pad_0158[0x470];
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    unsigned char pad_05d0[0x68];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    unsigned char pad_0640[0x50];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    const hknpBody& getBody(hknpBodyId id) const;
    const hknpMaterialLibrary* getMaterialLibrary() const;
    hknpCollisionFilter* getCollisionFilter() const;
    const hknpShapeTagCodec* getShapeTagCodec() const;
    void castShape(const hknpShapeCastQuery&,const hkRotationf&,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};

// src: PC_PDB_2019 0x141658360
// @f4-second-body 0x141658360
__forceinline const hknpShapeTagCodec* hknpWorld::getShapeTagCodec() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_shapeTagCodec.val();
}

// src: PC_PDB_2019 0x140254010
// @f4-second-body 0x140254010
__forceinline hknpCollisionFilter* hknpWorld::getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter.val();
}

// src: PC_PDB_2019 0x140059840
// @f4-second-body 0x140059840
__forceinline const hknpMaterialLibrary* hknpWorld::getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_materialLibrary.val();
}

// src: PC_PDB_2019 0x140067ee0
// @f4-second-body 0x140067ee0
__forceinline const hknpBody& hknpWorld::getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_bodies[id.m_value];
}

static_assert(sizeof(hknpCollisionResult)==96 && sizeof(hknpShapeCastQuery)==128 && sizeof(hknpBody)==144,"query layout");
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x14001f990
// @f4-second-body 0x14001f990
__forceinline hknpCollisionQueryCollector::hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult&);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    void sortHits();
};

class hknpCharacterProxyInternals;

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct ObjectInteraction;
    void integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector, hknpAllHitsCollector& startCollector, hkArray<ObjectInteraction>* objectInteractionsOut);
    struct TriggerShape {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkBool m_isOverlapping;
    };
    struct Contact
    {
        hkVector4f m_position, m_normal;
        hkReal m_distance, m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkBool m_debugWasBodyBRemoved;
    };

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);

public:
    hkArray<Contact> m_manifold;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    class hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    hkReal m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    hkReal m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
    int m_userPlanes;
    hkReal m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
    hkArray<class hknpCharacterProxyListener*> m_listeners;
    hkArray<TriggerShape> m_overlappingTriggers;
    hkReal m_maxSlopeCosine, m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    struct TriggerHit {
        TriggerShape m_trigger;
        float m_fraction;
    };
    class QueryCollector : public hknpCollisionQueryCollector {
    public:
        QueryCollector(hknpAllHitsCollector* collector, const hknpMaterialLibrary* materialLibrary, bool collectTriggerHits);
        virtual void reset();
        virtual void addHit(const hknpCollisionResult&);
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult* getHits() const;
        hkInplaceArray<TriggerHit,4> m_triggerHits;
        hknpAllHitsCollector* m_collector;
        const hknpMaterialLibrary* m_materialLibrary;
        hkBool m_collectTriggerHits;
    };
    void updatePhantom();
    void updateOverlappingTriggers(const hkLocalArray<TriggerShape>& triggersSeen);
    void updateManifold(const hknpAllHitsCollector&,const hknpAllHitsCollector&,const hkVector4f&);
    static void updateTriggersSeen(const QueryCollector*,float,hkLocalArray<TriggerShape>&);
    void resolveContacts(const hkStepInfo&,const hkVector4f&,hkArray<ObjectInteraction>*);
    int findContact(const Contact&,const hkArrayBase<Contact>&,float) const;
    void fireContactAdded(const Contact&) const;
    void validateManifold();
    void createConstraintsFromManifold(hkReal timeTravelled, hkArray<hkSurfaceConstraintInfo>& constraints) const;
    void fireConstraintsProcessed(const hkArray<Contact>& manifold, hkSimplexSolverInput& input) const;
};

static_assert(sizeof(hknpCharacterProxy) == 304, "proxy size");
static_assert(sizeof(hkSurfaceConstraintInfo) == 64 && sizeof(hkSurfaceConstraintInteraction) == 16, "solver elements");
static_assert(sizeof(hkSimplexSolverInput) == 96, "solver input");

// src: PC_PDB_2019 hknpCharacterProxy.cpp:407-411
// @f4-second-body 0x141a6e270
hknpCharacterProxyInternals::QueryCollector::QueryCollector(hknpAllHitsCollector* collector, const hknpMaterialLibrary* materialLibrary, bool collectTriggerHits)
    : m_collector(collector), m_materialLibrary(materialLibrary), m_collectTriggerHits(collectTriggerHits)
{
    m_hints = m_collector->m_hints;
}

// src: PC_PDB_2019 hknpCharacterProxy.cpp:446-449
// @f4-second-body 0x141a6e3f0
void hknpCharacterProxyInternals::QueryCollector::reset()
{
    m_collector->reset();
    m_triggerHits.clear();
}
static_assert(sizeof(hknpCharacterProxyInternals::QueryCollector)==0x90,"query collector");

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl:188-195,228-230
#define HK_TIMER_BEGIN_LIST(NAME,FIRSTITEM) { hkMonitorStream& s = hkMonitorStream::getInstance(); if (s.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(s.getEnd()); h->m_commandAndMonitor = "Lt" NAME; h->m_nameOfFirstSplit = "St" FIRSTITEM; h->setTime(); s.setEnd((char*)(h+1)); } }
#define HK_TIMER_SPLIT_LIST(NAME) { hkMonitorStream& s = hkMonitorStream::getInstance(); HK_TIMER_INTERN(s, NAME, "S", HK_NULL); }
#define HK_TIMER_END_LIST() { hkMonitorStream& s = hkMonitorStream::getInstance(); HK_TIMER_INTERN(s, "", "l", HK_NULL); }

// src: PC_PDB_2019 0x141a6d0f0 hknpCharacterProxy.cpp:459-680
void hknpCharacterProxy::integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector, hknpAllHitsCollector& startCollector, hkArray<ObjectInteraction>* objectInteractionsOut)
{
    HK_TIMER_BEGIN_LIST("CharacterProxyIntegrate","Cast");
    hkLocalArray<TriggerShape> triggersSeen(8);
    hkReal remainingTime = stepInfo.m_deltaTime;
    hkVector4f newVelocity; newVelocity.setZero();
    m_lastDisplacement.setMul(hkSimdFloat32::fromFloat(remainingTime), m_velocity);
    hknpCharacterProxyInternals* internals = getInternals(this);
    internals->validateManifold();
    const hknpMaterialLibrary* materialLibrary = m_world->getMaterialLibrary();
    hknpCharacterProxyInternals::QueryCollector castCollectorWrapper(&castCollector, materialLibrary, true);
    hknpCharacterProxyInternals::QueryCollector startCollectorWrapper(&startCollector, materialLibrary, false);
    const hknpBody* body = m_bodyId.m_value != 0x7fffffff ? &m_world->getBody(m_bodyId) : 0;
    for (int iteration=0; remainingTime > 1.192092896e-07f && iteration < m_maxCastIterations; ++iteration) {
        HK_TIMER_SPLIT_LIST("InitialCast");
        castCollectorWrapper.reset();
        startCollectorWrapper.reset();
        {
            const hkVector4f origin = m_transform.getTranslation();
            hkVector4f to; to.setAdd(origin,m_lastDisplacement);
            hknpShapeCastQuery query(*m_shape,origin,to);
            query.m_filter = m_world->getCollisionFilter();
            query.m_filterData.m_collisionFilterInfo = m_collisionFilterInfo;
            query.m_startTolerance = m_keepDistance+m_keepContactTolerance;
            query.m_body = body;
            m_world->getShapeTagCodec()->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST,body,m_shape,&query.m_filterData);
            m_world->castShape(query,m_transform.getRotation(),&castCollectorWrapper,&startCollectorWrapper);
        }
        HK_TIMER_SPLIT_LIST("UpdateManifold");
        if (castCollector.hasHit()) castCollector.sortHits();
        internals->updateManifold(startCollector,castCollector,m_lastDisplacement);
        hkLocalArray<hkSurfaceConstraintInfo> constraints(m_manifold.getSize()+m_userPlanes+10);
        internals->createConstraintsFromManifold(stepInfo.m_deltaTime-remainingTime,constraints);
        internals->updateTriggersSeen(&castCollectorWrapper,castCollector.hasHit()?castCollector.getHits()[0].m_fraction.val():3.40282e+38f,triggersSeen);
        HK_TIMER_SPLIT_LIST("SlexMove");
        hkReal travelledTime;
        hkVector4f displacement;
        {
            hkSimplexSolverInput input;
            const hkVector4f velocity = m_velocity;
            input.m_velocity = velocity;
            input.m_deltaTime = remainingTime;
            input.m_constraints = constraints.begin();
            input.m_numConstraints = constraints.getSize();
            input.m_minDeltaTime = velocity.lengthSquared<3>().isEqualZero() ? 0.0f : 0.5f*m_keepDistance*velocity.lengthInverse<3>().getReal();
            input.m_position.setZero();   // src: PC_PDB_2019 hknpCharacterProxy.cpp:547
            input.m_upVector = m_up;
            hkVector4f maxSurface; maxSurface.setAll(m_maxCharacterSpeedForSolver);
            input.m_maxSurfaceVelocity.setXYZ(maxSurface);
            internals->fireConstraintsProcessed(m_manifold,input);
            hkLocalArray<hkSurfaceConstraintInteraction> interactions(input.m_numConstraints);
            hkSimplexSolverOutput output;
            output.m_planeInteractions = interactions.begin();
            hkSimplexSolverSolve(input,output);
            travelledTime = output.m_deltaTime;
            displacement = output.m_position;
            newVelocity = output.m_velocity;
        }
        HK_TIMER_SPLIT_LIST("ApplySurf");
        internals->resolveContacts(stepInfo,gravity,objectInteractionsOut);
        HK_TIMER_SPLIT_LIST("CastMove");
        int newContact = -1;
        if (displacement.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()) &&
            !m_lastDisplacement.allEqual<3>(displacement,hkSimdFloat32::fromFloat(0.001f))) {
            castCollectorWrapper.reset();
            {
                hkVector4f to; to.setAdd(displacement,m_transform.getTranslation());
                hknpShapeCastQuery query(*m_shape,m_transform.getTranslation(),to);
                query.m_filter = m_world->getCollisionFilter();
                query.m_filterData.m_collisionFilterInfo = m_collisionFilterInfo;

                query.m_body = body;
                m_world->getShapeTagCodec()->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST,body,m_shape,&query.m_filterData);
                m_world->castShape(query,m_transform.getRotation(),&castCollectorWrapper,0);
            }
            int numHits = castCollector.getNumHits();
            if (numHits>0) {
                castCollector.sortHits();
                const hknpCollisionResult* hits = castCollector.getHits();
                for (int i=0;i<numHits;++i) {
                    const hknpCollisionResult& hit = hits[i];
                    Contact contact;
                    contact.m_position = hit.m_position;
                    contact.m_normal = hit.m_normal;
                    contact.m_bodyB = hit.m_hitBodyInfo.m_bodyId;
                    contact.m_fraction = hit.m_fraction;
                    contact.m_shapeKeyB = hit.m_hitBodyInfo.m_shapeKey;
                    contact.m_shapeKeyA = hit.m_queryBodyInfo.m_shapeKey;
                    contact.m_collisionFilterInfoB = hit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
                    contact.m_distance = -contact.m_normal.dot<3>(displacement).getReal()*contact.m_fraction;
                    if (internals->findContact(contact,m_manifold,0.1f)==-1) {
                        internals->fireContactAdded(contact);
                        newContact = m_manifold.getSize();
                        m_manifold.pushBack(contact);
                        internals->updateTriggersSeen(&castCollectorWrapper,contact.m_fraction,triggersSeen);
                        break;
                    }
                }
            }
        }
        if (newContact>=0) {
            const Contact& contact = m_manifold[newContact];
            hkSimdFloat32 invLength = displacement.lengthInverse<3>();
            hkSimdFloat32 angle;
            angle.setMul(contact.m_normal.dot<3>(displacement),invLength);
            hkSimdFloat32 keep = hkSimdFloat32::fromFloat(m_keepDistance)/(-angle);
            hkSimdFloat32 hit = hkSimdFloat32::fromFloat(contact.m_fraction);
            hkSimdFloat32 adjusted = hit - keep*invLength;
            hkSimdFloat32 fraction;
            fraction.setClamped(adjusted,hkSimdFloat32::getConstant<HK_QUADREAL_0>(),hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            m_transform.getTranslation().addMul(fraction,displacement);
            remainingTime -= fraction.getReal()*travelledTime;
        } else {
            m_transform.getTranslation().add(displacement);
            remainingTime -= travelledTime;
        }
        m_lastDisplacement = displacement;
    }
    m_velocity = newVelocity;

    if (!objectInteractionsOut)
        internals->updatePhantom();
    internals->updateOverlappingTriggers(triggersSeen);
    HK_TIMER_END_LIST();
}
}   // namespace ns_hknpCharacterProxy_integrateWithCollectors
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_BEGIN_LIST")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_END_LIST")
#pragma pop_macro("HK_TIMER_INTERN")
#pragma pop_macro("HK_TIMER_SPLIT_LIST")

// @f4 0x141a6e420  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy.cpp:708
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace ns_hknpCharacterProxyInternals_resolveContacts {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE


// src: PC_PDB_2019 hkStepInfo
class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};

// src: PC_PDB_2019 hkContactPoint
class hkContactPoint
{
public:
    hkVector4f m_position, m_separatingNormal;
};


// src: PC_PDB_2019 hknpBody
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2
    };

    __forceinline hkUint32 isStaticOrKeyframed() const { return m_flags & (IS_STATIC | IS_KEYFRAMED); }

    hkTransformf m_transform;   // 0x00
    hkUint32 m_flags;   // 0x40
    hkUint32 m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    hkUint32 m_broadPhaseId;   // 0x6c
    hkUint16 m_materialId;   // 0x70
    hkUint8 m_qualityId;   // 0x72
    hkUint8 m_timAngle;   // 0x73
    hkUint16 m_maxTimDistance;   // 0x74
    hkUint16 m_maxContactDistance;   // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkUint8 m_spuFlags, m_shapeSizeDiv16;
    hkUint16 m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

// src: PC_PDB_2019 hknpMotion
class hknpMotion
{
public:
    void getPointVelocity(const hkVector4f& position, hkVector4f& velOut) const;
    void getInverseInertiaWorld(hkMatrix3f& invInertiaOut) const;

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }

    __forceinline hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkUint32 m_solverId;
    hkHalf m_linearVelocityCage[3], m_integrationFactor;
    hkUint16 m_motionPropertiesId, m_maxLinearAccelerationDistancePerStep;
    hkUint8 m_maxRotationToPreventTunneling, m_cellIndex;
    hkUint16 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE> class Accessor;
};

template <> class hknpThreadSafetyCheck::Accessor<0>
{
public:
    __forceinline Accessor(const hknpThreadSafetyCheck& check) : m_check(const_cast<hknpThreadSafetyCheck&>(check)) { m_check.acquireReadAccess(); }
    __forceinline ~Accessor() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpCharacterProxy;

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline hkBool32 get(int index) const { return (m_words[index >> 5] >> (index & 31)) & 1; }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

typedef hkUint16 hknpPropertyKey;

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize, m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && hkUint32(buffer->m_occupancy.getSize()) > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<hknpPropertyKey, PropertyBuffer*> m_propertyMap;
    int m_numAllocatedBodies, m_numMarkedBodies, m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<hkUint8> m_bodyIdToCellIndexMap;
    struct ScheduledBodyChange;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId, m_firstMarkedMotionId;
    int m_numAllocatedMotions, m_numMarkedMotions, m_peakMotionIndex;
    hkArray<void*> m_activeMotionGrid;
    bool m_isLocked;
};

class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    template <typename T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

    void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);

    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hkUint8 m_constraintManagerThroughLeavingBroadPhase[0x690 - 0x120];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 hknpCharacterObjectInteractionEvent
struct hknpCharacterObjectInteractionEvent
{
    hkVector4f m_position, m_normal;
    hkReal m_objectImpulse, m_timestep, m_projectedVelocity, m_objectMassInv;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019 hknpCharacterObjectInteractionResult
struct hknpCharacterObjectInteractionResult
{
    hkVector4f m_objectImpulse, m_impulsePosition;
};

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy : public hkReferencedObject
{
public:
    enum { CHARACTER_PROXY_PROPERTY_KEY = 0xf001 };   // src: reasoned name

    struct Contact
    {
        hkVector4f m_position, m_normal;
        hkReal m_distance, m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkBool m_debugWasBodyBRemoved;
    };
    struct ObjectInteraction
    {
        hknpBodyId m_bodyId;
        hkVector4f m_impulse, m_impulsePosition;
    };

    hkArray<Contact> m_manifold;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    hkReal m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    hkReal m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
    int m_userPlanes;
    hkReal m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
    hkArray<class hknpCharacterProxyListener*> m_listeners;
    hkArray<hknpBodyId> m_overlappingTriggers;
    hkReal m_maxSlopeCosine, m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    void fireCharacterInteraction(hknpCharacterProxy* otherProxy, const hkContactPoint& contact);
    void fireObjectInteraction(const hknpCharacterObjectInteractionEvent& input, hknpCharacterObjectInteractionResult& output);
    void resolveContacts(const hkStepInfo& stepInfo, const hkVector4f& worldGravity, hkArray<ObjectInteraction>* objectInteractionsOut);
};

static_assert(sizeof(hknpCharacterProxy) == 304 && sizeof(hknpCharacterProxy::Contact) == 64, "Proxy");
static_assert(sizeof(hknpBody) == 144 && sizeof(hknpMotion) == 128, "Body");
static_assert(sizeof(hknpBodyManager) == 200 && sizeof(hknpMotionManager) == 72, "Managers");

// src: PC_PDB_2019 0x141a6e420
void hknpCharacterProxyInternals::resolveContacts(const hkStepInfo& stepInfo, const hkVector4f& worldGravity, hkArray<ObjectInteraction>* objectInteractionsOut)
{
    if (objectInteractionsOut)
    {
        objectInteractionsOut->reserve(m_manifold.getSize());
    }

    for (int i = 0; i < m_manifold.getSize(); i++)
    {
        const Contact& contact = m_manifold[i];
        if (!contact.m_bodyB.isValid())
        {
            continue;
        }

        const hknpBody& body = m_world->getBody(contact.m_bodyB);
        hknpCharacterProxy** otherProxy = m_world->getBodyProperty<hknpCharacterProxy*>(body.m_id, CHARACTER_PROXY_PROPERTY_KEY);
        if (otherProxy)
        {
            hkContactPoint contactPoint;
            contactPoint.m_position = contact.m_position;
            contactPoint.m_separatingNormal = contact.m_normal;
            fireCharacterInteraction(*otherProxy, contactPoint);
        }
        else if (!body.isStaticOrKeyframed())
        {
            const hknpMotion& motion = m_world->getMotion(body.m_motionId);

            const hknpBodyId bodyId = contact.m_bodyB;
            hknpCharacterObjectInteractionEvent input;
            input.m_position = contact.m_position;
            input.m_normal = contact.m_normal;
            input.m_bodyId = bodyId;
            input.m_timestep = stepInfo.m_deltaTime;

            hkVector4f pointRelVel;
            motion.getPointVelocity(contact.m_position, pointRelVel);
            pointRelVel.sub(m_velocity);
            input.m_projectedVelocity = pointRelVel.dot<3>(input.m_normal).getReal();

            hkReal deltaVelocity = -input.m_projectedVelocity * 0.9f;
            if (input.m_normal(3) < 0.0f)
            {
                deltaVelocity += input.m_normal(3) * stepInfo.m_invDeltaTime * 0.4f;
            }

            hknpCharacterObjectInteractionResult output;
            output.m_impulsePosition = input.m_position;
            output.m_objectImpulse.setZero();

            if (deltaVelocity < 0.0f)
            {
                hkMatrix3f invInertia;
                motion.getInverseInertiaWorld(invInertia);
                hkVector4f r;
                r.setSub(input.m_position, motion.getCenterOfMassInWorld());
                hkVector4f jacAng;
                jacAng.setCross(r, input.m_normal);
                hkVector4f rc;
                rc._setRotatedDir(invInertia, jacAng);
                // Q14: the angular term held as a named SIMD value, then the scalar sum: keeps the matrix multiplies in
                // column order and the angular term as the destination of the add
                const hkSimdFloat32 angular = rc.dot<3>(jacAng);
                const hkReal invMass = motion.getInverseMass().getReal();
                input.m_objectMassInv = angular.getReal() + invMass;
                input.m_objectImpulse = deltaVelocity / input.m_objectMassInv;

                const hkReal maxPushImpulse = -m_characterStrength * stepInfo.m_deltaTime;
                if (input.m_objectImpulse < maxPushImpulse)
                {
                    input.m_objectImpulse = maxPushImpulse;
                }
                output.m_objectImpulse.setMul(hkSimdFloat32::fromFloat(input.m_objectImpulse), input.m_normal);
            }
            else
            {
                input.m_objectMassInv = motion.getInverseMass().getReal();
                input.m_objectImpulse = 0.0f;
            }

            {
                hkVector4f charVelDown;
                charVelDown.setMul(hkSimdFloat32::fromFloat(stepInfo.m_deltaTime), worldGravity);
                hkSimdFloat32 relVel = charVelDown.dot<3>(contact.m_normal);
                const hkSimdFloat32 projectedVelocity = hkSimdFloat32::fromFloat(input.m_projectedVelocity);
                relVel.setSelect(projectedVelocity.lessZero(), relVel - projectedVelocity, relVel);
                hkVector4f impulse;
                impulse.setAddMul(output.m_objectImpulse, contact.m_normal, relVel * hkSimdFloat32::fromFloat(m_characterMass));
                output.m_objectImpulse.setSelect(relVel.less(-hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), impulse, output.m_objectImpulse);
            }

            fireObjectInteraction(input, output);

            if (!objectInteractionsOut)
            {
                m_world->applyBodyImpulseAt(bodyId, output.m_objectImpulse, output.m_impulsePosition);
            }
            else
            {
                ObjectInteraction& interaction = objectInteractionsOut->expandOne();
                interaction.m_bodyId = bodyId;
                interaction.m_impulse = output.m_objectImpulse;
                interaction.m_impulsePosition = output.m_impulsePosition;
            }
        }
    }
}
}   // namespace ns_hknpCharacterProxyInternals_resolveContacts
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
