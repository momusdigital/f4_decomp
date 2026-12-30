// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConstraintAtomSolver
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkpSolverElemTemp.h"

// @f4 0x1417a50e0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:834
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpAtomSolverFunctions_solveDeformableAngConstraint {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConstraintAtomSolver


class hkpDeformableAngSchema
{
public:
	inline const hkSimdFloat32 getErp() const { return m_yieldStrengthOffDiag.getComponent<3>(); }

	hkVector4f m_yieldStrengthDiag;
	hkVector4f m_yieldStrengthOffDiag;
	hkVector4f m_ultimateStrengthDiag;
	hkVector4f m_ultimateStrengthOffDiag;
	hkQuaternionf m_coreFromPivotA;
	hkQuaternionf m_coreFromPivotB;
	hkQuaternionf m_pivotFromOffsetA;
	hkQuaternionf m_pivotFromOffsetB;
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVelocity;
		hkVector4f m_angularVelocity;
		hkVector4f m_invMasses;
	};
}

extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0[4];
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1[4];

static inline void convertQuaternionToRotation(hkQuaternionfParameter qi, hkRotationf& rotationOut)
{
	const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
	const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
	hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1,0,0,1));
	hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2,2,1,1));
	tmp2 = _mm_mul_ps(tmp2, tmp3);
	hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3,3,3,2));
	hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0,1,2,2));
	tmp4 = _mm_mul_ps(tmp4, tmp5);
	hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
	hkQuadFloat32 tmp6 = g_vectorfConstants_29_m128_f32_0.m_quad;
	tmp6 = _mm_sub_ss(tmp6, tmp1);
	tmp6 = _mm_sub_ss(tmp6, tmp2);
	tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
	tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1);
	tmp4 = _mm_add_ss(tmp4, g_vectorfConstants_29_m128_f32_0.m_quad);
	tmp3 = _mm_sub_ps(tmp4, tmp2);
	rotationOut.setColumn<0>((const hkVector4f&)tmp3);
	tmp2 = _mm_move_ss(tmp2, tmp1);
	tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
	tmp4 = _mm_sub_ps(tmp4, tmp2);
	tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2,3,0,1));
	rotationOut.setColumn<1>((const hkVector4f&)tmp4);
	tmp3 = _mm_movehl_ps(tmp3, tmp4);
	tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2,0,3,1));
	rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

inline void _multiply(hkVector4fParameter diag, hkVector4fParameter offDiag, hkVector4fParameter v, hkVector4f& vOut)
{
	hkVector4f vYzx;
	vYzx.setPermutation<hkVectorPermutation::YZXW>(v);
	hkVector4f offV;
	offV.setMul(offDiag, v);
	offV.setPermutation<hkVectorPermutation::ZXYW>(offV);
	vOut.setMul(vYzx, offDiag);
	vOut.addMul(diag, v);
	vOut.add(offV);
}

inline void computeMaxImpulse(const hkpDeformableAngSchema& schema, hkVector4fParameter dir, hkSimdFloat32Parameter sinHalfSq, hkVector4f& vMaxImpulseOut)
{
	const hkVector4f ultimateStrengthDiag = schema.m_ultimateStrengthDiag;
	const hkVector4f ultimateStrengthOffDiag = schema.m_ultimateStrengthOffDiag;
	const hkSimdFloat32 cosAngle = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - (sinHalfSq + sinHalfSq);
	const hkSimdFloat32 yieldCos = ultimateStrengthDiag.getComponent<3>();
	const hkSimdFloat32 ultimateCos = ultimateStrengthOffDiag.getComponent<3>();

	hkSimdFloat32 ultimateSinHalfSq;
	ultimateSinHalfSq.setMul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>() - ultimateCos);
	const hkVector4f yieldStrengthDiag = schema.m_yieldStrengthDiag;
	hkVector4f yieldImpulse;
	{
		hkVector4f vYzx;
		vYzx.setPermutation<hkVectorPermutation::YZXW>(dir);
		hkVector4f offV;
		offV.setMul(schema.m_yieldStrengthOffDiag, dir);
		offV.setPermutation<hkVectorPermutation::ZXYW>(offV);
		yieldImpulse.setMul(vYzx, schema.m_yieldStrengthOffDiag);
		yieldImpulse.addMul(yieldStrengthDiag, dir);
		yieldImpulse.add(offV);
	}
	yieldImpulse.setAbs(yieldImpulse);
	hkVector4f ultimateImpulse;
	_multiply(ultimateStrengthDiag, ultimateStrengthOffDiag, dir, ultimateImpulse);
	ultimateImpulse.setAbs(ultimateImpulse);
	const hkSimdFloat32& numerator = sinHalfSq;
	hkSimdFloat32 t;
	t.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(numerator, ultimateSinHalfSq);
	t = t - yieldStrengthDiag.getComponent<3>();
	ultimateImpulse.sub(yieldImpulse);
	t.setMax(t, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	t.zeroIfFalse(cosAngle.less(yieldCos));
	vMaxImpulseOut.setAddMul(yieldImpulse, ultimateImpulse, t);
}

