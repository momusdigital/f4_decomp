// hkRotationd: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMatrix3d.h"

class hkQuaterniond;
class hkSimdDouble64;
class hkVector4d;

class hkRotationd : public hkMatrix3d
{
public:
    void set(const hkQuaterniond &);
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    bool isOrthonormal(double) const;
    bool isOk() const;
    void renormalize();
};   // 0x60
