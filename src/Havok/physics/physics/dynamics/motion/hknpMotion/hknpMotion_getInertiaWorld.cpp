#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    void getInertiaWorld(hkMatrix3f&) const;
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PC_PDB_2019 0x14174ebb0
void hknpMotion::getInertiaWorld(hkMatrix3f& inertiaOut) const {
 hkRotationf rotation;
 rotation.set(m_orientation);
 hkVector4f inverseInertia,inertia;
 inverseInertia.load<4,HK_IO_SIMD_ALIGNED>(m_inverseInertia);
 inertia.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_HIGH>(inverseInertia);
 hkMatrix3f in;
 in.getColumn<0>().setMul(inertia.getComponent<0>(),rotation.getColumn<0>());
 in.getColumn<1>().setMul(inertia.getComponent<1>(),rotation.getColumn<1>());
 in.getColumn<2>().setMul(inertia.getComponent<2>(),rotation.getColumn<2>());
 inertiaOut.setMulInverse(in,rotation);
}
