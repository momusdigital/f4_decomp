// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14169f710  Havok/common/internal/convexhull/hkGeometryUtility.cpp:277
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x14169f710
hkBool makeEigenvectors(hkMatrix3f& mat, int max_iters)
{
    hkSimdFloat32 longest;
    longest.setZero();
    for (int i = 0; i < 3; ++i) {
        hkSimdFloat32 lengthSquared = mat.getColumn(i).lengthSquared<3>();
        if (lengthSquared > longest)
            longest = lengthSquared;
    }
    if (longest != hkSimdFloat32::convert(_mm_setzero_ps())) {
        const hkReal scale = longest.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>().getReal();
        for (int row = 0; row < 3; ++row)
            for (int col = 0; col < 3; ++col) {
                mat(row, col) = scale * mat(row, col);
            }
    }

    // Reduce the symmetric matrix to tridiagonal form.
    hkVector4f diag, off_diag;
    if (mat(0, 2) != 0.0f) {
        off_diag(2) = 0.0f;
        hkReal c = mat(0, 2), b = mat(0, 1);

        diag(0) = mat(0, 0);
        hkReal length = hkMath::sqrt(b * b + c * c);
        hkReal inverse = 1.0f / length;
        hkReal u = b * inverse;
        hkReal v = c * inverse;
        hkReal q = 2.0f * u * mat(1, 2) + v * (mat(2, 2) - mat(1, 1));
        diag(1) = mat(1, 1) + v * q;
        diag(2) = mat(2, 2) - v * q;
        off_diag(0) = length;
        off_diag(1) = mat(1, 2) - u * q;
        mat(0, 0) = 1.0f;
        mat(0, 1) = 0.0f;
        mat(0, 2) = 0.0f;
        mat(1, 0) = 0.0f;
        mat(1, 1) = u;
        mat(1, 2) = v;
        mat(2, 0) = 0.0f;
        mat(2, 1) = v;
        mat(2, 2) = -u;
    } else {
        off_diag(2) = 0.0f;
        diag(0) = mat(0, 0);
        diag(1) = mat(1, 1);
        diag(2) = mat(2, 2);
        off_diag(0) = mat(0, 1);
        off_diag(1) = mat(1, 2);
        mat.setIdentity();
    }

    // Implicit QL iteration. Accumulate the rotations in the columns of mat.
    for (int i = 0; i < 3; ++i) {
        int iter;
        for (iter = 0; iter < max_iters; ++iter) {
            int end;
            for (end = i; end <= 1; ++end)
                if (hkMath::fabs(off_diag(end)) < 1.0e-6f)
                    break;
            if (end == i)
                break;
            hkReal g = (diag(i + 1) - diag(i)) / (2.0f * off_diag(i));
            hkReal temp = hkMath::sqrt(g * g + 1.0f);
            if (g < 0.0f)
                g = diag(end) - diag(i) + off_diag(i) / (g - temp);
            else
                g = diag(end) - diag(i) + off_diag(i) / (g+temp);
            hkReal sine = 1.0f, cosine = 1.0f, shift = 0.0f;
            for (int j = end - 1; j >= i; --j) {
                hkReal x = sine * off_diag(j);
                hkReal y = cosine * off_diag(j);
                if (hkMath::fabs(x) > hkMath::fabs(g)) {
                    cosine = -g / x;
                    sine = -1.0f / hkMath::sqrt(1.0f + cosine * cosine);
                    cosine *= sine;
                    sine = -sine;
                    off_diag(j + 1) = x / sine;
                } else {
                    sine = -x / g;
                    cosine = -1.0f / hkMath::sqrt(1.0f + sine * sine);
                    sine *= cosine;
                    cosine = -cosine;
                    off_diag(j + 1) = g / cosine;
                }
                g = diag(j + 1) - shift;
                temp = (diag(j) - g) * sine + 2.0f * y * cosine;
                shift = sine * temp;
                diag(j + 1) = g + shift;
                g = cosine * temp - y;
                for (int row = 0; row < 3; ++row) {
                    temp = mat(row, j + 1);
                    mat(row, j + 1) = sine * mat(row, j) + cosine * temp;
                    mat(row, j) = cosine * mat(row, j) - sine * temp;
                }
            }
            diag(i) -= shift;
            off_diag(i) = g;
            off_diag(end) = 0.0f;
        }
        if (iter == max_iters)
            return false;
    }
    return true;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
