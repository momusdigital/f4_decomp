#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "shared/hkSlot.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal.h"
#include "shared/hkBitFieldStorage.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/hkCriticalSection.h"

// bhkCollisionQuery::Process: runs the queued physics query batches (ray casts, shape casts and
// closest-point queries) against the Havok world, under the query buffer write lock and a
// memory-context guard.
// src: PC_PDB_2019 0x141dbd030
// Written after the Havok 2014.1.0 SDK headers (hkArray, hkLocalArray, hkVector4f,
// hkQuaternionf, hkRotationf, hkTransformf, hkReferencedObject, hkRefPtr, hkMemoryRouter);
// the query loops build on an earlier contributor's draft. The private layouts follow
// the PC_PDB_2019 fields and the world access in 0x141d99830. The closest-points
// implementation builds on the earlier draft for 0x141dbf230.
// Our names include Cursors, QueryBuffer, the QueryShape constructor layers, ReadAccess,
// the flag labels for request kinds, the small accessors and the scalar loop variables.

extern __declspec(thread) uint32_t etMemContextS;   // the thread-local memory context
extern const uint32_t hknpBSCustomCollisionFilter_QueryFilterValueSC;

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
enum MEM_CONTEXT
{
    MC_COLLISION_QUERY = 0x33
};

// src: Havok 2014.1.0 SDK, the memory-context guard (Enter stores the new
// context and keeps the old one, Leave restores it)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool /*overridable*/, const char* /*apFile*/, int /*aiLine*/)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (uint32_t)memContext;
    }
    ~AutoMemContext()
    {
        etMemContextS = (uint32_t)iOldMemContext;
    }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    // Q14: Inline the array lifetime and save the allocation through begin().
    __forceinline explicit hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->begin();
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray() {
        if (wasReallocated() != true)
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

class CFilter {
public:
    CFilter(uint32_t value = 0) : uiFilter(value) {}
    uint32_t uiFilter;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    enum Type { CUSTOM = 4 };
    hknpCollisionFilter(Type filterType) : m_type(filterType) {}
    hkEnum<Type, uint8_t> m_type;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    // Q14: Separate default and layer constructors. Initialize the mask before CustomFilter.
    hknpBSCustomCollisionFilter() : hknpCollisionFilter(CUSTOM), CollideAgainstLayers(0) {
        IgnoreNoCollisionFlag = false;
    }
    explicit hknpBSCustomCollisionFilter(uint64_t layers) : hknpCollisionFilter(CUSTOM), CollideAgainstLayers(layers) {
        IgnoreNoCollisionFlag = false;
    }
    uint64_t CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

struct hknpCollisionQueryType { enum Enum { UNKNOWN = 0 }; };
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        void reset() {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<uint32_t> m_hitResult;

    void Reset() {
        m_queryType = hknpCollisionQueryType::UNKNOWN;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpCollisionQueryCollector.h
// Q14: Both collectors use implicit virtual destructors. Empty destructor bodies add vtable stores.
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR (HK_FORCE_INLINE in the SDK): frees sizeof(this class), size parameter unnamed
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCollisionQueryCollector)); } }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFixedClosestHitCollector : public hknpCollisionQueryCollector {
public:
    hknpFixedClosestHitCollector(hknpCollisionResult* buffer, int capacity)
        : Results(buffer, 0, capacity), iLargestFractionIdx(0x7fffffff) {
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

private:
    hkArray<hknpCollisionResult> Results;
    int iLargestFractionIdx;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
// Q14: Keep the direction and endpoint steps separate and use the shared fraction constant.
static __forceinline void hkcdRay_setDirection(hkVector4fParameter delta, hkSimdFloat32Parameter fraction, hkcdRay* ray) {
    hkVector4f direction;
    direction.setXYZ_W(delta, fraction);
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(direction);
    invDirection.setInt24W(int(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = direction;
    ray->m_invDirection = invDirection;
}

static __forceinline void SetEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end,
    hkSimdFloat32Parameter fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>()) {
    hkVector4f delta;
    delta.setSub(end, start);
    hkcdRay_setDirection(delta, fraction, &ray);
    ray.m_origin = start;
}

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    void SetResults(hknpCollisionResult* results) { m_filterData.m_userData = reinterpret_cast<uint64_t>(results); }
    hknpCollisionResult* GetResults() const { return reinterpret_cast<hknpCollisionResult*>(m_filterData.m_userData.val()); }
    void setFilter(hknpCollisionFilter* filter) { m_filter = filter; }
    void setFilterInfo(uint32_t filterInfo) { m_filterData.m_collisionFilterInfo = filterInfo; }
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

struct hkcdRayQueryFlags { enum Enum { NO_FLAGS = 0, ENABLE_INSIDE_HITS = 4 }; };
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, uint32_t> m_flags;
    hknpRayCastQuery() : m_flags(hkcdRayQueryFlags::NO_FLAGS) {}
};

struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
    hknpShapeCastQuery() : m_shape(0), m_accuracy(0.001f), m_startTolerance(0), m_hitTolerance(0), m_body(0) {}
};

struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
    hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
};

