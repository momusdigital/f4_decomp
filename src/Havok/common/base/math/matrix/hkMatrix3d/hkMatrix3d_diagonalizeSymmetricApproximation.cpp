#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141ab2f10
void hkMatrix3d::diagonalizeSymmetricApproximation(
    hkRotationd& eigenVec, hkVector4d& eigenVal, int maxIter) const
{
    // Q14: genuine SDK aligned whole-matrix copy; shared matrix alignment is sufficient.
    hkMatrix3d M;
    hkString::memCpy16(&M, this, sizeof(M) / 16);
    eigenVec.setIdentity();
    const hkDouble64 epsilon = 2.2204460492503131e-016;
    const hkDouble64 threshold = (getColumn<1>().lengthSquared<3>() +
        getColumn<0>().lengthSquared<3>() + getColumn<2>().lengthSquared<3>()).getReal() *
        (epsilon * epsilon);

    for (int iteration = 0; iteration < maxIter; ++iteration)
    {
        int row = 0;
        int column = 1;
        const hkDouble64 xy = M(0, 1);
        const hkDouble64 xz = M(0, 2);
        const hkDouble64 yz = M(1, 2);
        hkDouble64 maxPivot = hkMath::fabs(xy);
        const hkDouble64 upper = hkMath::fabs(xz);
        hkDouble64 pivot = hkMath::fabs(yz);
        if (upper > maxPivot)
        {
            column = 2;
            maxPivot = upper;
        }
        if (pivot > maxPivot)
        {
            row = 1;
            column = 2;
        }
        else
            pivot = maxPivot;
        if (!(pivot * pivot >= threshold))
            break;

        const hkDouble64 offDiagonal = M(row, column);
        const hkDouble64* rightDiagonal = &M(column, column);
        const hkDouble64* leftDiagonal = &M(row, row);
        const hkDouble64 tau = (*rightDiagonal - *leftDiagonal) / (2.0 * offDiagonal);
        const hkDouble64 root = hkMath::sqrt(tau * tau + 1.0);
        hkDouble64 tangent = 1.0;
        if (tau >= 0.0)
            tangent /= root + tau;
        else
            tangent /= tau - root;
        const hkDouble64 cosine = hkMath::sqrtInverse(tangent * tangent + 1.0);
        const hkDouble64 sine = cosine * tangent;

        hkMatrix3d J;
        J.setIdentity();
        J(row, row) = cosine;
        J(row, column) = sine;
        J(column, row) = -sine;
        J(column, column) = cosine;
        hkMatrix3d Jt;
        Jt.setIdentity();
        Jt(row, row) = cosine;
        Jt(row, column) = -sine;
        Jt(column, row) = sine;
        Jt(column, column) = cosine;

        M.mul(J);
        M.setMul(Jt, M);
        eigenVec.mul(J);
    }

    eigenVal.set(M.getElement<0, 0>(), M.getElement<1, 1>(),
                 M.getElement<2, 2>(), M.getElement<2, 2>());
}