inline void _computeTransposeMul(const hkMatrix3f& a, const hkMatrix3f& b, hkMatrix3f& out)
{
	hkVector4f c0, c1, c2;
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b.getColumn<0>(), a.getColumn<0>(), a.getColumn<1>(), a.getColumn<2>(), c0);
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b.getColumn<1>(), a.getColumn<0>(), a.getColumn<1>(), a.getColumn<2>(), c1);
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b.getColumn<2>(), a.getColumn<0>(), a.getColumn<1>(), a.getColumn<2>(), c2);
	out.setCols(c0, c1, c2);
}

inline void _computeInverseBasisTransform(const hkMatrix3f& UT, hkVector4fParameter invMass, hkSymmetricMatrix3f& K)
{
	hkVector4f c0;
	c0.setMul(UT.getColumn<0>(), invMass);
	hkVector4f c1;
	c1.setMul(UT.getColumn<1>(), invMass);
	hkVector4f c2;
	c2.setMul(UT.getColumn<2>(), invMass);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(UT.getColumn<0>(), c0, UT.getColumn<1>(), c1, UT.getColumn<2>(), c2, K.m_diag);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(UT.getColumn<1>(), c0, UT.getColumn<2>(), c1, UT.getColumn<0>(), c2, K.m_offDiag);
}

inline void _solve(const hkSymmetricMatrix3f& K, hkVector4fParameter b, hkVector4f& x)
{
	hkVector4f absDiag;
	absDiag.setAbs(K.m_diag);
	hkVector4f absOffDiag;
	absOffDiag.setAbs(K.m_offDiag);
	hkVector4f maxAbs;
	maxAbs.setMax(absDiag, absOffDiag);
	hkSimdFloat32 invScale;
	invScale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(maxAbs.horizontalMax<3>());

	hkVector4f d;
	d.setMul(K.m_diag, invScale);
	hkVector4f o;
	o.setMul(K.m_offDiag, invScale);

	// Form the adjugate of the scaled symmetric matrix.
	hkSymmetricMatrix3f adjugate;
	hkVector4f dYzx;
	dYzx.setPermutation<hkVectorPermutation::YZXW>(d);
	hkVector4f dZxy;
	dZxy.setPermutation<hkVectorPermutation::ZXYW>(d);
	adjugate.m_diag.setMul(dYzx, dZxy);
	hkVector4f dProd;
	dProd.setMul(adjugate.m_diag, d);
	hkVector4f dzo;
	dzo.setMul(dZxy, o);

	hkVector4f oYzx;
	oYzx.setPermutation<hkVectorPermutation::YZXW>(o);
	hkVector4f oZxy;
	oZxy.setPermutation<hkVectorPermutation::ZXYW>(o);
	hkVector4f oSq;
	oSq.setMul(oYzx, oYzx);
	adjugate.m_offDiag.setMul(oZxy, oYzx);
	adjugate.m_diag.sub(oSq);
	hkVector4f oProd;
	oProd.setMul(adjugate.m_offDiag, o);
	adjugate.m_offDiag.sub(dzo);
	oSq.mul(d);
	oProd.add(oProd);
	dProd.add(oProd);

	hkSimdFloat32 det = dProd.getComponent<0>() - oSq.horizontalAdd<3>();
	hkSimdFloat32 absDet;
	absDet.setAbs(det);
	hkSimdFloat32 invDet;
	invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
	invDet.zeroIfFalse(absDet.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
	invDet.mul(invScale);

	hkSymmetricMatrix3f inv;
	inv.setMul(invDet, adjugate);
	_multiply(inv.m_diag, inv.m_offDiag, b, x);
}

inline void applyLocalAngularImpulse(hknpVelocityAccumulator* acc, hkVector4fParameter impulse)
{
	acc->m_angularVelocity.addMul(impulse, acc->m_invMasses);
}

static inline void composePivotA(hkQuaternionfParameter rotation, hkQuaternionfParameter q1, hkQuaternionf& out)
{
	const hkQuaternionf q0 = rotation;
	const hkVector4f& q0i = q0.getImag();
	const hkVector4f& q1i = q1.getImag();
	const hkSimdFloat32 q0r = rotation.getRealPart();
	hkVector4f vec;
	vec.setCross(q0i, q1i);
	const hkSimdFloat32 q1r = q1.getRealPart();
	vec.addMul(q0r, q1i);
	vec.addMul(q1r, q0i);
	const hkSimdFloat32 w = (q0r * q1r) - q0i.dot<3>(q1i);
	out.m_vec.setXYZ_W(vec, w);
}

static inline void composePivotB(hkQuaternionfParameter rotation, hkQuaternionfParameter q1, hkQuaternionf& out)
{
	const hkQuaternionf q0 = rotation;
	const hkQuaternionf q0c = q0;
	const hkVector4f& q0i = q0c.getImag();
	const hkVector4f& q1i = q1.getImag();
	const hkSimdFloat32 q0r = hkSimdFloat32::convert(_mm_shuffle_ps(rotation.m_vec.m_quad, rotation.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3)));
	const hkSimdFloat32 q1r = q1.getRealPart();
	hkVector4f vec;
	vec.setCross(q0i, q1i);
	hkVector4f lhsTerm = q1i;
	lhsTerm.mul(q0r);
	vec.add(lhsTerm);
	vec.addMul(q1.getRealPart(), q0i);
	const hkSimdFloat32 w = (q0r * q1r) - q0i.dot<3>(q1i);
	out.m_vec.setXYZ_W(vec, w);
}

