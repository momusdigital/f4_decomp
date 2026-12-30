#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometry
// src: PC_PDB_2019 0x142dc4250 hkPackedUnitVector_m_offset
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1414b6850
// hknpWorld::updateMotionAndAttachedBodiesAfterModifyingTransform: after a body's transform was set, a dynamic body moves its
// motion (center of mass and orientation) along; a static body gets a new integer AABB, and the bodies it left or now touches
// are woken up.

extern const hkQuadReal hkIntSpaceUtil_s_aabb16Max; // largest value of the integer space

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    enum { STATIC = 0 };
};

// src: Havok 2014.1.0 hkAabb16.h (layout and the HK_ALIGN16 on m_min)
struct hkAabb16
{
    // src: Havok 2014.1.0 hkAabb16.inl hkAabb16::setEmpty
    // @f4-second-body 0x1414b9760
    __forceinline void setEmpty()
    {
        m_min[0] = m_min[1] = m_min[2] = 0xffff;
        m_max[0] = m_max[1] = m_max[2] = 0;
        m_key = m_key1 = 0;
    }


    // src: Havok 2014.1.0 hkAabb16.inl, hkAabb16::isEqual
    // @f4-second-body 0x1414b91b0
    inline bool isEqual(const hkAabb16& testAabb) const
    {
        hkUint16 x0 = m_max[0] - testAabb.m_max[0];
        hkUint16 y0 = m_max[1] - testAabb.m_max[1];
        hkUint16 z0 = m_max[2] - testAabb.m_max[2];

        hkUint16 x1 = testAabb.m_min[0] - m_min[0];
        hkUint16 y1 = testAabb.m_min[1] - m_min[1];
        hkUint16 z1 = testAabb.m_min[2] - m_min[2];

        x0 |= y0;
        x1 |= y1;
        x0 |= z0;
        x1 |= z1;

        x0 |= x1;

        return x0 == 0;
    }

    // src: Havok 2014.1.0 hkAabb16.inl, hkAabb16::disjoint
    // @f4-second-body 0x1414b8820
    inline hkBool32 disjoint(const hkAabb16& testAabb) const
    {
        union PointerUnion { const hkUint16* s; const hkUint32* i; };

        int z0 = int(m_max[2]) - int(testAabb.m_min[2]);
        int z1 = int(testAabb.m_max[2]) - int(m_min[2]);

        PointerUnion pmin; pmin.s = &m_min[0];
        PointerUnion pmax; pmax.s = &m_max[0];
        hkUint32 minAxy = *pmin.i;
        hkUint32 maxAxy = *pmax.i;

        PointerUnion pBmin; pBmin.s = &testAabb.m_min[0];
        PointerUnion pBmax; pBmax.s = &testAabb.m_max[0];
        hkUint32 minBxy = *pBmin.i;
        hkUint32 maxBxy = *pBmax.i;

        maxAxy -= minBxy;
        maxBxy -= minAxy;
        z0 |= z1;
        maxAxy |= maxBxy;
        maxAxy |= z0;
        return maxAxy & 0x80008000;
    }

    __declspec(align(16)) hkUint16 m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class hkIntSpaceUtil
{
public:
    // src: Havok 2014.1.0 hkIntSpaceUtil.inl, hkIntSpaceUtil::convertAabb
    // @f4-second-body 0x140270bc0
    inline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi;  mi.setAdd( m_bitOffsetLow,  aabbF.m_min );
        hkVector4f ma;  ma.setAdd( m_bitOffsetHigh, aabbF.m_max );

        mi.mul( m_bitScale );
        ma.mul( m_bitScale );

        hkVector4f minVal; minVal.setZero();
        hkVector4f maxVal; maxVal.m_quad = hkIntSpaceUtil_s_aabb16Max;

        mi.setMax( minVal, mi );
        ma.setMax( minVal, ma );
        mi.setMin( maxVal, mi );
        ma.setMin( maxVal, ma );

        hkIntVector imi; imi.setConvertF32toS32( mi );
        hkIntVector ima; ima.setConvertF32toS32( ma );

        ((hkIntVector&)aabbOut).setConvertU32ToU16( imi, ima );
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

class hknpCollisionFilter;

class hknpShape
{
public:
    virtual void v00(); virtual void v01(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void getType(); virtual void calcSize();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
};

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

    // @f4-second-body 0x14005b5b0
    inline hkBool32 isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1; }
    // @f4-second-body 0x140280580
    inline hkBool32 isInactive() const { return 0 == (m_flags & (IS_STATIC | IS_ACTIVE)); }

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
    hkUint16 m_radiusOfComCenteredBoundingSphere;    // src: reasoned names from here on
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_pad76;
    hkUint32 m_userData78;
    hkUint32 m_userData7c;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    char m_pad88[0x8];
};

class hknpBroadPhase
{
public:
    struct AabbQuery
    {
        // @f4-second-body 0x1414b7660
        inline AabbQuery()
        {
            m_materialId = 0xffff;
            m_collisionFilterInfo = 0;
            m_userData = 0;
            m_aabb.setEmpty();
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

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

class hknpActivationBehavior
{
public:
    enum Enum
    {
        DO_NOT_ACTIVATE = 0,          // src: reasoned names
        ACTIVATE_ALL_OVERLAPS = 1,
        ACTIVATE_NEW_OVERLAPS = 2
    };
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    char m_pad20[0x60];
};

class hknpWorld;

class hknpMotionUtil
{
public:
    static void updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId);
    static __forceinline void calcStaticBodyAabb(const hknpBody& body, const hkSimdFloat32& collisionTolance, hkAabb* __restrict aabbOut);
};

// src: PC_PDB_2019 0x1414b8780 (hknpMotionUtil::calcStaticBodyAabb, hknpMotionUtil.inl, an inline function of this unit)
// @f4-second-body 0x1414b8780
void hknpMotionUtil::calcStaticBodyAabb(const hknpBody& body, const hkSimdFloat32& collisionTolance, hkAabb* __restrict aabbOut)
{
    const hknpShape* shape = body.m_shape;
    shape->calcAabb(body.m_transform, *aabbOut);

    hkSimdFloat32 halfTolerance = collisionTolance; halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    aabbOut->expandBy(halfTolerance);
}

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

protected:
    friend class hknpWorld;

