// NiCapsuleTriIntersector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiIntersector.h"
#include "types/NiTrigon.h"

class NiPoint3;

class NiCapsuleTriIntersector : public NiIntersector
{
public:
    virtual ~NiCapsuleTriIntersector();
    virtual float Pseudodistance(const NiPoint3 &, const NiPoint3 &, float) const;
    virtual void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);

    __declspec(align(8)) uint8_t m_kCapsule[0x8];   // const NiCapsuleBV &, 0x40
    NiTrigon m_kTri;   // 0x48
    float m_fInvRadiusSqr;   // 0x6c
    float m_fParameter0;   // 0x70
    float m_fParameter1;   // 0x74
};   // 0x78