namespace hknpAtomSolverFunctions
{
	template <typename VelocityAccumulator>
	void solveDeformableAngConstraint(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB, const hkpDeformableAngSchema& schema,
		VelocityAccumulator* __restrict mA, VelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a50e0
	template <>
	void solveDeformableAngConstraint<hknpVelocityAccumulator>(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB, const hkpDeformableAngSchema& schema,
		hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkQuaternionf pA;
		composePivotA(coreToWorldA.m_rotation, schema.m_coreFromPivotA, pA);
		hkQuaternionf pB;
		composePivotB(coreToWorldB.m_rotation, schema.m_coreFromPivotB, pB);
		hkQuaternionf pAB;
		pAB.setInverseMul(pA, pB);

		hkVector4f vMaxAngImpulse;
		{
			const hkSimdFloat32 sinHalfSq = pAB.m_vec.lengthSquared<3>();
			const hkSimdFloat32 invSinHalf = sinHalfSq.sqrtInverse();
			hkVector4f dir;
			dir.setMul(invSinHalf, pAB.m_vec);
			dir.setSelect(sinHalfSq.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()), dir, g_vectorfConstants_29_m128_f32_0);
			computeMaxImpulse(schema, dir, sinHalfSq, vMaxAngImpulse);
		}

		// Apply the offset from B before transforming into the offset frame of A.
		hkQuaternionf tA = pAB;
		{
			hkVector4f& lhs = tA.m_vec;
			const hkVector4f rhs = schema.m_pivotFromOffsetB.m_vec;
			hkVector4f vec;
			vec.setCross(lhs, rhs);
			const hkSimdFloat32 a = tA.getRealPart();
			const hkSimdFloat32 b = schema.m_pivotFromOffsetB.getRealPart();
			hkVector4f scaled;
			scaled.setMul(b, lhs);
			hkVector4f axis;
			axis.setMul(a, rhs);
			lhs.m_quad = _mm_mul_ps(lhs.m_quad, rhs.m_quad);
			vec.add(axis);
			vec.add(scaled);
			const hkSimdFloat32 product = a * b;
			const hkSimdFloat32 w = product - lhs.horizontalAdd<3>();
			tA.m_vec.setXYZ_W(vec, w);
		}
		hkQuaternionf qErr = tA;
		qErr.setInverseMul(schema.m_pivotFromOffsetA, qErr);

		hkVector4f vBias;
		vBias.setMul(-schema.getErp(), qErr.m_vec);

		hkMatrix4f P;
		hkQuaternionUtilImpl<hkFloat32>::_computePreMultiplyOperator(qErr, P);
		hkMatrix3f P3;
		P3.setCols(P.getColumn<0>(), P.getColumn<1>(), P.getColumn<2>());

		hkMatrix3f UBT;
		{
			hkQuaternionf coreFromOffsetB;
			coreFromOffsetB.setMul(schema.m_coreFromPivotB, schema.m_pivotFromOffsetB);
			hkQuaternionf offsetFromCoreB;
			offsetFromCoreB.setInverse(coreFromOffsetB);
			hkRotationf lB;
			convertQuaternionToRotation(offsetFromCoreB, lB);
			_computeTransposeMul(lB, P3, UBT);
			UBT._mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		}

		hkMatrix3f UAT;
		{
			hkMatrix3f PT;
			PT._setTranspose(P3);
			hkQuaternionf coreFromOffsetA;
			coreFromOffsetA.setMul(schema.m_coreFromPivotA, schema.m_pivotFromOffsetA);
			hkQuaternionf offsetFromCoreA;
			offsetFromCoreA.setInverse(coreFromOffsetA);
			hkRotationf lA;
			convertQuaternionToRotation(offsetFromCoreA, lA);
			_computeTransposeMul(lA, PT, UAT);
			UAT._mul(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		}

		hkSymmetricMatrix3f K;
		{
			hkSymmetricMatrix3f KA;
			_computeInverseBasisTransform(UAT, mA->m_invMasses, KA);
			hkSymmetricMatrix3f KB;
			_computeInverseBasisTransform(UBT, mB->m_invMasses, KB);
			K.setAdd(KA, KB);
		}

		hkVector4f impulse;
		{
			_solve(K, vBias, impulse);
			hkVector4f recipDiag;
			recipDiag.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(K.m_diag);
			hkVector4f vMinAngImpulse;
			vMinAngImpulse.setNeg<3>(vMaxAngImpulse);

			// Refine the impulse with four clamped Jacobi iterations.
			for (int i = 3; i >= 0; i--)
			{
				hkVector4f offX;
				offX.setMul(K.m_offDiag, impulse);
				impulse.setPermutation<hkVectorPermutation::YZXW>(impulse);
				impulse.mul(K.m_offDiag);
				offX.setPermutation<hkVectorPermutation::ZXYW>(offX);
				offX.add(impulse);
				impulse.setSub(vBias, offX);
				impulse.mul(recipDiag);
				impulse.setMin(impulse, vMaxAngImpulse);
				impulse.setMax(impulse, vMinAngImpulse);
			}
		}

		hkVector4f vAngImpulseA;
		vAngImpulseA._setRotatedDir(UAT, impulse);
		hkVector4f vAngImpulseB;
		vAngImpulseB._setRotatedDir(UBT, impulse);
		hkVector4f impApplied;
		impApplied.load<3>(&temps->m_impulseApplied);
		impApplied.add(impulse);
		impApplied.store<3>(&temps->m_impulseApplied);

		applyLocalAngularImpulse(mA, vAngImpulseA);
		applyLocalAngularImpulse(mB, vAngImpulseB);
	}
}
}   // namespace ns_hknpAtomSolverFunctions_solveDeformableAngConstraint
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417a6a60  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:642
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpAtomSolverFunctions_solveQuatAngular3D_hknpVelocityAccumulator {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpConstraintAtomSolver


namespace {
class hknpVelocityAccumulator {
  public:
    hkVector4f m_linearVel, m_angularVel, m_invMasses;

    __forceinline void applyLocalAngularImpulse(const hkVector4f &impulse) {
        m_angularVel.addMul(m_invMasses, impulse);
    }
};

} // namespace

namespace hknpAtomSolverFunctions {
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0[4];
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1[4];

// Expand the quaternion with the two shared column sign masks.
static __forceinline void convertQuaternionToRotation(const hkQuaternionf &q, hkRotationf &rotation) {
    const hkQuadFloat32 v = q.m_vec.m_quad;
    const hkQuadFloat32 twice = _mm_add_ps(v, v);
    hkQuadFloat32 products = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 0, 1)),
                                        _mm_shuffle_ps(twice, twice, _MM_SHUFFLE(2, 2, 1, 1)));
    hkQuadFloat32 spin = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 2)),
                                    _mm_shuffle_ps(twice, twice, _MM_SHUFFLE(0, 1, 2, 2)));
    const hkQuadFloat32 xx = _mm_mul_ss(v, twice);
    const hkQuadFloat32 zz = _mm_sub_ss(_mm_sub_ss(g_vectorfConstants[HK_QUADREAL_1000], xx), products);
    products = _mm_xor_ps(products, *reinterpret_cast<const hkQuadFloat32 *>(hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0));
    spin = _mm_add_ss(_mm_xor_ps(spin, *reinterpret_cast<const hkQuadFloat32 *>(hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1)),
                      g_vectorfConstants[HK_QUADREAL_1000]);
    const hkQuadFloat32 x = _mm_sub_ps(spin, products);
    const hkQuadFloat32 cross =
        _mm_sub_ps(_mm_xor_ps(spin, *reinterpret_cast<const hkQuadFloat32 *>(hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0)),
                   _mm_move_ss(products, xx));
    const hkQuadFloat32 y = _mm_shuffle_ps(cross, cross, _MM_SHUFFLE(2, 3, 0, 1));
    rotation.getColumn<0>().m_quad = x;
    rotation.getColumn<1>().m_quad = y;
    rotation.getColumn<2>().m_quad = _mm_shuffle_ps(_mm_movehl_ps(x, y), zz, _MM_SHUFFLE(2, 0, 3, 1));
}

