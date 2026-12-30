// hkTransformf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkRotationf.h"
#include "types/hkVector4f.h"

class hkQsTransformf;
class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;

class hkTransformf
{
public:
    void set(const hkRotationf &, const hkVector4f &);
    void set(const hkQuaternionf &, const hkVector4f &);
    void setIdentity();
    static const hkTransformf &getIdentity();
    bool isApproximatelyEqual(const hkTransformf &, float) const;
    unsigned int isApproximatelyEqualSimd(const hkTransformf &, const hkSimdFloat32 &) const;
    const hkVector4f &getTranslation() const;
    hkVector4f &getTranslation();
    const hkRotationf &getRotation() const;
    hkRotationf &getRotation();
    void setInverse(const hkTransformf &);
    void setMul(const hkQsTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkTransformf &);
    void setMulEq(const hkTransformf &);
    void get4x4ColumnMajor(double *) const;
    void get4x4ColumnMajor(float *) const;
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void setMulMulInverse(const hkTransformf &, const hkTransformf &);
    bool isOk() const;
    const hkVector4f &getColumn(int) const;
    hkVector4f &getColumn(int);

    hkRotationf m_rotation;   // 0x0
    hkVector4f m_translation;   // 0x30
};   // 0x40
