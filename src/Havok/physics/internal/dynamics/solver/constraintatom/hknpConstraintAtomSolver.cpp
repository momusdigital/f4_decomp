// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "hknpSolverInfo.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hkpSolverResults.h"
#include "fields/hknpCsJacRange.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkCommand.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpIdxRange.h"
#include "types/hkpSolverElemTemp.h"

// @f4 0x1417a0db0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver.cpp:41
extern void hknpConstraintAtomSolverSetup_buildJacobiansSt(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t, uint64_t);

void hknpConstraintAtomSolver_setupConstraints(uint64_t self,int64_t *tl,uint64_t schemaWriter,uint64_t solverTempsWriter, uint64_t activePairWriter)
{
  int64_t value1;

  value1 = *tl;
  hknpConstraintAtomSolverSetup_buildJacobiansSt((uint64_t)(value1), (uint64_t)(value1 + 0x330), (uint64_t)(*(uint64_t *)(value1 + 0x128)), (uint32_t)(*(int *)(value1 + 0x148) + 1), (uint64_t)(schemaWriter), (uint64_t)(solverTempsWriter), (uint64_t)(activePairWriter));
  return;
}

// @f4 0x1417a0e00  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver.cpp:794
namespace ns_hknpConstraintAtomSolver_solveJacobians {
class hknpSolverVelocity;
struct hknpSolverStep;

// src: PC_PDB_2019 0x1417a0e00
struct hknpConstraintAtomSolver
{
    virtual const void* solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                       const hknpSolverStep& solverStep, const void* jacRange, void* solverVelA,
                                       void* solverVelB, const void* motionEntryA, const void* motionEntryB) const;
};

// src: PDB 1.10.155
struct hknpSolverSumVelocity
{
    float m_linear[3];
    float m_angular[3];
    float m_extra[2];
};

// src: PDB 1.10.155 (hkBlockStreamBase::Range)
struct hkBlockStreamRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
};

// src: PDB 1.10.155
struct hknpCsJacRange
{
    void* m_startBlock;
    int m_startByteLocation;
    int m_numElements;
    hknpCsJacRange* m_next;
    void* m_reserved;
    unsigned char m_solverId;
    char m_pad[15];
    hkBlockStreamRange m_tempsRange;
};


// src: PDB 1.10.155
struct hknpSolverStepInfo
{
    char m_pad00[0x28];
    const hknpSolverInfo* m_solverInfo;
    char m_pad30[0x58];
    const hknpSolverSumVelocity* m_solverSumVelocities;
};

extern "C"
{
    extern unsigned char HK_flyingcolors_newphysics_hknpConstraintAtomSolver;
    void hknpCheckKeycode(hknpConstraintAtomSolver* self);
    void hknpProcessFlyingColors(unsigned char* flag);
    const hknpCsJacRange* hknpConstraintAtomSolver_solveJacobiansImpl(const hknpSimulationThreadContext* tl, const hknpSolverInfo* solverInfo,
                                        const hknpSolverStep* solverStep, const hknpCsJacRange* jacRange,
                                        const hkBlockStreamRange* tempsRange,
                                        const hknpSolverSumVelocity* sumVelocitiesA, void* solverVelA,
                                        const hknpSolverSumVelocity* sumVelocitiesB, void* solverVelB);
    void hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians();
}

const void* hknpConstraintAtomSolver::solveJacobians(const hknpSimulationThreadContext& tl, const void* stepInfo,
                                                    const hknpSolverStep& solverStep, const void* jacRange,
                                                    void* solverVelA, void* solverVelB,
                                                    const void* motionEntryA, const void* motionEntryB) const
{
    if (HK_flyingcolors_newphysics_hknpConstraintAtomSolver == 0)
    {
        hknpCheckKeycode(const_cast<hknpConstraintAtomSolver*>(this));
        hknpProcessFlyingColors(&HK_flyingcolors_newphysics_hknpConstraintAtomSolver);
        if (HK_flyingcolors_newphysics_hknpConstraintAtomSolver == 0)
            return nullptr;
    }

    const hknpSolverStepInfo* info = static_cast<const hknpSolverStepInfo*>(stepInfo);
    const hknpIdxRange* entryA = static_cast<const hknpIdxRange*>(motionEntryA);
    const hknpIdxRange* entryB = static_cast<const hknpIdxRange*>(motionEntryB);
    const hknpCsJacRange* range = static_cast<const hknpCsJacRange*>(jacRange);
    unsigned char solverId = range->m_solverId;
    do
    {
        if (&hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians != nullptr)
        {
            hknpConstraintAtomSolver_solveJacobiansImpl(&tl, info->m_solverInfo, &solverStep, range, &range->m_tempsRange,
                          &info->m_solverSumVelocities[entryA->m_start], solverVelA,
                          &info->m_solverSumVelocities[entryB->m_start], solverVelB);
        }
        range = range->m_next;
    } while (range != nullptr && range->m_solverId == solverId);
    return range;
}
}   // namespace ns_hknpConstraintAtomSolver_solveJacobians

// @f4 0x1417a2920  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:154
namespace ns_hknpAtomSolverFunctions_computeAngularInverseMass {
namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a2920
	void computeAngularInverseMass(
		const hkVector4f& invIA,
		const hkVector4f& invIB,
		const hkMatrix3f& UA,
		const hkMatrix3f& UB,
		hkMatrix3f& K)
	{
		// Q14: binding the column references in interleaved A/B order fixes
		// MSVC 2012's CSE value-numbering and register coloring to 12 XMM
		// registers (xmm0-xmm11, frame 0x68) instead of spilling into xmm12.
		const hkVector4f& ua0 = UA.getColumn<0>();
		const hkVector4f& ub0 = UB.getColumn<0>();
		const hkVector4f& ua1 = UA.getColumn<1>();
		const hkVector4f& ub1 = UB.getColumn<1>();
		const hkVector4f& ua2 = UA.getColumn<2>();
		const hkVector4f& ub2 = UB.getColumn<2>();

		hkVector4f t00, t01, t02, t11, t12, t22;
		t00.setMul(ua0, ua0);
		t01.setMul(ua0, ua1);
		t02.setMul(ua0, ua2);
		t11.setMul(ua1, ua1);
		t12.setMul(ua1, ua2);
		t22.setMul(ua2, ua2);

		t00.mul(invIA);
		t01.mul(invIA);
		t02.mul(invIA);
		t11.mul(invIA);
		t12.mul(invIA);
		t22.mul(invIA);

		hkVector4f q00, q01, q02, q11, q12, q22;
		q00.setMul(ub0, ub0);
		q01.setMul(ub0, ub1);
		q02.setMul(ub0, ub2);
		q11.setMul(ub1, ub1);
		q12.setMul(ub1, ub2);
		q22.setMul(ub2, ub2);

		t00.addMul(q00, invIB);
		t01.addMul(q01, invIB);
		t02.addMul(q02, invIB);
		t11.addMul(q11, invIB);
		t12.addMul(q12, invIB);
		t22.addMul(q22, invIB);

		// Q14: inline expansion of Havok's HK_TRANSPOSE3f macro (matching the
		// _tmp/_ctmp locals); hkVector4UtilImpl::transpose alters register scheduling.
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t00.m_quad, t01.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t00.m_quad, t01.m_quad), t02.m_quad, 0xe4);
			t00.m_quad = _mm_movelh_ps(_tmp, t02.m_quad);
			t01.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t00.m_quad, _tmp), t02.m_quad, 0xd4);
			t02.m_quad = _ctmp;
		}
		{
			const hkQuadFloat32 _tmp = _mm_unpacklo_ps(t11.m_quad, t12.m_quad);
			const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(t11.m_quad, t12.m_quad), t22.m_quad, 0xe4);
			t11.m_quad = _mm_movelh_ps(_tmp, t22.m_quad);
			t12.m_quad = _mm_shuffle_ps(_mm_movehl_ps(t11.m_quad, _tmp), t22.m_quad, 0xd4);
			t22.m_quad = _ctmp;
		}

		hkVector4f dotsA;
		dotsA.setAdd(t00, t01);
		dotsA.add(t02);

		hkVector4f dotsB;
		dotsB.setAdd(t11, t12);
		dotsB.add(t22);

		K.setColumn<0>(dotsA);

		hkVector4f tmpB;
		t00.setBroadcast<1>(dotsA);
		tmpB.setPermutation<hkVectorPermutation::XXYY>(dotsB);
		tmpB.setSelect<hkVector4ComparisonMask::MASK_X>(t00, tmpB);
		K.setColumn<1>(tmpB);

		dotsA.setBroadcast<2>(dotsA);
		dotsB.setSelect<hkVector4ComparisonMask::MASK_X>(dotsA, dotsB);
		K.setColumn<2>(dotsB);
	}
}
}   // namespace ns_hknpAtomSolverFunctions_computeAngularInverseMass

// @f4 0x1417a2aa0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:295
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_computeInverseVirtualMass3D_hkSymmetricMatrix3Impl {
// src: PC_PDB_2019 0x1417a2aa0
#define HK_DISABLE_MATH_CONSTRUCTORS

static inline void _computeCrossProduct(hkVector4f arm, const hkMatrix3f& t, hkMatrix3f& u)
{
	const hkSimdFloat32 x = arm.getComponent<0>();
	const hkSimdFloat32 y = arm.getComponent<1>();
	const hkSimdFloat32 z = arm.getComponent<2>();
	hkVector4f c0; c0.setMul(t.getColumn<1>(), z); c0.subMul(t.getColumn<2>(), y);
	u.getColumn<0>() = c0;
	hkVector4f c1; c1.setMul(t.getColumn<2>(), x); c1.subMul(t.getColumn<0>(), z);
	u.getColumn<1>() = c1;
	hkVector4f c2; c2.setMul(t.getColumn<0>(), y); c2.subMul(t.getColumn<1>(), x);
	u.getColumn<2>() = c2;
}

static inline void _computeInverseBasisTransform(const hkMatrix3f& u, hkVector4fParameter invInertia, hkSymmetricMatrix3f& out)
{
	hkVector4f c0 = u.getColumn<0>();
	hkVector4f c1 = u.getColumn<1>();
	hkVector4f c2 = u.getColumn<2>();
	hkVector4f a0; a0.setMul(c0, invInertia);
	hkVector4f a1; a1.setMul(c1, invInertia);
	hkVector4f a2; a2.setMul(c2, invInertia);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(a0, c0, a1, c1, a2, c2, out.m_diag);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(c1, a0, c2, a1, a2, c0, out.m_offDiag);
}

namespace hknpAtomSolverFunctions
{
	void computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB, const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, hkSymmetricMatrix3Impl<float>& outK, hkMatrix3f& UA, hkMatrix3f& UB);
}

void hknpAtomSolverFunctions::computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB, const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, hkSymmetricMatrix3Impl<float>& outK, hkMatrix3f& UA, hkMatrix3f& UB)
{
	hkQuaternionf invRotA; invRotA.setInverse(rotA);
	hkQuaternionf invRotB; invRotB.setInverse(rotB);
	hkRotationf tA; hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(invRotA, tA);
	hkRotationf tB; hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(invRotB, tB);
	_computeCrossProduct(vWorldArmA, tA, UA);
	_computeCrossProduct(vWorldArmB, tB, UB);

	hkSymmetricMatrix3f tmpUA; _computeInverseBasisTransform(UA, invInertiaA, tmpUA);
	hkSymmetricMatrix3f tmpUB; _computeInverseBasisTransform(UB, invInertiaB, tmpUB);
	hkSymmetricMatrix3f K; K.setAdd(tmpUA, tmpUB);
	K.addDiag(invInertiaA.getComponent<3>() + invInertiaB.getComponent<3>());
	outK = K;
}
}   // namespace ns_hknpAtomSolverFunctions_computeInverseVirtualMass3D_hkSymmetricMatrix3Impl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a2e30  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver.cpp:816
extern void hknpConstraintAtomSolver_solveJacobiansImpl(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpConstraintAtomSolver_solveJacobians_Impl_solveJacobians(uint64_t threadContext,int64_t solverStepInfo,uint64_t solverStepRef,int64_t jacobianRange, uint64_t solverVelocityA,uint64_t solverVelocityB,int *motionIdxRangeA,int *motionIdxRangeB)
{
  hknpConstraintAtomSolver_solveJacobiansImpl((uint64_t)(threadContext), (uint64_t)(*(uint64_t *)(solverStepInfo + 0x28)), (uint64_t)(solverStepRef), (uint64_t)(jacobianRange), (uint64_t)(jacobianRange + 0x30), (uint64_t)((int64_t)*motionIdxRangeA * 0x20 + *(int64_t *)(solverStepInfo + 0x88)), (uint64_t)(solverVelocityA), (uint64_t)((int64_t)*motionIdxRangeB * 0x20 + *(int64_t *)(solverStepInfo + 0x88)), (uint64_t)(solverVelocityB));
  return;
}

// @f4 0x1417a2eb0  Havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.inl:144
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSymmetricMatrixUtilImpl_float_solve_4 {
// hkSymmetricMatrixUtilImpl<float>::_solve<4>  // src: PC_PDB_2019 0x1417a2eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Solves mtx * x = b for x with |x| <= vMax per component: the unbounded solution, then four Jacobi iterations that
// clamp it to the interval.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the ones it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Solves the linear system: mtx * v = b, for v.
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Computes vOut = t * vIn
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut);

    /// Solves the linear system: mtx * v = b for v, where |v| < vMax per component.
    /// The problem is a LCP and the returned solution is an approximation computed via Jacobi iterations.
    /// The number of iterations is given as a template parameter
    template <int NIter>
    static __forceinline void _solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl (this and the members below)
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
{
    typename hkRealTypes<FT>::Vector tmp0; tmp0.setMul(t.m_diag, vIn);       // [m00 * x, m11 * y, m22 * z]
    typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(t.m_offDiag, vIn);    // [m01 * x, m12 * y, m20 * z]
    typename hkRealTypes<FT>::Vector tmp2;
    tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);             // [y, z, x, w]
    tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]

    tmp0.addMul(t.m_offDiag, tmp2);                                           // [m00 * x + m01 * y, m11 * y + m12 * z, m22 * z + m20 * x]
    vOut.setAdd(tmp0, tmp1);                                                  // [m00 * x + m01 * y + m20 * z, m01 * x + m11 * y + m12 * z, m20 * x + m12 * y + m22 * z]
}

template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::Vector& solutionOut)
{
    typename hkRealTypes<FT>::SymmetricMatrix3 inv;
    _computeInverse(mtx, inv);
    _multiply(inv, b, solutionOut);
}

