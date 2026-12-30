// hkQTransformf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkClass;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;

class hkQTransformf
{
public:
    static const hkClass &staticClass();
    void set(const hkTransformf &);
    void set(const hkQuaternionf &, const hkVector4f &);
    void setInverse(const hkQTransformf &);
    void _setInverse(const hkQTransformf &);
    void setMul(const hkQTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkQTransformf &);
    void setMul(const hkQTransformf &, const hkQTransformf &);
    void _setMul(const hkQTransformf &, const hkQTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkQTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkQTransformf &);
    void setMulInverseMul(const hkQTransformf &, const hkQTransformf &);
    void _setMulInverseMul(const hkQTransformf &, const hkQTransformf &);
    void setMulMulInverse(const hkQTransformf &, const hkQTransformf &);
    void _setMulMulInverse(const hkQTransformf &, const hkQTransformf &);
    bool isOk() const;

    hkQuaternionf m_rotation;   // 0x0
    hkVector4f m_translation;   // 0x10
};   // 0x20
