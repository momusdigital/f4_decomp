// Functions of Havok/physics/physics/dynamics/world/hknpWorld in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpDeactivationState.h"
#include "havok_base.h"

// @f4 0x1414bdbd0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:1260
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpWorld_addBodies {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry

extern "C" {
    extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0;
    extern const hkQuadFloat32 hkIntSpaceUtil_s_aabb16Max;
}

static __forceinline hkUint8 lowByte(hkUint32 value)
{
    union { hkUint32 m_all; hkUint8 m_bytes[4]; } v;
    v.m_all = value;
    return v.m_bytes[0];
}

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance();

    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* p) { m_end = p; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

static __forceinline void monitorBeginList(const char* listName, const char* firstSplit)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(stream.getEnd());
        h->m_commandAndMonitor = listName;
        h->m_nameOfFirstSplit = firstSplit;
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

static __forceinline void monitorSplitList(const char* splitName)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = splitName;
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

static __forceinline void monitorEndList()
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "lt";
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<hkUint32, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : hkHandle<hkUint32, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
    __forceinline int getIndex() const { return static_cast<int>(m_value); }
};

struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionId : public hkHandle<hkUint32, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    __forceinline explicit hknpMotionId(hkUint32 v) : hkHandle<hkUint32, 2147483647, hknpMotionIdBaseDiscriminant>(v) {}
    __forceinline int getIndex() const { return static_cast<int>(m_value); }
};

struct hknpIslandIdDiscriminant {};
typedef hkHandle<hkUint16, 65535, hknpIslandIdDiscriminant> hknpIslandId;

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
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

template <> class hknpThreadSafetyCheck::Accessor<1>
{
public:
    __forceinline Accessor(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~Accessor() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};


class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
        IS_TRIGGER = 1 << 4,
        IS_ADDED_TO_WORLD = 1 << 10
    };

    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hknpBodyId m_id;                                         // 0x60
    hknpBodyId m_nextAttachedBodyId;                         // 0x64
    hknpMotionId m_motionId;                                 // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hkUint16 m_materialId;                                   // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkUint16 m_radiusOfComCenteredBoundingSphere;            // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkUint64 m_motionToBodyRotation;                         // 0x80
    hkUint64 m_userData;                                     // 0x88
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                  // 0x00
    hkVector4f m_orientation;                                // 0x10
    hkUint16 m_inverseInertia[4];                            // 0x20
    hknpBodyId m_firstAttachedBodyId;                        // 0x28
    hkUint32 m_solverId;                                     // 0x2c
    hkUint8 m_rest[0x80 - 0x30];                             // 0x30
};


class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    hkUint64 m_qualityModifiedSignal;                        // 0x10
    hkUint64 m_pad18;                                        // 0x18
    hknpBodyQuality m_qualities[32];                         // 0x20
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;                               // 0x00
    hkVector4f m_bitOffsetHigh;                              // 0x10
    hkVector4f m_bitScale;                                   // 0x20
    hkVector4f m_bitScaleInv;                                // 0x30
    hkAabb m_aabb;                                           // 0x40

    __forceinline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f zero; zero.setZero();
        hkVector4f maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;
        hkVector4f scale = m_bitScale;
        hkVector4f mi; mi.setAdd(aabbF.m_min, m_bitOffsetLow); mi.mul(scale);
        mi.setMax(zero, mi); mi.setMin(maxVal, mi);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max); ma.mul(scale);
        ma.setMax(zero, ma); ma.setMin(maxVal, ma);
        hkIntVector mii; mii.setConvertF32toS32(mi);
        hkIntVector mai; mai.setConvertF32toS32(ma);
        hkIntVector c; c.setConvertU32ToU16(mii, mai);
        c.store<4>(reinterpret_cast<hkUint32*>(&aabbOut));
    }
};

class hknpCollisionFilter;


class hknpBroadPhase
{
public:
    struct __declspec(align(16)) AabbQuery
    {
        hkAabb16 m_aabb16;                                   // 0x00
        const hknpCollisionFilter* m_collisionFilter;        // 0x10
        hknpQueryFilterData m_filterData;                    // 0x18
        const hknpBody* m_bodies;                            // 0x28

        __forceinline AabbQuery()
        {
            m_filterData.m_collisionFilterInfo = 0;
            m_filterData.m_materialId = 0xffff;
            m_filterData.m_userData = 0;
            m_collisionFilter = 0;
            m_bodies = 0;
        }
    };

    virtual ~hknpBroadPhase();                                                                           // 0x00
    virtual void addBodies(const hknpBodyId* bodyIds, int numBodies, const hknpBody* bodies);            // 0x08
    virtual void vslot02();                                                                              // 0x10
    virtual void vslot03();                                                                              // 0x18
    virtual void vslot04();                                                                              // 0x20
    virtual void vslot05();                                                                              // 0x28
    virtual void vslot06();                                                                              // 0x30
    virtual void vslot07();                                                                              // 0x38
    virtual void vslot08();                                                                              // 0x40
    virtual void vslot09();                                                                              // 0x48
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId>& bodyIdsOut) const;               // 0x50
};

class hknpModifierManager
{
public:
    hkUint8 m_pad000[0x5e8];
    const hknpCollisionFilter* m_collisionFilter;            // 0x5e8
};

class hknpDeactivatedIsland
{
public:
    hkUint8 m_pad00[0x50];
    hknpIslandId m_islandId;                                 // 0x50
    hknpIslandId m_nextConnectedIslandId;                    // 0x52
    hknpIslandId m_headConnectedIslandId;                    // 0x54
    hkUint16 m_garbageIndex;                                 // 0x56
    hkBool m_useExclusiveCacheRanges;                        // 0x58
    hkBool m_isMarkedForActivation;                          // 0x59
};


class hknpWorld;

class hknpDeactivationManager
{
public:
    enum AddInactiveBodyResult
    {
        ADDED_AS_ACTIVE = 0,
        ADDED_AS_INACTIVE = 1,
        ALREADY_IN_ISLAND = 2
    };

