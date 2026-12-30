// hkMatrix3f: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkRotationf;
class hkSimdFloat32;
class hkVector4f;

class hkQuaternionf;
struct hkResult;
class hkMatrix3f
{
public:
    const hkVector4f &getColumn(int) const;
    hkVector4f &getColumn(int);
    void setCols(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setIdentity();
    bool isApproximatelyEqual(const hkMatrix3f &, float) const;
    bool isSymmetric(float) const;
    void setInverse(const hkMatrix3f &);
    void transpose();
    void setTranspose(const hkMatrix3f &);
    void _setTranspose(const hkMatrix3f &);
    void setMulInverse(const hkMatrix3f &, const hkRotationf &);
    void sub(const hkMatrix3f &);
    void mul(const hkSimdFloat32 &);
    void mul(const hkMatrix3f &);
    void multiplyVector(const hkVector4f &, hkVector4f &) const;

    hkVector4f m_col0;   // 0x0
    hkVector4f m_col1;   // 0x10
    hkVector4f m_col2;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool isApproximatelyEqualSimd(const hkMatrix3f &, const hkSimdFloat32 &) const;
    void setCrossSkewSymmetric(const hkVector4f &);
    hkResult invert(float);
    void setInverseSymmetric(const hkMatrix3f &);
    void solveSymmetric(const hkVector4f &, hkVector4f &);
    void invertSymmetric();
    void _invertSymmetric();
    void setMul(const hkSimdFloat32 &, const hkMatrix3f &);
    void setMul(const hkQuaternionf &, const hkMatrix3f &);
    void setMul(const hkMatrix3f &, const hkMatrix3f &);
    void setMulInverseMul(const hkRotationf &, const hkMatrix3f &);
    void setTransposeMul(const hkMatrix3f &, const hkMatrix3f &);
    void changeBasis(const hkRotationf &);
    void add(const hkMatrix3f &);
    bool isOk() const;
    const hkSimdFloat32 getDeterminant() const;
    hkResult diagonalizeSymmetric(hkRotationf &, hkVector4f &, int, float) const;
    hkResult diagonalizeSymmetricWarmStart(hkMatrix3f &, hkVector4f &, int, float) const;
    void diagonalizeSymmetricApproximation(hkRotationf &, hkVector4f &, int) const;
};   // 0x30
