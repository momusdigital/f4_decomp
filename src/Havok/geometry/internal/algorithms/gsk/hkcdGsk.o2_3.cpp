// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdGsk
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x141517420  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:140
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdGskBase_findClosestTriangle {
// hkcdGskBase::findClosestTriangle  // src: PC_PDB_2019 0x141517420
// Written after the Havok 2014.1.0 SDK: the GSK implementation file is not shipped; the body follows the SDK's own
// compiled hkcdInternal.lib (statement order, calls and variable names of its debug build).
// For the tetrahedron 'tetra' and the point a0 (outside it), finds which of the three faces around the apex tetra[3]
// a0 is closest to, by the squared distances to their planes: returns 3 for the base triangle when a0 is inside its
// prism, -1 when a0 is too close to every face, the face's index when it is clearly the closest, and otherwise asks the
// slower backup search.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdGsk   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// src: PDB 1.10.155 (class and member names; the class layout is not needed here); a private stand-in until include/ has
// the class
class hkcdGskBase
{
	protected:

		static int __cdecl findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticOjbects );

		static int __cdecl findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign );
};

// src: PC_PDB_2019 0x1415178b0 (function name)
// @f4-second-body 0x1415178b0
// The backup search the game inlines here, written as its own function; src: Havok 2014.1.0 SDK, hkcdInternal.lib (variable records of hkcdGsk.obj)
__forceinline int __cdecl hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign )
{
	int ip = 1;
	int i = 2;

	int mask = oldDots.greaterEqualZero().getMask();

	for ( int in = 0; in < 3; ip = i, i = in, in++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( in ) & mask ) && ( hkVector4Comparison::getMaskForComponent( ip ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[in], tetra[i] );
			hkVector4 edge1; edge1.setSub( tetra[ip], tetra[i] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[i] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[i] );

			hkSimdReal da0 = diffA0.dot<3>( edge0 );
			hkSimdReal da1 = diffA0.dot<3>( edge1 );

			hkSimdReal dT0 = diffT3.dot<3>( edge0 );
			hkSimdReal dT1 = diffT3.dot<3>( edge1 );

			if ( ( da0 * dT1 ).isLess( da1 * dT0 ) )
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( ip );
			}
			else
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( in );
			}
		}
	}

	if ( mask & hkVector4ComparisonMask::MASK_XYZ ) return hkVector4Comparison_maskToFirstIndex[mask];

	return -1;
}

