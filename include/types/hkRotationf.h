// hkRotationf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMatrix3f.h"

class hkQuaternionf;
class hkSimdFloat32;
class hkVector4f;

class hkRotationf : public hkMatrix3f
{
public:
    void set(const hkQuaternionf &);
    void setAxisAngle(const hkVector4f &, const hkSimdFloat32 &);
    void setAxisAngle(const hkVector4f &, float);
    bool isOrthonormal(float) const;
    static const hkRotationf &getIdentity();
    bool isOk() const;
    void renormalize();
};   // 0x30
