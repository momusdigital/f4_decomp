#include "f4_common.h"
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

namespace hkTrait { template<> struct IsPodType<hknpMotion> : public TypeIsPod {}; }
// src: PC_PDB_2019 0x141dd93b0
void hkArray_hknpMotion_hkContainerHeapAllocator_pushBack(hkArray<hknpMotion,hkContainerHeapAllocator>* self,hknpMotion const& e){ self->pushBack(e); }