// src: Havok 2014.1.0 SDK, hkcdInternal.lib (variable records of hkcdGsk.obj)
int __cdecl hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticOjbects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticOjbects )
	{
		hkVector4 support; support.setCross( edge0, edge1 );
		hkVector4 dots;
		{
			hkVector4 pt0; pt0.setSub( a0, tetra[1] );
			hkVector4 pt1; pt1.setSub( a0, tetra[2] );
			hkVector4 pt2; pt2.setSub( a0, tetra[0] );
			hkVector4 n0; n0.setCross( pt0, edge0 );
			hkVector4 n1; n1.setCross( pt1, edge1 );
			hkVector4 n2; n2.setCross( pt2, edge2 );

			hkVector4Util::dot3_3vs3( n0, support, n1, support, n2, support, dots );
		}
		if ( !dots.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 ne0; ne0.setSub( tetra[3], tetra[0] );
	hkVector4 ne1; ne1.setSub( tetra[3], tetra[1] );
	hkVector4 ne2; ne2.setSub( tetra[3], tetra[2] );

	hkVector4 normal0; normal0.setCross( edge0, ne1 );
	hkVector4 normal1; normal1.setCross( edge1, ne2 );
	hkVector4 normal2; normal2.setCross( edge2, ne0 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );
	hkVector4 dots; hkVector4Util::dot3_3vs3( normal0, relA, normal1, relA, normal2, relA, dots );
	hkVector4 normalLengths2; hkVector4Util::dot3_3vs3( normal0, normal0, normal1, normal1, normal2, normal2, normalLengths2 );

	hkVector4Comparison isZero = normalLengths2.equalZero();

	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );

	hkVector4 dotsAbs; dotsAbs.setAbs( dots );
	hkVector4 dotsSquared; dotsSquared.setMul( dots, dotsAbs );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	hkSimdReal maxDistanceSquared; maxDistanceSquared.setFromFloat( 0.001f * 0.001f );

	if ( bestDot.isLess( maxDistanceSquared ) )
	{
		return -1;
	}

	hkSimdReal scale; scale.setFromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}

	hkVector4 dotsInMemory = dots;   // Q14: kept for the SDK's x86 bytes (the game's x64 bytes are the same without it; the PDB and the SDK's variable records list no such local)
	int bestTri = findClosestTriangleBackup( a0, tetra, dotsInMemory, sign );
	return bestTri;
}
}   // namespace ns_hkcdGskBase_findClosestTriangle
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14151c8e0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:524
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkcdGskBase_reduceDimension {
// src: PC_PDB_2019 0x14151c8e0, Geometry/Internal/Algorithms/Gsk/hkcdGskImpl.inl
// src: Havok 2014.1 Geometry/Internal/Types/hkcdVertex.h
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdGsk
#define HKMASKALIGN_SPECIAL_MEMBERS

extern const hkInt8 hkcdGskBase_maskToIndex[];
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_2[];
extern const hkFloat32 real_358637be;


// src: Havok 2014.1 Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// @f4-second-body 0x14151b7d0
__forceinline void hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, hkSimdReal& tOut, hkSimdReal& uOut )
{
	hkVector4 d12; d12.setSub( B, A );

	hkSimdReal R = dA.dot<3>( dB );
	hkSimdReal S1 = dA.dot<3>( d12 );
	hkSimdReal S2 = dB.dot<3>( d12 );
	const hkSimdReal D1 = dA.lengthSquared<3>();
	const hkSimdReal D2 = dB.lengthSquared<3>();

	const hkSimdReal eps = hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	hkSimdReal denom = D1 * D2 - R * R;
	denom.setMax( denom, eps );

	hkSimdReal invDenom; invDenom.setReciprocal( denom );
	hkSimdReal invD2; invD2.setReciprocal( D2 );
	hkSimdReal invD1; invD1.setReciprocal( D1 );

	hkSimdReal t;
	{
		// Q14: segment parameter numerator computed as t = S1 * D2 followed by t.subMul(S2, R) (statement split matching the listing's evaluation order; the single SDK expression costs 91 rows in the core).
		t = S1 * D2;
		t.subMul( S2, R );
		t.setClamped( t, hkSimdReal::getConstant<HK_QUADREAL_0>(), denom );
		t.mul( invDenom );
	}

	t.setSelect( denom.lessEqual( eps ), hkSimdReal::getConstant<HK_QUADREAL_1>(), t );

	hkSimdReal u;
	{
		u = t * ( invD2 * R ) - ( invD2 * S2 );
		u.setClampedZeroOne( u );
	}

	{
		t = u * ( invD1 * R ) + ( invD1 * S1 );
		t.setClampedZeroOne( t );
	}
	uOut = u;
	tOut = t;
}

// @f4-second-body 0x14151b530
__forceinline hkVector4Comparison hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut )
{
	hkSimdReal t, u;
	hkcdClosestPointSegmentSegment( A, dA, B, dB, t, u );

	hkVector4 closestPointA; closestPointA.setAddMul( A, dA, t );
	hkVector4 closestPointB; closestPointB.setAddMul( B, dB, u );

	hkVector4 AminusB; AminusB.setSub( closestPointA, closestPointB );

	hkVector4 ttuu; ttuu.set( t, t, u, u );
	const hkVector4 c1010 = hkVector4::getConstant<HK_QUADREAL_1010>();

	closestPointAout = closestPointA;
	closestAminusClosestBout = AminusB;
	distanceSquaredOut = AminusB.lengthSquared<3>();

	return ttuu.equal( c1010 );
}

