// Functions of bshavok/hknpBSMouseSpringAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"

// @f4 0x141dc2100  bshavok/hknpBSMouseSpringAction.cpp:49
namespace ns_hknpBSMouseSpringAction_applyAction_bool {
// The thread's "physics world already locked by this thread" flag.
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpWorld;

void hknpBSWorld_markForWrite(hknpWorld* apWorld);  // read-lock the world
void hknpBSWorld_unmarkForRead(hknpWorld* apWorld);  // release a write lock
void hknpBSWorld_unmarkForWrite(hknpWorld* apWorld);  // release a read lock


// Holds read access to a thread-safety check for the lifetime of the scope.
struct hknpReadAccessScope
{
    hknpThreadSafetyCheck* m_check;

    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
};

struct hknpBodyId
{
    int m_serialAndIndex;

    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    __forceinline int value() const { return m_serialAndIndex; }
};

struct hknpCollisionFlags
{
    hkUint32 m_storage;
};

struct hknpBody
{
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    hknpShape* m_shape;
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_broadPhaseId;
    hkUint32 m_collisionLookAheadDistance;
    hkUint32 m_aabbMin;
    hkUint32 m_aabbMax;
    int m_motionId;  // hknpMotionId
    int m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint8 m_tail[0x20];

    __forceinline hkBool32 isValid() const { return m_flags & 3; }
    __forceinline hkBool32 isAddedToWorld() const { return m_indexIntoActiveListOrDeactivatedIslandId + 1 != 0; }
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkHalf m_orientation[8];
    hkHalf m_inverseInertia[4];
    hkUint8 m_pad28[0x18];
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    void buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& effMassMatrixOut) const;
    void getAngularVelocity(hkVector4f& angularVelocityOut) const;
    void getPointVelocity(const hkVector4f& position, hkVector4f& velocityOut) const;
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_DELAYED,
        REBUILD_NOW
    };

    hkUint8 m_pad0[0x20];
    hknpBody* m_bodies;
    int m_bodiesSize;
    int m_bodiesCapacityAndFlags;
    hkUint8 m_pad30[0xb0];
    hknpMotion* m_motions;
    hkUint8 m_padE8[0x5a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hkBool32 valid = id.isValid() && (hkUint32)id.value() < (hkUint32)(m_bodiesCapacityAndFlags & 0x3fffffff) &&
                               m_bodies[id.value()].isValid();
        return valid;
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId id) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hkBool32 added = isBodyValid(id) && m_bodies[id.value()].isAddedToWorld();
        return added;
    }

    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hknpBody& body = m_bodies[id.value()];
        return body;
    }

    __forceinline const hknpMotion& getMotion(int motionId) const
    {
        hknpReadAccessScope access(const_cast<hknpThreadSafetyCheck*>(&m_threadSafetyCheck));
        const hknpMotion& motion = m_motions[motionId];
        return motion;
    }

    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation,
                             float deltaTime, hkVector4f& linearVelocityOut, hkVector4f& angularVelocityOut) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);
    void applyBodyLinearImpulse(hknpBodyId bodyId, const hkVector4f& impulse);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode rebuildCaches);
};

// Holds the physics world locked for reading unless this thread already holds it.
class BSWorldReadLock
{
public:
    __forceinline BSWorldReadLock(hknpWorld* apWorld) : m_world(apWorld), m_type(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (m_world)
                hknpBSWorld_markForWrite(m_world);
        }
        else
        {
            m_world = nullptr;
            m_type = 2;
        }
    }

    __forceinline ~BSWorldReadLock()
    {
        if (m_world)
        {
            if (m_type == 0)
                hknpBSWorld_unmarkForRead(m_world);
            else
                hknpBSWorld_unmarkForWrite(m_world);
        }
    }

    hknpWorld* m_world;
    int m_type;
};

