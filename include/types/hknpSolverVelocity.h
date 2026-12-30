// hknpSolverVelocity: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkHalf.h"

class hkVector4f;

class hknpSolverVelocity
{
public:
    void getLinearVelocity(hkVector4f &) const;
    void getAngularVelocity(hkVector4f &) const;
    void setVelocity(const hkVector4f &, const hkVector4f &);
    void getInvInertias(hkVector4f &) const;
    hkVector4f *linearVelocity();
    const hkVector4f *linearVelocity() const;
    const float *angularVelocity() const;
    float *angularVelocity();
    const hkVector4f *vector0() const;
    hkVector4f *vector0();
    const hkVector4f *vector1() const;
    hkVector4f *vector1();

    float m_linearVelocity[3];   // 0x0
    float m_angularVelocity[3];   // 0xc
    hkHalf m_invInertiaTensor[3];   // 0x18
    hkHalf m_invMassIntertia;   // 0x1e
};   // 0x20