template <typename FT>
template <int NIter>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_solve(const typename hkRealTypes<FT>::SymmetricMatrix3& mtx, typename hkRealTypes<FT>::VectorParameter b, typename hkRealTypes<FT>::VectorParameter vMax, typename hkRealTypes<FT>::Vector& solutionOut)
{
    // Compute the unbounded solution
    typename hkRealTypes<FT>::Vector x; _solve(mtx, b, x);
    typename hkRealTypes<FT>::Vector vMin; vMin.template setNeg<3>(vMax);

    // Applying the limit makes the problem a LCP. Run a few Jacobi iterations
    // to compute an approximate solution that obeys the limits.
    typename hkRealTypes<FT>::Vector invD; invD.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(mtx.m_diag);
    for (int iter = NIter - 1; iter >= 0; iter--)
    {
        // Compute new solution
        typename hkRealTypes<FT>::Vector tmp1; tmp1.setMul(mtx.m_offDiag, x);    // [m01 * x, m12 * y, m20 * z]
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(x);               // [y, z, x, w]
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);            // [m20 * z, m01 * x, m12 * y]
        x.setAddMul(tmp1, mtx.m_offDiag, tmp2);                                   // [m01 * y + m20 * z, m01 * x + m12 * z, m20 * x + m12 * y]
        x.setSub(b, x);
        x.mul(invD);

        // Clamp to interval
        x.setMin(x, vMax);
        x.setMax(x, vMin);
    }

    solutionOut = x;
}

template void hkSymmetricMatrixUtilImpl<float>::_solve<4>(const hkSymmetricMatrix3f& mtx, const hkVector4f& b, const hkVector4f& vMax, hkVector4f& solutionOut);
}   // namespace ns_hkSymmetricMatrixUtilImpl_float_solve_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a3d50  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:385
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpAtomSolverFunctions_getFuturePositions {
#define g_vectorfConstants g_vectorfConstants_2
// the game's Havok was built without hkVector4f's copy constructor (kit opt-in); it gives the quaternion real-part broadcast its register form
#define HK_DISABLE_MATH_CONSTRUCTORS
// the 23-bit normalize loads hkMath::hkSse_floatHalf / hkSse_floatThree; bind them by address as the submitted havok files do
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

// layout read off the listing: the solver info keeps a vector at +0x40 and the step's delta time at +0x124
struct hkpSolverInfo {
    char m_pad0[0x40];
    hkVector4f m_integrateVelocityFactor;  // +0x40
    char m_pad50[0x124 - 0x50];
    hkFloat32 m_deltaTime;                 // +0x124
};
namespace {
// layout read off the listing: velocities at +0x00/+0x10, the ones scaled by the factor at +0x30/+0x40
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_pad20;
    hkVector4f m_linearVelDelta;
    hkVector4f m_angularVelDelta;
};
} // namespace

namespace hknpAtomSolverFunctions {
// src: PC_PDB_2019 0x1417a3d50
template <class Accumulator, class SolverInfo>
void getFuturePositions(const SolverInfo &solverInfo, const Accumulator *mA, const hkVector4f &comAInWorld,
                        const hkQuaternionf &coreQworldA, const Accumulator *mB, const hkVector4f &comBInWorld,
                        const hkQuaternionf &coreQworldB, hkQTransform *__restrict futurePosOutA, hkQTransform *__restrict futurePosOutB) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkVector4f vFactor;
    vFactor.setSub(solverInfo.m_integrateVelocityFactor, one);
    hkSimdFloat32 dt;
    dt.load<1>(&solverInfo.m_deltaTime);

    hkVector4f vLinA, vLinB;
    vLinA.setAddMul(mA->m_linearVel, mA->m_linearVelDelta, vFactor);
    vLinB.setAddMul(mB->m_linearVel, mB->m_linearVelDelta, vFactor);
    futurePosOutA->m_translation.setAddMul(comAInWorld, vLinA, dt);
    futurePosOutB->m_translation.setAddMul(comBInWorld, vLinB, dt);

    const hkSimdFloat32 halfTimeStep = dt * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f dqA, dqB;
    dqA.setAddMul(mA->m_angularVel, mA->m_angularVelDelta, vFactor);
    dqA.mul(halfTimeStep);
    dqB.setAddMul(mB->m_angularVel, mB->m_angularVelDelta, vFactor);
    dqB.mul(halfTimeStep);
    dqA.setXYZ_W(dqA, one);
    dqB.setXYZ_W(dqB, one);

    hkQuaternionf qA, qB;
    qA.setInverseMul(coreQworldA, reinterpret_cast<const hkQuaternionf &>(dqA));
    qB.setInverseMul(coreQworldB, reinterpret_cast<const hkQuaternionf &>(dqB));
    qA.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    qB.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    futurePosOutA->m_rotation = qA;
    futurePosOutB->m_rotation = qB;
}
template void getFuturePositions<hknpVelocityAccumulator, hkpSolverInfo>(
    const hkpSolverInfo &, const hknpVelocityAccumulator *, const hkVector4f &, const hkQuaternionf &,
    const hknpVelocityAccumulator *, const hkVector4f &, const hkQuaternionf &, hkQTransform *__restrict,
    hkQTransform *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace ns_hknpAtomSolverFunctions_getFuturePositions
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1417a3f90  Havok/physics/constraintsolver/solve/fpu/hkpfpusolverinternal.h:137
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSolver_getLinearDv0UserTau_hknpVelocityAccumulator_hkpSolverInfo {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getRhsSr() const
	{
		return m_linear0.getComponent<3>();
	}
};

struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
	float m_contactRestingVelocity;
	unsigned char m_deactivationInfo[192];
	float m_deltaTime;
	float m_invDeltaTime;
	int m_numSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_invNumSteps;
	hkBool m_forceCoherentConstraintOrderingInSolver;
	unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
	unsigned char m_deactivationIntegrateCounter;
	float m_maxConstraintViolationSqrd;
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;

		// Q14: by-value accessors prevent MSVC 2012 from allocating phantom CSE XMM
		// registers for repeated accumulator reads while matching the original schedule.
		__forceinline hkVector4f getSumLinearVel() const { return m_sumLinearVel; }
		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
	};
}

namespace hkSolver
{
	// src: PC_PDB_2019 0x1417a3f90
	template <typename Acc, typename Info>
	hkSimdFloat32 getLinearDv0UserTau(
		const hkp1Lin2AngJacobian& jac,
		const Acc* __restrict mA,
		const Acc* __restrict mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping)
	{
		// Q14: computing ru first and svel4/vel4 in c, b, a order with by-value sum getters
		// (and direct m_sumAngularVel in angVelA/B) matches the game's xmm0..xmm8 schedule.
		hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		hkVector4f svel4;
		{
			hkVector4f c;
			c.setSub(mA->getSumLinearVel(), mB->getSumLinearVel());
			c.mul(jac.m_linear0);
			hkVector4f b;
			b.setMul(jac.m_angular[1], mB->getSumAngularVel());
			hkVector4f a;
			a.setMul(jac.m_angular[0], mA->getSumAngularVel());
			svel4.setAdd(a, b);
			svel4.add(c);
			svel4.mul(ru);
		}

		hkVector4f angVelA;
		angVelA.setSub(mA->m_angularVel, mA->m_sumAngularVel);
		hkVector4f angVelB;
		angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
		hkVector4f linVelA;
		linVelA.setSub(mA->m_linearVel, mA->getSumLinearVel());
		hkVector4f linVelB;
		linVelB.setSub(mB->m_linearVel, mB->getSumLinearVel());

		hkVector4f vel4;
		{
			hkVector4f c;
			c.setSub(linVelA, linVelB);
			c.mul(jac.m_linear0);
			hkVector4f b;
			b.setMul(angVelB, jac.m_angular[1]);
			hkVector4f a;
			a.setMul(angVelA, jac.m_angular[0]);
			vel4.setAdd(a, b);
			vel4.add(c);
			vel4.mul(damping);
		}

		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * jac.getRhsSr();
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template hkSimdFloat32 getLinearDv0UserTau<hknpVelocityAccumulator, hkpSolverInfo>(
		const hkp1Lin2AngJacobian&,
		const hknpVelocityAccumulator* __restrict,
		const hknpVelocityAccumulator* __restrict,
		const hkpSolverInfo&,
		const hkSimdFloat32&,
		const hkSimdFloat32&);
}
}   // namespace ns_hkSolver_getLinearDv0UserTau_hknpVelocityAccumulator_hkpSolverInfo
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4070  Havok/physics/constraintsolver/solve/fpu/hkpfpusolverinternal.h:31
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSolver_getLinearDv0UserTauWithCustomRhs {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];
};

struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
	float m_contactRestingVelocity;
	unsigned char m_deactivationInfo[192];
	float m_deltaTime;
	float m_invDeltaTime;
	int m_numSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_invNumSteps;
	hkBool m_forceCoherentConstraintOrderingInSolver;
	unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
	unsigned char m_deactivationIntegrateCounter;
	float m_maxConstraintViolationSqrd;
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;

		// Q14: by-value accessors keep MSVC 2012 from creating phantom CSE XMM registers
		// for repeated accumulator fields while matching the original schedule.
		__forceinline hkVector4f getAngularVel() const { return m_angularVel; }
		__forceinline hkVector4f getSumLinearVel() const { return m_sumLinearVel; }
		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
	};
}

namespace hkSolver
{
	// src: PC_PDB_2019 0x1417a4070
	template <typename Acc, typename Info>
	hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(
		const hkp1Lin2AngJacobian& jac,
		const Acc* __restrict mA,
		const Acc* __restrict mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping,
		const hkSimdFloat32& rhs)
	{
		hkVector4f svel4;
		{
			// Q14: c, b, a order and by-value sum getters match the game's xmm2/5/6/7/8 packing.
			hkVector4f c;
			c.setSub(mA->getSumLinearVel(), mB->getSumLinearVel());
			c.mul(jac.m_linear0);
			hkVector4f b;
			b.setMul(jac.m_angular[1], mB->getSumAngularVel());
			hkVector4f a;
			a.setMul(jac.m_angular[0], mA->getSumAngularVel());
			svel4.setAdd(a, b);
			svel4.add(c);
			hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
			svel4.mul(ru);
		}

		// Q14: B before A with getAngularVel() schedules linVelA ([r8]) into xmm1 at +0x1f.
		hkVector4f angVelB;
		angVelB.setSub(mB->getAngularVel(), mB->m_sumAngularVel);
		hkVector4f angVelA;
		angVelA.setSub(mA->getAngularVel(), mA->m_sumAngularVel);
		hkVector4f linVelB;
		linVelB.setSub(mB->m_linearVel, mB->m_sumLinearVel);
		hkVector4f linVelA;
		linVelA.setSub(mA->m_linearVel, mA->m_sumLinearVel);

		hkVector4f vel4;
		{
			hkVector4f a;
			a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b;
			b.setMul(angVelB, jac.m_angular[1]);
			hkVector4f c;
			c.setSub(linVelA, linVelB);
			c.mul(jac.m_linear0);
			vel4.setAdd(a, b);
			vel4.add(c);
			vel4.mul(damping);
		}

		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * rhs;
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template hkSimdFloat32 getLinearDv0UserTauWithCustomRhs<hknpVelocityAccumulator, hkpSolverInfo>(
		const hkp1Lin2AngJacobian&,
		const hknpVelocityAccumulator* __restrict,
		const hknpVelocityAccumulator* __restrict,
		const hkpSolverInfo&,
		const hkSimdFloat32&,
		const hkSimdFloat32&,
		const hkSimdFloat32&);
}
}   // namespace ns_hkSolver_getLinearDv0UserTauWithCustomRhs
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4220  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.inl:65
typedef uint64_t vfunc_t(...);

uint8_t * hknpConstraintSolver_iterateSolveJacobians_hknpCsAtomJacRange(vfunc_t *impl,uint8_t *tl,uint8_t *stepInfo, uint8_t *solverStep,uint8_t *jacRange_,uint8_t *solverVelA, uint8_t *solverVelB,uint8_t *motionEntryA,uint8_t *motionEntryB)
{
    uint8_t v1;

    v1 = jacRange_[0x20];
    do {
        if (impl != (vfunc_t *)0x0) {
            (*(vfunc_t *)(impl))(tl,stepInfo,solverStep,jacRange_,solverVelA,solverVelB,motionEntryA, motionEntryB);
        }
        jacRange_ = *(uint8_t * *)&((fields::hknpCsJacRange *)jacRange_)->m_next;
    } while ((jacRange_ != (uint8_t *)0x0) && (jacRange_[0x20] == v1));
    return jacRange_;
}

// @f4 0x1417a4510  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:115
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solve1dAngLimits {
// src: PC_PDB_2019 0x1417a4510, hknpConstraintAtomSolver.obj (layouts, params, locals, inlined helpers)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkp2AngJacobian (hkpJacobianElement.h in Havok 2013.2, getAngularRhsSr/getEffMassSr)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getAngularRhsSr() const
	{
		return m_angular[1].getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

// src: PC_PDB_2019 hkpJacobian1dAngularLimitsSchema (m_jac, m_minRhs, m_maxRhs, m_tau)
class hkpJacobian1dAngularLimitsSchema
{
public:
	hkp2AngJacobian m_jac;
	float m_minRhs;
	float m_maxRhs;
	float m_tau;
	float m_padding;
};

// src: PC_PDB_2019 hkpSolverInfo (hkpSolverInfo.h in Havok 2013.2, fields used here)
struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
};

struct hknpAtomSolverStep;

// src: PC_PDB_2019 hkpSolverElemTemp (hkpSolverElemTemp.h in Havok 2013.2)
struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

// src: PC_PDB_2019 `anonymous'::hknpVelocityAccumulator
namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;
	};
}

// src: hkSolver::getAngularDv0UserTau / applyAngularImpulse (Havok constraint solver, hknpConstraintAtomSolver.obj inlined helpers)
namespace hkSolver
{
	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getAngularDv0UserTauWithCustomRhs(const hkp2AngJacobian& jac, const VEL* __restrict mA, const VEL* __restrict mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping, const hkSimdFloat32& customAngularRhs)
	{
		hkVector4f vel4;
		{
			hkVector4f angVelA; angVelA.setSub(mA->m_angularVel, mA->m_sumAngularVel);
			hkVector4f angVelB; angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			vel4.setAdd(a, b);
		}
		hkVector4f svel4;
		{
			hkVector4f angVelA = mA->m_sumAngularVel;
			hkVector4f angVelB = mB->m_sumAngularVel;
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			svel4.setAdd(a, b);
		}
		const hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		svel4.mul(ru);
		vel4.mul(damping);
		hkVector4f dv; dv.setAdd(svel4, vel4);
		const hkSimdFloat32 rhsUpdate = dv.horizontalAdd3();
		return customAngularRhs * tau - rhsUpdate;
	}

	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getAngularDv0UserTau(const hkp2AngJacobian& jac, const VEL* __restrict mA, const VEL* __restrict mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping)
	{
		return getAngularDv0UserTauWithCustomRhs(jac, mA, mB, info, tau, damping, jac.getAngularRhsSr());
	}

	template<class VEL>
	__forceinline void applyAngularImpulse(const hkSimdFloat32& imp, const hkp2AngJacobian& jac, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp& sr)
	{
		hkVector4f impA; impA.setMul(imp, mA->m_invMasses);
		hkVector4f impB; impB.setMul(imp, mB->m_invMasses);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 s; s.load<1>(&sr.m_impulseApplied);
		mA->m_angularVel.add3clobberW(impA);
		mB->m_angularVel.add3clobberW(impB);
		s = s + imp;
		s.store<1>(&sr.m_impulseApplied);
	}
}

