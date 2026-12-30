#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpBroadPhaseConfig.h"
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(int id) : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant>(id) {}
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    static hknpMotionId staticMotion() { return hknpMotionId(0); }
    bool isStatic() const { return *this == staticMotion(); }
    explicit hknpMotionId(int id) : hkHandle<unsigned, 0x7fffffff, hknpMotionIdDiscriminant>(id) {}
};

class hknpMaterialLibrary : public hkReferencedObject {};
class hknpMotionPropertiesLibrary : public hkReferencedObject {};
class hknpBodyQualityLibrary : public hkReferencedObject {};
class hknpCollisionFilter : public hkReferencedObject {};
class hknpShapeTagCodec : public hkReferencedObject {};
struct hknpWorldCinfo {
    hknpWorldCinfo();
    int m_bodyBufferCapacity;
    struct hknpBody *m_userBodyBuffer;
    int m_motionBufferCapacity;
    struct hknpMotion *m_userMotionBuffer;
    int m_constraintBufferCapacity;
    struct hknpConstraint *m_userConstraintBuffer;
    hkBlockStreamAllocator *m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    unsigned char m_simulationType;
    int m_numSplitterCells;
    hkVector4f m_gravity;
    hkBool m_enableContactCaching, m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    hkAabb m_broadPhaseAabb;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    float m_collisionTolerance, m_relativeCollisionAccuracy;
    hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects;
    float m_solverTau, m_solverDamp;
    int m_solverIterations, m_solverMicrosteps;
    float m_defaultSolverTimestep, m_maxApproachSpeedForHighQualitySolver;
    hkBool m_enableDeactivation, m_deleteCachesOnDeactivation;
    int m_largeIslandSize;
    hkBool m_enableSolverDynamicScheduling;
    int m_contactSolverType;
    float m_unitScale;
    hkBool m_applyUnitScaleToStaticConstants;
};
class hknpShape : public hkReferencedObject {};
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpBody {
    hknpBody &operator=(const hknpBody &other) {
        hkString::memCpy16NonEmpty(this, &other, sizeof(*this) / 16);
        return *this;
    }
    hknpBody(const hknpBody &other) { *this = other; }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    hknpMotionId getMotionId() const { return m_motionId; }
    void setMotionId(hknpMotionId id) { m_motionId = id; }
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant> {
    typedef hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant> Base;
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int v) : Base(v) {}
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant> hknpSolverId;
struct hknpMotion {
    hknpMotion &operator=(const hknpMotion &other) {
        hkString::memCpy16NonEmpty(this, &other, sizeof(*this) / 16);
        return *this;
    }
    hknpMotion(const hknpMotion &other) { *this = other; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkHalf m_linearVelocityCage[3], m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;
};
namespace hkTrait {
template <> struct IsPodType<hknpBody> : TypeIsPod {};
template <> struct IsPodType<hknpMotion> : TypeIsPod {};
}
class hkpConstraintData : public hkReferencedObject {};
struct hknpConstraint {
    hknpBodyId m_bodyIdA, m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    char m_runtimeInfo[40];
};
struct hknpConstraintCinfo {
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyIdA, m_bodyIdB;
    unsigned char m_flags;
    hknpConstraintCinfo() : m_flags(0) {}
};
class hknpConstraintManager {
  public:
    class Iterator {
      public:
        Iterator(const hknpConstraintManager &);
        const hknpConstraint *m_constraints;
        const unsigned m_numConstraints;
        unsigned m_index;
        bool isValid() const { return m_index != 0x7fffffff; }
        const hknpConstraint &getConstraint() const { return m_constraints[m_index]; }
        bool atEmpty() const { return !getConstraint().m_bodyIdA.isValid(); }
        void next() {
            while (++m_index < m_numConstraints)
                if (!atEmpty())
                    return;
            m_index = 0x7fffffff;
        }
    };
    char m_pool[32];
    int m_numAllocatedConstraints;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBodyManager {
    class hknpWorld *m_world;
    class hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_freeBodyState[24];
    hkArray<hkStringPtr> m_bodyNames;
    char m_propertyMapAndCounts[24];
    unsigned m_peakBodyIndex;
    char m_bodyChanges[100];
    struct BodyIterator {
        const hknpBodyManager &m_bodyManager;
        int m_bodyIndex;
        hknpBodyId getBodyId() const { return hknpBodyId(m_bodyIndex); }
        BodyIterator(const hknpBodyManager &m) : m_bodyManager(m), m_bodyIndex(0) { next(); }
        void next() {
            while (++m_bodyIndex <= static_cast<int>(m_bodyManager.m_peakBodyIndex))
                if (m_bodyManager.m_bodies[m_bodyIndex].m_flags.anyIsSet(3))
                    return;
            m_bodyIndex = -1;
        }
    };
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    struct MotionManager {
        hknpBodyManager *m_bodyManager;
        hkArray<hknpMotion> m_motions;
        char m_motionState[48];
    } m_motionManager;
    hknpConstraintManager m_constraintManager;
    char m_simulationState[0x690 - 0x144];
    const hknpBody &getBody(hknpBodyId id) const { return m_bodyManager.m_bodies[int(id.value())]; }
    const hknpMotion &getMotion(hknpMotionId id) const {
        return m_motionManager.m_motions.begin()[id.value()];
    }
    void getCinfo(hknpWorldCinfo &) const;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };

    hknpBodyManager::BodyIterator getBodyIterator() const {
        ReadAccess read(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpWorldSnapshot : public hkReferencedObject {
    hknpWorldCinfo m_worldCinfo;
    hkArray<hknpBody> m_bodies;
    hkArray<hkStringPtr> m_bodyNames;
    hkArray<hknpMotion> m_motions;
    hkArray<hknpConstraintCinfo> m_constraints;

  public:
    hknpWorldSnapshot(const hknpWorld &);
    virtual ~hknpWorldSnapshot();
};
// src: PC_PDB_2019 0x141dd7790
hknpWorldSnapshot::hknpWorldSnapshot(const hknpWorld &world) {
    world.getCinfo(m_worldCinfo);
    if (m_worldCinfo.m_persistentStreamAllocator)
        m_worldCinfo.m_persistentStreamAllocator->addReference();
    if (m_worldCinfo.m_materialLibrary)
        m_worldCinfo.m_materialLibrary->addReference();
    if (m_worldCinfo.m_motionPropertiesLibrary)
        m_worldCinfo.m_motionPropertiesLibrary->addReference();
    if (m_worldCinfo.m_qualityLibrary)
        m_worldCinfo.m_qualityLibrary->addReference();
    hkArray<hknpMotionId> newMotionIds;
    newMotionIds.setSize(world.m_motionManager.m_motions.getCapacity());
    for (int i = 0; i < newMotionIds.getSize(); ++i)
        newMotionIds[i] = hknpMotionId::staticMotion();
    for (hknpBodyManager::BodyIterator it = world.getBodyIterator(); it.m_bodyIndex != -1; it.next()) {
        const hknpBody &body = world.getBody(it.getBodyId());
        if (!(body.m_broadPhaseId + 1u))
            continue;
        m_bodies.pushBack(body);
        const char *name = body.m_id.value() < unsigned(world.m_bodyManager.m_bodyNames.getSize())
                               ? world.m_bodyManager.m_bodyNames[body.m_id.value()].cString()
                               : 0;
        m_bodyNames.pushBack(hkStringPtr(name));
        unsigned motionId = body.getMotionId().value();
        if (!body.getMotionId().isStatic()) {
            if (newMotionIds[motionId].isStatic()) {
                newMotionIds[motionId] = hknpMotionId(m_motions.getSize() + 1);
                m_motions.pushBack(world.getMotion(hknpMotionId(motionId)));
            }
            m_bodies.back().setMotionId(newMotionIds[motionId]);
        }
        if (body.m_shape)
            body.m_shape->addReference();
    }
    m_constraints.reserve(world.m_constraintManager.m_numAllocatedConstraints);
    for (hknpConstraintManager::Iterator it(world.m_constraintManager); it.isValid(); it.next()) {
        const hknpConstraint &constraint = it.getConstraint();
        hknpConstraintCinfo &info = m_constraints.expandOne();
        info.m_bodyIdA = constraint.m_bodyIdA;
        info.m_bodyIdB = constraint.m_bodyIdB;
        info.m_constraintData = constraint.m_data;
        info.m_constraintData->addReference();
    }
}
