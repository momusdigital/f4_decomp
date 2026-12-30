// hclPinchedContactHandlerCPU: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclCollidable;
class hkBool;
class hkSimdFloat32;
class hkVector4f;

class hclPinchedContactHandlerCPU
{
public:
    void modifySignedDistanceForPinchDetection(hkVector4f &, const hkVector4f &);
    void modifySignedDistanceForPinchDetection(hkSimdFloat32 &, const hkSimdFloat32 &);
    void pinchedContactLogic(unsigned short, const hkSimdFloat32 &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, signed char);
    void handle1Contact(unsigned short, float, const hclCollidable *, const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f *, hkVector4f *, const hkSimdFloat32 &);

    hkBool *m_contactEnabledInOut;   // 0x0
    hkBool *m_particlePinchedInOut;   // 0x8
    signed char *m_contactPinchPriorityInOut;   // 0x10
    void *m_contactPointsOut;   // hclContactPointSet::ContactPoint *, 0x18
    unsigned short m_minPinchedParticleIndex;   // 0x20
};   // 0x28