static __forceinline void _computeTransposeMul(const hkMatrix3f &rotation, const hkMatrix3f &axes,
                                               hkMatrix3f &out) {
    const hkVector4f &x = rotation.getColumn<0>();
    const hkVector4f &y = rotation.getColumn<1>();
    const hkVector4f &z = rotation.getColumn<2>();
    hkVector4f u, v, w;
    hkVector4Util::dot3_3vs3(x, axes.getColumn<0>(), y, axes.getColumn<0>(), z, axes.getColumn<0>(), u);
    hkVector4Util::dot3_3vs3(x, axes.getColumn<1>(), y, axes.getColumn<1>(), z, axes.getColumn<1>(), v);
    hkVector4Util::dot3_3vs3(x, axes.getColumn<2>(), y, axes.getColumn<2>(), z, axes.getColumn<2>(), w);
    out.setCols(u, v, w);
}

static __forceinline void angularEntry(const hkVector4f &a, const hkVector4f &aOther,
                                       const hkVector4f &b, const hkVector4f &bOther,
                                       const hkVector4f &invIA, const hkVector4f &invIB,
                                       hkVector4f &entry) {
    hkVector4f left, right;
    left.setMul(a, aOther);
    right.setMul(b, bOther);
    right.mul(invIB);
    left.mul(invIA);
    entry.setAdd(right, left);
}

