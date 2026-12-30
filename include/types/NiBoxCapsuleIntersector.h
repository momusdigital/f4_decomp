// NiBoxCapsuleIntersector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiIntersector.h"

class NiPoint3;

class NiBoxCapsuleIntersector : public NiIntersector
{
public:
    virtual ~NiBoxCapsuleIntersector();
    virtual float Pseudodistance(const NiPoint3 &, const NiPoint3 &, float) const;
    virtual void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);

    __declspec(align(8)) uint8_t m_kBox[0x8];   // const NiBoxBV &, 0x40
    __declspec(align(8)) uint8_t m_kCapsule[0x8];   // const NiCapsuleBV &, 0x48
    float m_fInvRadiusSqr;   // 0x50
    float m_afParameter[3];   // 0x54
};   // 0x60
