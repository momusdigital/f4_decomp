// hkp1Lin2AngJacobian: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkpVelocityAccumulator;

class hkp1Lin2AngJacobian
{
public:
    void setRHS(const hkSimdFloat32 &);
    void setRHS(float);
    const hkSimdFloat32 getRhsSr() const;
    float getEffMass() const;
    hkSimdFloat32 getEffMassSr() const;
    void setEffMass(const hkSimdFloat32 &);
    void setEffMass(float);
    float getUserValue() const;
    hkSimdFloat32 getUserValueSr() const;
    void setUserValue(const hkSimdFloat32 &);
    void setUserValue(float);
    hkSimdFloat32 getDiag(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &) const;
    hkSimdFloat32 getNonDiag(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkSimdFloat32 getNonDiagSameObjects(const hkpVelocityAccumulator &, const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;
    hkSimdFloat32 getNonDiagDifferentObjects(const hkpVelocityAccumulator &, const hkp1Lin2AngJacobian &) const;

    hkVector4f m_linear0;   // 0x0
    hkVector4f m_angular[2];   // 0x10
};   // 0x30
