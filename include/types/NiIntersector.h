// NiIntersector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class NiPoint3;

class NiIntersector
{
public:
    // src: PC_PDB_2019
    enum IntersectionType
    {
        IT_INVALID,
        IT_EMPTY,
        IT_CONTACT,
        IT_OVERLAP,
    };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3 &, const NiPoint3 &);
    virtual void Find(const NiPoint3 &, const NiPoint3 &);
    virtual float Pseudodistance(const NiPoint3 &, const NiPoint3 &, float) const;
    virtual void ComputeContactInformation(const NiPoint3 &, const NiPoint3 &);
    int GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3 &GetContactPoint() const;
    const NiPoint3 &GetContactNormal() const;

    float m_fMaxTime;   // 0x8
    float m_fDerivativeTimeStep;   // 0xc
    float m_fInvDerivativeTimeStep;   // 0x10
    float m_fPseudodistanceThreshold;   // 0x14
    int m_iMaxIterations;   // 0x18
    int m_eIntersectionType;   // 0x1c
    float m_fContactTime;   // 0x20
    NiPoint3 m_kContactPoint;   // 0x24
    NiPoint3 m_kContactNormal;   // 0x30
};   // 0x40