    // src: PC_PDB_2019 0x1414b98c0 (protected inline member; the listing shows it inlined here, where a plain inline one stays a call)
    // @f4-second-body 0x1414b98c0
    __forceinline void setScheduledBodyFlags(hknpBodyId bodyId, ScheduledBodyFlags flags)
    {
        int32_t& changeIndex = m_bodyIdToScheduledBodyChange[bodyId.value()];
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

public:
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

// src: PC_PDB_2019 (hknpThreadSafetyCheck and its Accessor<0> read / Accessor<1> write scopes, 0x140058260..0x140058540)
class hknpThreadSafetyCheck
{
public:
    enum AccessType { READ = 0, WRITE = 1 };   // src: reasoned names for the template argument

    template <int ACCESS>
    class Accessor
    {
    public:
        Accessor(hknpThreadSafetyCheck& check);
        ~Accessor();

        hknpThreadSafetyCheck* m_check;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// @f4-second-body 0x140058280
template <> inline hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::READ>::Accessor(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
// @f4-second-body 0x140058540
template <> inline hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::READ>::~Accessor() { m_check->releaseReadAccess(); }
// @f4-second-body 0x140058260
template <> inline hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::WRITE>::Accessor(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
// @f4-second-body 0x140058530
template <> inline hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::WRITE>::~Accessor() { m_check->releaseWriteAccess(); }

template <typename A, typename B>
class hkSignal2
{
public:
    void fire(A a, B b);
    void* m_slots;
};

class hknpWorld
{
public:
    enum PivotLocation
    {
        PIVOT_BODY_POSITION = 0,      // src: reasoned names
        PIVOT_CENTER_OF_MASS = 1
    };

protected:
    void updateMotionAndAttachedBodiesAfterModifyingTransform(hknpBodyId bodyId, const hkQuaternionf* orientation, PivotLocation pivot,
                                                              hknpActivationBehavior::Enum activationBehavior);
    void synchronizeBodiesFromMotion(hknpBodyId bodyId, const hkSimdFloat32& comMovedDistance, const hkSimdFloat32& comMovedAngle);

public:
    // src: PC_PDB_2019 0x140059800 (the int argument is not used by the body)
    // @f4-second-body 0x140059800
    inline void checkNotInSimulation(int allowedStates = 0) const { hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::READ> access(m_threadSafetyCheck); }

    // @f4-second-body 0x140067ee0
    inline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::READ> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    // @f4-second-body 0x1414b84f0
    inline hknpMotion& accessMotionUnchecked(hknpMotionId id)
    {
        hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::WRITE> access(m_threadSafetyCheck);
        return m_motions[id.value()];
    }

    char m_pad0[0x10];
    hknpBodyManager m_bodyManager;                          // 0x10
    char m_padd8[0x8];
    hkArray<hknpMotion> m_motions;                          // 0xe0 (m_motionManager.m_motions)
    char m_padf0[0x178 - 0xf0];
    hknpBroadPhase* m_broadPhase;                           // 0x178
    hkIntSpaceUtil m_intSpaceUtil;                          // 0x180
    hkSimdFloat32 m_collisionTolerance;                     // 0x1e0
    char m_pad1f0[0x4a0 - 0x1f0];
    hknpDeactivationManager* m_deactivationManager;         // 0x4a0
    char m_pad4a8[0x510 - 0x4a8];
    hkSignal2<hknpWorld*, hknpBodyId> m_staticBodyMovedSignal;   // 0x510 (m_signals) src: reasoned name
    char m_pad518[0x690 - 0x518];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690 (checked from const accessors too)
};

void hknpWorld::updateMotionAndAttachedBodiesAfterModifyingTransform(hknpBodyId bodyId, const hkQuaternionf* orientation,
                                                                     PivotLocation pivot, hknpActivationBehavior::Enum activationBehavior)
{
    hknpThreadSafetyCheck::Accessor<hknpThreadSafetyCheck::WRITE> accessScope(m_threadSafetyCheck);

    hknpBody& body = m_bodyManager.m_bodies[bodyId.value()];
    if (body.m_motionId.value() != hknpMotionId::STATIC)
    {
        const hknpMotionId motionId = body.m_motionId;
        hknpMotion& motion = accessMotionUnchecked(motionId);

        hkSimdFloat32 comMovedDistance; comMovedDistance.setZero();
        hkSimdFloat32 comMovedAngle; comMovedAngle.setZero();

        // the body keeps its center of mass (relative to the body) in the w components of its rotation
        const hkRotationf& rotation = body.m_transform.getRotation();
        hkVector4f localCom;
        localCom.set(rotation.getColumn<0>().getComponent<3>(), rotation.getColumn<1>().getComponent<3>(),
                     rotation.getColumn<2>().getComponent<3>(), rotation.getColumn<2>().getComponent<3>());
        hkVector4f newCom; newCom._setTransformedPos(body.m_transform, localCom);

        if (pivot == PIVOT_BODY_POSITION)
        {
            hkVector4f comMoved; comMoved.setSub(newCom, motion.m_centerOfMass);
            motion.m_centerOfMass.setXYZ(newCom);
            comMovedDistance = comMoved.length<3>();
        }

        if (orientation != 0)
        {
            hkQuaternionf motionToBody;
            body.m_motionToBodyRotation.unpack(&motionToBody.m_vec);
            motionToBody.normalize();
            hkQuaternionf newOrientation; newOrientation.setMul(*orientation, motionToBody);
            hkVector4f angle; motion.m_orientation.estimateAngleTo(newOrientation, angle);
            motion.m_orientation = newOrientation;
            comMovedAngle = angle.length<3>();
        }

        hknpMotionUtil::updateCellIdx(this, &motion, motionId);
        synchronizeBodiesFromMotion(bodyId, comMovedDistance, comMovedAngle);
        if (body.isAddedToWorld())
        {
            m_deactivationManager->markBodyForActivation(bodyId);
        }
    }
    else
    {
        hkAabb aabb;
        body.syncStaticMotionToBodyTransform();
        m_staticBodyMovedSignal.fire(this, bodyId);
        if (body.isAddedToWorld())
        {
            body.m_maxTimDistance = 0xffff;
            body.m_timAngle = 0xff;
            m_bodyManager.setScheduledBodyFlags(bodyId, hknpBodyManager::REBUILD_COLLISION_CACHES);
        }

        const hkAabb16 previousAabb = body.m_aabb;
        hknpMotionUtil::calcStaticBodyAabb(body, m_collisionTolerance, &aabb);
        hkAabb16 newAabb;

        m_intSpaceUtil.convertAabb(aabb, newAabb);

        if (!newAabb.isEqual(body.m_aabb))
        {
            body.m_aabb = newAabb;
            if (body.isAddedToWorld())
            {
                m_broadPhase->updateBodyLayers(&bodyId, 1);
                if (activationBehavior != hknpActivationBehavior::DO_NOT_ACTIVATE)
                {
                    // wake up the bodies the body left
                    {
                        hkInplaceArray<hknpBodyId, 32> hitsAtOldPosition;
                        {
                          hknpBroadPhase::AabbQuery query;
                          query.m_aabb = previousAabb;
                          query.m_bodies = m_bodyManager.m_bodies.begin();
                          m_broadPhase->queryAabb(query, hitsAtOldPosition);
                        }
                        for (int i = 0; i < hitsAtOldPosition.getSize(); i++)
                        {
                            const hknpBodyId hitId = hitsAtOldPosition[i];
                            const hknpBody& hitBody = getBody(hitId);
                            if (hitBody.isInactive())
                            {
                                if (activationBehavior == hknpActivationBehavior::ACTIVATE_ALL_OVERLAPS || newAabb.disjoint(hitBody.m_aabb))
                                {
                                    m_deactivationManager->markBodyForActivation(hitId);
                                }
                            }
                        }
                    }
                    // wake up the bodies the body moved into
                    {
                        hkInplaceArray<hknpBodyId, 32> hitsAtNewPosition;
                        hknpBroadPhase::AabbQuery query;
                        query.m_aabb = body.m_aabb;
                        query.m_bodies = m_bodyManager.m_bodies.begin();
                        m_broadPhase->queryAabb(query, hitsAtNewPosition);
                        for (int i = 0; i < hitsAtNewPosition.getSize(); i++)
                        {
                            const hknpBodyId hitId = hitsAtNewPosition[i];
                            const hknpBody& hitBody = getBody(hitId);
                            if (hitId != bodyId && hitBody.isInactive())
                            {
                                const hkBool32 wereDisjoint = m_bodyManager.m_previousAabbs[hitId.value()].disjoint(m_bodyManager.m_previousAabbs[bodyId.value()]);
                                if (activationBehavior == hknpActivationBehavior::ACTIVATE_ALL_OVERLAPS || wereDisjoint)
                                {
                                    m_deactivationManager->markBodyForActivation(hitId);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    checkNotInSimulation();
}
