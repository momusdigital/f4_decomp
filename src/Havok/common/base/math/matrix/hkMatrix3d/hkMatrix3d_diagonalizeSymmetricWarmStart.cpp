// src: Havok 2013.2 hkMatrix3d.cpp:250-445 (HK_FORCE_INLINE helpers and diagonalizeSymmetricWarmStart; double twin of 14169cf80), Havok 2014 hkMatrix3d
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"

static __forceinline const hkSimdDouble64 _frobeniusNormSqr(const hkMatrix3d& M)
{
    return M.getColumn<0>().lengthSquared<3>() + M.getColumn<1>().lengthSquared<3>() + M.getColumn<2>().lengthSquared<3>();
}

static __forceinline const hkSimdDouble64 _offDiagNormSqr(const hkMatrix3d& M)
{
    const hkSimdDouble64 m01 = M.getElement<0,1>();
    const hkSimdDouble64 m02 = M.getElement<0,2>();
    const hkSimdDouble64 m12 = M.getElement<1,2>();
    return hkSimdDouble64::getConstant<HK_QUADREAL_2>()*(m01*m01 + m02*m02 + m12*m12);
}

static __forceinline void _constructSchurMatrix(const hkMatrix3d& M, int p, int q, hkDouble64& c, hkDouble64& s)
{
    hkDouble64 Mpq = M(p,q);
    if ( Mpq != hkDouble64(0) )
    {
        hkDouble64 tau = ( M(q,q) - M(p,p) ) / (hkDouble64(2) * Mpq);
        hkDouble64 t = hkMath::sqrt(hkDouble64(1) + tau*tau);
        if (tau>=hkDouble64(0))  t = hkDouble64(1) / (tau + t);
        else                     t = hkDouble64(1) / (tau - t);
        c = hkMath::sqrtInverse(hkDouble64(1) + t*t);
        s = t * c;
    }
    else
    {
        c = hkDouble64(1);
        s = hkDouble64(0);
    }
}

static __forceinline hkDouble64 _findLargestOffDiagEntry(const hkMatrix3d& M, int& p, int& q)
{
    p = 0; q = 1;
    hkDouble64 maxent = hkMath::fabs(M(0,1));
    hkDouble64 mag02  = hkMath::fabs(M(0,2));
    hkDouble64 mag12  = hkMath::fabs(M(1,2));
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
static __forceinline void _constructJacobiRotation(hkMatrix3d& J, int p, int q, hkDouble64 c, hkDouble64 s)
{
    J.setIdentity();
    J(p, p) = c;
    if ( !transpose)
    {
        J(p, q) = s;
        J(q, p) = -s;
    }
    else
    {
        J(p, q) = -s;
        J(q, p) = s;
    }

    J(q, q) = c;
}

hkResult hkMatrix3d::diagonalizeSymmetricWarmStart(hkMatrix3d& eigenVec, hkVector4d& eigenVal, int maxIter, hkDouble64 epsilon) const
{
    hkMatrix3d m;
    {
        hkMatrix3d tempM(*this);
        hkMatrix3d eigenVecTrans(eigenVec);
        eigenVecTrans.transpose();

        m.setMul(eigenVecTrans, tempM);
        m.mul(eigenVec);
    }

    hkSimdDouble64 eps; eps.setFromFloat(epsilon);
    const hkSimdDouble64 epsSqr = eps*eps * _frobeniusNormSqr(*this);
    int nIter = 0;
    hkSimdDouble64 normSqr; normSqr.setZero();

    for (;;)
    {
        normSqr = _offDiagNormSqr(m);
        if ( normSqr<epsSqr || nIter>=maxIter ) break;

        int p = 0, q = 0;
        _findLargestOffDiagEntry(m, p, q);

        hkDouble64 c, s;
        _constructSchurMatrix(m, p, q, c, s);

        hkMatrix3d jacobi;
        _constructJacobiRotation<false>(jacobi, p, q, c, s);

        hkMatrix3d jacobiTrans(jacobi); jacobiTrans.transpose();
        m.mul(jacobi);
        m.setMul(jacobiTrans, m);

        eigenVec.mul(jacobi);

        nIter++;
    }

    hkVector4d& col0 = eigenVec.getColumn<0>();
    hkVector4d& col1 = eigenVec.getColumn<1>();
    hkVector4d& col2 = eigenVec.getColumn<2>();

    col0.normalize<3>();
    col1.normalize<3>();
    col2.normalize<3>();

    eigenVal.set(m.getElement<0,0>(), m.getElement<1,1>(), m.getElement<2,2>(), m.getElement<2,2>());

    if (normSqr>epsSqr)
    {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