    hknpWorld* m_world;                                      // 0x00
    hkArray<hknpDeactivationState> m_deactivationStates;     // 0x08
    hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;    // 0x18
    hkArray<hknpIslandId> m_freeIslandIds;                   // 0x28
    hkUint8 m_bodyLinks[16];                                 // 0x38
    hkArray<hknpBodyId> m_bodiesMarkedForDeactivation;       // 0x48
    hkArray<hknpIslandId> m_islandsMarkedForActivation;      // 0x58

    void activateMarkedIslands(bool updateBodyFlags);
    AddInactiveBodyResult addInactiveBody(hknpBodyId bodyId);
};

class hknpMotionManager
{
public:
    void* m_bodyManager;                                     // 0x00
    hkArray<hknpMotion> m_motions;                           // 0x08
    hkUint8 m_pad18[0x48 - 0x18];                            // 0x18

    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
};

class hknpBodyManager
{
    friend class hknpWorld;
public:
    enum ScheduledBodyFlagsEnum
    {
        SCHEDULED_ADD_ACTIVE = 1,
        SCHEDULED_ADD_INACTIVE = 4,
        SCHEDULED_STATIC_ADDED = 0x20
    };

    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, hkUint16> m_scheduledBodyFlags;
        hkUint32 m_pendingAddIndex;

        void clear();
    };

    __forceinline void setScheduledBodyFlags(hknpBodyId bodyId, hkFlags<ScheduledBodyFlagsEnum, hkUint16> flags)
    {
        hkUint32& changeIdx = m_scheduledBodyChangeIndices[bodyId.getIndex()];
        ScheduledBodyChange* change;
        if (changeIdx != 0x7fffffff)
        {
            change = &m_scheduledBodyChanges[changeIdx];
        }
        else
        {
            changeIdx = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges.expandOne();
            change->clear();
            change->m_bodyId = bodyId;
        }
        change->m_scheduledBodyFlags.orWith(flags.get());
    }

    hknpWorld* m_world;                                      // 0x00
    hknpMotionManager* m_motionManager;                      // 0x08
    hkArray<hknpBody> m_bodies;                              // 0x10 (world +0x20)
    hkBool m_bodyBufferIsUserOwned;                          // 0x20
    hknpBodyId m_firstFreeBodyId;                            // 0x24
    hkArray<hkAabb16> m_previousAabbs;                       // 0x28 (world +0x38)
    hkUint8 m_pad38[0x88 - 0x38];                            // 0x38
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;     // 0x88 (world +0x98)
    hkArray<hkUint32> m_scheduledBodyChangeIndices;          // 0x98 (world +0xa8)
    hkArray<hknpBodyId> m_bodiesToAddAsActive;               // 0xa8
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;             // 0xb8

protected:
    void appendToPendingAddList(const hknpBodyId* ids, int numIds, hkFlags<ScheduledBodyFlagsEnum, hkUint16> flags);
    void addBodyGroupToActiveGroup(hknpBodyId bodyId);
};

template <typename P0, typename P1>
class hkSignal2
{
public:
    hkUlong m_handlers;

    __forceinline bool hasHandlers() const { return (m_handlers & ~hkUlong(3)) != 0; }
    void fire(P0 p0, P1 p1);
};

struct hknpWorldSignals
{
    hkUint8 m_pad00[0x28];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyAdded;           // 0x28 (world +0x4d8)
    hkUint8 m_pad30[0xe8 - 0x30];
};

struct hknpMotionUtil
{
    static void calcSweptBodyAabb(
        hknpBody* body,
        const hknpMotion& motion,
        const hknpBodyQuality& quality,
        const hkSimdFloat32& collisionTolerance,
        const hknpSolverInfo& solverInfo,
        hkIntSpaceUtil& intSpaceUtil);
};

namespace hknpBSBroadPhaseConfigUtil
{
    hkUint8 getBroadphaseLayerAsActive(const hknpBody& body);
}

class hknpWorld : public hkReferencedObject
{
public:
    enum AdditionMode
    {
        ADD_BODY_DO_NOT_ADD = 0,
        ADD_BODY_NOW = 1,
        ADD_BODY_DELAYED = 2
    };

    enum AdditionFlagsEnum
    {
        ADD_INACTIVE = 1
    };

    hknpBodyManager m_bodyManager;                           // 0x010
    hknpMotionManager m_motionManager;                       // 0x0d8
    hkUint8 m_pad120[0x150 - 0x120];                         // 0x120
    hknpModifierManager* m_modifierManager;                  // 0x150
    hkUint8 m_pad158[0x178 - 0x158];                         // 0x158
    hknpBroadPhase* m_broadPhase;                            // 0x178
    hkIntSpaceUtil m_intSpaceUtil;                           // 0x180
    hkSimdFloat32 m_collisionTolerance;                      // 0x1e0
    hkUint8 m_pad1f0[0x330 - 0x1f0];                         // 0x1f0
    hknpSolverInfo m_solverInfo;                             // 0x330
    hkUint8 m_pad470[0x498 - 0x470];                         // 0x470
    hkBool m_deactivationEnabled;                            // 0x498
    hknpDeactivationManager* m_deactivationManager;          // 0x4a0
    hkBool m_deleteCachesOnDeactivation;                     // 0x4a8
    hknpWorldSignals m_signals;                              // 0x4b0
    hkUint8 m_pad598[0x5d8 - 0x598];                         // 0x598
    hknpBodyQualityLibrary* m_qualityLibrary;                // 0x5d8
    hkUint8 m_pad5e0[0x690 - 0x5e0];                         // 0x5e0
    hknpThreadSafetyCheck m_threadSafetyCheck;               // 0x690

    __forceinline hknpBodyManager& getBodyManager()
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_bodyManager;
    }

    __forceinline const hknpBodyQualityLibrary* getBodyQualityLibrary() const
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_qualityLibrary;
    }

    __forceinline const hknpCollisionFilter* getCollisionFilter() const
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.getIndex()];
    }

    __forceinline hknpBody& getBodyWritable(hknpBodyId id)
    {
        hknpThreadSafetyCheck::Accessor<1> lock(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.getIndex()];
    }

    __forceinline hknpMotion& getMotionWritable(const hknpBody& body)
    {
        hknpThreadSafetyCheck::Accessor<1> lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[body.m_motionId.getIndex()];
    }

    __forceinline hknpMotion& getMotionWritable(hknpMotionId id)
    {
        hknpThreadSafetyCheck::Accessor<1> lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.getIndex()];
    }

    void activateBodies(const hkArrayBase<hknpBodyId>& bodyIds, hkUint8 layer);
    void invalidateInactiveCachesForBodies(const hkArrayBase<hknpBodyId>& bodyIds);

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, hkUint8> additionFlags);