namespace hknpAtomSolverFunctions
{
	template<class VEL, class INFO, class STEP>
	void solve1dAngLimits(const INFO& info, const STEP& temp, const hkpJacobian1dAngularLimitsSchema& schema, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict temps);

	template<>
	void solve1dAngLimits<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep&, const hkpJacobian1dAngularLimitsSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 tau; tau.load<1>(&schema.m_tau);
		hkSimdFloat32 damping; damping.load<1>(&info.m_damping);
		const hkSimdFloat32 dv = hkSolver::getAngularDv0UserTau(schema.m_jac, mA, mB, info, tau, damping);
		hkSimdFloat32 negAppliedImpulse; negAppliedImpulse.load<1>(&temps[0].m_impulseApplied);
		negAppliedImpulse = -negAppliedImpulse;
		hkSimdFloat32 impulse;
		{
			hkSimdFloat32 minRhs; minRhs.load<1>(&schema.m_minRhs);
			impulse = (dv - minRhs) * schema.m_jac.getEffMassSr();
			if (impulse > negAppliedImpulse)
			{
				hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps[0]);
				return;
			}
		}
		{
			hkSimdFloat32 maxRhs; maxRhs.load<1>(&schema.m_maxRhs);
			impulse = (dv - maxRhs) * schema.m_jac.getEffMassSr();
			if (impulse < negAppliedImpulse)
			{
				hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps[0]);
			}
		}
	}
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dAngLimits
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4650  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1100
namespace ns_hknpAtomSolverFunctions_solve1dAngular {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getAngularDv0() const { return m_angular[1].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};

namespace hkpJacobianSchemaInfo
{
	struct Angular1D {};
}

class hkpJacobian1dAngularSchema : public hkpJacobianSchemaInfo::Angular1D
{
public:
	hkp2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		hkReal m_impulseApplied;
		hkReal m_usedImpulseFactor;
	};
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hknpAtomSolverFunctions
{
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a4650
	template <typename ACCUM, typename INFO, typename STEP>
	void solve1dAngular(const INFO& info, const STEP& temp, const hkpJacobian1dAngularSchema& schema,
		ACCUM* __restrict mA, ACCUM* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		const hkp2AngJacobian& jac = schema.m_jac;

		hkVector4f dv;
		dv.setMul(jac.m_angular[0], mA->m_angularVel);
		dv.addMul(jac.m_angular[1], mB->m_angularVel);

		hkSimdFloat32 impulse = (jac.getAngularDv0() - dv.horizontalAdd<3>()) * jac.getEffMassSr();

		hkVector4f impA; impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB; impB.setMul(mB->m_invMasses, impulse);
		mA->m_angularVel.addMul(impA, jac.m_angular[0]);
		mB->m_angularVel.addMul(impB, jac.m_angular[1]);

		hkSimdFloat32 applied; applied.load<1>(&temps->m_impulseApplied);
		applied.add(impulse);
		applied.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dAngular<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo&, const hknpAtomSolverStep&,
		const hkpJacobian1dAngularSchema&, hknpVelocityAccumulator* __restrict, hknpVelocityAccumulator* __restrict, hkpSolverElemTemp* __restrict);
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dAngular

// @f4 0x1417a46f0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1584
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpAtomSolverFunctions_solve1dAngularMotor {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS


struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
	float m_contactRestingVelocity;
	unsigned char m_deactivationInfo[192];
	float m_deltaTime;
	float m_invDeltaTime;
	int m_numSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_invNumSteps;
	hkBool m_forceCoherentConstraintOrderingInSolver;
	unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
	unsigned char m_deactivationIntegrateCounter;
	float m_maxConstraintViolationSqrd;
};

struct hknpSolverStep
{
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	hkUint32 m_flags;
	hkUint32 unk24;
	hkUint32 unk28;
	hkUint32 unk2C;
};

class hknpJacobianHeaderSchema;
struct hknpAtomSolverStep : public hknpSolverStep
{
	const hknpJacobianHeaderSchema* m_headerSchema;
};

struct hkpSolverElemTemp
{
	hkFloat32 m_impulseApplied;
	hkFloat32 m_usedImpulseFactor;
};


struct hkp1dMotorSolverInfo
{
	hkFloat32 m_maxImpulsePerSubstep;
	hkFloat32 m_minImpulsePerSubstep;
	hkFloat32 m_motorVelocity;
	hkFloat32 m_tau;
	hkFloat32 m_damping;
};

class hkp2AngJacobian
{
public:
	hkVector4f m_jac[2];

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_jac[0].getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getAngularRhsSr() const
	{
		return m_jac[1].getComponent<3>();
	}
};

class hkpJacobian1dAngularMotorSchema
{
public:
	hkp2AngJacobian m_jac;
	hkp1dMotorSolverInfo m_motorSolverInfo;
	hkUint32 m_motorIndex;
};


namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;

		__forceinline hkVector4f getAngularVel() const { return m_angularVel; }
		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
	};
}

namespace hkSolver
{

	template <typename Acc, typename Info>
	hkSimdFloat32 getAngularDv0UserTauWithCustomRhs(
		const hkp2AngJacobian& jac,
		const Acc* mA,
		const Acc* mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping,
		const hkSimdFloat32& rhs)
	{
		// Q14: ru first, A before B, and the sum-velocity terms (a, b) after the velocity terms give the game's instruction
		// order; the by-value getSumAngularVel() keeps the sum velocities as memory operands.
		hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		hkVector4f angVelA;
		angVelA.setSub(mA->m_angularVel, mA->m_sumAngularVel);
		hkVector4f angVelB;
		angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
		hkVector4f a2;
		a2.setMul(angVelA, jac.m_jac[0]);
		hkVector4f a;
		a.setMul(jac.m_jac[0], mA->getSumAngularVel());
		hkVector4f b2;
		b2.setMul(angVelB, jac.m_jac[1]);
		hkVector4f vel4;
		vel4.setAdd(b2, a2);
		hkVector4f b;
		b.setMul(jac.m_jac[1], mB->getSumAngularVel());
		hkVector4f svel4;
		svel4.setAdd(a, b);
		svel4.mul(ru);
		vel4.mul(damping);
		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * rhs;
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template <typename Acc>
	__forceinline void applyAngularImpulse(const hkp2AngJacobian& jac, Acc* mA, Acc* mB, hkSimdFloat32Parameter impulse)
	{
		hkVector4f impulseA = mA->m_invMasses;
		impulseA.mul(impulse);
		hkVector4f impulseB = mB->m_invMasses;
		impulseB.mul(impulse);
		mA->m_angularVel.addMul(impulseA, jac.m_jac[0]);
		mB->m_angularVel.addMul(impulseB, jac.m_jac[1]);
	}
}

namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a46f0
	template <typename Acc, typename Info, typename Step>
	void solve1dAngularMotor(const hknpSimulationThreadContext* tl, const Info& info, const Step& temp,
		const hkpJacobian1dAngularMotorSchema& schema, Acc* __restrict mA, Acc* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		// Q14: tau is loaded up front; the other motor values are loaded where they are first used, which places their
		// loads at the first free register as in the game.
		hkSimdFloat32 motorTau;
		motorTau.load<1>(&schema.m_motorSolverInfo.m_tau);
		hkSimdFloat32 motorVelocity;
		motorVelocity.load<1>(&schema.m_motorSolverInfo.m_motorVelocity);
		hkSimdFloat32 customAngularRhs = motorVelocity * temp.m_frictionRhsFactor + schema.m_jac.getAngularRhsSr();
		hkSimdFloat32 motorDamping;
		motorDamping.load<1>(&schema.m_motorSolverInfo.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getAngularDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, motorTau, motorDamping, customAngularRhs);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImpulsePerSubstep;
		maxImpulsePerSubstep.load<1>(&schema.m_motorSolverInfo.m_maxImpulsePerSubstep);
		hkSimdFloat32 minImpulsePerSubstep;
		minImpulsePerSubstep.load<1>(&schema.m_motorSolverInfo.m_minImpulsePerSubstep);

		// Q14: the factor is stored inside each branch; the else branch stores the constant as a plain float.
		hkSimdFloat32 factor;
		if (impulse > maxImpulsePerSubstep)
		{
			factor.setDiv(maxImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = maxImpulsePerSubstep;
		}
		else if (impulse < minImpulsePerSubstep)
		{
			factor.setDiv(minImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = minImpulsePerSubstep;
		}
		else
		{
			temps->m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyAngularImpulse(schema.m_jac, mA, mB, impulse);
		hkSimdFloat32 appliedImpulse;
		appliedImpulse.load<1>(&temps->m_impulseApplied);
		appliedImpulse.add(impulse);
		appliedImpulse.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dAngularMotor<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hknpSimulationThreadContext* tl,
		const hkpSolverInfo& info, const hknpAtomSolverStep& temp, const hkpJacobian1dAngularMotorSchema& schema,
		hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut);
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dAngularMotor
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417a4870  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:145
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solve1dBilateral {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hkpSolverInfo;
struct hknpAtomSolverStep;

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

class hkpJacobian1dBilateralSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		hkReal m_impulseApplied;
		hkReal m_usedImpulseFactor;
	};
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hkSolver
{
	// Q14: keeping getLinearDv0 and applyImpulse as separate __forceinline helpers lets
	// the back end fold the second read of jac.m_angular[0] into mulps instead of
	// rematerializing a CSE temp across the linear velocity update.
	template <typename Acc>
	__forceinline hkSimdFloat32 getLinearDv0(
		const hkp1Lin2AngJacobian& jac,
		const Acc* __restrict mA,
		const Acc* __restrict mB)
	{
		hkVector4f a;
		a.setMul(mA->m_angularVel, jac.m_angular[0]);
		hkVector4f b;
		b.setMul(jac.m_angular[1], mB->m_angularVel);
		hkVector4f c;
		c.setSub(mA->m_linearVel, mB->m_linearVel);
		c.mul(jac.m_linear0);
		hkVector4f vel4;
		vel4.setAdd(a, b);
		vel4.add(c);
		return jac.m_linear0.getComponent<3>() - vel4.horizontalAdd<3>();
	}

	// Q14: updating both linear velocities before both angular velocities assigns impA to
	// xmm2 and impB to xmm1 and matches the original interleaved load/store schedule.
	template <typename Acc>
	__forceinline void applyImpulse(
		const hkp1Lin2AngJacobian& jac,
		hkSimdFloat32Parameter impulse,
		Acc* __restrict mA,
		Acc* __restrict mB)
	{
		hkVector4f impA;
		impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB;
		impB.setMul(mB->m_invMasses, impulse);

		mA->m_linearVel.addMul(jac.m_linear0, impA.getComponent<3>());
		mB->m_linearVel.subMul(jac.m_linear0, impB.getComponent<3>());
		mA->m_angularVel.addMul(impA, jac.m_angular[0]);
		mB->m_angularVel.addMul(jac.m_angular[1], impB);
	}
}

namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a4870
	template <typename Acc, typename Info, typename Step>
	void solve1dBilateral(
		const Info& info,
		const Step& temp,
		const hkpJacobian1dBilateralSchema& schema,
		Acc* __restrict mA,
		Acc* __restrict mB,
		hkpSolverElemTemp* __restrict temps)
	{
		const hkSimdFloat32 vel = hkSolver::getLinearDv0(schema.m_jac, mA, mB);
		const hkSimdFloat32 impulse = vel * schema.m_jac.getEffMassSr();
		hkSolver::applyImpulse(schema.m_jac, impulse, mA, mB);

		hkSimdFloat32 impulseApplied;
		impulseApplied.load<1>(&temps->m_impulseApplied);
		impulseApplied.add(impulse);
		impulseApplied.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dBilateral<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(
		const hkpSolverInfo&,
		const hknpAtomSolverStep&,
		const hkpJacobian1dBilateralSchema&,
		hknpVelocityAccumulator* __restrict,
		hknpVelocityAccumulator* __restrict,
		hkpSolverElemTemp* __restrict);
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dBilateral
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4960  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1089
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solve1dBilateralUserTau {
// src: PC_PDB_2019 0x1417a4960, hknpConstraintAtomSolver.obj (layouts, params, locals, inlined helpers)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkp1Lin2AngJacobian (hkpJacobianElement.h in Havok 2013.2, getRhsSr/getEffMassSr)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const
	{
		return m_linear0.getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

// src: PC_PDB_2019 hkpJacobian1dBilateralUserTauSchema (m_jac, m_tau, m_damping)
class hkpJacobian1dBilateralUserTauSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_tau;
	float m_damping;
	float m_padding[2];
};

// src: PC_PDB_2019 hkpSolverInfo (hkpSolverInfo.h in Havok 2013.2, fields used here)
struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
};

struct hknpAtomSolverStep;

// src: PC_PDB_2019 hkpSolverElemTemp (hkpSolverElemTemp.h in Havok 2013.2)
struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

// src: PC_PDB_2019 `anonymous'::hknpVelocityAccumulator
namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;
	};
}

// src: hkSolver::getLinearDv0UserTau / applyImpulse (Havok constraint solver, hknpConstraintAtomSolver.obj inlined helpers)
namespace hkSolver
{
	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(const hkp1Lin2AngJacobian& jac, const VEL& mA, const VEL& mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping, const hkSimdFloat32& customRhs)
	{
		hkVector4f vel4;
		{
			hkVector4f linVelA; linVelA.setSub(mA.m_linearVel, mA.m_sumLinearVel);
			hkVector4f angVelA; angVelA.setSub(mA.m_angularVel, mA.m_sumAngularVel);
			hkVector4f linVelB; linVelB.setSub(mB.m_linearVel, mB.m_sumLinearVel);
			hkVector4f angVelB; angVelB.setSub(mB.m_angularVel, mB.m_sumAngularVel);
			hkVector4f c; c.setSub(linVelA, linVelB);
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			c.mul(jac.m_linear0);
			a.add(b);
			vel4.setAdd(a, c);
		}
		hkVector4f svel4;
		{
			hkVector4f linVelA = mA.m_sumLinearVel;
			hkVector4f angVelA = mA.m_sumAngularVel;
			hkVector4f linVelB = mB.m_sumLinearVel;
			hkVector4f angVelB = mB.m_sumAngularVel;
			hkVector4f c; c.setSub(linVelA, linVelB);
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			c.mul(jac.m_linear0);
			a.add(b);
			svel4.setAdd(a, c);
		}
		const hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		svel4.mul(ru);
		vel4.mul(damping);
		hkVector4f dv; dv.setAdd(svel4, vel4);
		const hkSimdFloat32 rhsUpdate = dv.horizontalAdd3();
		return customRhs * tau - rhsUpdate;
	}

	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getLinearDv0UserTau(const hkp1Lin2AngJacobian& jac, const VEL& mA, const VEL& mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping)
	{
		return getLinearDv0UserTauWithCustomRhs(jac, mA, mB, info, tau, damping, jac.getRhsSr());
	}

	template<class VEL>
	__forceinline void applyImpulse(const hkSimdFloat32& imp, const hkp1Lin2AngJacobian& jac, VEL& mA, VEL& mB, hkpSolverElemTemp& sr)
	{
		hkVector4f impA; impA.setMul(imp, mA.m_invMasses);
		hkVector4f impB; impB.setMul(imp, mB.m_invMasses);
		hkVector4f impLinA; impLinA.setBroadcast<3>(impA);
		hkVector4f impLinB; impLinB.setBroadcast<3>(impB);
		impLinA.mul(jac.m_linear0);
		impLinB.mul(jac.m_linear0);
		mA.m_linearVel.add3clobberW(impLinA);
		mB.m_linearVel.sub3clobberW(impLinB);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 s; s.load<1>(&sr.m_impulseApplied);
		mA.m_angularVel.add3clobberW(impA);
		mB.m_angularVel.add3clobberW(impB);
		s = s + imp;
		s.store<1>(&sr.m_impulseApplied);
	}
}

namespace hknpAtomSolverFunctions
{
	template<class VEL, class INFO, class STEP>
	void solve1dBilateralUserTau(const INFO& info, const STEP& temp, const hkpJacobian1dBilateralUserTauSchema& schema, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict temps);

	template<>
	void solve1dBilateralUserTau<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep&, const hkpJacobian1dBilateralUserTauSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 tau; tau.load<1>(&schema.m_tau);
		hkSimdFloat32 damping; damping.load<1>(&schema.m_damping);
		const hkSimdFloat32 dv = hkSolver::getLinearDv0UserTau(schema.m_jac, *mA, *mB, info, tau, damping);
		const hkSimdFloat32 impulse = schema.m_jac.getEffMassSr() * dv;
		hkSolver::applyImpulse(impulse, schema.m_jac, *mA, *mB, temps[0]);
	}
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dBilateralUserTau
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4ae0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1070
namespace ns_hknpAtomSolverFunctions_solve1dBilateralWithImpulseLimit {
struct hkpSolverInfo;
struct hknpAtomSolverStep;

struct hkpSolverElemTemp
{
    float m_impulseApplied;
};

namespace
{
    // Field names inferred from the velocity updates.
    struct hknpVelocityAccumulator
    {
        hkVector4f linearVelocity;
        hkVector4f angularVelocity;
        hkVector4f invMasses;
    };
}

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    template <class Accumulator>
    hkSimdFloat32 getLinearDv0(const Accumulator* mA, const Accumulator* mB) const
    {
        hkVector4f linear, angular;
        linear.setSub(mA->linearVelocity, mB->linearVelocity);
        linear.mul(m_linear0);
        angular.setMul(m_angular[0], mA->angularVelocity);
        angular.addMul(m_angular[1], mB->angularVelocity);
        angular.add(linear);
        return m_linear0.getComponent<3>() - angular.horizontalAdd<3>();
    }

    hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }

    template <class Accumulator>
    void applyImpulse(hkSimdFloat32Parameter impulse, Accumulator* mA, Accumulator* mB) const
    {
        hkVector4f scaleA, scaleB;
        scaleA.setMul(mA->invMasses, impulse);
        scaleB.setMul(mB->invMasses, impulse);
        mA->linearVelocity.addMul(scaleA.getComponent<3>(), m_linear0);
        mB->linearVelocity.subMul(scaleB.getComponent<3>(), m_linear0);
        mB->angularVelocity.addMul(scaleB, m_angular[1]);
        mA->angularVelocity.addMul(scaleA, m_angular[0]);
    }
};

class hkpJacobian1dBilateralSchema
{
public:
    hkp1Lin2AngJacobian m_jac;
};

namespace hknpAtomSolverFunctions
{
    template <class Accumulator, class SolverInfo, class SolverStep>
    void solve1dBilateralWithImpulseLimit(const SolverInfo& info, const SolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps);

    // src: PC_PDB_2019 0x1417a4ae0
    template <>
    void solve1dBilateralWithImpulseLimit<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep& temp,
        const hkpJacobian1dBilateralSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
        hkpSolverElemTemp* __restrict temps)
    {
        const hkSimdFloat32 vel = schema.m_jac.getLinearDv0(mA, mB);
        hkSimdFloat32 impulse = vel * schema.m_jac.getEffMassSr();
        hkSimdFloat32 applied;
        applied.load<1>(&temps->m_impulseApplied);
        const hkSimdFloat32 limit = schema.m_jac.getUserValueSr();
        const hkSimdFloat32 minImpulse = -limit - applied;
        const hkSimdFloat32 maxImpulse = limit - applied;
        impulse.setMax(minImpulse, impulse);
        impulse.setMin(maxImpulse, impulse);
        schema.m_jac.applyImpulse(impulse, mA, mB);
        applied.add(impulse);
        applied.store<1>(&temps->m_impulseApplied);
    }
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dBilateralWithImpulseLimit

// @f4 0x1417a4bf0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1510
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solve1dFriction {
// src: PC_PDB_2019 0x1417a4bf0, hknpConstraintAtomSolver.obj (layouts, params, locals, inlined helpers)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkp1Lin2AngJacobian (hkpJacobianElement.h in Havok 2013.2, getRhsSr/getEffMassSr)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const
	{
		return m_linear0.getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

// src: PC_PDB_2019 hkpJacobian1dFrictionSchema (m_jac, m_maxImpulse)
class hkpJacobian1dFrictionSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_maxImpulse;
	float m_padding[3];
};

class hknpSimulationThreadContext;
struct hkpSolverInfo;
struct hknpAtomSolverStep;
class hkpSolverResults;

// src: PC_PDB_2019 hkpSolverElemTemp (hkpSolverElemTemp.h in Havok 2013.2)
struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

// src: PC_PDB_2019 `anonymous'::hknpVelocityAccumulator
namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;
	};
}

// src: hkSolver::getLinearDv0 / applyImpulse (Havok constraint solver, hknpConstraintAtomSolver.obj inlined helpers)
namespace hkSolver
{
	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getLinearDv0(const hkp1Lin2AngJacobian& jac, const VEL& mA, const VEL& mB, const INFO&)
	{
		hkVector4f a; a.setSub(mA.m_linearVel, mB.m_linearVel);
		hkVector4f b; b.setMul(mA.m_angularVel, jac.m_angular[0]);
		hkVector4f c; c.setMul(mB.m_angularVel, jac.m_angular[1]);
		a.mul(jac.m_linear0);
		b.add(c);
		b.add(a);
		const hkSimdFloat32 vel = b.horizontalAdd3();
		const hkSimdFloat32 dv = jac.getRhsSr() - vel;
		return dv;
	}