class bhkWorld;

namespace bhkCollisionQuery { void Process(bhkWorld& arWorld); }

class bhkCollisionQueryRequest {
public:
    friend void bhkCollisionQuery::Process(bhkWorld& arWorld);

    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    uint64_t CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    uint32_t uiFilter;
    uint32_t uiFlags;
    uint32_t uiResultIdx;

    enum QueryType { RAY_CAST, SHAPE_CAST, CLOSEST_POINTS, CANCELLED = 7 };
    QueryType GetQueryType() const { return static_cast<QueryType>(uiFlags & 7); }
    void SetResultIndex(uint32_t index) { uiResultIdx = index; }
    uint32_t GetResultCount() const { return (uiFlags >> 8) & 0xff; }

private:
    // Q14: Test each kind positively and copy the shape rotation through a quaternion.
    bool InitializeCommand(hknpRayCastQuery& arQuery) const {
        if (GetQueryType() == RAY_CAST) {
            SetEndPoints(arQuery.m_ray, From, To);
            arQuery.setFilterInfo(uiFilter);
            return true;
        }
        return false;
    }

    bool InitializeCommand(hknpShapeCastQuery& arQuery, hkRotationf& arQueryShapeOrientation) const {
        if (GetQueryType() == SHAPE_CAST) {
            SetEndPoints(arQuery.m_ray, From, To);
            arQuery.setFilterInfo(uiFilter);
            arQuery.m_shape = spShape.val();
            hkQuaternionf rot;
            rot.m_vec = Vec;
            arQueryShapeOrientation.set(rot);
            return true;
        }
        return false;
    }
};

#include <new>

// The shared shape layouts omit the constructors. These adapters add no fields.
// Q14: Inline the shape and vertex setup separately. Initialize properties first
// and measure the relative vertex offset from its own array member.
template<class Base>
class QueryShape : public Base {
public:
    __forceinline QueryShape(float radius) {
        this->m_properties = 0;
        this->m_numShapeKeyBits = 0;
        this->m_dispatchType = hknpCollisionDispatchType::CONVEX;
        this->m_convexRadius = radius;
        this->m_userData = 0;
    }
};

template<class Base>
class QueryConvex : public QueryShape<Base> {
public:
    __forceinline QueryConvex(float radius, int vertices, int shapeSize) : QueryShape<Base>(radius) {
        this->m_vertices.m_offset = static_cast<hkUint16>(shapeSize - offsetof(Base, m_vertices));
        this->m_vertices.m_size = static_cast<hkUint16>(vertices);
    }
};

class hknpSphereShape : public QueryConvex<hknpConvexShape> {
public:
    __forceinline hknpSphereShape(const hkVector4f& center, float radius)
        : QueryConvex<hknpConvexShape>(radius, 4, sizeof(hknpSphereShape)) {
        m_flags.setAll(0x111);
        hkVector4f* v = const_cast<hkcdVertex*>(m_vertices.begin());
        v[0] = center;
        v[1] = center;
        v[2] = center;
        v[3] = center;
        v[0].setInt24W(0);
        v[1].setInt24W(0);
        v[2].setInt24W(0);
        v[3].setInt24W(0);
    }
};

class QueryPolytope : public QueryConvex<hknpConvexPolytopeShape> {
public:
    __forceinline QueryPolytope(float radius) : QueryConvex<hknpConvexPolytopeShape>(radius, 8, 112) {
        m_flags.setAll(0x103);
        m_planes.m_size = 8;
        m_planes.m_offset = 176;
        m_faces.m_size = 6;
        m_faces.m_offset = 300;
        m_indices.m_size = 24;
        m_indices.m_offset = 328;
    }
};