protected:
    void registerBodyAtActiveList(hknpBodyId bodyId, hknpMotionId motionId);
};

void hknpWorld::addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, hkUint8> additionFlags)
{
    hknpThreadSafetyCheck::Accessor<1> writeLock(m_threadSafetyCheck);
    getBodyManager();
    hknpMotionManager& mm = m_motionManager;

    if (numIds <= 0 || additionMode == ADD_BODY_DO_NOT_ADD)
    {
        return;
    }

    if (!m_deactivationEnabled)
    {
        additionFlags.andWith(static_cast<hkUint8>(~ADD_INACTIVE));
    }

    if (additionMode == ADD_BODY_DELAYED)
    {
        if (additionFlags.anyIsSet(ADD_INACTIVE))
        {
            m_bodyManager.appendToPendingAddList(ids, numIds, hknpBodyManager::SCHEDULED_ADD_INACTIVE);
        }
        else
        {
            m_bodyManager.appendToPendingAddList(ids, numIds, hknpBodyManager::SCHEDULED_ADD_ACTIVE);
        }
        return;
    }

    monitorBeginList("LtAddBodies", "StSetup");

    for (int i = 0; i < numIds; ++i)
    {
        hknpBodyId id = ids[i];
        hknpBody* __restrict bodyPtr = &m_bodyManager.m_bodies[id.getIndex()];
        hknpBody& body = *bodyPtr;
        const hknpBodyQualityLibrary* qualityLib = getBodyQualityLibrary();
        hkUint32 flags = body.m_flags;
        const hknpBodyQuality& quality = qualityLib->m_qualities[body.m_qualityId];

        if (flags & hknpBody::IS_DYNAMIC)
        {
            if (!lowByte(flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE)) && body.m_indexIntoActiveListOrDeactivatedIslandId != 0x7fffffff)
            {
                hknpDeactivationManager* dm = m_deactivationManager;
                hknpDeactivatedIsland* island = dm->m_deactivatedIslands[static_cast<hkUint16>(body.m_indexIntoActiveListOrDeactivatedIslandId)];
                hknpIslandId curId = island->m_headConnectedIslandId;
                do
                {
                    hknpDeactivatedIsland* cur = dm->m_deactivatedIslands[curId.value()];
                    if (!cur->m_isMarkedForActivation)
                    {
                        cur->m_isMarkedForActivation = true;
                        dm->m_islandsMarkedForActivation.pushBack(curId);
                    }
                    curId = cur->m_nextConnectedIslandId;
                } while (curId.value() != 0xffff);
                m_deactivationManager->activateMarkedIslands(true);
            }

            flags |= hknpBody::IS_ADDED_TO_WORLD;
            body.m_flags = flags;
            if (!additionFlags.anyIsSet(ADD_INACTIVE))
            {
                registerBodyAtActiveList(id, body.m_motionId);
            }
            else
            {
                body.m_flags = flags & ~hknpBody::IS_ACTIVE;
            }

            hknpMotion& motion = getMotionWritable(body);
            hknpMotionUtil::calcSweptBodyAabb(&body, motion, quality, m_collisionTolerance, m_solverInfo, m_intSpaceUtil);
        }
        else
        {
            m_bodyManager.setScheduledBodyFlags(id, hknpBodyManager::SCHEDULED_STATIC_ADDED);

            hkAabb aabb;
            body.m_shape->calcAabb(body.m_transform, aabb);
            hkSimdFloat32 halfTol;
            halfTol.m_real = _mm_mul_ps(m_collisionTolerance.m_real, g_vectorfConstants_18_m128_f32_0);
            aabb.expandBy(halfTol);
            m_intSpaceUtil.convertAabb(aabb, body.m_aabb);

            hkInplaceArray<hknpBodyId, 512> bodyIds;
            hknpBroadPhase::AabbQuery query;
            hkVector4f aabbVec; aabbVec.load<4>(reinterpret_cast<const hkReal*>(&body.m_aabb));
            hkIntVector packedAabb; packedAabb.m_quad = _mm_castps_si128(aabbVec.m_quad);
            packedAabb.store<4>(reinterpret_cast<hkUint32*>(&query.m_aabb16));
            query.m_collisionFilter = getCollisionFilter();
            query.m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
            query.m_bodies = m_bodyManager.m_bodies.begin();
            m_broadPhase->queryAabb(query, bodyIds);

            if (!additionFlags.anyIsSet(ADD_INACTIVE) || (body.m_flags & hknpBody::IS_TRIGGER))
            {
                hkUint8 layer = hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(body);
                activateBodies(bodyIds, layer);
            }
            invalidateInactiveCachesForBodies(bodyIds);
        }

        hkAabb16& prevAabb = m_bodyManager.m_previousAabbs[id.getIndex()];
        prevAabb.m_min[1] = 0xffff;
        prevAabb.m_min[2] = 0xffff;
        prevAabb.m_max[0] = 0;
        prevAabb.m_min[0] = 0xffff;
        prevAabb.m_key = 0;
        prevAabb.m_max[1] = 0;
        prevAabb.m_max[2] = 0;
        prevAabb.m_key1 = 0;
    }

    monitorSplitList("StAddToBroadPhase");

    if (!additionFlags.anyIsSet(ADD_INACTIVE))
    {
        m_broadPhase->addBodies(ids, numIds, m_bodyManager.m_bodies.begin());
    }
    else
    {
        hkArray<hknpBodyId, hkContainerTempAllocator> bodiesToAddToBroadphase;
        for (int i = 0; i < numIds; ++i)
        {
            const hknpBody& body = getBody(ids[i]);
            if (body.m_flags & hknpBody::IS_DYNAMIC)
            {
                hknpDeactivationManager::AddInactiveBodyResult res = m_deactivationManager->addInactiveBody(ids[i]);
                if (res == hknpDeactivationManager::ADDED_AS_ACTIVE)
                {
                    hknpDeactivationState& state = m_deactivationManager->m_deactivationStates[body.m_motionId.getIndex()];
                    state.m_frameCounter = static_cast<hkUint8>(ids[i].value() & 3);
                    if (state.m_numDeactivationChecks != 0xff)
                    {
                        state.m_numDeactivationChecks = 0;
                    }
                    hknpMotion& motion = getMotionWritable(body.m_motionId);
                    if (motion.m_solverId == 0x7fffffff)
                    {
                        mm.addActiveMotion(motion, body.m_motionId);
                    }
                    m_bodyManager.addBodyGroupToActiveGroup(ids[i]);
                }
                else if (res == hknpDeactivationManager::ALREADY_IN_ISLAND)
                {
                    continue;
                }
            }

            hknpBodyId curId = ids[i];
            bodiesToAddToBroadphase.clear();
            do
            {
                hknpBody& curBody = getBodyWritable(curId);
                bodiesToAddToBroadphase.pushBack(curBody.m_id);
                curId = curBody.m_nextAttachedBodyId;
            } while (curId.value() != 0x7fffffff && curId != ids[i]);

            m_broadPhase->addBodies(bodiesToAddToBroadphase.begin(), bodiesToAddToBroadphase.getSize(), m_bodyManager.m_bodies.begin());
        }
    }

    monitorSplitList("StFireCallbacks");

    if (m_signals.m_bodyAdded.hasHandlers())
    {
        for (int i = 0; i < numIds; ++i)
        {
            const hknpBodyId id = ids[i];
            m_signals.m_bodyAdded.fire(this, id);
        }
    }

    getBodyManager();
    monitorEndList();
}
}   // namespace ns_hknpWorld_addBodies
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414beea0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2044
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpWorld_attachBodies {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry

// src: PC_PDB_2019 0x1414beea0
// hknpWorld::attachBodies: moves bodies onto the target body's motion (activating them, re-registering them in the
// active list) and drops the forced new collision pairs between bodies that are now attached together.

struct hknpBodyId
{
    bool operator==(const hknpBodyId& other) const { return m_serialAndIndex == other.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& other) const { return m_serialAndIndex != other.m_serialAndIndex; }
    int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_serialAndIndex;
};

struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};


