// hkMatrix3d: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4d.h"

class hkQuaterniond;
class hkSimdDouble64;
class hkVector4d;

struct hkResult;
class hkRotationd;
class hkMatrix3d
{
public:
    void getRows(hkVector4d &, hkVector4d &, hkVector4d &) const;
    bool isApproximatelyEqual(const hkMatrix3d &, double) const;
    bool isApproximatelyEqualSimd(const hkMatrix3d &, const hkSimdDouble64 &) const;
    hkSimdDouble64 frobeniusNormSqr() const;
    void setMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void setMul(const hkQuaterniond &, const hkMatrix3d &);
    void setMul(const hkMatrix3d &, const hkMatrix3d &);
    void mul(const hkSimdDouble64 &);
    void mul(const hkMatrix3d &);
    bool isOk() const;

    hkVector4d m_col0;   // 0x0
    hkVector4d m_col1;   // 0x20
    hkVector4d m_col2;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const hkVector4d &getColumn(int) const;
    hkVector4d &getColumn(int);
    bool isSymmetric(double) const;
    hkResult invert(double);
    void setInverse(const hkMatrix3d &);
    void setInverseSymmetric(const hkMatrix3d &);
    void invertSymmetric();
    void transpose();
    void setTranspose(const hkMatrix3d &);
    void _setTranspose(const hkMatrix3d &);
    void setMulInverse(const hkMatrix3d &, const hkRotationd &);
    void setMulInverseMul(const hkRotationd &, const hkMatrix3d &);
    void setTransposeMul(const hkMatrix3d &, const hkMatrix3d &);
    void changeBasis(const hkRotationd &);
    hkResult diagonalizeSymmetric(hkRotationd &, hkVector4d &, int, double) const;
    hkResult diagonalizeSymmetricWarmStart(hkMatrix3d &, hkVector4d &, int, double) const;
    void diagonalizeSymmetricApproximation(hkRotationd &, hkVector4d &, int) const;
};   // 0x60
