// src: PC_PDB_2019 0x141f1b230
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const hkInt64 hkVector4dComparison_maskToComparison_hkcdPlanarGeometry[8];

namespace
{
    typedef hkcdMathErrorBoundsCalculator::Vector ErrorVector;
    typedef hkcdMathErrorBoundsCalculator::Scalar ErrorScalar;

    __forceinline void computeUlp(hkSimdDouble64Parameter xIn, hkSimdDouble64& ulpOut)
    {
        const hkInt64 MB = 52;
        __declspec(align(32)) hkInt64 x;

        xIn.store<1, HK_IO_SIMD_ALIGNED>((hkDouble64*)&x);
        x = x & 0x7FF0000000000000L;
        x = x - (MB << MB);
        x = (x < 0) ? 0 : x;

        ulpOut.load<1, HK_IO_SIMD_ALIGNED>((hkDouble64*)&x);
    }

    __forceinline void computeUlp(hkVector4dParameter xIn, hkVector4d& ulpOut)
    {
        __declspec(align(32)) hkUint64 buf[4];

        hkInt64Vector4 x;
        xIn.store<4, HK_IO_NATIVE_ALIGNED>((hkDouble64*)buf);
        x.load<4, HK_IO_SIMD_ALIGNED>(buf);

        hkInt64Vector4 mMask;
        mMask.setAll(0x7FF0000000000000L);
        x.setAnd(x, mMask);

        const hkUint64 MB = 52;
        hkInt64Vector4 mBits;
        mBits.setAll(MB << MB);
        x.setSub(x, mBits);

        mBits.setZero();
        hkVector4fComparison negative = x.lessZero();
        x.setSelect(negative, mBits, x);

        x.store<4, HK_IO_SIMD_ALIGNED>(buf);
        ulpOut.load<4, HK_IO_NATIVE_ALIGNED>((hkDouble64*)buf);
    }

    __forceinline void setScalarAdd(ErrorScalar& result, const ErrorScalar& lhs, const ErrorScalar& rhs)
    {
        result.m_val.setAdd(lhs.m_val, rhs.m_val);
        computeUlp(result.m_val, result.m_err);
        result.m_err.add(lhs.m_err);
        result.m_err.add(rhs.m_err);
    }

    __forceinline void setScalarMul(ErrorScalar& result, const ErrorScalar& lhs, const ErrorScalar& rhs)
    {
        result.m_val.setMul(lhs.m_val, rhs.m_val);

        hkSimdDouble64 errorLhs;
        errorLhs.setAbs(lhs.m_val);
        errorLhs.mul(rhs.m_err);

        hkSimdDouble64 errorRhs;
        errorRhs.setAbs(rhs.m_val);
        errorRhs.mul(lhs.m_err);

        hkSimdDouble64 combinedError;
        combinedError.setMul(lhs.m_err, rhs.m_err);
        combinedError.add(errorLhs);
        combinedError.add(errorRhs);

        computeUlp(result.m_val, result.m_err);
        result.m_err.add(combinedError);
    }

    __forceinline void setVector(ErrorVector& result, hkVector4dParameter value)
    {
        result.m_val = value;
        computeUlp(result.m_val, result.m_err);
    }

    __forceinline void setVector(ErrorVector& result,
                                 const ErrorScalar& x,
                                 const ErrorScalar& y,
                                 const ErrorScalar& z,
                                 const ErrorScalar& w)
    {
        result.m_val.set(x.m_val, y.m_val, z.m_val, w.m_val);
        result.m_err.set(x.m_err, y.m_err, z.m_err, w.m_err);
    }

    __forceinline void setVectorAdd(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        result.m_val.setAdd(lhs.m_val, rhs.m_val);
        computeUlp(result.m_val, result.m_err);
        result.m_err.add(lhs.m_err);
        result.m_err.add(rhs.m_err);
    }

    __forceinline void setVectorMul(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        result.m_val.setMul(lhs.m_val, rhs.m_val);

        hkVector4d errorLhs;
        errorLhs.setAbs(lhs.m_val);
        errorLhs.mul(rhs.m_err);

        hkVector4d errorRhs;
        errorRhs.setAbs(rhs.m_val);
        errorRhs.mul(lhs.m_err);

        hkVector4d combinedError;
        combinedError.setMul(lhs.m_err, rhs.m_err);
        combinedError.add(errorLhs);
        combinedError.add(errorRhs);

        computeUlp(result.m_val, result.m_err);
        result.m_err.add(combinedError);
    }