static __forceinline void computeAngularInverseMass(const hkVector4f &invIA, const hkVector4f &invIB,
                                                    const hkMatrix3f &UA, const hkMatrix3f &UB,
                                                    hkMatrix3f &K) {
    const hkVector4f &a0 = UA.getColumn<0>(), &a1 = UA.getColumn<1>(), &a2 = UA.getColumn<2>();
    const hkVector4f &b0 = UB.getColumn<0>(), &b1 = UB.getColumn<1>(), &b2 = UB.getColumn<2>();
    hkVector4f xx, xy, xz, yy, yz, zz;
    angularEntry(a0, a0, b0, b0, invIA, invIB, xx);
    angularEntry(a0, a1, b0, b1, invIA, invIB, xy);
    angularEntry(a0, a2, b0, b2, invIA, invIB, xz);
    angularEntry(a1, a1, b1, b1, invIA, invIB, yy);
    angularEntry(a2, a1, b2, b1, invIA, invIB, yz);
    angularEntry(a2, a2, b2, b2, invIA, invIB, zz);
    hkVector4f first, last;

    // The transposes put three matrix entries in parallel lanes for the sums.
    hkVector4Util::transpose(xx, xy, xz);
    hkVector4Util::transpose(yy, yz, zz);
    first.m_quad = _mm_add_ps(xx.m_quad, xy.m_quad);
    last.setAdd(yy, yz);
    first.m_quad = _mm_add_ps(xz.m_quad, first.m_quad);
    last.m_quad = _mm_add_ps(zz.m_quad, last.m_quad);
    hkVector4f middle;
    middle.m_quad = _mm_unpacklo_ps(last.m_quad, last.m_quad);
    middle.setComponent<0>(first.getComponent<1>());
    hkVector4f third = last;
    third.setComponent<0>(first.getComponent<2>());
    K.setCols(first, middle, third);
}