class hknpCapsuleShape : public QueryPolytope {
protected:
    void init(const hkVector4f&, const hkVector4f&);
public:
    __forceinline hknpCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius) : QueryPolytope(radius) {
        init(a, b);
    }

    hkVector4f m_a;
    hkVector4f m_b;
};
extern int hknpConvexPolytopeShape_calcConvexPolytopeShapeSize(int, int, int, int);

// Q14: Test bit 16 by shifting. Bind the capsule endpoint before reading its radius.
// src: PC_PDB_2019 0x141dbf230
// @f4-second-body 0x141dbf230
bool bhkCollisionQueryRequest_InitializeCommand(const bhkCollisionQueryRequest* self,
    hknpClosestPointsQuery &arQuery, hkTransformf &arQueryShapeTransform,
    hkLocalArray<const hknpShape *> &arLocalQueryObjectA) {
    if (self->GetQueryType() == bhkCollisionQueryRequest::CLOSEST_POINTS) {
        arQuery.setFilterInfo(self->uiFilter);
        if (!((self->uiFlags >> 16) & 1)) {
            arQuery.m_shape = self->spShape.val();
            arQueryShapeTransform.setTranslation(self->From);
            arQuery.m_maxDistance = self->To(0);
            hkQuaternionf rot;
            rot.m_vec = self->Vec;
            arQueryShapeTransform.getRotation().set(rot);
        } else {
            if (self->To(3) <= 0) {
                void *p = hkMemoryRouter::easyAlloc(
                        hkMemoryRouter::getInstance().temp(), 128);
                float radius = self->To(0);
                hknpSphereShape *sphere =
                        p ? ::new (p) hknpSphereShape(self->From, radius) : 0;
                sphere->setMemorySizeAndFlags(0);
                arQuery.m_shape = sphere;
            } else {
                int size = hknpConvexPolytopeShape_calcConvexPolytopeShapeSize(8, 6, 24, 112);
                void *p = hkMemoryRouter::easyAlloc(
                        hkMemoryRouter::getInstance().temp(), size);
                const hkVector4f& end = self->To;
                float radius = end(3);
                hknpCapsuleShape *capsule =
                        p ? ::new (p) hknpCapsuleShape(self->From, end, radius) : 0;
                capsule->setMemorySizeAndFlags(0);
                arQuery.m_shape = capsule;
            }
            const hknpShape *shape = arQuery.m_shape;
            arLocalQueryObjectA.pushBack(shape);
            arQueryShapeTransform.setIdentity();
            arQuery.m_maxDistance = 0;
        }
        return true;
    }
    return false;
}

// Q14: The three consecutive groups each have six 64-bit counters. Keep the range
// arithmetic in the accessors and index the fixed buffers through operator[].
struct Cursors {
    uint64_t first, last, processedBegin, processedEnd, resultBegin, resultEnd;
    uint64_t ResultEnd(uint64_t used) const { return resultBegin + used; }
    uint64_t ProcessedEnd(uint64_t used) const { return first + used; }
    void StartBatch() { resultBegin = resultEnd; }
    uint32_t Pending() const { return static_cast<uint32_t>(last - first); }
    uint32_t ResultOffset() const { return static_cast<uint8_t>(resultBegin); }
};
static_assert(sizeof(Cursors) == 0x30, "query cursor stride");
static_assert(sizeof(bhkCollisionQueryRequest) == 0x50, "request stride");
static_assert(sizeof(hknpCollisionResult) == 0x60, "result stride");
extern Cursors ullRayCastRequestedBegin[3];

extern BSReadWriteLock RequestBufferALock;

template<class T, unsigned int Capacity>
struct QueryBuffer {
    T entries[Capacity];
    T& operator[](uint64_t index) { return entries[index]; }
};

extern QueryBuffer<bhkCollisionQueryRequest, 256> RayCastRequestA;
extern QueryBuffer<bhkCollisionQueryRequest, 256> ShapeCastRequestA;
extern QueryBuffer<bhkCollisionQueryRequest, 256> ClosestRequestA;
extern QueryBuffer<hknpCollisionResult, 256> RayCastResultA;
extern QueryBuffer<hknpCollisionResult, 256> ShapeCastResultA;
extern QueryBuffer<hknpCollisionResult, 256> ClosestResultA;


