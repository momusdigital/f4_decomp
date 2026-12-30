// hkp2AngJacobian: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkpVelocityAccumulator;

class hkp2AngJacobian
{
public:
    hkSimdFloat32 getEffMassSr() const;
    void setEffMass(const hkSimdFloat32 &);
    void setEffMass(float);
    void setAngularRhs(const hkSimdFloat32 &);
    void setAngularRhs(float);
    hkSimdFloat32 getAngularRhsSr() const;
    const hkSimdFloat32 getRhsSr() const;
    hkSimdFloat32 getAngularDiag(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &) const;

    hkVector4f m_angular[2];   // 0x0
};   // 0x20
