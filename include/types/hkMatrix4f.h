// hkMatrix4f: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkQTransformf;
class hkQsTransformf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;

struct hkResult;
class hkMatrix4f
{
public:
    hkVector4f &getColumn(int);
    const hkVector4f &getColumn(int) const;
    void setRows(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void set(const hkQsTransformf &);
    void set(const hkQTransformf &);
    void set(const hkTransformf &);
    void set4x4ColumnMajor(const double *);
    void set4x4ColumnMajor(const float *);
    void get4x4RowMajor(double *) const;
    void get4x4RowMajor(float *) const;
    void transpose();
    void setTranspose(const hkMatrix4f &);
    void setMul(const hkSimdFloat32 &, const hkMatrix4f &);
    void setMul(const hkMatrix4f &, const hkMatrix4f &);
    void add(const hkMatrix4f &);
    void _add(const hkMatrix4f &);
    void sub(const hkMatrix4f &);
    void transformPosition(const hkVector4f &, hkVector4f &) const;
    void transformDirection(const hkVector4f &, hkVector4f &) const;
    void multiplyVector(const hkVector4f &, hkVector4f &) const;

    hkVector4f m_col0;   // 0x0
    hkVector4f m_col1;   // 0x10
    hkVector4f m_col2;   // 0x20
    hkVector4f m_col3;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkMatrix4f &getIdentity();
    void set4x4RowMajor(const double *);
    void set4x4RowMajor(const float *);
    hkResult setInverse(const hkMatrix4f &, const hkSimdFloat32 &);
    void setMulAffine(const hkMatrix4f &, const hkMatrix4f &);
    bool isOk() const;
    unsigned int isAffineTransformation() const;
};   // 0x40