class hknpBSMouseSpringAction : public hkReferencedObject  // src: PC_PDB_2019 0x141dc2100
{
public:
    hkUlong m_userData;
    hknpBodyId m_body;
    hkTransformf m_grabOffsetTransf;
    hkRotationf m_goalRotation;
    hkVector4f m_worldPosition;
    hkVector4f m_localPosition;
    hkVector4f m_previousDiff;
    float m_maxRelativeForce;
    float m_springElasticity;
    float m_springDamping;
    float m_objectDamping;
    hknpCollisionFlags m_collisionFlags;

protected:
    void applyAction(hknpWorld* apWorld, float aDeltaTime, bool aCacheDiff);
};

void hknpBSMouseSpringAction::applyAction(hknpWorld* apWorld, float aDeltaTime, bool aCacheDiff)  // src: PC_PDB_2019 0x141dc2100
{
    if (!m_body.isValid() || !apWorld->isBodyAdded(m_body))
        return;

    BSWorldReadLock lock(apWorld);

    const hknpBody& body = apWorld->getBody(m_body);

    const hkSimdFloat32 deltaTime = hkSimdFloat32::convert(_mm_set1_ps(aDeltaTime));
    hkSimdFloat32 invDeltaTime;
    invDeltaTime.m_real = hkMath::quadReciprocal(deltaTime.m_real);

    hkVector4f rbPos;
    rbPos.setTransformedPos(body.m_transform, m_localPosition);
    hkVector4f diff;
    diff.setSub(rbPos, m_worldPosition);

    hkVector4f goalAngVel;
    {
        hkQuaternionf rot;
        rot.set(m_goalRotation);
        rot.normalize();

        hkVector4f linVel;
        apWorld->computeHardKeyFrame(m_body, m_worldPosition, rot, aDeltaTime, linVel, goalAngVel);
    }

    if (body.m_flags & 8 || !diff.allEqual<3>(m_previousDiff, hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) ||
        !goalAngVel.allEqualZero<3>(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        hkVector4f angularVelocity;
        hkVector4f impulse;
        hkMatrix3f effMassMatrix;
        hkVector4f linearVelocity;
        hkVector4f relVel;
        const hknpMotion& motion = apWorld->getMotion(body.m_motionId);
        motion.buildEffMassMatrixAt(rbPos, effMassMatrix);

        const hkSimdFloat32 objectDamping = hkSimdFloat32::fromFloat(m_objectDamping);
        linearVelocity.setMul(motion.m_linearVelocity, objectDamping);
        motion.getAngularVelocity(angularVelocity);
        angularVelocity.mul(objectDamping);
        apWorld->setBodyVelocity(m_body, linearVelocity, angularVelocity);

        motion.getPointVelocity(rbPos, relVel);

        hkVector4f springForce;
        springForce.setMul(hkSimdFloat32::fromFloat(m_springElasticity) * invDeltaTime, diff);
        springForce.addMul(hkSimdFloat32::fromFloat(m_springDamping), relVel);

        impulse._setRotatedDir(effMassMatrix, springForce);
        impulse.setNeg<4>(impulse);

        apWorld->setBodyAngularVelocity(m_body, goalAngVel);

        const hkSimdFloat32 impulseLengthSquared = impulse.lengthSquared<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>(motion.getInverseMass());
        const hkSimdFloat32 maxImpulse = mass * deltaTime * hkSimdFloat32::fromFloat(m_maxRelativeForce);
        if (impulseLengthSquared > maxImpulse * maxImpulse)
        {
            impulse.mul(impulseLengthSquared.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() * maxImpulse);
        }
        apWorld->applyBodyLinearImpulse(m_body, impulse);

        if (m_collisionFlags.m_storage)
            apWorld->enableBodyFlags(m_body, m_collisionFlags, hknpWorld::REBUILD_NOW);

        if (aCacheDiff)
            m_previousDiff = diff;
    }
}
}   // namespace ns_hknpBSMouseSpringAction_applyAction_bool