    template <hkVectorPermutation::Permutation permutation>
    __forceinline void setVectorPermutation(ErrorVector& result, const ErrorVector& value)
    {
        result.m_val.setPermutation<permutation>(value.m_val);
        result.m_err.setPermutation<permutation>(value.m_err);
    }

    __forceinline void setVectorNeg(ErrorVector& result, const ErrorVector& value)
    {
        result.m_val.setNeg<4>(value.m_val);
        result.m_err = value.m_err;
    }

    __forceinline void setVectorSub(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        ErrorVector negated;
        setVectorNeg(negated, rhs);
        setVectorAdd(result, lhs, negated);
    }

    __forceinline void setVectorCross(ErrorVector& result, const ErrorVector& lhs, const ErrorVector& rhs)
    {
        ErrorVector lhsYzx;
        setVectorPermutation<hkVectorPermutation::YZXW>(lhsYzx, lhs);
        ErrorVector lhsZxy;
        setVectorPermutation<hkVectorPermutation::ZXYW>(lhsZxy, lhs);
        ErrorVector rhsYzx;
        setVectorPermutation<hkVectorPermutation::YZXW>(rhsYzx, rhs);
        ErrorVector rhsZxy;
        setVectorPermutation<hkVectorPermutation::ZXYW>(rhsZxy, rhs);

        ErrorVector positive;
        setVectorMul(positive, lhsYzx, rhsZxy);
        ErrorVector negative;
        setVectorMul(negative, lhsZxy, rhsYzx);
        setVectorSub(result, positive, negative);
    }

    __forceinline void dot3(const ErrorVector& lhs, const ErrorVector& rhs, ErrorScalar& result)
    {
        ErrorVector products;
        setVectorMul(products, lhs, rhs);

        ErrorScalar component;
        products.getComponent<0>(result);
        products.getComponent<1>(component);
        setScalarAdd(result, component, result);
        products.getComponent<2>(component);
        setScalarAdd(result, component, result);
    }

    __forceinline void setVectorFlipSign(ErrorVector& result,
                                         const ErrorVector& value,
                                         hkVector4dComparisonParameter mask)
    {
        result.m_val.setFlipSign(value.m_val, mask);
        result.m_err = value.m_err;
    }
}

void hkcdPlanarGeometryPredicates_computeIntersectionDeterminants(const hkVector4d& planeEqnA,
                   const hkVector4d& planeEqnB,
                   const hkVector4d& planeEqnC,
                   hkcdMathErrorBoundsCalculator::Vector& determinantsOut)
{
    typedef hkcdMathErrorBoundsCalculator::Vector Vec;
    typedef hkcdMathErrorBoundsCalculator::Scalar Num;

    Vec eqnA, eqnB, eqnC;
    setVector(eqnA, planeEqnA);
    setVector(eqnB, planeEqnB);
    setVector(eqnC, planeEqnC);

    Vec xA, xB, temp;
    {
        setVectorPermutation<hkVectorPermutation::WYZX>(xA, eqnA);
        setVectorPermutation<hkVectorPermutation::WYZX>(xB, eqnB);
        setVectorPermutation<hkVectorPermutation::WYZX>(temp, eqnC);
        setVectorCross(xB, xB, temp);
    }
    Vec yA, yB;
    {
        setVectorPermutation<hkVectorPermutation::XWZY>(yA, eqnA);
        setVectorPermutation<hkVectorPermutation::XWZY>(yB, eqnB);
        setVectorPermutation<hkVectorPermutation::XWZY>(temp, eqnC);
        setVectorCross(yB, yB, temp);
    }
    Vec zA, zB;
    {
        setVectorPermutation<hkVectorPermutation::XYWZ>(zA, eqnA);
        setVectorPermutation<hkVectorPermutation::XYWZ>(zB, eqnB);
        setVectorPermutation<hkVectorPermutation::XYWZ>(temp, eqnC);
        setVectorCross(zB, zB, temp);
    }

    setVectorCross(temp, eqnB, eqnC);

    {
        Num dx;
        dot3(xA, xB, dx);
        Num dy;
        dot3(yA, yB, dy);
        Num dz;
        dot3(zA, zB, dz);
        Num dw;
        dot3(eqnA, temp, dw);
        setVector(temp, dx, dy, dz, dw);
    }

    hkVector4dComparison maskXYZ;
    maskXYZ.set<hkVector4ComparisonMask::MASK_XYZ>();
    setVectorFlipSign(determinantsOut, temp, maskXYZ);
}
