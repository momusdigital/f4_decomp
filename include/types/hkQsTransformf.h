// hkQsTransformf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkMatrix4f;
class hkQTransformf;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;

class hkQsTransformf
{
public:
    bool set(const hkMatrix4f &);
    void set(const hkVector4f &, const hkQuaternionf &);
    void set(const hkVector4f &, const hkQuaternionf &, const hkVector4f &);
    void setIdentity();
    void setInterpolate4(const hkQsTransformf &, const hkQsTransformf &, const hkSimdFloat32 &);
    void setFromTransformNoScale(const hkTransformf &);
    void copyToTransformNoScale(hkTransformf &) const;
    void setFromTransform(const hkQTransformf &);
    void setFromTransform(const hkTransformf &);
    void copyToTransform(hkTransformf &) const;
    void setInverse(const hkQsTransformf &);
    void setMul(const hkQsTransformf &, const hkQsTransformf &);
    void setMulInverseMul(const hkQsTransformf &, const hkQsTransformf &);
    void setMulMulInverse(const hkQsTransformf &, const hkQsTransformf &);
    void setMulEq(const hkQsTransformf &);
    void get4x4ColumnMajor(float *) const;
    bool set4x4ColumnMajor(const float *);
    bool isOk(const float) const;
    bool isApproximatelyEqual(const hkQsTransformf &, float) const;
    void setZero();
    static void fastRenormalizeBatch(hkQsTransformf *, float, unsigned int);
    static void fastRenormalizeBatch(hkQsTransformf *, float *, unsigned int);
    static void fastRenormalizeQuaternionBatch(hkQsTransformf *, unsigned int);

    hkVector4f m_translation;   // 0x0
    hkQuaternionf m_rotation;   // 0x10
    hkVector4f m_scale;   // 0x20
};   // 0x30
