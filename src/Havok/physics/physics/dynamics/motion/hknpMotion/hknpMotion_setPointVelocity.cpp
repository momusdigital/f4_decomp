#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkUint16 hknpMotionPropertiesId;

class hknpMotion
{
public:
    void setPointVelocity(const hkVector4f& velocity, const hkVector4f& position);
    void buildEffMassMatrixAt(const hkVector4f& position, hkMatrix3f& matrix) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<hkUint32, 0x7fffffff, struct hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

static_assert(sizeof(hknpMotion) == 128, "hknpMotion size");
static_assert(offsetof(hknpMotion, m_inverseInertia) == 32, "inverse inertia offset");
static_assert(offsetof(hknpMotion, m_linearVelocity) == 64, "linear velocity offset");
static_assert(offsetof(hknpMotion, m_angularVelocity) == 80, "angular velocity offset");

// src: PC_PDB_2019 0x14174ef80
void hknpMotion::setPointVelocity(const hkVector4f& velocity, const hkVector4f& position)
{
    hkMatrix3f effMassMatrix;
    buildEffMassMatrixAt(position, effMassMatrix);

    hkVector4f offset;
    offset.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f angularVelocityWorld;
    angularVelocityWorld._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f pointVelocity;
    pointVelocity.setCross(angularVelocityWorld, offset);
    pointVelocity.add(m_linearVelocity);

    hkVector4f deltaVelocity;
    deltaVelocity.setSub(velocity, pointVelocity);

    hkVector4f impulse, impulseOffset, angularImpulse;
    hkVector4f linearVelocity, localAngularDelta, inverseInertiaAndMass;
    effMassMatrix.multiplyVector(deltaVelocity, impulse);

    // Q14: Capture both velocities with aligned loads before applying the impulse.
    hkVector4f angular;
    angular.m_quad = _mm_load_ps((const float*)&m_angularVelocity);
    hkVector4f linear;
    linear.m_quad = _mm_load_ps((const float*)&m_linearVelocity);
    inverseInertiaAndMass.load<4>(m_inverseInertia);
    impulseOffset.setSub(position, m_centerOfMassAndMassFactor);

    linearVelocity.setMul(impulse, inverseInertiaAndMass.getComponent<3>());
    linearVelocity.add(linear);

    // The inverse inertia is diagonal in the local frame.
    angularImpulse.setCross(impulseOffset, impulse);
    localAngularDelta._setRotatedInverseDir(m_orientation, angularImpulse);
    localAngularDelta.mul(inverseInertiaAndMass);

    linearVelocity.zeroComponent<3>();
    linearVelocity.store<4>((float*)&m_linearVelocity);
    localAngularDelta.setAdd(angular, localAngularDelta);
    m_angularVelocity.setXYZ_0(localAngularDelta);
}