class hkcdGskBase
{
	public:
		enum ReduceDimensionResult
		{
			REDUCE_DIMENSION_OK,
			REDUCE_DIMENSION_STOP
		};

		enum NextCase
		{
			NEXT_CASE_POINT,
			NEXT_CASE_FAILED,
			NEXT_CASE_EDGE_EDGE,
			NEXT_CASE_DONE
		};

	protected:
		template <int SIGN>
		static __forceinline int process_point_edge( hkVector4* __restrict vertsA, hkVector4* __restrict vertsB, int dimB, hkVector4* __restrict supportOut );

		template <int N>
		__forceinline int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict tri, hkVector4* __restrict normalOut );

		static __forceinline int findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign );
		static __forceinline int findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticObjects );

		__forceinline NextCase _processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut );

		ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects );

	public:
		hkVector4 m_checkTriangleDots;
		hkPadSpu<int> m_lastDimB;
		hkcdVertex m_verticesA[4];
		hkcdVertex m_verticesBinA[4];
		hkVector4 m_support;
		hkVector4 m_closestPointOnEdgeA;
};

// @f4-second-body 0x141515e70
// @f4-second-body 0x141515fa0
template <int SIGN>
__forceinline int hkcdGskBase::process_point_edge( hkVector4* __restrict vertsA, hkVector4* __restrict vertsB, int dimB, hkVector4* __restrict supportOut )
{
	hkVector4 edge; edge.setSub( vertsB[1], vertsB[0] );
	hkVector4 a; a.setSub( vertsB[1], *vertsA );
	hkVector4 b; b.setSub( vertsB[0], *vertsA );

	const hkSimdReal adot = a.dot<3>( edge );
	const hkSimdReal bdot = b.dot<3>( edge );

	if ( ( adot * bdot ).isLessZero() )
	{
		hkVector4 s; s.setMul( b, adot );
		const hkSimdReal edgeLen2 = edge.lengthSquared<3>();
		s.subMul( a, bdot );
		hkVector4 c; c.setCross( edge, s );
		hkSimdReal invEdgeLen2; invEdgeLen2.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>( edgeLen2 );

		if ( SIGN > 0 )
		{
			supportOut->setCross( edge, c );
		}
		else
		{
			supportOut->setCross( c, edge );
		}
		supportOut->mul( invEdgeLen2 );
		return 2;
	}
	else
	{
		hkVector4 newVertexB; newVertexB.setSelect( adot.lessEqualZero(), vertsB[1], vertsB[0] );
		if ( SIGN > 0 )
		{
			supportOut->setSub( *vertsA, newVertexB );
		}
		else
		{
			supportOut->setSub( newVertexB, *vertsA );
		}
		vertsB[0] = newVertexB;
		return 1;
	}
}