class hknpMotion
{
public:
    char m_pad0[0x28];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0x54];
};

class hknpBody
{
public:
    // Low byte of the flags selected by the mask.
    __forceinline hkUint8 testFlags(hkUint32 mask) const
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } selected;
        selected.m_all = m_flags & mask;
        return selected.m_bytes[0];
    }
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    char m_pad0[0x40];
    unsigned int m_flags;
    char m_pad44[0x20];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    char m_pad70[0x20];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// holds read access to a world for the scope
class hknpReadAccessScope
{
public:
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_check;
};

// holds write access to a world for the scope
class hknpWriteAccessScope
{
public:
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }

    hknpThreadSafetyCheck* m_check;
};

class hknpWorld;

template <typename A, typename B>
class hkSignal2
{
public:
    void fire(A a, B b);
    void* m_slots;
};

template <typename A, typename B, typename C>
class hkSignal3
{
public:
    void fire(A a, B b, C c);
    void* m_slots;
};

class hknpDeactivationManager
{
public:
    void activateMarkedIslands(bool force);
};

class hknpCollisionCacheManager
{
public:
    char m_pad0[0xc00];
    hkArray<hknpBodyIdPair> m_forcedNewBodyPairs;
};

class hknpWorld
{
public:
    enum UpdateMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES = 0,
        KEEP_MASS_PROPERTIES = 2
    };

    enum RebuildMassPropertiesMode
    {
        REBUILD_DELAYED = 1
    };

    void attachBodies(hknpBodyId targetBodyId, const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties);
    void activateBody(hknpBodyId bodyId);
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode);

    __forceinline void checkReadAccess() { hknpReadAccessScope access(&m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(const hknpBodyId& id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpBody& accessBody(hknpBodyId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_motions[(int)id.m_serialAndIndex];
    }

protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* orientation);
    void removeBodyFromMotion(hknpBody* body);
    void registerBodyAtActiveList(hknpBodyId bodyId, hknpMotionId motionId);
    void unregisterBodyAtActiveList(hknpBody* body);

public:
    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0xe0 - 0x28];
    hknpMotion* m_motions;
    char m_pade8[0x1f0 - 0xe8];
    hknpCollisionCacheManager* m_collisionCacheManager;
    char m_pad1f8[0x4a0 - 0x1f8];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad4a8[0x520 - 0x4a8];
    hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId> m_bodyAttachedSignal;
    char m_pad528[0x538 - 0x528];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyChangedSignal;
    char m_pad540[0x690 - 0x540];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::attachBodies(hknpBodyId targetBodyId, const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties)
{
    hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
    checkReadAccess();

    const hknpBody& targetBody = getBody(targetBodyId);
    hknpMotionId targetMotionId = targetBody.m_motionId;
    bool rebuildMassProperties = (updateMassProperties != KEEP_MASS_PROPERTIES) && !(targetBody.m_flags & 5);

    for (int i = 0; i < numIds; i++)
    {
        hknpBodyId bodyId = bodyIds[i];
        hknpBody& body = accessBody(bodyId);
        if (body.m_motionId.m_serialAndIndex == targetBody.m_motionId.m_serialAndIndex)
        {
            continue;
        }

        m_bodyAttachedSignal.fire(this, bodyId, targetBodyId);

        bool activate = false;
        if (!body.testFlags(9))
        {
            activateBody(bodyId);
            activate = true;
        }
        if (!targetBody.testFlags(9))
        {
            activateBody(targetBodyId);
            activate = true;
        }
        if (activate)
        {
            m_deactivationManager->activateMarkedIslands(true);
        }

        hkUint32 isActive = body.m_indexIntoActiveListOrDeactivatedIslandId + 1;
        if (body.m_motionId.m_serialAndIndex != 0)
        {
            if (isActive)
            {
                unregisterBodyAtActiveList(&body);
            }
            removeBodyFromMotion(&body);
        }
        addBodyToMotion(bodyId, targetMotionId, 0);
        if (isActive)
        {
            registerBodyAtActiveList(bodyId, targetMotionId);
            rebuildBodyCollisionCaches(bodyId);
        }

        if (!rebuildMassProperties)
        {
            body.updateComCenteredBoundingRadius(getMotion(body.m_motionId));
        }

        m_bodyChangedSignal.fire(this, bodyId);
    }

    const hknpMotion& targetMotion = getMotion(targetBody.m_motionId);
    if (m_collisionCacheManager->m_forcedNewBodyPairs.getSize())
    {
        hkInplaceArray<hknpBodyId, 128> attachedBodies;
        hknpBodyId firstBodyId = targetMotion.m_firstAttachedBodyId;
        hknpBodyId attachedBodyId = firstBodyId;
        do
        {
            attachedBodies.pushBack(attachedBodyId);
            attachedBodyId = m_bodies[attachedBodyId.value()].m_nextAttachedBodyId;
        } while (attachedBodyId != firstBodyId);

        for (int i = m_collisionCacheManager->m_forcedNewBodyPairs.getSize() - 1; i >= 0; i--)
        {
            const hknpBodyIdPair& pair = m_collisionCacheManager->m_forcedNewBodyPairs[i];
            if (attachedBodies.indexOf(pair.m_bodyA) != -1 && attachedBodies.indexOf(pair.m_bodyB) != -1)
            {
                hkArray<hknpBodyIdPair>& pairs = m_collisionCacheManager->m_forcedNewBodyPairs;
                pairs.popBack();
                if (pairs.getSize() != i)
                {
                    hkMemUtil::memCpyOneAligned<sizeof(hknpBodyIdPair), __alignof(hknpBodyIdPair)>(&pairs[i], &pairs[pairs.getSize()]);
                }
            }
        }
    }

    if (rebuildMassProperties)
    {
        rebuildMotionMassProperties(targetMotionId, REBUILD_DELAYED);
    }
    m_bodyChangedSignal.fire(this, targetBodyId);
}
}   // namespace ns_hknpWorld_attachBodies
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414bf2d0  Havok/physics/physics/dynamics/world/hknpWorld.cpp:2178
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpWorld_detachBodies {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry

// src: PC_PDB_2019 0x1414bf2d0
// hknpWorld::detachBodies: takes each body off the motion it shares with other bodies, gives it a motion of its own,
// corrects the mass properties of the motion it left, and asks for collision pairs with the bodies it was attached to.

// 16-byte aligned like the SDK's own declaration (the shared header has no alignment)
struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;



struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};


