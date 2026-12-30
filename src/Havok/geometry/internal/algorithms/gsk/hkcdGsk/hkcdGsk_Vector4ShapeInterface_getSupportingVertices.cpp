#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"

// A position with a 16-bit id in .w.
// src: Havok 2014.1.0 Geometry/Internal/Types/hkcdVertex.h (class hkcdVertex); PC_PDB_2019
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline const hkcdVertex& operator=( const hkcdVertex& p ) { assign(p); return *this; }
		__forceinline void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGskBase
{
// Interface the GSK algorithm queries for support vertices. src: PC_PDB_2019
class ShapeInterface
{
public:
	virtual ~ShapeInterface();
};
}

// A point cloud given as vertices padded to a multiple of four. src: PC_PDB_2019
struct hkcdGsk_Vector4Shape
{
	const hkcdVertex* m_vertices;
	int m_numVertices;
};

// src: PC_PDB_2019
struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
	virtual void getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA,
		const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut,
		hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const;
};

// Furthest vertices of two point clouds along directionA (A) and -directionA (B, in B's space).
// src: Havok 2014.1.0 Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl:294 (hkcdSupportingVertexPoints2), verbatim
__forceinline void hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	hkVector4Parameter directionA, const hkTransform& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4* __restrict vertexBinAOut)
{
	hkVector4 negDir; negDir.setNeg<4>(directionA);
	hkVector4 directionB; directionB._setRotatedInverseDir(aTb.getRotation(), negDir);

	hk4xVector4 bestVertA; bestVertA.moveLoad(fvA);
	hk4xVector4 bestVertB; bestVertB.moveLoad(fvB);

	hk4xSingle directionAVec; directionAVec.setVector(directionA);
	hk4xSingle directionBVec; directionBVec.setVector(directionB);

	hk4xReal bestDotA; bestDotA.setDot<3>(directionAVec, bestVertA);
	hk4xReal bestDotB; bestDotB.setDot<3>(directionBVec, bestVertB);

	fvA += 4;
	fvB += 4;

	int a = numVerticesA - 4;
	int b = numVerticesB - 4;

	int maxNum = hkMath::min2(a, b);

	while (maxNum > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xVector4 vertB; vertB.moveLoad(fvB);

		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);

		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);

		hk4xMask compA; dotA.greater(bA, compA);
		hk4xMask compB; dotB.greater(bB, compB);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while (a > 0)
	{
		hk4xVector4 vertA; vertA.moveLoad(fvA);
		hk4xReal dotA; dotA.setDot<3>(directionAVec, vertA);
		hk4xVector4 bA; bA.setBroadcast(bestDotA);
		hk4xMask compA; dotA.greater(bA, compA);

		bestDotA.setSelect(compA, dotA, bestDotA);
		bestVertA.setSelect(compA, vertA, bestVertA);

		fvA += 4;
		a -= 4;
	}

	while (b > 0)
	{
		hk4xVector4 vertB; vertB.moveLoad(fvB);
		hk4xReal dotB; dotB.setDot<3>(directionBVec, vertB);
		hk4xVector4 bB; bB.setBroadcast(bestDotB);
		hk4xMask compB; dotB.greater(bB, compB);
		bestDotB.setSelect(compB, dotB, bestDotB);
		bestVertB.setSelect(compB, vertB, bestVertB);

		fvB += 4;
		b -= 4;
	}

	hkVector4 bestA;
	{
		hkVector4Comparison cmp1gt0 = bestDotA.getReal<1>().greater(bestDotA.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotA.getReal<3>().greater(bestDotA.getReal<2>());

		hkSimdReal bestDotA01; bestDotA01.setSelect(cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>());
		hkVector4 bestVertA01; bestVertA01.setSelect(cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>());
		hkSimdReal bestDotA23; bestDotA23.setSelect(cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>());
		hkVector4 bestVertA23; bestVertA23.setSelect(cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>());

		hkVector4Comparison a01GTa23 = bestDotA01.greater(bestDotA23);
		bestA.setSelect(a01GTa23, bestVertA01, bestVertA23);
	}
	hkVector4 bestB;
	{
		hkVector4Comparison cmp1gt0 = bestDotB.getReal<1>().greater(bestDotB.getReal<0>());
		hkVector4Comparison cmp3gt2 = bestDotB.getReal<3>().greater(bestDotB.getReal<2>());

		hkSimdReal bestDotB01; bestDotB01.setSelect(cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>());
		hkVector4 bestVertB01; bestVertB01.setSelect(cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>());
		hkSimdReal bestDotB23; bestDotB23.setSelect(cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>());
		hkVector4 bestVertB23; bestVertB23.setSelect(cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>());

		hkVector4Comparison b01GTb23 = bestDotB01.greater(bestDotB23);
		bestB.setSelect(b01GTb23, bestVertB01, bestVertB23);
	}

	vertexBinAOut->_setTransformedPos(aTb, bestB);
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}

// src: PC_PDB_2019 0x14151a9b0
void hkcdGsk_Vector4ShapeInterface::getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA,
	const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const
{
	const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
	const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
	hkcdSupportingVertexPoints2(a->m_vertices, a->m_numVertices, b->m_vertices, b->m_numVertices,
		directionA, aTb, vertexAinAOut, vertexBinBOut, vertexBinAout);
}