class hknpThreadSafetyCheck {
public:
    struct State {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    void acquireReadAccess();
    void releaseReadAccess();

    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;
};

class hkIntSpaceUtil {
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

template <> class hkBlockStream<char> : public hkBlockStreamBase::Stream {};


class hkBitField {
public:
    hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > m_storage;
};

class hknpBodyManager {
public:
    struct PropertyBuffer;
    enum ScheduledBodyFlagsEnum : int;
    struct ScheduledBodyChange {
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, hkUint16> m_scheduledBodyFlags;
        hkUint32 m_pendingAddIndex;
    };
    hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16>, hkContainerHeapAllocator> m_propertyMap;
    hkUint32 m_numAllocatedBodies;
    hkUint32 m_numMarkedBodies;
    hkUint32 m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<hkUint8, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<hkUint32, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager {
public:
    struct CellData {
        hkArray<hknpMotionId, hkContainerHeapAllocator> m_solverIdToMotionId;
    };
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    hkUint32 m_numAllocatedMotions;
    hkUint32 m_numMarkedMotions;
    hkUint32 m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

typedef hkHandle<unsigned int, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpConstraintManager {
public:
    hknpWorld* m_world;
    class hknpConstraint* m_constraintBuffer;
    hkUint32 m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    hkUint32 m_numAllocatedConstraints;
    hkUint32 m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;
};

struct hknpWorldSignals {
    hkSignal m_worldDestroyed;
    hkSignal m_worldShifted;
    hkSignal m_bodyBufferFull;
    hkSignal m_bodyBufferChanged;
    hkSignal m_bodyCreated;
    hkSignal m_bodyAdded;
    hkSignal m_bodyRemoved;
    hkSignal m_bodyDestroyed;
    hkSignal m_motionBufferFull;
    hkSignal m_motionBufferChanged;
    hkSignal m_motionCreated;
    hkSignal m_motionDestroyed;
    hkSignal m_staticBodyMoved;
    hkSignal m_bodySwitchStaticDynamic;
    hkSignal m_bodyAttached;
    hkSignal m_bodyDetached;
    hkSignal m_bodyShapeChanged;
    hkSignal m_bodyChanged;
    hkSignal m_constraintBufferFull;
    hkSignal m_constraintBufferChanged;
    hkSignal m_constraintCreated;
    hkSignal m_constraintDestroyed;
    hkSignal m_constraintEnabled;
    hkSignal m_constraintDisabled;
    hkSignal m_immediateConstraintAdded;
    hkSignal m_preCollide;
    hkSignal m_postCollide;
    hkSignal m_preSolve;
    hkSignal m_postSolve;
};

class hknpShapeManager {
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

struct hknpWorldCinfo {
    enum SimulationType : int;
    enum LeavingBroadPhaseBehavior : int;
};

class hknpWorld : public hkReferencedObject {
public:
    enum SimulationStage : int;
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    class hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    class hknpSimulation* m_simulation;
    class hknpSpaceSplitter* m_spaceSplitter;
    class hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    class hknpCollisionCacheManager* m_collisionCacheManager;
    class hknpCollisionDispatcher* m_collisionDispatcher;
    class hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    class hknpContactConstraintSolver* m_contactSolver;
    class hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<class hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<class hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    class hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    class hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<class hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<class hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<class hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<class hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    class hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<class hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<class hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    class hknpPostCollideTask* m_postCollideTask;
    class hknpPostSolveTask* m_postSolveTask;
    hkEnum<SimulationStage, hkUint32> m_simulationStage;
    class hknpSimulationContext* m_simulationContext;
    class hknpActionManager* m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType, hkUint8> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior, hkUint8> m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    // Q14: Release read access before assigning the filter to the query.
    struct ReadAccess {
        hknpThreadSafetyCheck& check;
        explicit ReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    hknpCollisionFilter* getCollisionFilter() const {
        ReadAccess read(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter.val();
    }

    void castRay(const hknpRayCastQuery& query, hknpCollisionQueryCollector* collector) const;
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& rotation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* collector2) const;
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& transform,
                          hknpCollisionQueryCollector* collector) const;
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld : public NiObject {
public:
    hkRefPtr<class hkTaskQueue> spTaskQueue;
    BSTArray<class bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<class hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hknpBSWorld* GetWorldNP() const { return spWorldNP.val(); }
    hkRefPtr<hknpBSWorld> spWorldNP;
};

static_assert(offsetof(bhkWorld, spWorldNP) == 0x60, "spWorldNP");
static_assert(offsetof(hknpWorld, m_modifierManager) == 0x150, "m_modifierManager");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "m_threadSafetyCheck");

// Q14: Assign a temporary to the expanded slot and write the filter info before the
// pointer. The inlined copies leave two unused layer-mask stores in Process, as in the game.
// src: PC_PDB_2019 0x141dbf680
// @f4-second-body 0x141dbf680
void InitializeCollisionFilter(hknpCollisionQuery& query, const bhkCollisionQueryRequest& request,
                   const bhkWorld& arWorld, hkLocalArray<hknpBSCustomCollisionFilter>& customFilterA) {
    if (!request.CustomCollideLayers) {
        query.setFilter(arWorld.GetWorldNP()->getCollisionFilter());
    } else {
        hknpBSCustomCollisionFilter& filter = customFilterA.expandOne();
        filter = hknpBSCustomCollisionFilter(request.CustomCollideLayers);
        filter.CustomFilter = query.m_filterData.m_collisionFilterInfo.val();
        query.setFilterInfo(hknpBSCustomCollisionFilter_QueryFilterValueSC);
        query.setFilter(&filter);
    }
}

namespace bhkCollisionQuery {

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : mrLock(arLock) { mrLock.LockForWrite(); }
    ~BSAutoWriteLock() { mrLock.UnlockWrite(); }
private:
    BSReadWriteLock& mrLock;
};

// src: PC_PDB_2019 0x141dbd030
void Process(bhkWorld& arWorld)
{
    AutoMemContext memContext(MC_COLLISION_QUERY, true, __FILE__, __LINE__);
    BSAutoWriteLock writeLock(RequestBufferALock);

    ullRayCastRequestedBegin[0].StartBatch();
    ullRayCastRequestedBegin[1].StartBatch();
    ullRayCastRequestedBegin[2].StartBatch();
    // Q14: Count rays before shapes. In each loop declare the running total
    // before the stop flag and restore that total first when the batch fills.
    uint32_t numRay = ullRayCastRequestedBegin[0].Pending();
    uint32_t numShape = ullRayCastRequestedBegin[1].Pending();
    uint32_t numClosest = ullRayCastRequestedBegin[2].Pending();
    uint32_t numFilter = numClosest + numShape + numRay;

    hkLocalArray<hknpBSCustomCollisionFilter> customFilterA(static_cast<int>(numFilter));
    hkLocalArray<hknpRayCastQuery> rayCastQueryA(static_cast<int>(numRay));
    hkLocalArray<int> rayCastResultSizeA(static_cast<int>(numRay));

    // Q14: Index the requests directly throughout, including during cleanup.
    // Name the result pointer both when queuing and when building each collector.
    uint64_t rayProcessed = 0;
    if (numRay) {
        uint64_t rayIndex = ullRayCastRequestedBegin[0].first;
        uint32_t rayOffset = ullRayCastRequestedBegin[0].ResultOffset();
        uint64_t rayCount = 0;
        bool full = false;
        for (uint32_t i = 0; i < numRay && !full; ++i) {
            hknpRayCastQuery castQuery;
            uint8_t slot = (uint8_t)rayIndex;
            if (RayCastRequestA[slot].InitializeCommand(castQuery)) {
                InitializeCollisionFilter(castQuery, RayCastRequestA[slot], arWorld, customFilterA);
                uint32_t count = RayCastRequestA[slot].GetResultCount();
                uint64_t previousCount = rayCount;
                if (count + rayOffset > 0x100) {
                    rayCount += 0x100 - (uint64_t)rayOffset;
                    rayOffset = 0;
                }
                rayCount += count;
                if (rayCount <= 0x100) {
                    hknpCollisionResult* results = &RayCastResultA[rayOffset];
                    castQuery.SetResults(results);
                    castQuery.m_flags.setAll(hkcdRayQueryFlags::ENABLE_INSIDE_HITS);
                    rayCastQueryA.pushBack(castQuery);
                    rayCastResultSizeA.pushBack(count);
                    RayCastRequestA[slot].SetResultIndex(rayOffset);
                } else {
                    rayCount = previousCount;
                    full = true;
                    --rayIndex;
                }
                rayOffset += count;
            }
            ++rayIndex;
        }
        uint64_t first = ullRayCastRequestedBegin[0].resultBegin;
        rayProcessed = rayIndex - ullRayCastRequestedBegin[0].first;
        uint64_t last = ullRayCastRequestedBegin[0].ResultEnd(rayCount);
        ullRayCastRequestedBegin[0].resultEnd = last;
        for (; first < last; ++first) {
            RayCastResultA[(uint8_t)first].Reset();
        }
    }

    hkLocalArray<hknpShapeCastQuery> shapeCastQueryA(static_cast<int>(numShape));
    hkLocalArray<hkRotationf> shapeCastRotationA(static_cast<int>(numShape));
    hkLocalArray<int> shapeCastResultSizeA(static_cast<int>(numShape));

    // Q14: Reuse the cursor for the shape and closest-point ranges, including retirement.
    uint64_t shapeProcessed = 0;
    uint64_t first;
    if (numShape) {
        uint64_t shapeIndex = ullRayCastRequestedBegin[1].first;
        uint32_t shapeOffset = ullRayCastRequestedBegin[1].ResultOffset();
        uint64_t shapeCount = 0;
        bool full = false;
        for (uint32_t i = 0; i < numShape && !full; ++i) {
            // Q14: Keep the masked shape slot wide. The other two loops narrow to a byte.
            uint64_t slot = shapeIndex & 0xff;
            hknpShapeCastQuery castQuery;
            hkRotationf rot;
            if (ShapeCastRequestA[slot].InitializeCommand(castQuery, rot)) {
                InitializeCollisionFilter(castQuery, ShapeCastRequestA[slot], arWorld, customFilterA);
                uint32_t count = ShapeCastRequestA[slot].GetResultCount();
                uint64_t previousCount = shapeCount;
                if (count + shapeOffset > 0x100) {
                    shapeCount += 0x100 - (uint64_t)shapeOffset;
                    shapeOffset = 0;
                }
                shapeCount += count;
                if (shapeCount <= 0x100) {
                    hknpCollisionResult* results = &ShapeCastResultA[shapeOffset];
                    castQuery.SetResults(results);
                    shapeCastQueryA.pushBack(castQuery);
                    shapeCastResultSizeA.pushBack(count);
                    shapeCastRotationA.pushBack(rot);
                    ShapeCastRequestA[slot].SetResultIndex(shapeOffset);
                } else {
                    shapeCount = previousCount;
                    full = true;
                    --shapeIndex;
                }
                shapeOffset += count;
            }
            ++shapeIndex;
        }
        first = ullRayCastRequestedBegin[1].resultBegin;
        shapeProcessed = shapeIndex - ullRayCastRequestedBegin[1].first;
        uint64_t last = ullRayCastRequestedBegin[1].ResultEnd(shapeCount);
        ullRayCastRequestedBegin[1].resultEnd = last;
        for (; first < last; ++first) {
            ShapeCastResultA[(uint8_t)first].Reset();
        }
    }

    hkLocalArray<hknpClosestPointsQuery> closestPointsQueryA(static_cast<int>(numClosest));
    hkLocalArray<const hknpShape*> localQueryObjectA(static_cast<int>(numClosest));
    hkLocalArray<hkTransformf> closestPointsTransfA(static_cast<int>(numClosest));
    hkLocalArray<int> closestPointResultSizeA(static_cast<int>(numClosest));

    uint64_t closestProcessed = 0;
    if (numClosest) {
        uint64_t closestIndex = ullRayCastRequestedBegin[2].first;
        uint32_t closestOffset = ullRayCastRequestedBegin[2].ResultOffset();
        uint64_t closestCount = 0;
        bool full = false;
        for (uint32_t i = 0; i < numClosest && !full; ++i) {
            uint8_t slot = (uint8_t)closestIndex;
            hknpClosestPointsQuery closestQuery;
            hkTransformf queryTransf;
            if (bhkCollisionQueryRequest_InitializeCommand(&ClosestRequestA[slot], closestQuery, queryTransf, localQueryObjectA)) {
                InitializeCollisionFilter(closestQuery, ClosestRequestA[slot], arWorld, customFilterA);
                uint32_t count = ClosestRequestA[slot].GetResultCount();
                uint64_t previousCount = closestCount;
                if (count + closestOffset > 0x100) {
                    closestCount += 0x100 - (uint64_t)closestOffset;
                    closestOffset = 0;
                }
                closestCount += count;
                if (closestCount <= 0x100) {
                    hknpCollisionResult* results = &ClosestResultA[closestOffset];
                    closestQuery.SetResults(results);
                    closestPointsQueryA.pushBack(closestQuery);
                    closestPointResultSizeA.pushBack(count);
                    closestPointsTransfA.pushBack(queryTransf);
                    ClosestRequestA[slot].SetResultIndex(closestOffset);
                } else {
                    closestCount = previousCount;
                    full = true;
                    --closestIndex;
                }
                closestOffset += count;
            }
            ++closestIndex;
        }
        first = ullRayCastRequestedBegin[2].resultBegin;
        closestProcessed = closestIndex - ullRayCastRequestedBegin[2].first;
        uint64_t last = first + closestCount;
        ullRayCastRequestedBegin[2].resultEnd = last;
        for (; first < last; ++first) {
            ClosestResultA[(uint8_t)first].Reset();
        }
    }

    // Q14: Test the three arrays for work before entering the collector loops.
    if (!rayCastQueryA.isEmpty() || !shapeCastQueryA.isEmpty() || !closestPointsQueryA.isEmpty()) {
        for (int i = 0; i < rayCastQueryA.getSize(); ++i) {
            hknpCollisionResult* results = rayCastQueryA[i].GetResults();
            hknpFixedClosestHitCollector collector(results, rayCastResultSizeA[i]);
            arWorld.GetWorldNP()->castRay(rayCastQueryA[i], &collector);
        }
        for (int i = 0; i < shapeCastQueryA.getSize(); ++i) {
            hknpCollisionResult* results = shapeCastQueryA[i].GetResults();
            hknpFixedClosestHitCollector collector(results, shapeCastResultSizeA[i]);
            arWorld.GetWorldNP()->castShape(shapeCastQueryA[i], shapeCastRotationA[i], &collector, 0);
        }
        for (int i = 0; i < closestPointsQueryA.getSize(); ++i) {
            hknpCollisionResult* results = closestPointsQueryA[i].GetResults();
            hknpFixedClosestHitCollector collector(results, closestPointResultSizeA[i]);
            arWorld.GetWorldNP()->getClosestPoints(closestPointsQueryA[i], closestPointsTransfA[i], &collector);
        }
    }

    uint64_t rayBegin = ullRayCastRequestedBegin[0].first;
    uint64_t shapeBegin = ullRayCastRequestedBegin[1].first;
    uint64_t rayEnd = ullRayCastRequestedBegin[0].ProcessedEnd(rayProcessed);
    ullRayCastRequestedBegin[0].processedBegin = rayBegin;
    ullRayCastRequestedBegin[0].processedEnd = rayEnd;
    ullRayCastRequestedBegin[1].processedBegin = shapeBegin;
    if (!rayCastQueryA.isEmpty()) {
        ullRayCastRequestedBegin[0].first = ullRayCastRequestedBegin[0].processedEnd;
    }
    ullRayCastRequestedBegin[1].processedEnd = ullRayCastRequestedBegin[1].ProcessedEnd(shapeProcessed);
    if (shapeCastQueryA.getSize() != 0) {
        for (uint64_t k = shapeBegin; k < ullRayCastRequestedBegin[1].processedEnd; ++k) {
            if (ShapeCastRequestA[static_cast<uint8_t>(k)].GetQueryType() != bhkCollisionQueryRequest::CANCELLED) {
                ShapeCastRequestA[static_cast<uint8_t>(k)].spShape = (const hknpShape*)0;
            }
        }
        ullRayCastRequestedBegin[1].first = ullRayCastRequestedBegin[1].processedEnd;
    }

    first = ullRayCastRequestedBegin[2].first;
    ullRayCastRequestedBegin[2].processedBegin = first;
    ullRayCastRequestedBegin[2].processedEnd = first + closestProcessed;
    if (closestPointsQueryA.getSize() != 0) {
        for (uint64_t k = first; k < ullRayCastRequestedBegin[2].processedEnd; ++k) {
            if (ClosestRequestA[static_cast<uint8_t>(k)].GetQueryType() != bhkCollisionQueryRequest::CANCELLED) {
                ClosestRequestA[static_cast<uint8_t>(k)].spShape = (const hknpShape*)0;
            }
        }
        ullRayCastRequestedBegin[2].first = ullRayCastRequestedBegin[2].processedEnd;
    }

    for (int i = 0; i < localQueryObjectA.getSize(); ++i) {
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().temp(), const_cast<hknpShape*>(localQueryObjectA[i]));
    }
}

}