// @f4-second-body 0x14150e7d0
// @f4-second-body 0x14150e980
template <int N>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict tri, hkVector4* __restrict normalOut )
{
	hkVector4 e12; e12.setSub( tri[2], tri[1] );
	hkVector4 e20; e20.setSub( tri[0], tri[2] );
	hkVector4 e01; e01.setSub( tri[1], tri[0] );

	hkVector4 normal; normal.setCross( e12, e20 );

	hkVector4 am1; am1.setSub( a, tri[1] );
	hkVector4 am2; am2.setSub( a, tri[2] );
	hkVector4 am0; am0.setSub( a, tri[0] );

	hkVector4 c0; c0.setCross( am1, e12 );
	hkVector4 c1; c1.setCross( am2, e20 );
	hkVector4 c2; c2.setCross( am0, e01 );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( c0, normal, c1, normal, c2, normal, dots );

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	if ( N )
	{
		hkVector4 d; d.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( normal.dot<3>( d ).isLessZero() )
			{
				normal.setNeg<4>( normal );
				hkMath::swapAligned( tri[0], tri[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*normalOut = normal;
	}
	m_checkTriangleDots = dots;
	return mask;
}

// src: PC_PDB_2019 0x1415178b0 hkcdGskImpl.inl
// @f4-second-body 0x1415178b0
// Q14: findClosestTriangleBackup uses the PDB mask type with an explicit enum conversion after clearing a bit, keeps the four dot products in line-record order, and uses the SDK's equivalent isLess member where the PDB names operator<.
__forceinline int hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots, const hkSimdReal& sign )
{
	int i1 = 1;
	int i2 = 2;
	hkVector4ComparisonMask::Mask mask = oldDots.greaterEqualZero().getMask();

	for ( int i0 = 0; i0 < 3; i0++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( i0 ) & mask ) && ( hkVector4Comparison::getMaskForComponent( i1 ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[i0], tetra[i2] );
			hkVector4 edge1; edge1.setSub( tetra[i1], tetra[i2] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[i2] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[i2] );

			const hkSimdReal aDot0 = diffA0.dot<3>( edge0 );
			const hkSimdReal aDot1 = diffA0.dot<3>( edge1 );
			const hkSimdReal tDot0 = diffT3.dot<3>( edge0 );
			const hkSimdReal tDot1 = diffT3.dot<3>( edge1 );

			if ( ( aDot0 * tDot1 ).isLess( tDot0 * aDot1 ) )
			{
				mask = static_cast<hkVector4ComparisonMask::Mask>( mask & ~hkVector4Comparison::getMaskForComponent( i1 ) );
			}
			else
			{
				mask = static_cast<hkVector4ComparisonMask::Mask>( mask & ~hkVector4Comparison::getMaskForComponent( i0 ) );
			}
		}
		i1 = i2;
		i2 = i0;
	}
	if ( mask & 7 )
	{
		return hkVector4Comparison_maskToFirstIndex_2[mask];
	}
	return -1;
}

// src: PC_PDB_2019 0x141517420 hkcdGskImpl.inl
// @f4-second-body 0x141517420
// Q14: findClosestTriangle keeps the local return value bestTri and initialises isZero separately (a direct return or a combined declaration/assignment changes the helper's or the caller's code).
__forceinline int hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign, bool assumeStaticObjects )
{
	hkVector4 edge0; edge0.setSub( tetra[2], tetra[1] );
	hkVector4 edge1; edge1.setSub( tetra[0], tetra[2] );
	hkVector4 edge2; edge2.setSub( tetra[1], tetra[0] );

	if ( !assumeStaticObjects )
	{
		hkVector4 normal; normal.setCross( edge0, edge1 );
		hkVector4 am1; am1.setSub( a0, tetra[1] );
		hkVector4 am2; am2.setSub( a0, tetra[2] );
		hkVector4 am0; am0.setSub( a0, tetra[0] );

		hkVector4 c0; c0.setCross( am1, edge0 );
		hkVector4 c1; c1.setCross( am2, edge1 );
		hkVector4 c2; c2.setCross( am0, edge2 );

		hkVector4 inside;
		hkVector4Util::dot3_3vs3( c0, normal, c1, normal, c2, normal, inside );
		if ( !inside.allLessZero<3>() )
		{
			return 3;
		}
	}

	hkVector4 d0; d0.setSub( tetra[3], tetra[0] );
	hkVector4 d1; d1.setSub( tetra[3], tetra[1] );
	hkVector4 d2; d2.setSub( tetra[3], tetra[2] );

	hkVector4 n0; n0.setCross( edge0, d1 );
	hkVector4 n1; n1.setCross( edge1, d2 );
	hkVector4 n2; n2.setCross( edge2, d0 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( n0, relA, n1, relA, n2, relA, dots );
	hkVector4 normalLengths2;
	hkVector4Util::dot3_3vs3( n0, n0, n1, n1, n2, n2, normalLengths2 );

	hkVector4Comparison isZero;
	isZero = normalLengths2.equalZero();
	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );
	hkVector4 absDots; absDots.setAbs( dots );
	hkVector4 dotsSquared; dotsSquared.setMul( dots, absDots );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	const hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	const hkReal minVal = real_358637be;
	hkSimdReal eps; eps.setFromFloat( minVal );
	if ( bestDot.isLess( eps ) )
	{
		return -1;
	}

	hkSimdReal scale; scale.setFromFloat( 1.1f );
	dotsSquared.setComponent( bestIndex, hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>() );
	if ( bestDot.isGreater( dotsSquared.horizontalMax<3>() * scale ) )
	{
		return bestIndex;
	}
	const int bestTri = findClosestTriangleBackup( a0, tetra, dots, sign );
	return bestTri;
}