	template<class VEL>
	__forceinline void applyImpulse(const hkSimdFloat32& imp, const hkp1Lin2AngJacobian& jac, VEL& mA, VEL& mB, hkpSolverElemTemp& sr)
	{
		hkVector4f impA; impA.setMul(imp, mA.m_invMasses);
		hkVector4f impB; impB.setMul(imp, mB.m_invMasses);
		hkVector4f impLinA; impLinA.setBroadcast<3>(impA);
		hkVector4f impLinB; impLinB.setBroadcast<3>(impB);
		impLinA.mul(jac.m_linear0);
		impLinB.mul(jac.m_linear0);
		mA.m_linearVel.add3clobberW(impLinA);
		mB.m_linearVel.sub3clobberW(impLinB);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 s; s.load<1>(&sr.m_impulseApplied);
		mA.m_angularVel.add3clobberW(impA);
		mB.m_angularVel.add3clobberW(impB);
		s = s + imp;
		s.store<1>(&sr.m_impulseApplied);
	}
}

namespace hknpAtomSolverFunctions
{
	template<class VEL, class INFO, class STEP>
	void solve1dFriction(const hknpSimulationThreadContext* tl, const INFO& info, const STEP& temp, const hkpJacobian1dFrictionSchema& schema, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut);

	template<>
	void solve1dFriction<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hknpSimulationThreadContext*, const hkpSolverInfo& info, const hknpAtomSolverStep&, const hkpJacobian1dFrictionSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict)
	{
		hkSimdFloat32 imp0;
		hkSimdFloat32 fimp0;
		hkSimdFloat32 maxImpulse;
		const hkSimdFloat32 dv0 = hkSolver::getLinearDv0(schema.m_jac, *mA, *mB, info);
		imp0 = schema.m_jac.getEffMassSr() * dv0;
		fimp0.setAbs(imp0);
		maxImpulse.load<1>(&schema.m_maxImpulse);
		if (fimp0 > maxImpulse)
		{
			hkSimdFloat32 factor; factor.setDiv(maxImpulse, fimp0);
			factor.store<1>(&temps[1].m_usedImpulseFactor);
			imp0.setFlipSign(maxImpulse, imp0);
		}
		else
		{
			temps[1].m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyImpulse(imp0, schema.m_jac, *mA, *mB, temps[0]);
	}
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dFriction
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4d30  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:85
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpAtomSolverFunctions_solve1dLinLimits {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

struct hkpSolverInfo;
struct hknpAtomSolverStep;

struct hkpSolverElemTemp
{
    union
    {
        hkReal m_impulseApplied;
        hkReal m_usedImpulseFactor;
    };
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    template <typename Accumulator>
    __forceinline const hkSimdFloat32 getLinearDv0(const Accumulator& mA, const Accumulator& mB) const
    {
        hkVector4f linear;
        linear.setSub(mA.m_linearVel, mB.m_linearVel);
        linear.mul(m_linear0);
        hkVector4f sum;
        sum.setMul(m_angular[1], mB.m_angularVel);
        sum.addMul(m_angular[0], mA.m_angularVel);
        sum.add(linear);
        return m_linear0.getComponent<3>() - sum.horizontalAdd<3>();
    }

    __forceinline const hkSimdFloat32 getEffMassSr() const
    {
        return m_angular[0].getComponent<3>();
    }

    template <typename Accumulator>
    __forceinline void applyImpulse(hkSimdFloat32Parameter impulse, Accumulator& mA, Accumulator& mB) const
    {
        // Q14: copy-then-mul and linear updates before angular updates match the original register coloring and chaining.
        hkVector4f impulseA = mA.m_invMasses;
        impulseA.mul(impulse);
        hkVector4f impulseB = mB.m_invMasses;
        impulseB.mul(impulse);
        mA.m_linearVel.addMul(impulseA.getComponent<3>(), m_linear0);
        mB.m_linearVel.subMul(impulseB.getComponent<3>(), m_linear0);
        mA.m_angularVel.addMul(impulseA, m_angular[0]);
        mB.m_angularVel.addMul(impulseB, m_angular[1]);
    }
};

class hkpJacobian1dLinearLimitsSchema
{
public:
    hkp1Lin2AngJacobian m_jac;
    hkReal m_minRhs;
    hkReal m_maxRhs;
    hkReal m_padding[2];
};

namespace
{
    class hknpVelocityAccumulator
    {
    public:
        hkVector4f m_linearVel;
        hkVector4f m_angularVel;
        hkVector4f m_invMasses;
    };
}

namespace hknpAtomSolverFunctions
{
    // src: PC_PDB_2019 0x1417a4d30
    template <typename Accumulator, typename SolverInfo, typename SolverStep>
    void solve1dLinLimits(const SolverInfo& info, const SolverStep& temp, const hkpJacobian1dLinearLimitsSchema& schema,
        Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
    {
        // Q14: local references to *mA/*mB break the xmm0/xmm2 tie in getLinearDv0.
        Accumulator& accA = *mA;
        Accumulator& accB = *mB;

        hkSimdFloat32 negAppliedImpulse;
        negAppliedImpulse.load<1>(&temps->m_impulseApplied);
        negAppliedImpulse = -negAppliedImpulse;

        const hkSimdFloat32 dv = schema.m_jac.getLinearDv0(accA, accB);

        hkSimdFloat32 minRhs;
        minRhs.load<1>(&schema.m_minRhs);
        hkSimdFloat32 impulse = (dv - minRhs) * schema.m_jac.getEffMassSr();
        if (impulse > negAppliedImpulse)
        {
            schema.m_jac.applyImpulse(impulse, accA, accB);
            hkSimdFloat32 appliedImpulse;
            appliedImpulse.load<1>(&temps->m_impulseApplied);
            appliedImpulse.add(impulse);
            appliedImpulse.store<1>(&temps->m_impulseApplied);
        }

        hkSimdFloat32 maxRhs;
        maxRhs.load<1>(&schema.m_maxRhs);
        impulse = (dv - maxRhs) * schema.m_jac.getEffMassSr();
        if (impulse < negAppliedImpulse)
        {
            schema.m_jac.applyImpulse(impulse, accA, accB);
            hkSimdFloat32 appliedImpulse;
            appliedImpulse.load<1>(&temps->m_impulseApplied);
            appliedImpulse.add(impulse);
            appliedImpulse.store<1>(&temps->m_impulseApplied);
        }
    }

    template void solve1dLinLimits<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info,
        const hknpAtomSolverStep& temp, const hkpJacobian1dLinearLimitsSchema& schema,
        hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps);
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dLinLimits
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417a4ee0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1638
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpAtomSolverFunctions_solve1dLinearMotor {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS


struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
	float m_contactRestingVelocity;
	unsigned char m_deactivationInfo[192];
	float m_deltaTime;
	float m_invDeltaTime;
	int m_numSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_invNumSteps;
	hkBool m_forceCoherentConstraintOrderingInSolver;
	unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
	unsigned char m_deactivationIntegrateCounter;
	float m_maxConstraintViolationSqrd;
};

struct hknpSolverStep
{
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	hkUint32 m_flags;
	hkUint32 unk24;
	hkUint32 unk28;
	hkUint32 unk2C;
};

class hknpJacobianHeaderSchema;
struct hknpAtomSolverStep : public hknpSolverStep
{
	const hknpJacobianHeaderSchema* m_headerSchema;
};

struct hkpSolverElemTemp
{
	hkFloat32 m_impulseApplied;
	hkFloat32 m_usedImpulseFactor;
};


struct hkp1dMotorSolverInfo
{
	hkFloat32 m_maxImpulsePerSubstep;
	hkFloat32 m_minImpulsePerSubstep;
	hkFloat32 m_motorVelocity;
	hkFloat32 m_tau;
	hkFloat32 m_damping;
};

class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const
	{
		return m_linear.getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

class hkpJacobian1dLinearMotorSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	hkp1dMotorSolverInfo m_motorSolverInfo;
	hkFloat32 m_padding[3];
};


namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;

		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
		__forceinline hkVector4f getSumLinearVel() const { return m_sumLinearVel; }
	};
}

namespace hkSolver
{
	template <typename Acc, typename Info>
	hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(
		const hkp1Lin2AngJacobian& jac,
		const Acc* mA,
		const Acc* mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping,
		const hkSimdFloat32& rhs)
	{
		hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		// Q14: A's velocities and B's linear velocity read through local references, B's angular velocity through
		// the pointer, and c built by copy-then-sub: this colours the angular chains as in the game (B in xmm0,
		// A in xmm4) and reloads mA before mB.
		const Acc& accA = *mA;
		const Acc& accB = *mB;
		hkVector4f angVelA;
		angVelA.setSub(accA.m_angularVel, accA.m_sumAngularVel);
		hkVector4f angVelB;
		angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
		hkVector4f a2;
		a2.setMul(angVelA, jac.m_angular[0]);
		hkVector4f b2;
		b2.setMul(angVelB, jac.m_angular[1]);
		hkVector4f vel4;
		vel4.setAdd(a2, b2);
		hkVector4f linVelB;
		linVelB.setSub(accB.m_linearVel, accB.m_sumLinearVel);
		hkVector4f linVelA;
		linVelA.setSub(accA.m_linearVel, accA.m_sumLinearVel);
		hkVector4f c = mA->getSumLinearVel();
		c.sub(mB->getSumLinearVel());
		c.mul(jac.m_linear);
		linVelA.sub(linVelB);
		linVelA.mul(jac.m_linear);
		vel4.add(linVelA);
		hkVector4f b;
		b.setMul(mB->getSumAngularVel(), jac.m_angular[1]);
		hkVector4f a;
		a.setMul(mA->getSumAngularVel(), jac.m_angular[0]);
		hkVector4f svel4;
		svel4.setAdd(a, b);
		svel4.add(c);
		svel4.mul(ru);
		vel4.mul(damping);
		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * rhs;
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template <typename Acc>
	__forceinline void applyImpulse(const hkp1Lin2AngJacobian& jac, Acc* mA, Acc* mB, hkSimdFloat32Parameter impulse)
	{
		// Q14: the linear updates before the angular ones give the game's store order.
		hkVector4f impulseA = mA->m_invMasses;
		impulseA.mul(impulse);
		hkVector4f impulseB = mB->m_invMasses;
		impulseB.mul(impulse);
		mA->m_linearVel.addMul(impulseA.getComponent<3>(), jac.m_linear);
		mB->m_linearVel.subMul(impulseB.getComponent<3>(), jac.m_linear);
		mA->m_angularVel.addMul(impulseA, jac.m_angular[0]);
		mB->m_angularVel.addMul(impulseB, jac.m_angular[1]);
	}
}

namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a4ee0
	template <typename Acc, typename Info, typename Step>
	void solve1dLinearMotor(const hknpSimulationThreadContext* tl, const Info& info, const Step& temp,
		const hkpJacobian1dLinearMotorSchema& schema, Acc* __restrict mA, Acc* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		const hkp1dMotorSolverInfo& motorInfo = schema.m_motorSolverInfo;
		// Q14: tau is loaded up front; the other motor values are loaded where they are first used, which places their
		// loads at the first free register as in the game.
		hkSimdFloat32 motorTau;
		motorTau.load<1>(&motorInfo.m_tau);
		hkSimdFloat32 motorVelocity;
		motorVelocity.load<1>(&motorInfo.m_motorVelocity);
		hkSimdFloat32 customAngularRhs = motorVelocity * temp.m_frictionRhsFactor + schema.m_jac.getRhsSr();
		hkSimdFloat32 motorDamping;
		motorDamping.load<1>(&motorInfo.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, motorTau, motorDamping, customAngularRhs);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImpulsePerSubstep;
		maxImpulsePerSubstep.load<1>(&motorInfo.m_maxImpulsePerSubstep);
		hkSimdFloat32 minImpulsePerSubstep;
		minImpulsePerSubstep.load<1>(&motorInfo.m_minImpulsePerSubstep);

		// Q14: the factor is stored inside each branch; the else branch stores the constant as a plain float.
		hkSimdFloat32 factor;
		if (impulse > maxImpulsePerSubstep)
		{
			factor.setDiv(maxImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = maxImpulsePerSubstep;
		}
		else if (impulse < minImpulsePerSubstep)
		{
			factor.setDiv(minImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = minImpulsePerSubstep;
		}
		else
		{
			temps->m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyImpulse(schema.m_jac, mA, mB, impulse);
		hkSimdFloat32 appliedImpulse;
		appliedImpulse.load<1>(&temps->m_impulseApplied);
		appliedImpulse.add(impulse);
		appliedImpulse.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dLinearMotor<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hknpSimulationThreadContext* tl,
		const hkpSolverInfo& info, const hknpAtomSolverStep& temp, const hkpJacobian1dLinearMotorSchema& schema,
		hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut);
}
}   // namespace ns_hknpAtomSolverFunctions_solve1dLinearMotor
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417a5ca0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:986
extern void hknpAtomSolverFunctions_getFuturePositions(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpAtomSolverFunctions_solveDeformableAngConstraint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpAtomSolverFunctions_solveDeformableAngConstraintNpStub(uint64_t solverInfo,uint64_t temp,int64_t schema,uint64_t mA, uint64_t mB,uint64_t temps)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hknpAtomSolverFunctions_getFuturePositions((uint64_t)(solverInfo), (uint64_t)(mA), (uint64_t)(schema + 0x80), (uint64_t)(schema + 0xa0), (uint64_t)(mB), (uint64_t)(schema + 0x90), (uint64_t)(schema + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  hknpAtomSolverFunctions_solveDeformableAngConstraint((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(schema), (uint64_t)(mA), (uint64_t)(mB), (uint64_t)(temps));
  return;
}

// @f4 0x1417a5d40  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:777
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solveDeformableLinConstraint {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpSolverElemTemp {
    float m_impulseApplied;
};

namespace {
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invInertia;
};
}

static __forceinline void _multiply(const hkVector4f& diag, const hkVector4f& offDiag,
                                            const hkVector4f& v, hkVector4f& result)
{
    result.setMul(diag, v);
    hkVector4f next, previous;
    next.setPermutation<hkVectorPermutation::YZXW>(v);
    previous.setMul(offDiag, v);
    previous.setPermutation<hkVectorPermutation::ZXYW>(previous);
    result.addMul(offDiag, next);
    result.add(previous);
}

class hkpDeformableLinSchema {
public:
    hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
    hkVector4f m_pivotA, m_pivotB;
    hkVector4f m_offsetA, m_offsetB;

    __forceinline hkSimdFloat32 getArmLengthA() const { return m_pivotA.getComponent<3>(); }
    __forceinline hkSimdFloat32 getArmLengthB() const { return m_pivotB.getComponent<3>(); }
    __forceinline hkSimdFloat32 getErp() const { return m_ultimateStrengthOffDiag.getComponent<3>(); }

    __forceinline void computeMaxImpulse(const hkVector4f& error, hkVector4f& limit) const
    {
        hkSimdFloat32 length2 = error.lengthSquared<3>();
        hkSimdFloat32 invLength = length2.sqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>();
        hkVector4f direction;
        direction.setMul(error, invLength);
        direction.setSelect(length2.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()),
                            direction, hkVector4f::getConstant<HK_QUADREAL_1000>());
        hkSymmetricMatrix3f yieldStrength, ultimateStrength;
        hkSimdFloat32 length = length2 * invLength;
        hkVector4f yield, ultimate;
        hkSimdFloat32 extension = length - m_offsetA.getComponent<3>();
        yieldStrength.m_diag = m_yieldStrengthDiag;
        ultimateStrength.m_diag = m_ultimateStrengthDiag;
        ultimateStrength.m_offDiag = m_ultimateStrengthOffDiag;
        yieldStrength.m_offDiag = m_yieldStrengthOffDiag;
        _multiply(yieldStrength.m_diag, yieldStrength.m_offDiag, direction, yield);
        yield.setAbs(yield);
        _multiply(ultimateStrength.m_diag, ultimateStrength.m_offDiag, direction, ultimate);
        ultimate.setAbs(ultimate);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        hkSimdFloat32 ratio;
        ratio.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(length, m_offsetB.getComponent<3>());
        ratio.sub(m_ultimateStrengthDiag.getComponent<3>());
        ratio.setMax(ratio, zero);
        ratio.zeroIfFalse(extension.greaterZero());
        limit.setInterpolate(yield, ultimate, ratio);
    }
};

static __forceinline void _solve(const hkSymmetricMatrix3f& K, const hkVector4f& error,
                                       const hkVector4f& limit, hkVector4f& impulse)
{
    hkVector4f diagAbs, offAbs;
    diagAbs.setAbs(K.m_diag);
    offAbs.setAbs(K.m_offDiag);
    diagAbs.setMax(diagAbs, offAbs);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(diagAbs.horizontalMax<3>());
    hkSymmetricMatrix3f scaled;
    scaled.m_offDiag.setMul(K.m_offDiag, scale);
    scaled.m_diag.setMul(K.m_diag, scale);

    // The independent off-diagonal elements are xy, yz and zx.
    hkVector4f detProducts, diagPrev, offNext, offPrev;
    detProducts.setPermutation<hkVectorPermutation::YZXW>(scaled.m_diag);
    diagPrev.setPermutation<hkVectorPermutation::ZXYW>(scaled.m_diag);
    offNext.setPermutation<hkVectorPermutation::YZXW>(scaled.m_offDiag);
    offPrev.setPermutation<hkVectorPermutation::ZXYW>(scaled.m_offDiag);
    hkVector4f diagPair, offPair, offSquare;
    diagPair.setMul(detProducts, diagPrev);
    offSquare.setMul(offNext, offNext);
    offPair.setMul(offPrev, offNext);
    // The cyclic diagonal is dead once diagPair holds its product. Accumulate the determinant here.
    detProducts.setMul(offPair, scaled.m_offDiag);
    detProducts.add(detProducts);
    detProducts.addMul(diagPair, scaled.m_diag);
    hkVector4f invDiag, invOff;
    hkSymmetricMatrix3f inverse;
    invDiag.setSub(diagPair, offSquare);
    invOff.setSubMul(offPair, diagPrev, scaled.m_offDiag);
    hkSimdFloat32 determinant = detProducts.getComponent<0>() - offSquare.dot<3>(scaled.m_diag);
    hkSimdFloat32 magnitude, invDet;
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    magnitude.setAbs(determinant);
    invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(magnitude.greater(epsilon));
    invDet.mul(scale);

    inverse.m_diag.setMul(invDiag, invDet);
    inverse.m_offDiag.setMul(invOff, invDet);
    hkVector4f current;
    _multiply(inverse.m_diag, inverse.m_offDiag, error, current);

    hkVector4f inverseDiagonal, lower;
    inverseDiagonal.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(K.m_diag);
    lower.setNeg<3>(limit);
    for (int iter = 3; iter >= 0; --iter) {
        hkVector4f adjacent, next;
        adjacent.setMul(K.m_offDiag, current);
        adjacent.setPermutation<hkVectorPermutation::ZXYW>(adjacent);
        next.setPermutation<hkVectorPermutation::YZXW>(current);
        adjacent.addMul(next, K.m_offDiag);
        current.setSub(error, adjacent);
        current.mul(inverseDiagonal);
        current.setMin(current, limit);
        current.setMax(current, lower);
    }
    impulse = current;
}

namespace hknpAtomSolverFunctions {
extern void computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB,
    const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA,
    const hkVector4f& invInertiaB, hkSymmetricMatrix3f& outK, hkMatrix3f& UA, hkMatrix3f& UB);

template <class Accumulator>
void solveDeformableLinConstraint(const hkQTransform&, const hkQTransform&, const hkpDeformableLinSchema&,
    Accumulator* __restrict, Accumulator* __restrict, hkpSolverElemTemp* __restrict);

// src: PC_PDB_2019 0x1417a5d40
template <>
void solveDeformableLinConstraint<hknpVelocityAccumulator>(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB,
    const hkpDeformableLinSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
    hkpSolverElemTemp* __restrict temps)
{
    hkQuaternionf qB = coreToWorldB.m_rotation;
    hkQuaternionf qA = coreToWorldA.m_rotation;
    hkQuaternionf rotA, rotB;
    rotA = qA;
    rotB = qB;
    hkVector4f vWorldArmA, vWorldArmB, armA, armB;
    vWorldArmA._setRotatedDir(qA, schema.m_pivotA);
    armA = vWorldArmA;
    vWorldArmB._setRotatedDir(qB, schema.m_pivotB);
    armB = vWorldArmB;
    hkSymmetricMatrix3f K;
    hkMatrix3f UA, UB;
    computeInverseVirtualMass3D(rotA, rotB, armA, armB, mA->m_invInertia, mB->m_invInertia, K, UA, UB);

    hkVector4f vLinError, vMaxLinImpulse;
    vLinError.setSub(vWorldArmB, vWorldArmA);
    vLinError.add(coreToWorldB.m_translation);
    vLinError.sub(coreToWorldA.m_translation);
    schema.computeMaxImpulse(vLinError, vMaxLinImpulse);
    hkVector4f vPivotOffsetA, vPivotOffsetB;
    vPivotOffsetA._setRotatedDir(qA, schema.m_offsetA);
    vPivotOffsetB._setRotatedDir(qB, schema.m_offsetB);
    vLinError.sub(vPivotOffsetA);
    vLinError.sub(vPivotOffsetB);
    vLinError.mul(schema.getErp());

    hkVector4f vAngImpulseA, vAngImpulseB;
    _solve(K, vLinError, vMaxLinImpulse, vLinError);
    const hkSimdFloat32 y = vLinError.getComponent<1>();
    const hkSimdFloat32 x = vLinError.getComponent<0>();
    const hkSimdFloat32 z = vLinError.getComponent<2>();
    vAngImpulseA.setMul(x, UA.getColumn<0>());
    vAngImpulseA.addMul(y, UA.getColumn<1>());
    vAngImpulseA.addMul(z, UA.getColumn<2>());
    vAngImpulseB.setMul(x, UB.getColumn<0>());
    vAngImpulseB.addMul(y, UB.getColumn<1>());
    vAngImpulseB.addMul(z, UB.getColumn<2>());
    vAngImpulseA.mul(schema.getArmLengthA());
    vAngImpulseB.mul(schema.getArmLengthB());
    hkVector4f impApplied;
    impApplied.load<3, HK_IO_BYTE_ALIGNED>(&temps->m_impulseApplied);
    impApplied.add(vLinError);
    hkVector4f deltaA;
    deltaA.setMul(mA->m_invInertia, vAngImpulseA);
    hkVector4f deltaB;
    deltaB.setMul(mB->m_invInertia, vAngImpulseB);
    impApplied.store<3, HK_IO_BYTE_ALIGNED>(&temps->m_impulseApplied);
    mA->m_angularVel.add(deltaA);
    mB->m_angularVel.sub(deltaB);
    mA->m_linearVel.addMul(vLinError, mA->m_invInertia.getComponent<3>());
    mB->m_linearVel.subMul(vLinError, mB->m_invInertia.getComponent<3>());
}

}
}   // namespace ns_hknpAtomSolverFunctions_solveDeformableLinConstraint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a6440  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:966
extern void hknpAtomSolverFunctions_getFuturePositions(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void hknpAtomSolverFunctions_solveDeformableLinConstraint(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpAtomSolverFunctions_solveDeformableLinConstraintNpStub(uint64_t solverInfo,uint64_t temp,int64_t schema,uint64_t mA, uint64_t mB,uint64_t temps)
{
  uint8_t buffer48 [32];
  uint8_t buffer28 [32];

  hknpAtomSolverFunctions_getFuturePositions((uint64_t)(solverInfo), (uint64_t)(mA), (uint64_t)(schema + 0x80), (uint64_t)(schema + 0xa0), (uint64_t)(mB), (uint64_t)(schema + 0x90), (uint64_t)(schema + 0xb0), (uint64_t)(buffer28), (uint64_t)(buffer48));
  hknpAtomSolverFunctions_solveDeformableLinConstraint((uint64_t)(buffer28), (uint64_t)(buffer48), (uint64_t)(schema), (uint64_t)(mA), (uint64_t)(mB), (uint64_t)(temps));
  return;
}

// @f4 0x1417a64e0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:327
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solveLinear3D_hknpVelocityAccumulator_restrict {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS


namespace {
class hknpVelocityAccumulator {
  public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
};
} // namespace

namespace hknpAtomSolverFunctions {

static __forceinline void _computeCrossMul(hkVector4f arm, hkMatrix3f columns, hkMatrix3f &out) {
    hkVector4f armYZX, armZXY;
    armYZX.setPermutation<hkVectorPermutation::YZXW>(arm);
    armZXY.setPermutation<hkVectorPermutation::ZXYW>(arm);

    const hkVector4f &axis0 = columns.getColumn<0>();
    const hkVector4f &axis1 = columns.getColumn<1>();
    const hkVector4f &axis2 = columns.getColumn<2>();

    hkVector4f y0, y1, y2, z0, z1, z2;
    y0.setPermutation<hkVectorPermutation::YZXW>(axis0);
    y1.setPermutation<hkVectorPermutation::YZXW>(axis1);
    y2.setPermutation<hkVectorPermutation::YZXW>(axis2);
    z0.setPermutation<hkVectorPermutation::ZXYW>(axis0);
    z1.setPermutation<hkVectorPermutation::ZXYW>(axis1);
    z2.setPermutation<hkVectorPermutation::ZXYW>(axis2);
    z0.mul(armYZX);
    z1.mul(armYZX);
    z2.mul(armYZX);

    out.getColumn<0>().setSubMul(z0, armZXY, y0);
    out.getColumn<1>().setSubMul(z1, armZXY, y1);
    out.getColumn<2>().setSubMul(z2, armZXY, y2);
}

static __forceinline void angularEntry(const hkVector4f &a, const hkVector4f &aOther,
                                       const hkVector4f &b, const hkVector4f &bOther,
                                       hkVector4f invIA, hkVector4f invIB,
                                       hkVector4f &entry) {
    hkVector4f left, right;
    left.setMul(a, aOther);
    right.setMul(b, bOther);
    left.mul(invIA);
    right.mul(invIB);
    entry.setAdd(left, right);
}

static __forceinline void computeAngularInverseMass(hkVector4f invIA, hkVector4f invIB,
                                                    const hkMatrix3f &UA, const hkMatrix3f &UB, hkMatrix3f &K) {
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
    last.m_quad = _mm_add_ps(yy.m_quad, yz.m_quad);
    first.m_quad = _mm_add_ps(xz.m_quad, first.m_quad);
    last.m_quad = _mm_add_ps(zz.m_quad, last.m_quad);
    hkVector4f middle;
    middle.m_quad = _mm_unpacklo_ps(last.m_quad, last.m_quad);
    middle.setComponent<0>(first.getComponent<1>());
    hkVector4f third = last;
    third.setComponent<0>(first.getComponent<2>());
    K.setCols(first, middle, third);
}

// Both accumulator arguments use the same concrete specialization of computeInverseVirtualMass3D.
// @f4-second-body 0x1417a3370
void computeInverseVirtualMass3D(
    const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
    const hkQuaternionf &rotA, const hkQuaternionf &rotB,
    const hkVector4f &localArmDirA, const hkVector4f &localArmDirB,
    const hknpVelocityAccumulator *__restrict mA, const hknpVelocityAccumulator *__restrict mB,
    hkMatrix3f &outK, hkMatrix3f &UA, hkMatrix3f &UB) {
    hkVector4f dA, dB;
    dA = localArmDirA;
    dB = localArmDirB;

    hkVector4f invIA, invIB;
    invIA = mA->m_invMasses;
    invIB = mB->m_invMasses;
    hkSimdFloat32 invMassAB = invIA.getComponent<3>() + invIB.getComponent<3>();
    hkSimdFloat32 armLenA = dA.getComponent<3>();
    hkSimdFloat32 armLenB = dB.getComponent<3>();
    invIA.mul(armLenA * fA);
    invIB.mul(armLenB * fB);

    hkMatrix3f tmpA, tmpB;
    _computeCrossMul(dA, axes, tmpA);
    _computeCrossMul(dB, axes, tmpB);

    hkQuaternionf invRotA, invRotB;
    invRotA.setInverse(rotA);
    invRotB.setInverse(rotB);
    UA.setMul(invRotA, tmpA);
    UB.setMul(invRotB, tmpB);

    hkMatrix3f K;
    computeAngularInverseMass(invIA, invIB, UA, UB, K);
    K.addDiagonal(invMassAB);
    outK = K;
}

template <class AccumulatorPtr>
void solveLinear3D(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                   const hkVector4f &armDirA, const hkVector4f &armDirB, const hkVector4f &bias,
                   const hkSimdFloat32 &maxLinearImpulse, const hkSimdFloat32 &maxAngularImpulse,
                   const hkQuaternionf &rotA, const hkQuaternionf &rotB, AccumulatorPtr &regA,
                   AccumulatorPtr &regB, hkpSolverElemTemp *__restrict temps,
                   const hkSimdFloat32 &impulseMultiplier);
typedef hknpVelocityAccumulator *__restrict AccumulatorPtr;
static __forceinline void applyLinearImpulse(hknpVelocityAccumulator *__restrict a,
                                             hknpVelocityAccumulator *__restrict b, const hkVector4f &world,
                                             const hkVector4f &angA, const hkVector4f &angB) {
    hkVector4f torqueA;
    torqueA.setMul(angA, a->m_invMasses);
    hkVector4f torqueB;
    torqueB.setMul(angB, b->m_invMasses);
    a->m_angularVel.add(torqueA);
    b->m_angularVel.sub(torqueB);
    const hkSimdFloat32 invMassA = a->m_invMasses.getComponent<3>();
    const hkSimdFloat32 invMassB = b->m_invMasses.getComponent<3>();
    hkVector4f dvA;
    dvA.setMul(invMassA, world);
    hkVector4f dvB;
    dvB.setMul(invMassB, world);
    a->m_linearVel.add(dvA);
    b->m_linearVel.sub(dvB);
}
// src: PC_PDB_2019 0x1417a64e0
template <>
void solveLinear3D<AccumulatorPtr>(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                                   const hkVector4f &armDirA, const hkVector4f &armDirB,
                                   const hkVector4f &bias, const hkSimdFloat32 &maxLinearImpulse,
                                   const hkSimdFloat32 &maxAngularImpulse, const hkQuaternionf &rotA,
                                   const hkQuaternionf &rotB, AccumulatorPtr &regA, AccumulatorPtr &regB,
                                   hkpSolverElemTemp *__restrict temps,
                                   const hkSimdFloat32 &impulseMultiplier) {
    hkMatrix3f K, UA, UB;
    computeInverseVirtualMass3D(axes, fA, fB, rotA, rotB, armDirA, armDirB, regA, regB, K, UA, UB);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(K.getColumn<0>().getComponent<0>());
    scale.setMax(scale, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setMin(scale, hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());
    K.mul(scale);
    hkVector4f vFullLambda;
    K.solveSymmetric(bias, vFullLambda);
    vFullLambda.mul(scale);
    vFullLambda.mul(impulseMultiplier);
    hkVector4f vLinLambda, vAngLambda;
    vLinLambda.setClampedToMaxLength(vFullLambda, maxLinearImpulse);
    vAngLambda.setClampedToMaxLength(vFullLambda, maxAngularImpulse);
    hkVector4f vLinImpulse, vLocalAngImpulseA, vLocalAngImpulseB;
    vLinImpulse._setRotatedDir(axes, vLinLambda);
    vLocalAngImpulseA._setRotatedDir(UA, vAngLambda);
    vLocalAngImpulseB._setRotatedDir(UB, vAngLambda);
    vLocalAngImpulseA.mul(fA);
    vLocalAngImpulseB.mul(fB);
    hkVector4f impApplied;
    impApplied.load<3>(&temps->m_impulseApplied);
    impApplied.add(vFullLambda);
    applyLinearImpulse(regA, regB, vLinImpulse, vLocalAngImpulseA, vLocalAngImpulseB);
    impApplied.store<3>(&temps->m_impulseApplied);
}
} // namespace hknpAtomSolverFunctions
}   // namespace ns_hknpAtomSolverFunctions_solveLinear3D_hknpVelocityAccumulator_restrict
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a6960  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1154
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpAtomSolverFunctions_solvePulley {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
struct hkpSolverInfo;
struct hknpAtomSolverStep;

class hkp2Lin2AngJacobian
{
public:
	hkVector4f m_linear[2];
	hkVector4f m_angular[2];

	// Q14: by-value accessor keeps m_angular[0] from creating a CSE reload copy in applyImpulse2Lin2Ang.
	__forceinline hkVector4f getAngular0() const
	{
		return m_angular[0];
	}

	__forceinline hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

class hkpJacobian1dPulleySchema
{
public:
	hkp2Lin2AngJacobian m_jac;
};


namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hknpAtomSolverFunctions
{
	template <class VelocityAccumulator>
	__forceinline hkSimdFloat32 getDv2Lin2Ang(
		const hkp2Lin2AngJacobian& jac,
		const VelocityAccumulator* __restrict mA,
		const VelocityAccumulator* __restrict mB)
	{
		hkVector4f vel;
		vel.setMul(mA->m_angularVel, jac.m_angular[0]);
		vel.addMul(jac.m_angular[1], mB->m_angularVel);

		hkVector4f linVel;
		linVel.setMul(jac.m_linear[0], mA->m_linearVel);
		linVel.subMul(jac.m_linear[1], mB->m_linearVel);

		vel.add(linVel);
		return jac.m_linear[0].getComponent<3>() - vel.horizontalAdd<3>();
	}

	template <class VelocityAccumulator>
	__forceinline void applyImpulse2Lin2Ang(
		const hkp2Lin2AngJacobian& jac,
		VelocityAccumulator* __restrict mA,
		VelocityAccumulator* __restrict mB,
		hkSimdFloat32Parameter impulse)
	{
		hkVector4f impA;
		impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB;
		impB.setMul(mB->m_invMasses, impulse);

		// Q14: linear updates before angular updates schedule mA->m_invMasses into xmm2 before mB->m_invMasses.
		mA->m_linearVel.addMul(jac.m_linear[0], impA.getComponent<3>());
		mB->m_linearVel.subMul(jac.m_linear[1], impB.getComponent<3>());
		mA->m_angularVel.addMul(impA, jac.getAngular0());
		mB->m_angularVel.addMul(jac.m_angular[1], impB);
	}

	template <class VelocityAccumulator, class SolverInfo, class SolverStep>
	void solvePulley(
		const SolverInfo& info,
		const SolverStep& solverTemp,
		const hkpJacobian1dPulleySchema& schema,
		VelocityAccumulator* __restrict mA,
		VelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a6960
	template <>
	void solvePulley<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(
		const hkpSolverInfo& info,
		const hknpAtomSolverStep& solverTemp,
		const hkpJacobian1dPulleySchema& schema,
		hknpVelocityAccumulator* __restrict mA,
		hknpVelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 dv = getDv2Lin2Ang(schema.m_jac, mA, mB);
		hkSimdFloat32 impulse = dv * schema.m_jac.getEffMassSr();
		applyImpulse2Lin2Ang(schema.m_jac, mA, mB, impulse);

		hkSimdFloat32 applied;
		applied.load<1>(&temps->m_impulseApplied);
		applied.add(impulse);
		applied.store<1>(&temps->m_impulseApplied);
	}
}
}   // namespace ns_hknpAtomSolverFunctions_solvePulley
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a73b0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:730
namespace ns_hknpAtomSolverFunctions_solveStableAngularConstraint3d {
struct __declspec(align(16)) Vec4
{
    float x;
    float y;
    float z;
    float w;
};

struct __declspec(align(16)) Future
{
    Vec4 v0;
    Vec4 v1;
};

struct hknpStableAngularSchema3d
{
    Vec4 m_data;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Vec4 m_worldComA;
    Vec4 m_worldComB;
    Vec4 m_coreFromWorldA;
    Vec4 m_coreFromWorldB;
};

void hknpAtomSolverFunctions_getFuturePositions(void* context, void* argument, Vec4* first, Vec4* second, void* fifth, Vec4* sixth, Vec4* seventh, Future* out1, Future* out2);
void hknpAtomSolverFunctions_solveQuatAngular3D_hknpVelocityAccumulator(Vec4* first, Vec4* second, void** third, void** fourth, Vec4* fifth, Vec4* sixth, void* seventh, void* eighth, void* ninth, Vec4* tenth);

// Solve the stable angular 3D constraint atom.
// src: PC_PDB_2019 0x1417a73b0
void hknpAtomSolverFunctions_solveStableAngularConstraint3d(void* solverInfo, void* temp, hknpStableAngularSchema3d* schema, void* mA, void* mB, void* temps)
{
    Future coreToWorldA;
    Future coreToWorldB;
    hknpAtomSolverFunctions_getFuturePositions(solverInfo, mA, &schema->m_worldComA, &schema->m_coreFromWorldA, mB, &schema->m_worldComB, &schema->m_coreFromWorldB, &coreToWorldA, &coreToWorldB);

    Vec4 rotA = coreToWorldA.v0;
    Vec4 rotB = coreToWorldB.v0;

    Vec4 impulseMultiplier;
    __m128 source = _mm_load_ps(&schema->m_worldComA.x);
    __m128 wide = _mm_shuffle_ps(source, source, 0xff);
    __m128 other = _mm_load_ps(&schema->m_data.x);
    _mm_store_ps(&impulseMultiplier.x, wide);
    __m128 mixed = _mm_shuffle_ps(other, other, 0xaa);
    __m128 yBroadcast = _mm_shuffle_ps(other, other, 0x55);
    _mm_store_ps(&coreToWorldB.v0.x, mixed);
    _mm_store_ps(&coreToWorldA.v0.x, yBroadcast);

    hknpAtomSolverFunctions_solveQuatAngular3D_hknpVelocityAccumulator(&coreToWorldA.v0, &coreToWorldB.v0, &schema->unk10, &schema->unk20, &rotA, &rotB, mA, mB, temps, &impulseMultiplier);
}
}   // namespace ns_hknpAtomSolverFunctions_solveStableAngularConstraint3d

// @f4 0x1417a74c0  Havok/physics/constraintsolver/solve/hkpsolverfunction.hxx:1010
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpAtomSolverFunctions_solveStableBallSocket {
#define g_vectorfConstants g_vectorfConstants_2

struct hkpSolverInfo;
struct hknpAtomSolverStep;
struct hkpSolverElemTemp;
class hknpVelocityAccumulator;
class hknpStableBallSocketSchema {
public:
  hkVector4f m_data0, m_armVecA, m_armVecB, m_data1;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void hknpAtomSolverFunctions_getFuturePositions(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);
extern void hknpAtomSolverFunctions_solveLinear3D_hknpVelocityAccumulator_restrict(const hkMatrix3f &, const hkSimdFloat32 &,
                          const hkSimdFloat32 &, const hkVector4f &,
                          const hkVector4f &, const hkVector4f &,
                          const hkSimdFloat32 &, const hkSimdFloat32 &,
                          const hkQuaternionf &, const hkQuaternionf &,
                          hknpVelocityAccumulator *__restrict &,
                          hknpVelocityAccumulator *__restrict &,
                          hkpSolverElemTemp *__restrict, const hkSimdFloat32 &);
namespace hknpAtomSolverFunctions {
// src: PC_PDB_2019 0x1417a74c0
template <class Accumulator, class SolverInfo, class SolverStep>
void solveStableBallSocket(const SolverInfo &solverInfo, const SolverStep &temp,
                           const hknpStableBallSocketSchema &schema,
                           Accumulator &regA, Accumulator &regB,
                           hkpSolverElemTemp *__restrict temps) {
  hkQTransform coreToWorldA, coreToWorldB;
  hknpAtomSolverFunctions_getFuturePositions(solverInfo, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &coreToWorldA,
                &coreToWorldB);
  hkVector4f vArmA, vArmB;
  vArmA._setRotatedDir(coreToWorldA.getRotation(), schema.m_armVecA);
  vArmB._setRotatedDir(coreToWorldB.getRotation(), schema.m_armVecB);
  hkSimdFloat32 armLenA = schema.m_armVecA.getComponent<3>(),
                armLenB = schema.m_armVecB.getComponent<3>();
  hkVector4f vComAB, dA, dB, vError;
  vComAB.setSub(coreToWorldB.getTranslation(), coreToWorldA.getTranslation());
  dA.setMul(vArmA, armLenA);
  dB.setMul(vArmB, armLenB);
  vError.setSub(dB, dA);
  vError.add(vComAB);
  vError.mul(schema.m_data1.getComponent<0>());
  hkMatrix3f axes;
  axes.setIdentity();
  const hkSimdFloat32 fA = schema.m_data1.getComponent<2>(),
                      fB = schema.m_data1.getComponent<3>();
  vArmA.setXYZ_W(vArmA, armLenA);
  vArmB.setXYZ_W(vArmB, armLenB);
  const hkSimdFloat32 impulseMultiplier =
      schema.m_comAinWorld.getComponent<3>();
  hknpAtomSolverFunctions_solveLinear3D_hknpVelocityAccumulator_restrict(
      axes, fA, fB, vArmA, vArmB, vError, schema.m_data0.getComponent<2>(),
      schema.m_data1.getComponent<1>(), coreToWorldA.getRotation(),
      coreToWorldB.getRotation(), regA, regB, temps, impulseMultiplier);
}
template void solveStableBallSocket<hknpVelocityAccumulator *__restrict,
                                    hkpSolverInfo, hknpAtomSolverStep>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableBallSocketSchema &, hknpVelocityAccumulator *__restrict &,
    hknpVelocityAccumulator *__restrict &, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace ns_hknpAtomSolverFunctions_solveStableBallSocket
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417a7e40  Havok/common/base/math/matrix/hkmatrix3util.inl:198
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMatrix3UtilImpl_float_computeCrossProduct {
// hkMatrix3UtilImpl<float>::_computeCrossProduct  // src: PC_PDB_2019 0x1417a7e40
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Matrix/hkMatrix3Util.h and hkMatrix3Util.inl).
// Sets each column of matrixOut to the cross product of the same column of matrixIn with v.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.h (the one member this file defines); a private
// stand-in until include/ has the class
template <typename FT>
class hkMatrix3UtilImpl
{
public:
    static __forceinline void _computeCrossProduct(const typename hkRealTypes<FT>::Matrix3& matrixIn, typename hkRealTypes<FT>::VectorParameter v,
                                                   typename hkRealTypes<FT>::Matrix3& matrixOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix3Util.inl
template <typename FT>
__forceinline void hkMatrix3UtilImpl<FT>::_computeCrossProduct(const typename hkRealTypes<FT>::Matrix3& matrixIn, typename hkRealTypes<FT>::VectorParameter v,
                                                               typename hkRealTypes<FT>::Matrix3& matrixOut)
{
    const typename hkRealTypes<FT>::Scalar x = v.template getComponent<0>();
    const typename hkRealTypes<FT>::Scalar y = v.template getComponent<1>();
    const typename hkRealTypes<FT>::Scalar z = v.template getComponent<2>();

    // the three columns of the source matrix
    const typename hkRealTypes<FT>::Vector sc0 = matrixIn.template getColumn<0>();
    const typename hkRealTypes<FT>::Vector sc1 = matrixIn.template getColumn<1>();
    const typename hkRealTypes<FT>::Vector sc2 = matrixIn.template getColumn<2>();

    // each destination column is a difference of two scaled source columns
    typename hkRealTypes<FT>::Vector dc0;
    dc0.setMul(sc1, z);
    dc0.subMul(sc2, y);
    typename hkRealTypes<FT>::Vector dc1;
    dc1.setMul(sc2, x);
    dc1.subMul(sc0, z);
    typename hkRealTypes<FT>::Vector dc2;
    dc2.setMul(sc0, y);
    dc2.subMul(sc1, x);
    matrixOut.setCols(dc0, dc1, dc2);
}

template class hkMatrix3UtilImpl<float>;
}   // namespace ns_hkMatrix3UtilImpl_float_computeCrossProduct
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a7eb0  Havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.inl:73
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSymmetricMatrixUtilImpl_float_computeInverse {
// hkSymmetricMatrixUtilImpl<float>::_computeInverse  // src: PC_PDB_2019 0x1417a7eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Sets inverseOut to the inverse of the symmetric matrix origT, computed on a copy scaled by its largest element; a
// determinant below epsilon gives a zero matrix.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the one it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template class hkSymmetricMatrixUtilImpl<float>;
}   // namespace ns_hkSymmetricMatrixUtilImpl_float_computeInverse
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a7ff0  Havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.inl:42
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkSymmetricMatrixUtilImpl_float_computeInverseBasisTransform {
// hkSymmetricMatrixUtilImpl<float>::_computeInverseBasisTransform  // src: PC_PDB_2019 0x1417a7ff0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Sets mtxOut to Transpose(R) * Diag(vD) * R, the symmetric matrix of R's basis scaled by the diagonal vD.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the one member this file
// defines); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _computeInverseBasisTransform(const typename hkRealTypes<FT>::Matrix3& R, typename hkRealTypes<FT>::VectorParameter vD,
                                                            typename hkRealTypes<FT>::SymmetricMatrix3& mtxOut);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverseBasisTransform(const typename hkRealTypes<FT>::Matrix3& R, typename hkRealTypes<FT>::VectorParameter vD,
                                                                                typename hkRealTypes<FT>::SymmetricMatrix3& mtxOut)
{
    // the columns of R
    const typename hkRealTypes<FT>::Vector c0 = R.template getColumn<0>();
    const typename hkRealTypes<FT>::Vector c1 = R.template getColumn<1>();
    const typename hkRealTypes<FT>::Vector c2 = R.template getColumn<2>();

    typename hkRealTypes<FT>::Vector dc0; dc0.setMul(c0, vD);
    typename hkRealTypes<FT>::Vector dc1; dc1.setMul(c1, vD);
    typename hkRealTypes<FT>::Vector dc2; dc2.setMul(c2, vD);

    hkVector4UtilImpl<FT>::dot3_3vs3(dc0, c0, dc1, c1, dc2, c2, mtxOut.m_diag);
    hkVector4UtilImpl<FT>::dot3_3vs3(dc0, c1, dc1, c2, dc2, c0, mtxOut.m_offDiag);
}

template class hkSymmetricMatrixUtilImpl<float>;
}   // namespace ns_hkSymmetricMatrixUtilImpl_float_computeInverseBasisTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a81d0  Havok/common/base/math/symmetricmatrix/hksymmetricmatrix3util.inl:130
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
// Bind the Havok constant tables to the game's data symbols.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// hkSymmetricMatrixUtilImpl<float>::_solve  // src: PC_PDB_2019 0x1417a81d0
// Solves mtx * x = b by inverting the symmetric matrix and multiplying.
void hkSymmetricMatrixUtilImpl_float_solve(const hkSymmetricMatrix3Impl<float>& mtx, const hkVector4f& b, hkVector4f& solutionOut)
{
	// Largest absolute matrix element; scale by its reciprocal first.
	hkVector4f d;
	d.setAbs(mtx.m_diag);
	hkVector4f od;
	od.setAbs(mtx.m_offDiag);
	d.setMax(d, od);
	hkSimdFloat32 pivot = d.horizontalMax<3>();

	hkSimdFloat32 invPivot;
	invPivot.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

	hkVector4f d_xyz;
	d_xyz.setMul(invPivot, mtx.m_diag);
	hkVector4f od_xyz;
	od_xyz.setMul(invPivot, mtx.m_offDiag);
	hkVector4f d_yzx;
	d_yzx.setPermutation<hkVectorPermutation::YZXW>(d_xyz);
	hkVector4f d_zxy;
	d_zxy.setPermutation<hkVectorPermutation::ZXYW>(d_xyz);
	hkVector4f diag;
	diag.setMul(d_yzx, d_zxy);
	hkVector4f det;
	det.setMul(d_xyz, diag);

	hkVector4f od_yzx;
	od_yzx.setPermutation<hkVectorPermutation::YZXW>(od_xyz);
	hkVector4f od_zxy;
	od_zxy.setPermutation<hkVectorPermutation::ZXYW>(od_xyz);
	hkVector4f od_yzx_Sq;
	od_yzx_Sq.setMul(od_yzx, od_yzx);
	diag.sub(od_yzx_Sq);

	hkVector4f offDiag;
	offDiag.setMul(od_yzx, od_zxy);
	hkVector4f offDiagProd;
	offDiagProd.setMul(od_xyz, offDiag);
	det.m_quad = _mm_add_ps(det.m_quad, _mm_add_ps(offDiagProd.m_quad, offDiagProd.m_quad));
	offDiag.subMul(d_zxy, od_xyz);

	hkSimdFloat32 determinant = det.getComponent<0>() - d_xyz.dot<3>(od_yzx_Sq);
	hkSimdFloat32 absDet;
	absDet.setAbs(determinant);
	hkSimdFloat32 invDet;
	invDet.setReciprocal(determinant);
	invDet.zeroIfFalse(absDet.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
	invDet.mul(invPivot);

	hkSymmetricMatrix3Impl<float> inv;
	inv.m_diag.setMul(diag, invDet);
	inv.m_offDiag.setMul(offDiag, invDet);

	// inv * b
	hkVector4f tmp0;
	tmp0.setMul(inv.m_diag, b);
	hkVector4f tmp1;
	tmp1.setMul(inv.m_offDiag, b);
	hkVector4f tmp2;
	tmp2.setPermutation<hkVectorPermutation::YZXW>(b);
	tmp1.setPermutation<hkVectorPermutation::ZXYW>(tmp1);
	tmp0.addMul(inv.m_offDiag, tmp2);
	solutionOut.setAdd(tmp0, tmp1);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1417a83c0  Havok/common/base/container/commandstream/hkCommandStream.inl:25
namespace ns_hkBlockStreamCommandWriter_allocBuffer {
// src: Havok 2014.1.0 SDK, Common/Base/Container/CommandStream/hkCommandStream.h and hkCommandStream.inl,
// Common/Base/Container/BlockStream/hkBlockStream.h and hkBlockStream.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseBlock.h and hkBlockStreamBaseBlock.inl,
// Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h and hkBlockStreamBaseIterators.inl,
// Common/Base/Object/hkBaseObject.h, Common/Base/Object/hkReferencedObject.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/hkBaseTypes.h

typedef unsigned char hkUchar;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef signed __int64 hkLong;

template <typename TYPE>
inline TYPE* hkAddByteOffset(TYPE* base, hkLong offset)
{
    return reinterpret_cast<TYPE*>(reinterpret_cast<hkUlong>(base) + offset);
}




namespace hkBlockStreamBase
{
    class Stream;

    struct Block
    {
    public:
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
        };

        void* begin();

    protected:
        hkUint32 m_numElementsAndBytesUsed;

    public:
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        hkUchar m_data[BLOCK_DATA_SIZE];
    };

    inline void* Block::begin()
    {
        return m_data;
    }

    class Writer
    {
    public:
        void advance(int numBytes);
        void* reserveBytes(int numBytes);

    protected:
        // src: PC_PDB_2019 0x14175e7b0
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;

    protected:
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
    };

    inline void Writer::advance(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        int numElements = m_currentBlockNumElems + 1;

        m_currentByteLocation = nextLocation;
        m_currentBlockNumElems = numElements;
    }

    inline void* Writer::reserveBytes(int numBytes)
    {
        int nextLocation = m_currentByteLocation + numBytes;
        if (nextLocation <= Block::BLOCK_DATA_SIZE)
        {
            return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
        }
        else
        {
            return allocateAndAccessNewBlock();
        }
    }
}

template <typename T>
class hkBlockStream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        T* reserve(int numBytes);
    };
};

template <typename T>
inline T* hkBlockStream<T>::Writer::reserve(int numBytes)
{
    return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
}


class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    // src: PC_PDB_2019 0x1417a83c0
    void* allocBuffer(int size);

public:
    hkBlockStream<hkCommand>::Writer m_writer;
};

// src: PC_PDB_2019 0x1417a83c0 (function name)
void* hkBlockStreamCommandWriter::allocBuffer(int size)
{
    size = (size + 15) & ~15;
    void* data = m_writer.reserve(size);
    m_writer.advance(size);
    return data;
}
}   // namespace ns_hkBlockStreamCommandWriter_allocBuffer

// @f4 0x1417a8460  Havok/physics/physics/dynamics/simulation/hknpSimulationThreadContext.inl:37
namespace ns_hknpSimulationThreadContext_beginCommand {
class hkCommand;
struct hkBlockStreamBase {
    struct Block {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint8_t m_data[0xfe0];   // 20
    };
    class Writer {
    public:
        void* reserve(int numBytes) {
            int loc = m_currentByteLocation;
            if (loc + numBytes <= 0xfe0)
                return &m_currentBlock->m_data[loc];
            return allocateAndAccessNewBlock();
        }
        void advance(int numBytes) {
            m_currentByteLocation += numBytes;
            m_numElementsInCurrentBlock++;
        }
    protected:
        void* allocateAndAccessNewBlock();
    public:
        void* m_blockStream;               // 00
        Block* m_currentBlock;             // 08
        int m_currentByteLocation;         // 10
        int m_numElementsInCurrentBlock;   // 14
    };
};
struct hkBlockStreamCommandWriter {
    void* m_vtable;   // 00
    void* m_unk08;    // 08
    hkBlockStreamBase::Writer m_writer;   // 10
};
class hknpSimulationThreadContext {
public:
    hkCommand* beginCommand(int size) const;
    uint64_t m_world_m_storage;
    uint64_t m_qualities_m_storage;
    uint64_t unk10;
    uint64_t m_materials_m_storage;
    uint64_t unk20;
    uint64_t m_motionProperties_m_storage;
    uint64_t m_modifierManager_m_storage;
    uint64_t m_shapeTagCodec_m_storage;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t m_deactivationData_m_storage;
    uint64_t m_solverStepInfo_m_storage;
    uint64_t m_deactivationStepInfo_m_storage;
    uint64_t m_cellIdxToGlobalSolverId_m_storage;
    uint64_t m_spaceSplitterData_m_storage;
    uint64_t unk268;
    uint64_t m_tempAllocator_m_storage;
    uint64_t m_heapAllocator_m_storage;
    uint64_t m_jacobianAllocator_m_storage;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t m_commandBlockStream_m_allocator;
    uint64_t unk2a8;
    uint64_t m_commandBlockStream_m_blockStreamPpu;
    uint64_t unk2b8;
    uint64_t m_commandBlockStream_m_blocks_m_data;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    hkBlockStreamCommandWriter* m_commandWriter;   // 3a0
};

// src: PC_PDB_2019 0x1417a8460
hkCommand* hknpSimulationThreadContext::beginCommand(int size) const {
    hkBlockStreamBase::Writer& w = m_commandWriter->m_writer;
    size = (size + 15) & ~15;
    hkCommand* cmd = static_cast<hkCommand*>(w.reserve(size));
    w.advance(size);
    return cmd;
}
}   // namespace ns_hknpSimulationThreadContext_beginCommand

// @f4 0x1417a84c0  Havok/physics/constraintsolver/jacobian/hkpstableschemas.inl:209
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpDeformableAngSchema_computeMaxImpulse {
// hkpDeformableAngSchema::computeMaxImpulse  // src: PC_PDB_2019 0x1417a84c0
// Written after the Havok 2014.1.0 SDK (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl and .h).
// Maximum angular impulse of a deformable constraint about a rotation axis: the yield impulse while the rotation is
// within the initial angle, blending toward the ultimate impulse as the angle grows past the tau toward the maximum
// angle, and the yield impulse alone otherwise.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and .inl (the one member used);
// a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
    {
        typename hkRealTypes<FT>::Vector tmp0;     tmp0.setMul(t.m_diag, vIn);
        typename hkRealTypes<FT>::Vector tmp1;     tmp1.setMul(t.m_offDiag, vIn);
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);

        tmp0.addMul(t.m_offDiag, tmp2);
        vOut.setAdd(tmp0, tmp1);
    }
};

// src: PDB 1.10.155 (class, member and method names, the layout; the four quaternion members are a gap named by its
// offset); a private stand-in until include/ has the class
class hkpDeformableAngSchema
{
public:
    void computeMaxImpulse(const hkVector4f& vRotationAxis, hkVector4f& vMaxAngImpulseOut) const;

    const hkSimdReal getCosInitialAngle() const { return m_ultimateStrengthDiag.getComponent<3>(); }
    const hkSimdReal getCosMaxAngle() const { return m_ultimateStrengthOffDiag.getComponent<3>(); }
    const hkSimdReal getTau() const { return m_yieldStrengthDiag.getComponent<3>(); }

    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
    unsigned char unknown040[0x40];
};

void hkpDeformableAngSchema::computeMaxImpulse(const hkVector4f& vRotationAxis, hkVector4f& vMaxAngImpulseOut) const
{
    const hkSimdReal sinHalfSq = vRotationAxis.lengthSquared<3>();
    const hkSimdReal invSinHalf = sinHalfSq.sqrtInverse();
    hkVector4f u;
    u.setMul(invSinHalf, vRotationAxis);
    u.setSelect(sinHalfSq.greater(hkSimdReal::getConstant<HK_QUADREAL_EPS_SQRD>()), u, hkVector4f::getConstant<HK_QUADREAL_1000>());

    const hkSimdReal cosA = hkSimdReal::getConstant<HK_QUADREAL_1>() - (sinHalfSq + sinHalfSq);
    const hkSimdReal cosA0 = getCosInitialAngle();
    const hkSimdReal cosAMax = getCosMaxAngle();
    const hkSimdReal sinHalfAMaxSq = (hkSimdReal::getConstant<HK_QUADREAL_1>() - cosAMax) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();

    hkSymmetricMatrix3f yl;
    yl.m_diag = m_yieldStrengthDiag;
    yl.m_offDiag = m_yieldStrengthOffDiag;
    hkSymmetricMatrix3f ul;
    ul.m_diag = m_ultimateStrengthDiag;
    ul.m_offDiag = m_ultimateStrengthOffDiag;

    hkVector4f yieldImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(yl, u, yieldImpulse);
    yieldImpulse.setAbs(yieldImpulse);
    hkVector4f ultimateImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(ul, u, ultimateImpulse);
    ultimateImpulse.setAbs(ultimateImpulse);

    hkSimdReal angleFactor;
    angleFactor.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(sinHalfSq, sinHalfAMaxSq);
    angleFactor.setMax(angleFactor - getTau(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    angleFactor.zeroIfFalse(cosA.less(cosA0));

    vMaxAngImpulseOut.setInterpolate(yieldImpulse, ultimateImpulse, angleFactor);
}
}   // namespace ns_hkpDeformableAngSchema_computeMaxImpulse
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a8680  Havok/physics/constraintsolver/jacobian/hkpstableschemas.inl:177
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpDeformableLinSchema_computeMaxImpulse {
// hkpDeformableLinSchema::computeMaxImpulse  // src: PC_PDB_2019 0x1417a8680
// Written after the Havok 2014.1.0 SDK (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl and .h).
// Maximum impulse of a deformable linear constraint along a movement direction: the yield impulse below the yield
// distance, blending toward the ultimate impulse as the distance error grows past the tau, and none while the
// constraint has not been stretched.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and .inl (the one member used);
// a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    static __forceinline void _multiply(const typename hkRealTypes<FT>::SymmetricMatrix3& t, typename hkRealTypes<FT>::VectorParameter vIn, typename hkRealTypes<FT>::Vector& vOut)
    {
        typename hkRealTypes<FT>::Vector tmp0;     tmp0.setMul(t.m_diag, vIn);
        typename hkRealTypes<FT>::Vector tmp1;     tmp1.setMul(t.m_offDiag, vIn);
        typename hkRealTypes<FT>::Vector tmp2;
        tmp2.template setPermutation<hkVectorPermutation::YZXW>(vIn);
        tmp1.template setPermutation<hkVectorPermutation::ZXYW>(tmp1);

        tmp0.addMul(t.m_offDiag, tmp2);
        vOut.setAdd(tmp0, tmp1);
    }
};

// src: PDB 1.10.155 (class, member and method names, the layout); a private stand-in until include/ has the class
class hkpDeformableLinSchema
{
public:
    void computeMaxImpulse(const hkVector4f& vMovementDir, hkVector4f& vMaxLinImpulseOut) const;

    const hkSimdReal getInitialDistance() const { return m_offsetA.getComponent<3>(); }
    const hkSimdReal getMaxDistance() const { return m_offsetB.getComponent<3>(); }
    const hkSimdReal getTau() const { return m_ultimateStrengthDiag.getComponent<3>(); }

    hkVector4f m_yieldStrengthDiag;
    hkVector4f m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag;
    hkVector4f m_ultimateStrengthOffDiag;
    hkVector4f m_pivotA;
    hkVector4f m_pivotB;
    hkVector4f m_offsetA;
    hkVector4f m_offsetB;
};

void hkpDeformableLinSchema::computeMaxImpulse(const hkVector4f& vMovementDir, hkVector4f& vMaxLinImpulseOut) const
{
    const hkSimdReal dSq = vMovementDir.lengthSquared<3>();
    const hkSimdReal invD = dSq.sqrtInverse();
    hkVector4f vDir;
    vDir.setMul(invD, vMovementDir);
    vDir.setSelect(dSq.greater(hkSimdReal::getConstant<HK_QUADREAL_EPS_SQRD>()), vDir, hkVector4f::getConstant<HK_QUADREAL_1000>());

    const hkSimdReal d = dSq * invD;
    const hkSimdReal d0 = getInitialDistance();
    const hkSimdReal dErr = d - d0;

    hkSymmetricMatrix3f y;
    y.m_diag = m_yieldStrengthDiag;
    y.m_offDiag = m_yieldStrengthOffDiag;
    hkSymmetricMatrix3f u;
    u.m_diag = m_ultimateStrengthDiag;
    u.m_offDiag = m_ultimateStrengthOffDiag;

    hkVector4f yieldImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(y, vDir, yieldImpulse);
    yieldImpulse.setAbs(yieldImpulse);
    hkVector4f ultimateImpulse;
    hkSymmetricMatrixUtilImpl<float>::_multiply(u, vDir, ultimateImpulse);
    ultimateImpulse.setAbs(ultimateImpulse);

    hkSimdReal distScale;
    distScale.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(d, getMaxDistance());
    distScale.setMax(distScale - getTau(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    distScale.zeroIfFalse(dErr.greaterZero());

    vMaxLinImpulseOut.setInterpolate(yieldImpulse, ultimateImpulse, distScale);
}
}   // namespace ns_hkpDeformableLinSchema_computeMaxImpulse
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a8f50  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver.cpp:457
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_ExportAccumulators_use {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: reasoned layout for the packed solver velocities and inverse inertia and mass
class __declspec(align(16)) hknpSolverVelocity
{
public:
    hkFloat32 m_linearVelocity[3];
    hkFloat32 m_angularVelocity[3];
    hkHalf m_invMasses[4];

    const hkVector4f& angularTailAndInverseMasses() const
    {
        return *reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]);
    }
};

// src: reasoned layout for the packed sums of linear and angular velocity
class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    hkFloat32 m_linearVelocity[3];
    hkFloat32 m_angularVelocity[3];
};

namespace
{
// src: reasoned names for the unpacked velocities and solver sums of each body
class hknpVelocityAccumulator
{
public:
    enum VelocityComponent
    {
        Linear,
        Angular,
        NumComponents
    };

    hkVector4f m_velocity[NumComponents];
    hkVector4f m_inverseInertiaAndMass;
    hkVector4f m_sum[NumComponents];

    __forceinline void load(const hknpSolverVelocity& velocity, const hknpSolverSumVelocity& sum)
    {
        m_velocity[Linear].load<4>(velocity.m_linearVelocity);
        m_velocity[Angular].load<4, HK_IO_NATIVE_ALIGNED>(velocity.m_angularVelocity);
        m_velocity[Angular].zeroComponent<3>();
        hkHalf8Util::unpackSecond(velocity.angularTailAndInverseMasses(), m_inverseInertiaAndMass);

        m_sum[Linear].load<4>(sum.m_linearVelocity);
        m_sum[Angular].load<4, HK_IO_NATIVE_ALIGNED>(sum.m_angularVelocity);
        m_sum[Angular].zeroComponent<3>();
    }

    __forceinline void simpleLastIntegrate(hkVector4fParameter integrateFactor, hkSimdFloat32Parameter lastIntegFactor)
    {
        // Q14: Retain the old sums in local vectors during integration.
        hkVector4f linearSum = m_sum[Linear];
        hkVector4f linearDelta;
        linearDelta.setSub(m_velocity[Linear], linearSum);
        linearSum.addMul(linearDelta, integrateFactor);
        m_sum[Linear] = linearSum;

        hkVector4f angularSum = m_sum[Angular];
        hkVector4f angularDelta;
        angularDelta.setSub(m_velocity[Angular], angularSum);
        angularDelta.mul(integrateFactor);
        angularDelta.add(angularSum);
        // Q14: Read the integrated linear sum before writing the angular sum.
        const hkVector4f integratedLinear = m_sum[Linear];
        angularDelta.store<4>(&m_sum[Angular](0));
        m_sum[Linear].setMul(lastIntegFactor, integratedLinear);
        // Q14: Scale the stored angular components together.
        hkVector4f scaledAngular;
        scaledAngular.load<4>(&lastIntegFactor.m_real.m128_f32[0]);
        hkVector4f storedAngular;
        storedAngular.load<4>(&m_sum[Angular](0));
        scaledAngular.mul(storedAngular);
        scaledAngular.store<4>(&m_sum[Angular](0));
    }
};

// src: PC_PDB_2019 0x1417a8f50
struct ExportAccumulators
{
    // src: reasoned names for the two bodies and the cached accumulators
    const hknpSolverVelocity* m_velocities[2];
    const hknpSolverSumVelocity* m_velocitySums[2];
    hknpVelocityAccumulator m_accumulators[2];
    hkBool m_used;

    void use(const hknpSolverInfo& npInfo, const hkSimdFloat32& lastIntegFactor);
};

// src: PC_PDB_2019 0x1417a8f50
void ExportAccumulators::use(const hknpSolverInfo& npInfo, const hkSimdFloat32& lastIntegFactor)
{
    if (m_used)
    {
        return;
    }

    const hknpSolverVelocity* velocityA = m_velocities[0];
    const hknpSolverSumVelocity* sumA = m_velocitySums[0];
    m_used = true;

    m_accumulators[0].load(*velocityA, *sumA);
    // Q14: Reuse the difference vector between the linear and angular updates.
    hknpVelocityAccumulator& first = m_accumulators[0];
    const int linear = hknpVelocityAccumulator::Linear;
    const int angular = hknpVelocityAccumulator::Angular;
    hkVector4f delta;
    delta.setSub(first.m_velocity[linear], first.m_sum[linear]);
    delta.mul(npInfo.m_integrateVelocityFactor);
    delta.add(first.m_sum[linear]);
    first.m_sum[linear] = delta;

    hkVector4f angularSum = first.m_sum[angular];
    delta.setSub(first.m_velocity[angular], angularSum);
    delta.mul(npInfo.m_integrateVelocityFactor);
    delta.add(angularSum);
    // Q14: Read the integrated linear sum before writing the angular sum.
    const hkVector4f integratedLinear = first.m_sum[linear];
    delta.store<4>(&first.m_sum[angular](0));

    first.m_sum[linear].setMul(lastIntegFactor, integratedLinear);
    // Q14: Scale the stored angular components together.
    hkVector4f scaledAngular;
    scaledAngular.load<4>(&lastIntegFactor.m_real.m128_f32[0]);
    hkVector4f storedAngular;
    storedAngular.load<4>(&first.m_sum[angular](0));
    scaledAngular.mul(storedAngular);
    scaledAngular.store<4>(&first.m_sum[angular](0));

    const hknpSolverVelocity* velocityB = m_velocities[1];
    const hknpSolverSumVelocity* sumB = m_velocitySums[1];
    m_accumulators[1].load(*velocityB, *sumB);
    m_accumulators[1].simpleLastIntegrate(npInfo.m_integrateVelocityFactor, lastIntegFactor);
}
}
}   // namespace ns_ExportAccumulators_use
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a90f0  Havok/common/base/types/hkBaseTypes.h:868
namespace ns_hkPadSpu_hknpSolverVelocity_val {
// src: PC_PDB_2019 0x1417a90f0  hkPadSpu<hknpSolverSumVelocity const*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpSolverVelocity_val

// @f4 0x1417a9100  Havok/common/base/types/hkBaseTypes.h:868
namespace ns_hkPadSpu_hknpSolverSumVelocity_val {
// src: PC_PDB_2019 0x1417a9100  hkPadSpu<hknpSolverSumVelocity const*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpSolverSumVelocity_val

// @f4 0x1417a9110  Havok/common/base/math/vector/sse/hkssesimdreal.inl:351
void hkSimdFloat32_zeroIfTrue(__m128* dst, const __m128* src)
{
    *dst = _mm_andnot_ps(*src, *dst);
}