// hkString::memCmp (a static member in the game; the shared header has hkString as a namespace)
int hkString_memCmp(const void* buf1, const void* buf2, int n);

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hkMassProperties
{
    __forceinline hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    __forceinline hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* massProperties) const;

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& massProperties) const;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
};

struct hknpShapeMassProperties
{
    char m_pad0[0x10];
    hkCompressedMassProperties m_compressedMassProperties;
};

class hknpShape
{
public:
    struct MassConfig
    {
        __forceinline MassConfig()
        {
            m_density = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = 0;
        }

        int m_quality;
        float m_inertiaFactor;
        float m_density;
    };

    virtual void v00(); virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void getType();
    virtual void calcSize(); virtual void calcAabb(); virtual void getMutationSignals(); virtual void getNumberOfSupportVertices(); virtual void getSupportVertices();
    virtual void getSupportingVertex(); virtual void convertVertexIdsToVertices(); virtual void getNumberOfFaces(); virtual void getFaceInfo(); virtual void getFaceVertices();
    virtual void getSupportingFace(); virtual void calcMinAngleBetweenFaces(); virtual void getSignedDistances(); virtual void getSignedDistanceContacts(); virtual void createShapeKeyMask();
    virtual void getShapeKeys(); virtual void getLeafShapes(); virtual void castRayImpl(); virtual void queryPointImpl(); virtual void v24();
    virtual void v25(); virtual void selectLevelOfDetail();
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massProperties) const;

    char m_pad8[0x18];
    hkRefCountedProperties* m_properties;
};

struct hknpMotionCinfo
{
    hknpMotionCinfo();

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocity) const;
    void getInverseInertiaWorld(hkMatrix3f& inverseInertiaWorld) const;
    void setFromMassProperties(const hkMassProperties& massProperties, const hkTransformf& massPropertiesTransform);

    // a motion with all inverse inertia values zero cannot move
    __forceinline bool isDynamic() const
    {
        const hkUint32 zero[2] = { 0, 0 };
        return hkString_memCmp(m_inverseInertia, zero, sizeof(zero)) != 0;
    }

    __forceinline hkSimdFloat32 getMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invInertia.getW());
        return mass;
    }

    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0xc];
    hkUint16 m_motionPropertiesId;
    char m_pad3a[4];
    hkUint8 m_cellIndex;
    char m_pad3f[1];
    hkVector4f m_linearVelocity;
    char m_pad50[0x30];
};

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
        TEMP_REBUILD_COLLISION_CACHES = 1 << 13
    };

    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* orientation);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    // Low byte of the flags selected by the mask.
    __forceinline hkUint8 testFlags(hkUint32 mask) const
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } selected;
        selected.m_all = m_flags & mask;
        return selected.m_bytes[0];
    }

    __forceinline void getCenterOfMassLocal(hkVector4f& comLocal) const
    {
const hkSimdFloat32 x = m_transform.getColumn<0>().getW();
        const hkSimdFloat32 y = m_transform.getColumn<1>().getW();
        const hkSimdFloat32 z = m_transform.getColumn<2>().getW();
        comLocal.set(x, y, z, z);
    }

    hkTransformf m_transform;
    unsigned int m_flags;
    hknpShape* m_shape;
    char m_pad50[0x14];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    char m_pad6c[0x24];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// holds read access to a world for the scope
class hknpReadAccessScope
{
public:
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_check;
};