// src: Havok 2014.1 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
namespace hkcdTriangleUtil
{
	inline void calcNonUnitNormal( hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal )
	{
		hkVector4 vAB; vAB.setSub( vB, vA );
		hkVector4 vAC; vAC.setSub( vC, vA );
		normal.setCross( vAB, vAC );
	}
}

// src: Havok 2014.1 Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// @f4-second-body 0x14151b9e0
__forceinline hkBool32 hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4Parameter vN, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vDots;
	{
		hkVector4 vPA; vPA.setSub( vA, vP );
		hkVector4 vPB; vPB.setSub( vB, vP );
		hkVector4 vPC; vPC.setSub( vC, vP );

		hkVector4 nPAB, nPBC, nPCA;
		hkVector4Util::cross_3vs1( vPB, vPC, vPA, vN, nPAB, nPBC, nPCA );
		hkVector4Util::dot3_3vs3( vPB, nPBC, vPC, nPCA, vPA, nPAB, vDots );
	}

	if ( baryOut )
	{
		hkSimdReal baryInvSum;
		baryInvSum.setReciprocal( vDots.horizontalAdd<3>() );
		baryOut->setMul( vDots, baryInvSum );
	}

	hkVector4 tolerance4; tolerance4.setAll( tolerance );
	return vDots.greater( tolerance4 ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// @f4-second-body 0x14151baf0
__forceinline hkBool32 hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vN;
	hkcdTriangleUtil::calcNonUnitNormal( vA, vB, vC, vN );

	return hkcdIntersectPointTriangle( vP, vA, vB, vC, vN, tolerance, baryOut );
}

