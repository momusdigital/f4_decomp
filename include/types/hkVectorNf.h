// hkVectorNf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkSimdFloat32;
class hkVector4f;

class hkVectorNf
{
public:
    void setSub(const hkVectorNf &, const hkVectorNf &);
    void setAdd(const hkVectorNf &, const hkVectorNf &);
    void sub(const hkVectorNf &);
    void setMul(const hkSimdFloat32 &, const hkVectorNf &);
    void mul(const hkSimdFloat32 &);
    hkSimdFloat32 dot(const hkVectorNf &) const;
    hkBool equals(const hkVectorNf &, float) const;
    hkBool equalsStrided(const float *, int, int, float) const;
    hkSimdFloat32 lengthSquared() const;
    hkSimdFloat32 length() const;
    hkSimdFloat32 normalize();
    void set(const float *, int);
    void setSizeAndZero(int);
    void setZero();
    void negate();
    hkBool isOk() const;
    void alias(hkVector4f *, int);
    void unalias();
    static void calcUnitAxes(const hkVectorNf &, const hkVectorNf &, const hkVectorNf &, hkVectorNf &, hkVectorNf &);
    static hkSimdFloat32 calcPlaneDistanceSquared(const hkVectorNf &, hkVectorNf &, hkVectorNf &, const hkVectorNf &);
    static void _setValues(hkVector4f *, const float *, int);
    void _setSize(int);
    void _setSizeAndZeroLast(int);

    hkVector4f *m_elements;   // 0x0
    int m_size;   // 0x8
    int m_flags;   // 0xc
};   // 0x10
