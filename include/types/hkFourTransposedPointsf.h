// hkFourTransposedPointsf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkMatrix3f;
class hkSimdFloat32;
class hkVector4f;
class hkVector4fComparison;
class hkcdVertex;

class hkClass;
class hkTransformf;
class hkFourTransposedPointsf
{
public:
    void set(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setAll(const hkVector4f &);
    void setSub(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setSub(const hkVector4f &, const hkFourTransposedPointsf &);
    void setSub(const hkFourTransposedPointsf &, const hkVector4f &);
    void setAdd(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setMulC(const hkFourTransposedPointsf &, const hkVector4f &);
    void setMul(const hkFourTransposedPointsf &, const hkSimdFloat32 &);
    void setMul(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setMin(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setMax(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void dot3(const hkFourTransposedPointsf &, hkVector4f &) const;
    void dot3(const hkVector4f &, hkVector4f &) const;
    void setAddMul(const hkFourTransposedPointsf &, const hkVector4f &, const hkVector4f &);
    void add(const hkFourTransposedPointsf &);
    void add(const hkVector4f &);
    void sub(const hkFourTransposedPointsf &);
    void sub(const hkVector4f &);
    void setAddMulT(const hkFourTransposedPointsf &, const hkFourTransposedPointsf &, const hkVector4f &);
    void setCross(const hkFourTransposedPointsf &, const hkVector4f &);
    void setCross(const hkVector4f &, const hkFourTransposedPointsf &);
    void flipSigns(const hkVector4f &);
    void setSelect(const hkVector4fComparison &, const hkFourTransposedPointsf &, const hkFourTransposedPointsf &);
    void setTransformedInverseDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void _setTransformedInverseDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void setRotatedDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    void _setRotatedDir(const hkMatrix3f &, const hkFourTransposedPointsf &);
    static void getOriginalVertices(const hkFourTransposedPointsf *, int, hkcdVertex *);

    hkVector4f m_vertices[3];   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void setTransformedInversePos(const hkTransformf &, const hkFourTransposedPointsf &);
};   // 0x30
