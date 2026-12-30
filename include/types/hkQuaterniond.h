// hkQuaterniond: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4d.h"

class hkRotationd;
class hkSimdDouble64;
class hkVector4d;

class hkQuaterniond
{
public:
    void setInverseMul(const hkQuaterniond &, const hkQuaterniond &);
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    void setAxisAngle_Approximate(const hkVector4d &, const hkSimdDouble64 &);
    void setFromEulerAngles(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setFromEulerAngles(double, double, double);
    void decomposeRestAxis(const hkVector4d &, hkQuaterniond &, hkSimdDouble64 &) const;
    void setSlerp(const hkQuaterniond &, const hkQuaterniond &, const hkSimdDouble64 &);
    void setBarycentric(const hkQuaterniond *, const hkVector4d &);
    hkSimdDouble64 getAngleSr() const;
    void setAndNormalize(const hkRotationd &);

    hkVector4d m_vec;   // 0x0
};   // 0x20