// holds write access to a world for the scope
class hknpWriteAccessScope
{
public:
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }

    hknpThreadSafetyCheck* m_check;
};

class hknpWorld;
class hknpSpaceSplitter;

template <typename A, typename B>
class hkSignal2
{
public:
    void fire(A a, B b);
    __forceinline bool hasSubscriptions() const { return ((hkUlong)m_slots & ~hkUlong(3)) != 0; }
    void* m_slots;
};

template <typename A, typename B, typename C>
class hkSignal3
{
public:
    void fire(A a, B b, C c);
    void* m_slots;
};

class hknpDeactivationManager
{
public:
    void activateMarkedIslands(bool force);
};

class hknpBodyManager;
class hknpMotionManager
{
public:
    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfo) const;
    void initializeMotion(hknpMotion* __restrict motion, const hknpMotionCinfo& motionCinfo, const hknpSpaceSplitter& spaceSplitter) const;
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    hknpBodyManager* m_pad0;
    hkArray<hknpMotion> m_motions;
    char m_pad18[0x30];
};

class hknpWorld
{
public:
    enum UpdateMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES = 0,
        UPDATE_MASS_PROPERTIES = 1,
        KEEP_MASS_PROPERTIES = 2
    };

    enum RebuildMassPropertiesMode
    {
        REBUILD_NOW = 0,
        REBUILD_DELAYED = 1
    };

    void detachBodies(const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties);
    void activateBody(hknpBodyId bodyId);
    hknpMotionId createMotion(const hknpMotionCinfo& motionCinfo);
    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode);
    void forceBodyPairCollisions(hknpBodyIdPair* pairs, int numPairs);

    __forceinline void checkReadAccess() { hknpReadAccessScope access(&m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpBody& accessBody(hknpBodyId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpMotion& accessMotion(hknpMotionId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

    __forceinline void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfo)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        m_motionManager.getMotionCinfo(motionId, motionCinfo);
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x38 - 0x30];
    hkArray<hkAabb16> m_previousAabbs;
    char m_pad48[0xd8 - 0x48];
    hknpMotionManager m_motionManager;
    char m_pad120[0x170 - 0x120];
    hknpSpaceSplitter* m_spaceSplitter;
    char m_pad178[0x4a0 - 0x178];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad4a8[0x528 - 0x4a8];
    hkSignal3<hknpWorld*, hknpBodyId, hknpMotionId> m_bodyDetachedSignal;
    char m_pad530[0x538 - 0x530];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyChangedSignal;
    char m_pad540[0x690 - 0x540];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    void removeActiveMotionIfNoAddedBodies(hknpMotionId motionId);
};

class hknpMotionUtil
{
public:
    static void updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId);
};

// true if the two boxes do not overlap
__forceinline hkUint32 aabbDisjoint(const hkAabb16& a, const hkAabb16& b)
{
    const hkUint64* a64 = (const hkUint64*)&a;
    hkUint32 d = (hkUint16(a64[1] >> 32) - b.m_min[2]) | (b.m_max[2] - hkUint16(a64[0] >> 32));
    d |= *(const hkUint32*)&b.m_max[0] - hkUint32(a64[0]);
    d |= hkUint32(a64[1]) - *(const hkUint32*)&b.m_min[0];
    return d & 0x80008000;
}