// src: PC_PDB_2019 0x1415165b0, hkcdGskImpl.inl:383-518
// @f4-second-body 0x1415165b0
// Q14: _processEdgeTriangle passes &vertexB[0] to both boundary tests, uses separate closest-point and delta outputs, keeps the mask branch order with early returns, and uses *vertexA for the point and indexed access for the edge.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	if ( comingFromEdgeEdge )
	{
		hkVector4 edge0; edge0.setSub( vertexB[1], vertexB[2] );
		hkVector4 edge1; edge1.setSub( vertexB[0], vertexB[2] );
		hkVector4 normal; normal.setCross( edge0, edge1 );
		hkVector4 diff0; diff0.setSub( *vertexA, vertexB[0] );
		hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );
		const hkSimdReal dot0 = normal.dot<3>( diff0 );
		const hkSimdReal dot1 = normal.dot<3>( diff1 );
		const hkSimdReal dot0Sqrd = dot0 * dot0;
		const hkSimdReal dot1Sqrd = dot1 * dot1;
		if ( ( dot0 * dot1 ).isLessZero() )
		{
			{
				const hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( *vertexA, vertexA[1], a );
				hkSimdReal tolerance; tolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], tolerance, 0 ) )
				{
					return NEXT_CASE_FAILED;
				}
			}
		_edge_edge_case:
			hkVector4 edgeA; edgeA.setSub( vertexA[1], vertexA[0] );

			hkVector4 closestA, delta;
			hkSimdReal distSqr0;
			hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge0, closestA, delta, distSqr0 );
			hkSimdReal distSqr1;
			hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge1, closestA, delta, distSqr1 );

			hkVector4Comparison edge1Closer = distSqr0.greater( distSqr1 );
			hkVector4 newVertexB0; newVertexB0.setSelect( edge1Closer, vertexB[0], vertexB[1] );
			hkVector4 newVertexB1;
			newVertexB1 = vertexB[2];
			vertexB[0] = newVertexB0;
			vertexB[1] = newVertexB1;
			return NEXT_CASE_EDGE_EDGE;
		}
		else
		{
			hkVector4 closerVertexA; closerVertexA.setSelect( dot0Sqrd.less( dot1Sqrd ), *vertexA, vertexA[1] );
			int mask = _checkTriangleBoundaries<1>( closerVertexA, &vertexB[0], supportOut );
			if ( mask == hkVector4ComparisonMask::MASK_XYZ )
			{
				*vertexA = closerVertexA;
				return NEXT_CASE_POINT;
			}
			goto _edge_edge_case;
		}
	}

	const hkVector4 oldDots = m_checkTriangleDots;
	hkVector4 diff0; diff0.setSub( *vertexA, vertexB[0] );
	hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );
	const hkSimdReal dot0 = supportOut->dot<3>( diff0 );
	const hkSimdReal dot1 = supportOut->dot<3>( diff1 );
	if ( ( dot0 * dot1 ).isLessZero() )
	{
		const hkSimdReal a = dot0 / ( dot0 - dot1 );
		hkVector4 pointOnSurface; pointOnSurface.setInterpolate( *vertexA, vertexA[1], a );
		hkSimdReal tolerance; tolerance.setZero();
		if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], tolerance, 0 ) )
		{
			return NEXT_CASE_FAILED;
		}
	}

	int mask = _checkTriangleBoundaries<0>( vertexA[1], &vertexB[0], supportOut );
	if ( mask == hkVector4ComparisonMask::MASK_XYZ )
	{
		*vertexA = vertexA[1];
		return NEXT_CASE_POINT;
	}

	if ( mask == 6 )
	{
		goto _remove_b0;
	}
	if ( mask == 5 )
	{
		goto _remove_b1;
	}
	if ( mask == 3 )
	{
		goto _done_ee;
	}
	// Compare the two candidate edges as the point moves across the triangle.
	if ( mask == 1 )
	{
		const hkSimdReal o1 = oldDots.getComponent<1>();
		const hkSimdReal o2 = oldDots.getComponent<2>();
		const hkSimdReal n1 = m_checkTriangleDots.getComponent<1>() - o1;
		const hkSimdReal n2 = m_checkTriangleDots.getComponent<2>() - o2;
		if ( n1 * o2 > n2 * o1 )
		{
			goto _done_ee;
		}
		goto _remove_b1;
	}
	else if ( mask == 2 )
	{
		const hkSimdReal o2 = oldDots.getComponent<2>();
		const hkSimdReal o0 = oldDots.getComponent<0>();
		const hkSimdReal n2 = m_checkTriangleDots.getComponent<2>() - o2;
		const hkSimdReal n0 = m_checkTriangleDots.getComponent<0>() - o0;
		if ( n2 * o0 > n0 * o2 )
		{
			goto _remove_b0;
		}
		goto _done_ee;
	}
	else if ( mask == 4 )
	{
		const hkSimdReal o0 = oldDots.getComponent<0>();
		const hkSimdReal o1 = oldDots.getComponent<1>();
		const hkSimdReal n0 = m_checkTriangleDots.getComponent<0>() - o0;
		const hkSimdReal n1 = m_checkTriangleDots.getComponent<1>() - o1;
		if ( n0 * o1 > n1 * o0 )
		{
			goto _remove_b1;
		}
		goto _remove_b0;
	}
_remove_b0:
	vertexB[0] = vertexB[2];
	return NEXT_CASE_EDGE_EDGE;
_remove_b1:
	vertexB[1] = vertexB[2];
_done_ee:
	return NEXT_CASE_EDGE_EDGE;
}

