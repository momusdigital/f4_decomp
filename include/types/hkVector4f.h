// hkVector4f: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include <xmmintrin.h>

class hkMatrix3f;
class hkQTransformf;
class hkQsTransformf;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4fComparison;

class hkVector4f
{
public:
    void set(float, float, float, float);
    void set(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setAll(const float &);
    void setAll(const hkSimdFloat32 &);
    void setZero();
    void zeroComponent(const int);
    void add(const hkVector4f &);
    void sub(const hkVector4f &);
    void mul(const hkSimdFloat32 &);
    void mul(const hkVector4f &);
    void setAdd(const hkVector4f &, const hkSimdFloat32 &);
    void setAdd(const hkVector4f &, const hkVector4f &);
    void setSub(const hkVector4f &, const hkSimdFloat32 &);
    void setSub(const hkVector4f &, const hkVector4f &);
    void setMul(const hkSimdFloat32 &, const hkVector4f &);
    void setMul(const hkVector4f &, const hkSimdFloat32 &);
    void setMul(const hkVector4f &, const hkVector4f &);
    void setDiv(const hkVector4f &, const hkVector4f &);
    void setReciprocal(const hkVector4f &);
    void addMul(const hkSimdFloat32 &, const hkVector4f &);
    void addMul(const hkVector4f &, const hkSimdFloat32 &);
    void addMul(const hkVector4f &, const hkVector4f &);
    void setAddMul(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    void setAddMul(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void setCross(const hkVector4f &, const hkVector4f &);
    void setInterpolate(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &);
    const hkVector4fComparison less(const hkVector4f &) const;
    const hkVector4fComparison lessEqual(const hkVector4f &) const;
    const hkVector4fComparison greater(const hkVector4f &) const;
    const hkVector4fComparison equal(const hkVector4f &) const;
    const hkVector4fComparison lessZero() const;
    void setSelect(const hkVector4fComparison &, const hkVector4f &, const hkVector4f &);
    void setAbs(const hkVector4f &);
    void setMin(const hkVector4f &, const hkVector4f &);
    void setMax(const hkVector4f &, const hkVector4f &);
    void setRotatedDir(const hkQuaternionf &, const hkVector4f &);
    void setRotatedDir(const hkMatrix3f &, const hkVector4f &);
    void setRotatedInverseDir(const hkQuaternionf &, const hkVector4f &);
    void setRotatedInverseDir(const hkMatrix3f &, const hkVector4f &);
    void setTransformedPos(const hkQTransformf &, const hkVector4f &);
    void setTransformedPos(const hkQsTransformf &, const hkVector4f &);
    void setTransformedPos(const hkTransformf &, const hkVector4f &);
    void setTransformedInversePos(const hkQTransformf &, const hkVector4f &);
    void setTransformedInversePos(const hkQsTransformf &, const hkVector4f &);
    void setTransformedInversePos(const hkTransformf &, const hkVector4f &);
    void _setRotatedDir(const hkQuaternionf &, const hkVector4f &);
    void _setRotatedDir(const hkMatrix3f &, const hkVector4f &);
    void _setRotatedInverseDir(const hkQuaternionf &, const hkVector4f &);
    void _setRotatedInverseDir(const hkMatrix3f &, const hkVector4f &);
    void _setTransformedPos(const hkQTransformf &, const hkVector4f &);
    void _setTransformedPos(const hkQsTransformf &, const hkVector4f &);
    void _setTransformedPos(const hkTransformf &, const hkVector4f &);
    void _setTransformedInversePos(const hkQTransformf &, const hkVector4f &);
    void _setTransformedInversePos(const hkQsTransformf &, const hkVector4f &);
    void _setTransformedInversePos(const hkTransformf &, const hkVector4f &);
    const hkSimdFloat32 dot4xyz1(const hkVector4f &) const;
    const hkSimdFloat32 distanceToSquared(const hkVector4f &) const;
    void setXYZ_W(const hkVector4f &, const hkSimdFloat32 &);
    void setXYZ_W(const hkVector4f &, const hkVector4f &);
    void setW(const hkSimdFloat32 &);
    void setW(const hkVector4f &);
    void setXYZ(const hkSimdFloat32 &);
    void setXYZ(float);
    void setXYZ(const hkVector4f &);
    void setXYZ_0(const hkVector4f &);
    void setInt24W(int);
    int getInt24W() const;
    int getInt16W() const;
    const hkSimdFloat32 getComponent(const int) const;
    const hkSimdFloat32 getW() const;
    void setBroadcast(const hkVector4f &, int);
    void setBroadcast(const int, const hkVector4f &);
    static const hkVector4f &getZero();
    static const hkVector4f &getConstant(int);
    void mul4(const hkSimdFloat32 &);
    void mul4(const hkVector4f &);
    hkSimdFloat32 dot3(const hkVector4f &) const;
    void setMul4(const hkSimdFloat32 &, const hkVector4f &);
    void setMul4(const hkVector4f &, const hkVector4f &);
    void setZero4();
    void setNeg4(const hkVector4f &);
    hkSimdFloat32 getSimdAt(int) const;
    hkSimdFloat32 length3() const;
    hkSimdFloat32 lengthSquared3() const;
    void setSub4(const hkVector4f &, const hkVector4f &);
    unsigned int equals3(const hkVector4f &, float) const;
    hkSimdFloat32 horizontalAdd3() const;
    void load3(const double *);
    void load3(const float *);
    void load4(const double *);
    void load4(const float *);
    void store3(double *) const;
    void store3(float *) const;
    hkSimdFloat32 horizontalAdd4() const;

    __m128 m_quad;   // 0x0
};   // 0x10
