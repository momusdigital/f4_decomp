#include "f4_common.h"
#include "hkPlanarPrelude.h"


class hknpMotion
{
public:
    void applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position);

private:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174edb0
void hknpMotion::applyPointImpulse(const hkVector4f& impulse, const hkVector4f& position)
{
    hkVector4f inverseInertia;
    inverseInertia.load<4>(m_inverseInertia);

    hkVector4f relativePosition = position;
    relativePosition.sub(m_centerOfMassAndMassFactor);

    hkVector4f torque;
    torque.setCross(relativePosition, impulse);

    hkVector4f localTorque;
    localTorque._setRotatedInverseDir(m_orientation, torque);

    hkVector4f linearVelocity = m_linearVelocity;
    linearVelocity.addMul(impulse, inverseInertia.getComponent<3>());

    hkVector4f angularVelocity = m_angularVelocity;
    angularVelocity.addMul(localTorque, inverseInertia);

    linearVelocity.zeroComponent<3>();
    angularVelocity.zeroComponent<3>();

    m_linearVelocity = linearVelocity;
    m_angularVelocity = angularVelocity;
}