// Q14: reduceDimension keeps the PDB case order and shared case labels, indexes the dropped vertex by the already reduced dimension of 2, uses the explicit XYZW mask, and splits the declaration and assignment of comp.
hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& support, bool assumeStaticOjbects )
{
	while ( 1 )
	{
		hkSimdReal factor;
		hkVector4 vertA;
		hkVector4* vertsA;
		hkVector4* vertsB;

		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
			_case_point_point:
				support.setSub( m_verticesA[0], m_verticesBinA[0] );
				goto _end;
			case ( 1 << 3 ) | 2:
			_case_point_edge:
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &support );
				goto _end;
			case ( 2 << 3 ) | 1:
			_case_edge_point:
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &support );
				goto _end;
			case ( 1 << 3 ) | 3:
			_case_point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], m_verticesBinA, &support );
				if ( mask != hkVector4ComparisonMask::MASK_XYZ )
				{
					int CI = hkcdGskBase_maskToIndex[mask];
					dimB = 2;
					if ( CI < 0 )
					{
						CI += 8;
						if ( CI >= 3 )
						{
							dimA = 1;
							dimB = 1;
							goto _case_point_point;
						}
						m_verticesBinA[CI] = m_verticesBinA[2];
					}
					else
					{
						int LI = hkcdGskBase_vertexToEdgeLut[CI];
						int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];
						hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[CI] );
						hkVector4 ledge; ledge.setSub( m_verticesBinA[LI], m_verticesBinA[CI] );
						hkVector4 uedge; uedge.setSub( m_verticesBinA[UI], m_verticesBinA[CI] );
						if ( diff.dot<3>( ledge ).isLessZero() )
						{
							m_verticesBinA[LI] = m_verticesBinA[dimB];
							if ( diff.dot<3>( uedge ).isLessZero() )
							{
								if ( UI == dimB )
								{
									UI = LI;
								}
								dimB = 1;
								m_verticesBinA[UI] = m_verticesBinA[1];
								goto _case_point_point;
							}
						}
						else
						{
							m_verticesBinA[UI] = m_verticesBinA[dimB];
						}
					}
					goto _case_point_edge;
				}
				goto _end;
			}
			case ( 3 << 3 ) | 1:
			_case_triangle_point:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], m_verticesA, &support );
				if ( mask != hkVector4ComparisonMask::MASK_XYZ )
				{
					int CI = hkcdGskBase_maskToIndex[mask];
					dimA = 2;
					if ( CI < 0 )
					{
						CI += 8;
						if ( CI >= 3 )
						{
							dimA = 1;
							dimB = 1;
							goto _case_point_point;
						}
						m_verticesA[CI] = m_verticesA[2];
					}
					else
					{
						int LI = hkcdGskBase_vertexToEdgeLut[CI];
						int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];
						hkVector4 diff; diff.setSub( m_verticesBinA[0], m_verticesA[CI] );
						hkVector4 ledge; ledge.setSub( m_verticesA[LI], m_verticesA[CI] );
						hkVector4 uedge; uedge.setSub( m_verticesA[UI], m_verticesA[CI] );
						if ( diff.dot<3>( ledge ).isLessZero() )
						{
							m_verticesA[LI] = m_verticesA[dimA];
							if ( diff.dot<3>( uedge ).isLessZero() )
							{
								if ( UI == dimA )
								{
									UI = LI;
								}
								dimA = 1;
								m_verticesA[UI] = m_verticesA[1];
								goto _case_point_point;
							}
						}
						else
						{
							m_verticesA[UI] = m_verticesA[dimA];
						}
					}
					goto _case_edge_point;
				}
				goto _end;
			}
			case ( 3 << 3 ) | 2:
				vertsA = m_verticesBinA;
				vertsB = m_verticesA;
				goto _process_edge_triangle;
			case ( 2 << 3 ) | 3:
				vertsA = m_verticesA;
				vertsB = m_verticesBinA;
			_process_edge_triangle:
				{
					NextCase nextcase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &support );
					switch ( nextcase )
					{
						case NEXT_CASE_POINT:
							if ( dimA == 2 )
							{
								dimA = 1;
							}
							else
							{
								dimB = 1;
							}
							goto _end;
						case NEXT_CASE_FAILED:
							goto _penetration;
						case NEXT_CASE_EDGE_EDGE:
							dimA = 2;
							dimB = 2;
							break;
						default:
							goto _end;
					}
				}
			case ( 2 << 3 ) | 2:
				{
					hkVector4 a0 = m_verticesA[0];
					hkVector4 a1 = m_verticesA[1];
					hkVector4 b0 = m_verticesBinA[0];
					hkVector4 b1 = m_verticesBinA[1];
					hkVector4 edgeA; edgeA.setSub( a1, a0 );
					hkVector4 edgeB; edgeB.setSub( b1, b0 );

					support.setCross( edgeA, edgeB );
					hkVector4 planeA; planeA.setCross( support, edgeA );
					hkVector4 planeB; planeB.setCross( support, edgeB );

					hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
					hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
					hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

					hkVector4 dots;
					hkVector4Util::dot3_4vs4( a0minusB0, planeB, b0minusA1, planeB, a0minusB0, planeA, b1minusA0, planeA, dots );
					hkVector4Comparison comp;
					comp = dots.greaterZero();
					if ( comp.allAreSet<hkVector4ComparisonMask::MASK_XYZW>() )
					{
						const hkSimdReal a = dots.getComponent<0>();
						const hkSimdReal b = dots.getComponent<1>();
						const hkSimdReal r = a / ( a + b );
						support.setFlipSign( support, support.dot<3>( a0minusB0 ) );
						m_closestPointOnEdgeA.setInterpolate( a0, a1, r );
						goto _end;
					}
					switch ( comp.getMask() )
					{
						case 0x7:
							m_verticesBinA[0] = m_verticesBinA[1];
						case 0xb:
							dimB = 1;
							goto _case_edge_point;
						case 0xd:
							m_verticesA[0] = m_verticesA[1];
						case 0xe:
							dimA = 1;
							goto _case_point_edge;
						default:
						{
							hkVector4 closestAminusClosestB;
							hkSimdReal distanceSquared;
							int result = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA, closestAminusClosestB, distanceSquared ).getMask();
							if ( result == 0 )
							{
								support.setFlipSign( support, support.dot<3>( a0minusB0 ) );
								goto _end;
							}
							if ( result & 1 )
							{
								m_verticesA[0] = m_verticesA[1];
								dimA = 1;
							}
							else if ( result & 2 )
							{
								dimA = 1;
							}
							if ( result & 4 )
							{
								m_verticesBinA[0] = m_verticesBinA[1];
								dimB = 1;
							}
							else if ( result & 8 )
							{
								dimB = 1;
							}
							break;
						}
					}
					continue;
				}
			case ( 1 << 3 ) | 4:
				factor = hkSimdReal::getConstant<HK_QUADREAL_1>();
				vertA = m_verticesA[0];
				vertsB = m_verticesBinA;
				goto _case_tetra;
			case ( 4 << 3 ) | 1:
				factor = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
				vertA = m_verticesBinA[0];
				vertsB = m_verticesA;
			_case_tetra:
			{
				int maxIndex = findClosestTriangle( vertA, vertsB, factor, assumeStaticOjbects );
				if ( maxIndex < 0 )
				{
					goto _penetration;
				}
				vertsB[maxIndex] = vertsB[3];
				if ( dimA == 4 )
				{
					dimA = 3;
					goto _case_triangle_point;
				}
				dimB = 3;
				goto _case_point_triangle;
			}
			default:
				goto _penetration;
		}
	_end:
		m_lastDimB = dimB;
		return REDUCE_DIMENSION_OK;
	}
_penetration:
	return REDUCE_DIMENSION_STOP;
}
}   // namespace ns_hkcdGskBase_reduceDimension
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