static __forceinline void composeFrame(const hkQuaternionf &body, const hkQuaternionf &local,
                                       hkQuaternionf &result) {
    const hkVector4f world = body.getImag();
    const hkVector4f frame = local.getImag();
    hkSimdFloat32 bodyW;
    bodyW.m_real = _mm_shuffle_ps(body.m_vec.m_quad, body.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    hkSimdFloat32 localW;
    localW.m_real = _mm_shuffle_ps(local.m_vec.m_quad, local.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    hkVector4f axis;
    axis.setCross(world, frame);
    axis.addMul(frame, bodyW);
    axis.addMul(world, localW);
    hkVector4f products;
    products.m_quad = _mm_mul_ps(frame.m_quad, world.m_quad);
    const hkSimdFloat32 projection = products.horizontalAdd<3>();
    hkSimdFloat32 scalar;
    scalar.setMul(bodyW, localW);
    scalar.sub(projection);
    result.m_vec.setXYZ_W(axis, scalar);
}

template <class Accumulator>
void solveQuatAngular3D(const hkSimdFloat32 &erp, const hkSimdFloat32 &maxImpulse,
                        const hkQuaternionf &lA, const hkQuaternionf &lB, const hkQuaternionf &qA,
                        const hkQuaternionf &qB, Accumulator *__restrict regA,
                        Accumulator *__restrict regB, hkpSolverElemTemp *__restrict temps,
                        const hkSimdFloat32 &impulsesMultiplier);

// src: PC_PDB_2019 0x1417a6a60
template <>
void solveQuatAngular3D<hknpVelocityAccumulator>(
    const hkSimdFloat32 &erp, const hkSimdFloat32 &maxImpulse, const hkQuaternionf &lA,
    const hkQuaternionf &lB, const hkQuaternionf &qA, const hkQuaternionf &qB,
    hknpVelocityAccumulator *__restrict regA, hknpVelocityAccumulator *__restrict regB,
    hkpSolverElemTemp *__restrict temps, const hkSimdFloat32 &impulsesMultiplier) {
    hkQuaternionf pA, pB, pAB;
    composeFrame(qA, lA, pA);
    composeFrame(qB, lB, pB);
    pAB.setInverseMul(pA, pB);
    hkVector4f vBias;
    vBias.setMul(-erp, pAB.getImag());

    hkMatrix4f P;
    hkQuaternionUtil::_computePreMultiplyOperator(pAB, P);
    hkMatrix3f axes, transposed, UAT, UBT;
    axes.setCols(P.getColumn<0>(), P.getColumn<1>(), P.getColumn<2>());
    {
        hkQuaternionf inv;
        inv.setInverse(lB);
        hkRotationf rotation;
        convertQuaternionToRotation(inv, rotation);
        _computeTransposeMul(rotation, axes, UBT);
    }
    UBT._mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    transposed._setTranspose(axes);
    {
        hkQuaternionf inv;
        inv.setInverse(lA);
        hkRotationf rotation;
        convertQuaternionToRotation(inv, rotation);
        _computeTransposeMul(rotation, transposed, UAT);
    }
    UAT._mul(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    hkMatrix3f K;
    computeAngularInverseMass(regA->m_invMasses, regB->m_invMasses, UAT, UBT, K);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(K.getElement<0, 0>());
    scale.setMax(scale, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setMin(scale, hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());
    K.mul(scale);

    hkVector4f vLambda;
    K.solveSymmetric(vBias, vLambda);
    vLambda.mul(scale);
    vLambda.mul(impulsesMultiplier);
    vLambda.setClampedToMaxLength(vLambda, maxImpulse);
    hkVector4f vLocalAngImpulseA, vLocalAngImpulseB;
    vLocalAngImpulseA._setRotatedDir(UAT, vLambda);
    vLocalAngImpulseB._setRotatedDir(UBT, vLambda);
    hkVector4f impApplied;
    impApplied.load<3>(&temps->m_impulseApplied);
    impApplied.add(vLambda);
    regA->applyLocalAngularImpulse(vLocalAngImpulseA);
    regB->applyLocalAngularImpulse(vLocalAngImpulseB);
    impApplied.store<3>(&temps->m_impulseApplied);
}

} // namespace hknpAtomSolverFunctions
}   // namespace ns_hknpAtomSolverFunctions_solveQuatAngular3D_hknpVelocityAccumulator
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