void hknpWorld::detachBodies(const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties)
{
    hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
    checkReadAccess();

    for (int i = 0; i < numIds; i++)
    {
        const hknpBodyId bodyId = bodyIds[i];
        hknpBody& body = accessBody(bodyId);
        const hknpMotionId motionId = body.m_motionId;
        hknpMotion& motion = accessMotion(motionId);

        if (body.m_nextAttachedBodyId == bodyId)
        {
            continue;
        }

        if (!body.testFlags(hknpBody::IS_STATIC | hknpBody::IS_ACTIVE))
        {
            activateBody(bodyId);
            m_deactivationManager->activateMarkedIslands(true);
        }

        hknpMotionCinfo motionCinfo;
        getMotionCinfo(motionId, motionCinfo);

        // unlink the body from the ring of bodies attached to the motion
        {
            hknpBodyId prevId = body.m_nextAttachedBodyId;
            while (m_bodies[prevId.value()].m_nextAttachedBodyId != bodyId)
            {
                prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;
            }
            hknpBody& prevBody = m_bodies[prevId.value()];
            if (&prevBody == &body)
            {
                motion.m_firstAttachedBodyId = hknpBodyId(0x7fffffff);
            }
            else
            {
                prevBody.m_nextAttachedBodyId = body.m_nextAttachedBodyId;
                motion.m_firstAttachedBodyId = prevId;
            }
            body.m_nextAttachedBodyId = bodyId;
        }
        static_cast<hknpWorldEx*>(this)->removeActiveMotionIfNoAddedBodies(motionId);

        hkMassProperties newMassPropertiesBodySpace;
        {
            const hkRefCountedProperties* properties = body.m_shape->m_properties;
            hknpShapeMassProperties* shapeMass = properties ? (hknpShapeMassProperties*)properties->accessProperty(0xf100) : 0;
            if (shapeMass)
            {
                shapeMass->m_compressedMassProperties.unpack(newMassPropertiesBodySpace);
            }
            else
            {
                hknpShape::MassConfig massConfig;
                hkDiagonalizedMassProperties dmp;
                body.m_shape->buildMassProperties(massConfig, dmp);
                dmp.unpack(&newMassPropertiesBodySpace);
            }
        }

        hkVector4f angVelWorld;
        motion.getAngularVelocity(angVelWorld);

        hknpMotionId newMotionId;
        newMotionId = createMotion(motionCinfo);
        hknpMotion* __restrict newMotionPtr = &accessMotion(newMotionId);
        hknpMotion& newMotion = *newMotionPtr;
        m_motionManager.initializeMotion(&newMotion, motionCinfo, *m_spaceSplitter);

        newMassPropertiesBodySpace.m_mass *= motionCinfo.m_massFactor;
        newMassPropertiesBodySpace.m_inertiaTensor.mul(hkSimdFloat32::fromFloat(motionCinfo.m_massFactor));

        if (body.m_flags & hknpBody::IS_KEYFRAMED)
        {
            newMotion.m_motionPropertiesId = 1;
            body.m_flags &= ~hknpBody::IS_KEYFRAMED;
        }

        newMotion.setFromMassProperties(newMassPropertiesBodySpace, body.m_transform);
        body.updateMotionToBodyTransform(newMotion, 0);
        {
            hkVector4f comShift;
            comShift.setSub(newMotion.m_centerOfMass, motion.m_centerOfMass);
            hkVector4f linVel;
            linVel.setCross(angVelWorld, comShift);
            newMotion.m_linearVelocity.add(linVel);
            body.m_motionId = newMotionId;
            newMotion.m_firstAttachedBodyId = bodyId;
        }
        body.updateComCenteredBoundingRadius(newMotion);

        if (updateMassProperties == UPDATE_MASS_PROPERTIES)
        {
            if (motion.isDynamic())
            {
                hkMatrix3f inertiaWorld;
                motion.getInverseInertiaWorld(inertiaWorld);
                inertiaWorld.invertSymmetric();

                hkInplaceArray<hkMassElement, 2> massElements;
                massElements.setSizeUnchecked(2);

                massElements[0].m_transform.setInverse(body.m_transform);
                massElements[0].m_properties.m_inertiaTensor = inertiaWorld;
                massElements[0].m_properties.m_mass = motion.getMass().getReal();
                massElements[0].m_properties.m_centerOfMass = motion.m_centerOfMass;

                massElements[1].m_transform.setIdentity();
                massElements[1].m_properties = newMassPropertiesBodySpace;
                massElements[1].m_properties.m_mass *= -1.0f;
                massElements[1].m_properties.m_inertiaTensor.mul(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>());
                body.getCenterOfMassLocal(massElements[1].m_properties.m_centerOfMass);

                hkMassProperties remainingMassProperties;
                hkInertiaTensorComputer::combineMassProperties(massElements, remainingMassProperties);

                const hkVector4f oldCom = motion.m_centerOfMass;
                motion.setFromMassProperties(remainingMassProperties, body.m_transform);
                {
                    hkVector4f comShift;
                    comShift.setSub(motion.m_centerOfMass, oldCom);
                    hkVector4f linVel;
                    linVel.setCross(angVelWorld, comShift);
                    motion.m_linearVelocity.add(linVel);
                }

                const hknpBodyId firstId = motion.m_firstAttachedBodyId;
                hknpBodyId attachedId = firstId;
                do
                {
                    hknpBody& attachedBody = m_bodies[attachedId.value()];
                    attachedBody.updateMotionToBodyTransform(motion, 0);
                    attachedBody.updateComCenteredBoundingRadius(motion);
                    attachedId = attachedBody.m_nextAttachedBodyId;
                } while (attachedId != firstId);
            }
        }
        else if (updateMassProperties == REBUILD_MASS_PROPERTIES)
        {
            if (motion.isDynamic())
            {
                const hkVector4f oldCom = motion.m_centerOfMass;
                rebuildMotionMassProperties(motionId, REBUILD_NOW);
                hkVector4f comShift;
                comShift.setSub(motion.m_centerOfMass, oldCom);
                hkVector4f linVel;
                linVel.setCross(angVelWorld, comShift);
                motion.m_linearVelocity.add(linVel);
            }
        }

        newMotion.m_cellIndex = motion.m_cellIndex;
        hknpMotionUtil::updateCellIdx(this, &newMotion, newMotionId);
        if (body.m_flags & hknpBody::IS_ACTIVE)
        {
            m_motionManager.addActiveMotion(newMotion, newMotionId);
        }

        // ask for collisions between the body and the bodies it was attached to that still overlap it
        {
            const hknpBodyId firstId = motion.m_firstAttachedBodyId;
            hkInplaceArray<hknpBodyIdPair, 128> pairs;
            const hkAabb16 aabb = m_previousAabbs[bodyId.value()];
            hknpBodyId otherId = firstId;
            do
            {
                const hknpBody& otherBody = m_bodies[otherId.value()];
                if (!aabbDisjoint(aabb, m_previousAabbs[otherId.value()]))
                {
                    hknpBodyIdPair* __restrict pair = pairs.expandBy(1);
                    pair->m_bodyA = bodyId;
                    pair->m_bodyB = otherId;
                }
                otherId = otherBody.m_nextAttachedBodyId;
            } while (otherId != firstId);

            if (pairs.getSize())
            {
                forceBodyPairCollisions(pairs.begin(), pairs.getSize());
            }
            body.m_flags |= hknpBody::TEMP_REBUILD_COLLISION_CACHES;
        }

        m_bodyDetachedSignal.fire(this, bodyId, motionId);
        if (m_bodyChangedSignal.hasSubscriptions())
        {
            m_bodyChangedSignal.fire(this, bodyId);
            const hknpBodyId firstId = motion.m_firstAttachedBodyId;
            hknpBodyId attachedId = firstId;
            do
            {
                m_bodyChangedSignal.fire(this, attachedId);
                attachedId = getBody(attachedId).m_nextAttachedBodyId;
            } while (attachedId != firstId);
        }
    }

    checkReadAccess();
}
}   // namespace ns_hknpWorld_detachBodies
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414bff50  Havok/physics/physics/dynamics/world/hknpWorld.cpp:921
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpWorld_rebuildMotionMassProperties {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry

// src: PC_PDB_2019 0x1414bff50
// hknpWorld::rebuildMotionMassProperties: combines the mass properties of all bodies attached to a motion and writes
// the result back to the motion (or schedules this for later).

struct hknpBodyId
{
    bool operator==(const hknpBodyId& other) const { return m_serialAndIndex == other.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& other) const { return m_serialAndIndex != other.m_serialAndIndex; }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};


class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hkMassProperties
{
    __forceinline hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    __forceinline hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

struct hkDiagonalizedMassProperties
{
    void pack(const hkMassProperties& massProperties);
    void unpack(hkMassProperties* massProperties) const;

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
    void unpack(hkDiagonalizedMassProperties* massProperties) const;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
};

struct hknpShapeMassProperties
{
    char m_pad0[0x10];
    hkCompressedMassProperties m_compressedMassProperties;
};

class hknpShape
{
public:
    struct MassConfig
    {
        __forceinline MassConfig()
        {
            m_density = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = 0;
        }

        int m_quality;
        float m_inertiaFactor;
        float m_density;
    };

    virtual void v00(); virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void getType();
    virtual void calcSize(); virtual void calcAabb(); virtual void getMutationSignals(); virtual void getNumberOfSupportVertices(); virtual void getSupportVertices();
    virtual void getSupportingVertex(); virtual void convertVertexIdsToVertices(); virtual void getNumberOfFaces(); virtual void getFaceInfo(); virtual void getFaceVertices();
    virtual void getSupportingFace(); virtual void calcMinAngleBetweenFaces(); virtual void getSignedDistances(); virtual void getSignedDistanceContacts(); virtual void createShapeKeyMask();
    virtual void getShapeKeys(); virtual void getLeafShapes(); virtual void castRayImpl(); virtual void queryPointImpl(); virtual void v24();
    virtual void v25(); virtual void selectLevelOfDetail();
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massProperties) const;

    char m_pad8[0x18];
    hkRefCountedProperties* m_properties;
};

class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocity) const;
    void setAngularVelocity(const hkVector4f& angularVelocity);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0xc];
    hkUint16 m_motionPropertiesId;
    char m_pad3a[0x46];
};

