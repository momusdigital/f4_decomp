#define g_vectordConstants g_vectordConstants_2
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#include "hkPlanarPrelude.h"

#undef g_vectordConstants
#undef hkSse_doubleOne

namespace ns_hkMatrix3d_diagonalizeSymmetric {
static __forceinline void computeSchurRotation(const hkMatrix3d& matrix, int row, int column, double& cosine, double& sine)
{
    const double offDiagonal = matrix(row, column);
    if (offDiagonal != 0.0)
    {
        const double* rightDiagonal = &matrix(column, column);
        const double* leftDiagonal = &matrix(row, row);
        const double tau = (*rightDiagonal - *leftDiagonal) / (2.0 * offDiagonal);
        const double root = hkMath::sqrt(tau * tau + 1.0);
        double tangent = 1.0;
        if (tau >= 0.0)
            tangent /= root + tau;
        else
            tangent /= tau - root;
        cosine = hkMath::sqrtInverse(tangent * tangent + 1.0);
        sine = tangent * cosine;
        return;
    }
    cosine = 1.0;
    sine = 0.0;
}

}

// src: PC_PDB_2019 0x141ab2180
hkResult hkMatrix3d::diagonalizeSymmetric(
    hkRotationd& eigenvectors, hkVector4d& eigenvalues, int maxIterations, double epsilon) const
{
    hkMatrix3d matrix(*this);
    eigenvectors.setIdentity();
    const hkSimdDouble64 tolerance = hkSimdDouble64::fromFloat(epsilon);
    const hkSimdDouble64 threshold = (getColumn<1>().lengthSquared<3>() +
        getColumn<0>().lengthSquared<3>() + getColumn<2>().lengthSquared<3>()) *
        (tolerance * tolerance);
    hkSimdDouble64 xySimd = matrix.getElement<0, 1>();
    hkSimdDouble64 xzSimd = matrix.getElement<0, 2>();
    hkSimdDouble64 yzSimd = matrix.getElement<1, 2>();
    hkSimdDouble64 residual = (xzSimd * xzSimd + xySimd * xySimd + yzSimd * yzSimd) * hkSimdDouble64::getConstant<HK_QUADREAL_2>();
    int iteration = 0;
    while (residual.isGreater(threshold))
    {
        if (iteration >= maxIterations)
            break;
        int row = 0;
        int column = 1;
        const double xy = matrix(0, 1);
        const double xz = matrix(0, 2);
        const double yz = matrix(1, 2);
        double maxPivot = hkMath::fabs(xy);
        const double upper = hkMath::fabs(xz);
        const double pivot = hkMath::fabs(yz);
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
        double cosine;
        double sine;
        ns_hkMatrix3d_diagonalizeSymmetric::computeSchurRotation(matrix, row, column, cosine, sine);

        hkMatrix3d rotation;
        rotation.setIdentity();
        rotation(row, row) = cosine;
        rotation(row, column) = sine;
        rotation(column, row) = -sine;
        rotation(column, column) = cosine;
        hkMatrix3d inverse;
        inverse.setIdentity();
        inverse(row, row) = cosine;
        inverse(row, column) = -sine;
        inverse(column, row) = sine;
        inverse(column, column) = cosine;

        matrix.mul(rotation);
        matrix.setMul(inverse, matrix);
        eigenvectors.mul(rotation);
        ++iteration;
        xySimd = matrix.getElement<0, 1>();
        xzSimd = matrix.getElement<0, 2>();
        yzSimd = matrix.getElement<1, 2>();
        residual = (xzSimd * xzSimd + xySimd * xySimd + yzSimd * yzSimd) * hkSimdDouble64::getConstant<HK_QUADREAL_2>();
    }

    eigenvalues.set(matrix.getElement<0, 0>(), matrix.getElement<1, 1>(),
        matrix.getElement<2, 2>(), matrix.getElement<2, 2>());
    if (residual.isGreater(threshold))
        return HK_FAILURE;
    return HK_SUCCESS;
}

