// hkSimdFloat32: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include <xmmintrin.h>

class hkVector4fComparison;

class hkSimdFloat32
{
public:
    static const hkSimdFloat32 convert(const __m128 &);
    static hkSimdFloat32 fromFloat(const float &);
    static hkSimdFloat32 fromUint8(const unsigned char &);
    static hkSimdFloat32 fromInt32(const int &);
    void setFromFloat(const double &);
    void setFromFloat(const float &);
    void setFromInt32(const int &);
    void setZero();
    float getReal() const;
    void storeSaturateInt32(int *) const;
    void setMax(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setMin(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setClamped(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setAbs(const hkSimdFloat32 &);
    void setFloor(const hkSimdFloat32 &);
    void setSelect(const hkVector4fComparison &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void zeroIfFalse(const hkVector4fComparison &);
    void zeroIfTrue(const hkVector4fComparison &);
    void mul(const hkSimdFloat32 &);
    void setAdd(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setSub(const hkSimdFloat32 &, const hkSimdFloat32 &);
    void addMul(const hkSimdFloat32 &, const hkSimdFloat32 &);
    unsigned int isSignBitSet() const;
    unsigned int isNotEqual(const hkSimdFloat32 &) const;
    const hkVector4fComparison greater(const hkSimdFloat32 &) const;
    const hkVector4fComparison greaterZero() const;
    const hkSimdFloat32 sqrt() const;
    void setReciprocal(const hkSimdFloat32 &);

    __m128 m_real;   // 0x0
};   // 0x10
