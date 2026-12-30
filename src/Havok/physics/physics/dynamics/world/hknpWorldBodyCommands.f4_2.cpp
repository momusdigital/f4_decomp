// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpDeactivationManager.h"

// @f4 0x1414b56f0  Havok/physics/physics/dynamics/world/hknpWorldBodyCommands.cpp:265
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpWorld_setBodyMotion {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry

// src: PC_PDB_2019 0x1414b56f0
// hknpWorld::setBodyMotion: moves a body to another motion. Static -> dynamic wakes up the bodies around it (or rebuilds its
// caches at once), dynamic -> static recomputes its integer AABB and schedules a cache rebuild, dynamic -> dynamic re-registers it.

extern const hkQuadReal hkIntSpaceUtil_s_aabb16Max; // largest value of the integer space
extern const hkQuadReal hkIntVector_setConvertF32toS32_two31; // 2^31 in every lane: hkIntVector::setConvertF32toS32's overflow limit

// hkIntVector::setConvertF32toS32, using the game's copy of its limit constant
__forceinline void convertF32toS32(hkIntVector& out, const hkVector4f& v)
{
    const __m128 overflow = _mm_cmpge_ps(v.m_quad, hkIntVector_setConvertF32toS32_two31);
    out.m_quad = _mm_xor_si128(_mm_cvttps_epi32(v.m_quad), _mm_castps_si128(overflow));
}



struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    enum { STATIC = 0 };
};


// 16-byte aligned like the SDK's own declaration
struct __declspec(align(16)) hkAabb16
{
    __forceinline bool isEmpty() const
    {
        return 0 == hkUint16(~m_min[0] | ~m_min[1] | ~m_min[2] | m_max[0] | m_max[1] | m_max[2]);
    }

    __forceinline bool isEqual(const hkAabb16& other) const
    {
        return hkUint16((m_max[0] - other.m_max[0]) | (m_max[1] - other.m_max[1]) | (m_max[2] - other.m_max[2]) |
                        (other.m_min[1] - m_min[1]) | (other.m_min[2] - m_min[2]) | (other.m_min[0] - m_min[0])) == 0;
    }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

// low byte of a flag word
__forceinline hkUint8 lowByte(hkUint32 value)
{
    union { hkUint32 m_all; hkUint8 m_bytes[4]; } v;
    v.m_all = value;
    return v.m_bytes[0];
}

class hkIntSpaceUtil
{
public:
    // Q14: the clamp bounds come from the caller, built before the AABB is expanded (sets the xmm4/xmm5 assignment)
    __forceinline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut, const hkVector4f& zero, const hkVector4f& maxVal) const
    {
        hkVector4f scale = m_bitScale;
        hkVector4f mi; mi.setAdd(aabbF.m_min, m_bitOffsetLow); mi.mul(scale);
        mi.setMax(zero, mi); mi.setMin(maxVal, mi);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max); ma.mul(scale);
        ma.setMax(zero, ma); ma.setMin(maxVal, ma);
        hkIntVector mii; convertF32toS32(mii, mi);
        hkIntVector mai; convertF32toS32(mai, ma);
        hkIntVector c; c.setConvertU32ToU16(mii, mai);
        c.store<4>((hkUint32*)&aabbOut);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpCollisionFilter;


class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3
    };

    __forceinline hkBool32 isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1; }
    __forceinline hkUint8 isStaticOrActive() const { return lowByte(m_flags & (IS_STATIC | IS_ACTIVE)); }

    void syncStaticMotionToBodyTransform();

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    char m_pad70[0x20];
};

class hknpBroadPhase
{
public:
    struct AabbQuery
    {
        __forceinline AabbQuery()
        {
            m_collisionFilterInfo = 0;
            m_materialId = 0xffff;
            m_userData = 0;
            m_filter = 0;
            m_bodies = 0;
        }

        hkAabb16 m_aabb;
        const hknpCollisionFilter* m_filter;
        hkUint16 m_materialId;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
        const hknpBody* m_bodies;
    };

    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void updateBodyLayers(const hknpBodyId* ids, int numIds);   // src: reasoned name
    virtual void update(); virtual void optimize(); virtual void buildTaskGraph(); virtual void getExtents(); virtual void findAllPairs(); virtual void findNewPairs();
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId>& hitsOut) const;
};


class hknpMotionManager;
class hknpBodyManager
{
public:
    enum ScheduledBodyFlagsEnum
    {
        REBUILD_COLLISION_CACHES = 1 << 5   // src: reasoned name
    };
    typedef hkFlags<ScheduledBodyFlagsEnum, hkUint16> ScheduledBodyFlags;

