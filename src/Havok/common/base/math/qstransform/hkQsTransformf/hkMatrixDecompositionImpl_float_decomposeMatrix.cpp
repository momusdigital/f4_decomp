#define HK_DISABLE_MATH_CONSTRUCTORS
// src: PC_PDB_2019, hkMatrixDecompositionImpl<float>::decomposeMatrix
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

// hkMatrix3f::add, callee at the matrix addition in the shared Havok implementation.
extern void hkMatrix3f_add(hkMatrix3f* self, const hkMatrix3f& other);

template <>
void __cdecl hkMatrixDecompositionImpl<float>::decomposeMatrix (const hkMatrix4f& matrixIn, hkMatrixDecompositionImpl<float>::Decomposition& decompOut)
{

	const int maxNumIterations = 30;
	const float tolerance = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>().getReal();

	hkMatrix4f m4 = matrixIn;
	m4.resetFourthRow();

	hkTransformf t; m4.get(t);

	{
		decompOut.m_translation = t.getTranslation();
	}

	{
		hkRotationf qCur, qNext, qInvT;

		int numIterations = 0;

		qNext = t.getRotation();
		do
		{
			qCur = qNext;

			qInvT = qCur;
			qInvT.invert(tolerance);
			qInvT.transpose();

			hkMatrix3f temp;
			temp = qCur;
			hkMatrix3f_add(&temp, qInvT);
			qNext.setMul( hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), temp );

			numIterations++;
		} while((numIterations<maxNumIterations) && (!qNext.isApproximatelyEqual( qCur, tolerance )));

		decompOut.m_basis = qNext;
	}

	{
		hkVector4f c1 = decompOut.m_basis.getColumn<0>();
		c1.normalize<3>();
		hkVector4f c2 = decompOut.m_basis.getColumn<1>();
		c2.normalize<3>();
		hkVector4f c3 = decompOut.m_basis.getColumn<2>();
		c3.normalize<3>();

		hkVector4f r0; r0.setCross( c2, c3 );
		const hkSimdFloat32 determinant = c1.dot<3>(r0);
		const hkVector4fComparison detLessZero = determinant.lessZero();

		{

			c1.setFlipSign(c1, detLessZero);
		}

		decompOut.m_flips = detLessZero.anyIsSet();

		{
			hkRotationf rot;
			rot.setCols( c1, c2, c3 );
			decompOut.m_rotation.set(rot);
			decompOut.m_rotation.normalize();
		}

	}

	{
		hkTransformf TR; TR.set(decompOut.m_rotation, decompOut.m_translation);
		hkTransformf TRInv; TRInv.setInverse(TR);

		hkMatrix4f TRInv4; TRInv4.set(TRInv);
		decompOut.m_scaleAndSkew.setMul(TRInv4, m4);
	}

	const hkVector4f one = hkVector4f::getConstant<HK_QUADREAL_1>();
	hkSimdFloat32 eps; eps.setFromFloat(float(1e-3f));
	{

		decompOut.m_scaleAndSkew.getDiagonal(decompOut.m_scale);
		decompOut.m_scale.setW(one);
		decompOut.m_hasScale = ! decompOut.m_scale.allEqual<4>( one,eps );
	}

	{

		hkVector4f iscale; iscale.setReciprocal(decompOut.m_scale); iscale.setW(one);
		hkMatrix4f scaleInv; scaleInv.setDiagonal(iscale);
		decompOut.m_skew.setMul(scaleInv, decompOut.m_scaleAndSkew);

		decompOut.m_hasSkew = ! decompOut.m_skew.isApproximatelyIdentity(eps);
	}
}

