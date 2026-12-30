#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionPropertiesId : hkHandle<hkUint16, 0xffffu, hknpMotionPropertiesIdBaseDiscriminant> {};

class hknpMotion
{
public:
    void getPointVelocity(const hkVector4f& position, hkVector4f& velocity) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<hkUint32, 0x7fffffffu, hknpSolverIdDiscriminant> m_solverId;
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

// src: PC_PDB_2019 0x14174ed00
void hknpMotion::getPointVelocity(const hkVector4f& position, hkVector4f& velOut) const
{
    hkVector4f offset;
    offset.setSub(position, m_centerOfMassAndMassFactor);
    hkVector4f angularVelocity;
    angularVelocity._setRotatedDir(m_orientation, m_angularVelocity);
    hkVector4f tangentialVelocity;
    tangentialVelocity.setCross(angularVelocity, offset);
    velOut.setAdd(tangentialVelocity, m_linearVelocity);
}