    struct ScheduledBodyChange
    {
        void clear();

        hknpBodyId m_bodyId;
        ScheduledBodyFlags m_scheduledBodyFlags;
        hkUint16 m_pad6;
        int m_pendingAddIndex;
    };

    __forceinline bool isBodyPendingAdd(hknpBodyId bodyId) const
    {
        const int changeIndex = m_bodyIdToScheduledBodyChange[bodyId.value()];
        if (changeIndex != 0x7fffffff)
        {
            return m_scheduledBodyChanges[changeIndex].m_pendingAddIndex != 0x7fffffff;
        }
        return false;
    }

    __forceinline void setScheduledBodyFlags(hknpBodyId bodyId, ScheduledBodyFlags flags)
    {
        int& changeIndex = m_bodyIdToScheduledBodyChange[bodyId.value()];
        ScheduledBodyChange* change;
        if (changeIndex != 0x7fffffff)
        {
            change = &m_scheduledBodyChanges[changeIndex];
        }
        else
        {
            changeIndex = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges.expandOne();
            change->clear();
            change->m_bodyId = bodyId;
        }
        change->m_scheduledBodyFlags.orWith(flags.get());
    }

    hknpWorld* m_world;
    hknpMotionManager* m_unk08;
    hkArray<hknpBody> m_bodies;                           // 0x10
    char m_pad20[0x8];
    hkArray<hkAabb16> m_previousAabbs;                    // 0x28
    char m_pad38[0x50];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;  // 0x88
    hkArray<int> m_bodyIdToScheduledBodyChange;           // 0x98
    char m_pada8[0x20];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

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

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_NOW = 0,
        REBUILD_DELAYED = 1
    };

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
    void activateBody(hknpBodyId bodyId);
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void forceBodyPairCollisions(hknpBodyIdPair* pairs, int numPairs);

protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* orientation);
    void removeBodyFromMotion(hknpBody* body);
    void registerBodyAtActiveList(hknpBodyId bodyId, hknpMotionId motionId);
    void unregisterBodyAtActiveList(hknpBody* body);

public:
    __forceinline void checkReadAccess() { hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    __forceinline hknpBody& accessBody(const hknpBodyId& id)
    {
        if (!m_bodyManager.isBodyPendingAdd(id))
        {
            checkReadAccess();
        }
        return m_bodyManager.m_bodies[id.value()];
    }

    char m_pad0[0x10];
    hknpBodyManager m_bodyManager;                          // 0x10
    char m_padd8[0x178 - 0xd8];
    hknpBroadPhase* m_broadPhase;                           // 0x178
    hkIntSpaceUtil m_intSpaceUtil;                          // 0x180
    hkSimdFloat32 m_collisionTolerance;                     // 0x1e0
    char m_pad1f0[0x4a0 - 0x1f0];
    hknpDeactivationManager* m_deactivationManager;         // 0x4a0
    char m_pad4a8[0x518 - 0x4a8];
    hkSignal3<hknpWorld*, hknpBodyId, bool> m_bodySwitchStaticDynamicSignal;   // 0x518 (m_signals) src: reasoned name
    char m_pad520[0x538 - 0x520];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyChangedSignal;                     // 0x538 (m_signals) src: reasoned name
    char m_pad540[0x690 - 0x540];
    hknpThreadSafetyCheck m_threadSafetyCheck;              // 0x690
};

