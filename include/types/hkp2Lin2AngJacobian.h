// hkp2Lin2AngJacobian: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkpVelocityAccumulator;

class hkp2Lin2AngJacobian
{
public:
    void setRHS(const hkSimdFloat32 &);
    void setRHS(float);
    hkSimdFloat32 getRhsSr() const;
    hkSimdFloat32 getEffMassSr() const;
    void setEffMass(const hkSimdFloat32 &);
    void setEffMass(float);
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkSimdFloat32 &) const;

    hkVector4f m_linear[2];   // 0x0
    hkVector4f m_angular[2];   // 0x20
};   // 0x40
