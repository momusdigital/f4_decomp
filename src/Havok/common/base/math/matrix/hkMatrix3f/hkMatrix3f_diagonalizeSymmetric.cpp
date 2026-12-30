// src: rebuilt from the listing, the PDB line map and layouts; hkMatrix3f.cpp body is not in the Havok 2014 SDK tree
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"

struct SchurMatrix
{
    hkFloat32 c, s;
    int p, q;
};

static inline void _constructSchurMatrixUnchecked(const hkMatrix3f& M, int p, int q, SchurMatrix& S)
{
    S.p = p;
    S.q = q;
    hkFloat32 Mpq = M(p,q);
    hkFloat32 tau = ( M(q,q) - M(p,p) ) / (hkFloat32(2) * Mpq);
    hkFloat32 t = hkMath::sqrt(hkFloat32(1) + tau*tau);
    if (tau>=hkFloat32(0))  t = hkFloat32(1) / (tau + t);
    else                    t = hkFloat32(1) / (tau - t);
    S.c = hkMath::sqrtInverse(hkFloat32(1) + t*t);
    S.s = t * S.c;
}

static inline const hkSimdFloat32 _frobeniusNormSqr(const hkMatrix3f& M)
{
    return M.getColumn<0>().lengthSquared<3>() + M.getColumn<1>().lengthSquared<3>() + M.getColumn<2>().lengthSquared<3>();
}

static inline const hkSimdFloat32 _offDiagNormSqr(const hkMatrix3f& M)
{
    const hkSimdFloat32 m01 = M.getElement<0,1>();
    const hkSimdFloat32 m02 = M.getElement<0,2>();
    const hkSimdFloat32 m12 = M.getElement<1,2>();
    return hkSimdFloat32::getConstant<HK_QUADREAL_2>()*(m01*m01 + m02*m02 + m12*m12);
}

static inline void _constructSchurMatrix(const hkMatrix3f& M, int p, int q, SchurMatrix& S)
{
    S.p = p;
    S.q = q;
    hkFloat32 Mpq = M(p,q);
    if ( Mpq != hkFloat32(0) )
    {
        hkFloat32 tau = ( M(q,q) - M(p,p) ) / (hkFloat32(2) * Mpq);
        hkFloat32 t = hkMath::sqrt(hkFloat32(1) + tau*tau);
        if (tau>=hkFloat32(0))  t = hkFloat32(1) / (tau + t);
        else                    t = hkFloat32(1) / (tau - t);
        S.c = hkMath::sqrtInverse(hkFloat32(1) + t*t);
        S.s = t * S.c;
    }
    else
    {
        S.c = hkFloat32(1);
        S.s = hkFloat32(0);
    }
}
static inline hkFloat32 _findLargestOffDiagEntry(const hkMatrix3f& M, int& p, int& q)
{
    p = 0; q = 1;
    hkFloat32 maxent = hkMath::fabs(M(0,1));
    hkFloat32 mag02  = hkMath::fabs(M(0,2));
    hkFloat32 mag12  = hkMath::fabs(M(1,2));
    if ( mag02 > maxent )
    {
        p = 0; q = 2; maxent = mag02;
    }
    if ( mag12 > maxent )
    {
        p = 1; q = 2;
        return mag12;
    }
    return maxent;
}

template<bool transpose>
static inline void _constructJacobiRotation(hkMatrix3f& J, const SchurMatrix& S)
{
    J.setIdentity();
    J(S.p, S.p) = S.c;
    if ( !transpose)
    {
        J(S.p, S.q) = S.s;
        J(S.q, S.p) = -S.s;
    }
    else
    {
        J(S.p, S.q) = -S.s;
        J(S.q, S.p) = S.s;
    }

    J(S.q, S.q) = S.c;
}

hkResult hkMatrix3f::diagonalizeSymmetric(hkRotationf& eigenVec, hkVector4f& eigenVal, int maxIter, hkFloat32 epsilon) const
{
    hkMatrix3f M(*this);
    eigenVec.setIdentity();

    hkSimdFloat32 eps; eps.setFromFloat(epsilon);
    const hkSimdFloat32 epsSq2 = eps*eps; const hkSimdFloat32 epsSqr = epsSq2 * _frobeniusNormSqr(*this);
    int nIter = 0;
    hkSimdFloat32 normSqr; normSqr.setZero();

    for (;;)
    {
        normSqr = _offDiagNormSqr(M);
        if ( normSqr<=epsSqr || nIter>=maxIter ) break;

        int p = 0, q = 0;
        _findLargestOffDiagEntry(M, p, q);

        SchurMatrix S;
        _constructSchurMatrix(M, p, q, S);

        hkMatrix3f J;  _constructJacobiRotation<false>(J, S);
        hkMatrix3f Jt; _constructJacobiRotation<true>(Jt, S);

        M.mul(J);
        M.setMul(Jt,M);

        eigenVec.mul(J);

        nIter++;
    }

    eigenVal.set(M.getElement<0,0>(), M.getElement<1,1>(), M.getElement<2,2>(), M.getElement<2,2>());

    if (normSqr>epsSqr)
    {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}


