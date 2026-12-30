// NiCapsuleSphereIntersector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiIntersector.h"

class NiPoint3;

class NiCapsuleSphereIntersector : public NiIntersector
{
public:
    virtual ~NiCapsuleSphereIntersector();
    virtual float Pseudodistance(const NiPoint3 &, const NiPoint3 &, float) const;
    virtual void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);

    __declspec(align(8)) uint8_t m_kCapsule[0x8];   // const NiCapsuleBV &, 0x40
    __declspec(align(8)) uint8_t m_kSphere[0x8];   // const NiSphereBV &, 0x48
    float m_fInvRadiusSumSqr;   // 0x50
    float m_fParameter;   // 0x54
};   // 0x58
