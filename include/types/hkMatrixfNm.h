// hkMatrixfNm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkVector4f;
class hkVectorNf;

struct hkResult;
class hkMatrixfNm
{
public:
    void setIdentity();
    hkBool isIdentity(float) const;
    void setSize(int, int);
    hkBool isSymmetric(float) const;
    void set(int, int, const float *);
    void setTranspose(const hkMatrixfNm &);
    void add(const hkMatrixfNm &);
    void sub(const hkMatrixfNm &);
    void getColumn(int, hkVectorNf &) const;
    void getRow(int, hkVectorNf &) const;
    void setOuterProduct(const hkVectorNf &, const hkVectorNf &);
    void multiply(const hkVectorNf &, hkVectorNf &) const;
    void setMul(const hkMatrixfNm &, const hkMatrixfNm &);
    void _setSize(int, int);
    static void _setValues(int, int, const float *, hkVector4f *);

    __declspec(align(8)) uint8_t m_elements[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x0
    int m_numRows;   // 0x10
    int m_numCols;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkBool isOk() const;
    void setAdd(const hkMatrixfNm &, const hkMatrixfNm &);
    void setSub(const hkMatrixfNm &, const hkMatrixfNm &);
    hkResult invert();
    void setFpuMul(const hkMatrixfNm &, const hkMatrixfNm &);
};   // 0x18
