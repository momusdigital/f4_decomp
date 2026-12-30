// hkMatrix4d: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4d.h"

class hkQTransformd;
class hkQsTransformd;
struct hkResult;
class hkSimdDouble64;
class hkTransformd;
class hkMatrix4d
{
public:
    void add(const hkMatrix4d &);
    void sub(const hkMatrix4d &);
    bool isOk() const;

    hkVector4d m_col0;   // 0x0
    hkVector4d m_col1;   // 0x20
    hkVector4d m_col2;   // 0x40
    hkVector4d m_col3;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void set(const hkQsTransformd &);
    void set(const hkQTransformd &);
    void set(const hkTransformd &);
    void get4x4RowMajor(double *) const;
    void get4x4RowMajor(float *) const;
    void set4x4RowMajor(const double *);
    void set4x4RowMajor(const float *);
    hkResult setInverse(const hkMatrix4d &, const hkSimdDouble64 &);
    void transpose();
    unsigned int isAffineTransformation() const;
};   // 0x80
