// hknpRagdollController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpRagdoll;

class hknpRagdollController : public hkReferencedObject
{
public:
    virtual ~hknpRagdollController();
    virtual void driveToPose();

    hknpRagdoll *m_ragdoll;   // 0x10
    float m_strength;   // 0x18
    __declspec(align(8)) uint8_t m_desiredPose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_boneStrengths[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x30
};   // 0x40
