#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkPackedUnitVector_m_offset hkPackedUnitVector_m_offset_2
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};


class WorldReadAccess
{
    hknpThreadSafetyCheck& m_check;
public:
    explicit WorldReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }
    ~WorldReadAccess() { m_check.releaseReadAccess(); }
};

class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId, m_timAngle;
    hkUint16 m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkHalf m_linearVelocityCage[3], m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;

    __forceinline void integrate(const hkVector4f& linearVelocity, const hkVector4f& angularVelocity,
                                 const hkSimdFloat32& dt, hkVector4f& center, hkQuaternionf& predicted) const
    {
        hkQuaternionf step;
        const hkSimdFloat32 halfDt = dt * hkSimdFloat32::convert(
            _mm_load_ps(g_vectorfConstants[HK_QUADREAL_INV_2].m128_f32));
        center.setAddMul(m_centerOfMassAndMassFactor, linearVelocity, dt);
        step.m_vec.setMul(angularVelocity, halfDt);
        step.m_vec.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        predicted.setMul(m_orientation, step);
    }
};

class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_bodyPropertiesAndChangeLists[0xa8];
};

class hknpMotionManager
{
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_motionBufferAndActiveGrid[0x30];
};

class hknpWorld : public hkReferencedObject
{
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_constraintsAndSimulation[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpBody& getBody(const hknpBodyId& id) const
    {
        WorldReadAccess lock(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[int(id.value())];
    }

    const hknpMotion& getMotion(hknpMotionId id) const
    {
        WorldReadAccess lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[int(id.value())];
    }

public:
    void predictBodyTransform(hknpBodyId bodyId, float deltaTime, hkTransformf& transformOut) const;
};

// src: PC_PDB_2019 0x1414beb80
void hknpWorld::predictBodyTransform(hknpBodyId bodyId, float deltaTime, hkTransformf& transformOut) const
{
    WorldReadAccess lock(m_threadSafetyCheck);
    const hknpBody& body = getBody(bodyId);
    const hknpMotion& motion = getMotion(body.m_motionId);

    const hkSimdFloat32 dt = hkSimdFloat32::fromFloat(deltaTime);
    hkVector4f center;
    hkQuaternionf predicted;
    hkQuadFloat32 half;
    if (dt.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_0>())) {
        motion.integrate(motion.m_linearVelocity, motion.m_angularVelocity, dt, center, predicted);
        half = *reinterpret_cast<const hkQuadFloat32*>(hkMath::hkSse_floatHalf);
    } else {
        motion.integrate(motion.m_previousStepLinearVelocity, motion.m_previousStepAngularVelocity,
                         dt, center, predicted);
        half = *reinterpret_cast<const hkQuadFloat32*>(hkMath::hkSse_floatHalf);
    }

    {
        const hkSimdFloat32 lengthSquared = predicted.m_vec.lengthSquared<4>();
        const hkSimdFloat32 estimate = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        const hkSimdFloat32 three = hkSimdFloat32::convert(
            *reinterpret_cast<const hkQuadFloat32*>(hkMath::hkSse_floatThree));
        const hkSimdFloat32 correction = three - lengthSquared * estimate * estimate;
        predicted.m_vec.mul(estimate * hkSimdFloat32::convert(half) * correction);
    }

    hkQuaternionf motionToBody;
    body.m_motionToBodyRotation.unpack(&motionToBody.m_vec);
    hkVector4f localCom;
    localCom.set(body.m_transform.getColumn<0>()(3), body.m_transform.getColumn<1>()(3),
                 body.m_transform.getColumn<2>()(3), 0.0f);
    {
        const hkSimdFloat32 lengthSquared = motionToBody.m_vec.lengthSquared<4>();
        const hkSimdFloat32 estimate = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        const hkSimdFloat32 three = hkSimdFloat32::convert(
            *reinterpret_cast<const hkQuadFloat32*>(hkMath::hkSse_floatThree));
        const hkSimdFloat32 correction = three - lengthSquared * estimate * estimate;
        motionToBody.m_vec.mul(estimate * hkSimdFloat32::convert(half) * correction);
    }

    hkQuaternionf orientation;
    orientation.setMulInverse(predicted, motionToBody);
    hkVector4fUtil::convertQuaternionToRotation(orientation, transformOut.getRotation());

    hkVector4f offset;
    offset._setRotatedDir(transformOut.getRotation(), localCom);
    transformOut.getTranslation().setSub(center, offset);
}