void hknpWorld::setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior)
{
    hknpThreadSafetyCheck::Accessor<1> accessScope(m_threadSafetyCheck);

    hknpBody& body = accessBody(bodyId);
    if (body.m_motionId == motionId)
    {
        return;
    }

    if (body.m_motionId.value() == hknpMotionId::STATIC)
    {
        // static -> dynamic
        hkUint32* flags = &body.m_flags;
        *flags &= ~hknpBody::IS_STATIC;
        *flags |= hknpBody::IS_DYNAMIC;
        if (body.isAddedToWorld())
        {
            m_broadPhase->updateBodyLayers(&bodyId, 1);
        }
        body.m_motionId.m_value = 0x7fffffff;
        addBodyToMotion(bodyId, motionId, 0);

        if (body.isAddedToWorld())
        {
            registerBodyAtActiveList(bodyId, motionId);
            checkReadAccess();
            if (cacheBehavior == REBUILD_NOW)
            {
                rebuildBodyCollisionCaches(bodyId);
            }
            else
            {
                // wake up the bodies around it
                hkInplaceArray<hknpBodyId, 32> hits;
                hknpBroadPhase::AabbQuery query;
                hkVector4f aabbMin; aabbMin.load<4>((const hkReal*)&body.m_aabb);
                hkIntVector packedAabb; packedAabb.m_quad = _mm_castps_si128(aabbMin.m_quad);
                packedAabb.store<4>((hkUint32*)&query.m_aabb);
                query.m_bodies = m_bodyManager.m_bodies.begin();
                m_broadPhase->queryAabb(query, hits);

                // Q14: guarded loop with a byte offset: the offset starts inside the guard and the element address is base + offset
                int i = 0;
                if (i < hits.getSize())
                {
                    hkLong offset = 0;
                    for (; i < hits.getSize(); i++, offset += sizeof(hknpBodyId))
                    {
                        const hknpBodyId hitId = *hkAddByteOffsetConst(hits.begin(), offset);
                        if (hitId != bodyId)
                        {
                            const hknpBody& hitBody = getBody(hitId);
                            if (hitBody.m_flags & hknpBody::IS_STATIC)
                            {
                                hknpBodyIdPair staticPair;
                                staticPair.m_bodyA = bodyId;
                                staticPair.m_bodyB = hitId;
                                forceBodyPairCollisions(&staticPair, 1);
                            }
                            else if (!hitBody.isStaticOrActive())
                            {
                                activateBody(hitId);
                            }
                        }
                    }
                }
            }
        }
        m_bodySwitchStaticDynamicSignal.fire(this, bodyId, false);
        // Q14: the changed signal fires at the end of each branch (the compiler merges the three calls into one tail);
        // this order of the merged tail decides the r12/rbx/r13 restore order
        m_bodyChangedSignal.fire(this, bodyId);
    }
    else if (motionId.value() == hknpMotionId::STATIC)
    {
        // dynamic -> static
        const hkBool32 wasInactive = !body.isStaticOrActive();
        if (wasInactive)
        {
            activateBody(bodyId);
        }
        hkUint32* flags = &body.m_flags;
        *flags &= ~(hknpBody::IS_DYNAMIC | hknpBody::IS_KEYFRAMED);
        *flags |= hknpBody::IS_STATIC;

        hkAabb aabb;
        body.m_shape->calcAabb(body.m_transform, aabb);
        // Q14: integer-space bounds built before the expansion: this creation order gives xmm6/xmm5 to them and xmm4 to the expanded max
        hkVector4f maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;
        hkVector4f zero; zero.setZero();
        hkAabb expandedAabb;
        expandedAabb.setExpandBy(aabb, m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        m_intSpaceUtil.convertAabb(expandedAabb, m_bodyManager.m_bodies[bodyId.value()].m_aabb, zero, maxVal);

        if (body.isAddedToWorld())
        {
            m_broadPhase->updateBodyLayers(&bodyId, 1);
            if (!wasInactive)
            {
                unregisterBodyAtActiveList(&body);
            }
        }
        removeBodyFromMotion(&body);
        body.m_motionId.m_value = hknpMotionId::STATIC;
        body.syncStaticMotionToBodyTransform();

        if (body.isAddedToWorld())
        {
            if (cacheBehavior == REBUILD_NOW)
            {
                rebuildBodyCollisionCaches(bodyId);
            }
            else
            {
                const hkAabb16& previousAabb = m_bodyManager.m_previousAabbs[bodyId.value()];
                if (!previousAabb.isEmpty() && !previousAabb.isEqual(body.m_aabb))
                {
                    m_bodyManager.setScheduledBodyFlags(bodyId, hknpBodyManager::REBUILD_COLLISION_CACHES);
                }
            }
        }
        m_bodySwitchStaticDynamicSignal.fire(this, bodyId, true);
        m_bodyChangedSignal.fire(this, bodyId);
    }
    else
    {
        // dynamic -> dynamic
        if (body.isAddedToWorld() && !body.isStaticOrActive())
        {
            activateBody(bodyId);
            m_deactivationManager->activateMarkedIslands(true);
        }
        if (body.isAddedToWorld())
        {
            unregisterBodyAtActiveList(&body);
        }
        removeBodyFromMotion(&body);
        addBodyToMotion(bodyId, motionId, 0);
        if (body.isAddedToWorld())
        {
            registerBodyAtActiveList(bodyId, motionId);
            rebuildBodyCollisionCaches(bodyId);
        }
        m_bodyChangedSignal.fire(this, bodyId);
    }
}

}   // namespace ns_hknpWorld_setBodyMotion
#pragma pop_macro("HK_MASKTOCMP_F")