class hknpBody
{
public:
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* orientation);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    hkTransformf m_transform;
    unsigned int m_flags;
    hknpShape* m_shape;
    char m_pad50[0x14];
    hknpBodyId m_nextAttachedBodyId;
    char m_pad68[0x28];
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        void clear();

        hknpBodyId m_bodyId;
        hkUint16 m_scheduledBodyFlags;
        hkUint16 m_pad6[3];
    };
};

struct hknpMotionProperties
{
    unsigned int m_isExclusive;
    unsigned int m_flags;
    char m_pad8[0x38];
};

class hknpMotionPropertiesLibrary
{
public:
    char m_pad0[0x28];
    hknpMotionProperties* m_entries;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// holds read access to a world for the scope
class hknpReadAccessScope
{
public:
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_check;
};

// holds write access to a world for the scope
class hknpWriteAccessScope
{
public:
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }

    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    enum RebuildMassPropertiesMode
    {
        REBUILD_DELAYED = 1
    };

    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode);

    __forceinline void checkReadAccess() { hknpReadAccessScope access(&m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(const hknpBodyId& id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpMotion& accessMotion(hknpMotionId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_motions[id.value()];
    }

    __forceinline hknpBodyManager::ScheduledBodyChange& accessScheduledBodyChange(hknpBodyId bodyId)
    {
        int index = m_scheduledBodyChangeIndices[bodyId.value()];
        if (index != 0x7fffffff)
        {
            return m_scheduledBodyChanges[index];
        }
        m_scheduledBodyChangeIndices[bodyId.value()] = m_scheduledBodyChanges.getSize();
        hknpBodyManager::ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = bodyId;
        return change;
    }

    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0x98 - 0x28];
    hkArray<hknpBodyManager::ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    char m_padb8[0xe0 - 0xb8];
    hknpMotion* m_motions;
    char m_pade8[0x5d0 - 0xe8];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_pad5d8[0x690 - 0x5d8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode)
{
    hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
    checkReadAccess();

    hknpMotion& motion = accessMotion(motionId);
    if (m_motionPropertiesLibrary->m_entries[motion.m_motionPropertiesId].m_flags & 2)
    {
        return;
    }

    const hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
    if (!firstBodyId.isValid())
    {
        return;
    }

    if (rebuildMode == REBUILD_DELAYED)
    {
        accessScheduledBodyChange(firstBodyId).m_scheduledBodyFlags |= 8;
        return;
    }

    hkVector4f angVel;
    motion.getAngularVelocity(angVel);

    hkArray<hkMassElement> massElements;
    hknpBodyId bodyId = firstBodyId;
    do
    {
        const hknpBody& body = getBody(bodyId);

        hkDiagonalizedMassProperties dmp;
        const hkRefCountedProperties* properties = body.m_shape->m_properties;
        hknpShapeMassProperties* shapeMass = properties ? (hknpShapeMassProperties*)properties->accessProperty(0xf100) : 0;
        if (shapeMass)
        {
            shapeMass->m_compressedMassProperties.unpack(&dmp);
        }
        else
        {
            hknpShape::MassConfig massConfig;
            body.m_shape->buildMassProperties(massConfig, dmp);
        }

        const hkSimdFloat32 massFactor = motion.m_centerOfMassAndMassFactor.getW();
        dmp.m_mass *= massFactor.getReal();
        dmp.m_inertiaTensor.mul(massFactor);

        hkMassElement& element = massElements.expandOne();
        dmp.unpack(&element.m_properties);
        element.m_transform = body.m_transform;

        bodyId = getBody(bodyId).m_nextAttachedBodyId;
    } while (bodyId != firstBodyId);

    hkDiagonalizedMassProperties dmp;
    {
        hkMassProperties massProperties;
        hkInertiaTensorComputer::combineMassProperties(massElements, massProperties);
        dmp.pack(massProperties);
        dmp.m_inertiaTensor(3) = massProperties.m_mass;
    }

    hkVector4f inverseInertia;
    inverseInertia.setReciprocal(dmp.m_inertiaTensor);
    inverseInertia.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(motion.m_inverseInertia);
    motion.m_centerOfMassAndMassFactor.setXYZ(dmp.m_centerOfMass);
    motion.m_orientation = dmp.m_majorAxisSpace;

    bodyId = firstBodyId;
    do
    {
        hknpBody& body = m_bodies[bodyId.value()];
        body.updateMotionToBodyTransform(motion, 0);
        body.updateComCenteredBoundingRadius(motion);
        bodyId = getBody(bodyId).m_nextAttachedBodyId;
    } while (bodyId != firstBodyId);

    motion.setAngularVelocity(angVel);
}
}   // namespace ns_hknpWorld_rebuildMotionMassProperties
#pragma pop_macro("HK_MASKTOCMP_F")
