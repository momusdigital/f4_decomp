// src: Havok 2013.2 Source/Common/Base/Math/Matrix/hkMatrix3f.cpp:388 (diagonalizeSymmetricWarmStart and its static helpers)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS   // the unit was built with HK_DISABLE_MATH_CONSTRUCTORS: no user copy constructors
#include "hkPlanarPrelude.h"

struct SchurMatrix
{
    hkFloat32 c, s;
    int p, q;
};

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

hkResult hkMatrix3f::diagonalizeSymmetricWarmStart(hkMatrix3f& eigenVec, hkVector4f& eigenVal, int maxIter, hkFloat32 epsilon) const
{
	//Warm start, m = eigenVecTrans*m*eigenVec
	hkMatrix3f m;
	{
		hkMatrix3f tempM(*this);
		hkMatrix3f eigenVecTrans(eigenVec);
		eigenVecTrans.transpose();

		m.setMul(eigenVecTrans, tempM);
		m.mul(eigenVec);
	}

	hkSimdFloat32 eps; eps.setFromFloat(epsilon);
	const hkSimdFloat32 epsSqr = eps*eps * _frobeniusNormSqr(*this);
	int nIter = 0;
	hkSimdFloat32 normSqr; normSqr.setZero();

	for (;;)
	{
		normSqr = _offDiagNormSqr(m);
		if ( normSqr<epsSqr || nIter>=maxIter ) break;

		int p = 0, q = 0;
		_findLargestOffDiagEntry(m, p, q);

		SchurMatrix schur;
		_constructSchurMatrix(m, p, q, schur);

		hkMatrix3f jacobi;
		_constructJacobiRotation<false>(jacobi, schur);

		// m <- jacobiTrans*m*jacobi
		hkMatrix3f jacobiTrans(jacobi); jacobiTrans.transpose();
		m.mul(jacobi);
		m.setMul(jacobiTrans,m);

		// eigenVec <- eigenVec*jacobi
		eigenVec.mul(jacobi);

		nIter++;
	}

	hkVector4f& col0 = eigenVec.getColumn(0);
	hkVector4f& col1 = eigenVec.getColumn(1);
	hkVector4f& col2 = eigenVec.getColumn(2);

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
