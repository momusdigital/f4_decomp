// src: PC_PDB_2019 0x14150ec40, 0x141517a30, 0x1415170e0, 0x14151a9b0, 0x14151c870 and 0x14151c8e0 hkcdGskImpl.inl
// src: Havok 2014.1 Geometry/Internal/Types/hkcdVertex.h
// src: Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.inl
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdGsk
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern const hkInt8 hkcdGskBase_maskToIndex[];
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];
extern const hkUint8 hkVector4Comparison_maskToFirstIndex_2[];
extern const int hkcdGskBase_dimToMaskY[];	// hkcdGskBase::dimToMaskY
extern const int hkcdGskBase_dimToMaskZ[];	// hkcdGskBase::dimToMaskZ
extern unsigned long hkMonitorStream_m_instance;	// hkMonitorStream's thread-local slot
extern const char str_Et[];	// "Et"

class hkcdVertex : public hkVector4
{
	public:
		__forceinline const hkcdVertex& operator=( const hkcdVertex& p ) { assign(p); return *this; }
		__forceinline void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGsk
{
	struct Cache
	{
		typedef hkUint8 VertexId;

		__forceinline int getDimA() const { return m_dimAb>>6; }
		__forceinline int getDimB() const { return m_dimAb&0x3; }

		const VertexId* getVertexIdsA() const { return m_vertexIds; }
		const VertexId* getVertexIdsB() const { return &m_vertexIds[getDimA()]; }

		// src: Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
		__forceinline void setDims( int dimA, int dimB, int userData ) { m_dimAb = (hkUint8)((dimA<<6)|dimB|(userData<<2)); }

		// src: PC_PDB_2019 0x14151c870
		// @f4-second-body 0x14151c870
		__forceinline void pack( int dimA, int dimB, int status, const hkcdVertex* __restrict verticesA, const hkcdVertex* __restrict verticesBinA )
		{
			VertexId a0 = VertexId( verticesA[0].getInt16W() );
			VertexId a1 = VertexId( verticesA[1].getInt16W() );
			VertexId a2 = VertexId( verticesA[2].getInt16W() );
			VertexId b0 = VertexId( verticesBinA[0].getInt16W() );
			VertexId b1 = VertexId( verticesBinA[1].getInt16W() );
			VertexId b2 = VertexId( verticesBinA[2].getInt16W() );

			m_vertexIds[3 & ( dimA + 2 )] = b2;
			m_vertexIds[0] = a0;
			m_vertexIds[1] = a1;
			m_vertexIds[2] = a2;
			m_vertexIds[dimA] = b0;
			m_vertexIds[dimA + 1] = b1;
			setDims( dimA, dimB, status );
		}

		VertexId m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	struct GetClosestPointInput
	{
		hkTransform m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdReal m_coreCollisionTolerance;
		hkPadSpu<hkReal> m_terminationGrowthRate;
	};

	struct GetClosestPointOutput
	{
		hkSimdReal m_distance;
		hkVector4 m_normalInA;
		hkVector4 m_pointAinA;
	};

	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING,
		STATUS_PD_OUT_OF_MEMORY,
		STATUS_OK_FLAG,
		STATUS_PD_DISTANCE_TOO_BIG,
		STATUS_PENETRATING,
		STATUS_PD_UNSOLVABLE,
	};
}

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
		// Q14: segment numerator computed as t = S1 * D2 followed by t.subMul(S2, R) (statement split matching the listing's evaluation order).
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
	hkVector4 closestPointB;
	closestPointB.setMul( dB, u );
	closestPointB.add( B );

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

		class ShapeInterface
		{
			public:
				virtual ~ShapeInterface();
				virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const = 0;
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

		__forceinline ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects );
		hkcdGsk::GetClosestPointStatus handlePenetration( const ShapeInterface* shapeInterface, const void* shapeA, const void* shapeB, const hkTransform& aTb, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output, hkVector4* __restrict supportOut );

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
// Q14: findClosestTriangleBackup uses the PDB mask type with an explicit enum conversion after clearing a bit, keeps the four dot products in line-record order and uses isLess for the scalar comparison.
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
			hkSimdReal tDot1;
			tDot1 = diffT3.dot<3>( edge1 );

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
// Q14: findClosestTriangle keeps the local return value bestTri and initialises isZero where it is used; the tetrahedron differences are reused as setCross destinations, and the third normal uses a separate d0.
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

	hkVector4 n2; n2.setSub( tetra[3], tetra[0] );
	hkVector4 n0; n0.setSub( tetra[3], tetra[1] );
	hkVector4 n1; n1.setSub( tetra[3], tetra[2] );

	n0.setCross( edge0, n0 );
	n1.setCross( edge1, n1 );
	n2.setCross( edge2, n2 );

	hkVector4 relA; relA.setSub( a0, tetra[3] );
	relA.mul( sign );

	hkVector4 dots;
	hkVector4Util::dot3_3vs3( n0, relA, n1, relA, n2, relA, dots );
	hkVector4 normalLengths2;
	hkVector4Util::dot3_3vs3( n0, n0, n1, n1, n2, n2, normalLengths2 );

	hkVector4Comparison isZero;
	isZero = normalLengths2.equalZero();
	hkVector4 invLen2; invLen2.setReciprocal( normalLengths2 );
	hkVector4 dotsSquared; dotsSquared.setAbs( dots );
	dotsSquared.mul( dots );
	dotsSquared.mul( invLen2 );
	dotsSquared.setSelect( isZero, hkVector4::getConstant<HK_QUADREAL_MAX>(), dotsSquared );

	int bestIndex = dotsSquared.getIndexOfMaxComponent<3>();
	const hkSimdReal bestDot = dotsSquared.horizontalMax<3>();

	// Q14: the squared epsilon is written 0.001f * 0.001f, which rounds to the listing's constant; the literal 1e-6f differs in the low bit.
	hkSimdReal eps; eps.setFromFloat( 0.001f * 0.001f );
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
// Q14: _processEdgeTriangle passes &vertexB[0] to both boundary tests, uses separate closest-point and delta outputs and separate interpolation fractions, keeps the mask branch order with early returns, uses *vertexA for the point and indexed access for the edge, and copies the retained second vertex through newVertexB1 before committing the endpoints.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, unsigned int comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	hkSimdReal a;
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
				a = dot0 / ( dot0 - dot1 );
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
		a = dot0 / ( dot0 - dot1 );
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

// @f4-second-body 0x14151c8e0
// Q14: reduceDimension keeps the PDB case order and shared case labels, indexes the dropped vertex by the already reduced dimension of 2, uses the explicit XYZW mask, and splits the declaration and initialisation of comp.
__forceinline hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& supportOut, bool assumeStaticObjects )
{
	while ( 1 )
	{
		hkSimdReal factor;
		hkVector4 vertexA;
		hkVector4* vertsA;
		hkVector4* vertsB;

		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
			_case_point_point:
				supportOut.setSub( m_verticesA[0], m_verticesBinA[0] );
				goto _end;
			case ( 1 << 3 ) | 2:
			_case_point_edge:
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &supportOut );
				goto _end;
			case ( 2 << 3 ) | 1:
			_case_edge_point:
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &supportOut );
				goto _end;
			case ( 1 << 3 ) | 3:
			_case_point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], m_verticesBinA, &supportOut );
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
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], m_verticesA, &supportOut );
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
					NextCase nextCase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &supportOut );
					switch ( nextCase )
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

					supportOut.setCross( edgeA, edgeB );
					hkVector4 planeA; planeA.setCross( supportOut, edgeA );
					hkVector4 planeB; planeB.setCross( supportOut, edgeB );

					hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
					hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
					hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

					hkVector4 dots;
					hkVector4Util::dot3_4vs4( a0minusB0, planeB, b0minusA1, planeB, a0minusB0, planeA, b1minusA0, planeA, dots );
					const hkVector4Comparison comp = dots.greaterZero();
					if ( comp.getMask() == hkVector4ComparisonMask::MASK_XYZW )
					{
						const hkSimdReal a = dots.getComponent<0>();
						const hkSimdReal b = dots.getComponent<1>();
						const hkSimdReal r = a / ( a + b );
						supportOut.setFlipSign( supportOut, supportOut.dot<3>( a0minusB0 ) );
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
							const hkVector4Comparison equal = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA, closestAminusClosestB, distanceSquared );
							int result = equal.getMask();
							if ( result == 0 )
							{
								supportOut.setFlipSign( supportOut, supportOut.dot<3>( a0minusB0 ) );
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
				vertexA = m_verticesA[0];
				vertsB = m_verticesBinA;
				goto _case_tetra;
			case ( 4 << 3 ) | 1:
				factor = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
				vertexA = m_verticesBinA[0];
				vertsB = m_verticesA;
			_case_tetra:
			{
				int maxIndex = findClosestTriangle( vertexA, vertsB, factor, assumeStaticObjects );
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

// src: Havok 2014.1 Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
struct hkMonitorStream
{
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;

	struct Command
	{
		const char* m_commandAndMonitor;
	};
	struct TimerCommand : public Command
	{
		hkUint32 m_time0;
		hkUint32 m_time1;

		__forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }
	};

	__forceinline char* getEnd() { return m_end.val(); }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
};

// src: PC_PDB_2019 hkcdGsk.cpp:35 and 0x1415170e0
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


struct hkcdGsk_Vector4Shape
{
	__forceinline void convertVertexIdsToVertices( const hkUint8* ids, int numVerts, hkcdVertex* verticesOut ) const
	{
		do
		{
			const int index = *ids++;
			*verticesOut++ = m_vertices[index];
		}
		while ( --numVerts );
	}

	const hkcdVertex* m_vertices;
	int m_numVertices;
};

struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
	// @f4-second-body 0x1415170e0
	__forceinline void _unpackCache( const void* __restrict cacheIn, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA, hkcdVertex* verticesA, hkPadSpu<int>& dimB, hkcdVertex* verticesB ) const
	{
		const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
		const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
		const hkcdGsk::Cache* cache = (const hkcdGsk::Cache*)cacheIn;
		dimA = cache->getDimA();
		dimB = cache->getDimB();
		a->convertVertexIdsToVertices( cache->getVertexIdsA(), dimA, verticesA );
		b->convertVertexIdsToVertices( cache->getVertexIdsB(), dimB, verticesB );
	}

	// @f4-second-body 0x14151a9b0
	__forceinline virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAOut ) const
	{
		const hkcdGsk_Vector4Shape* a = (const hkcdGsk_Vector4Shape*)shapeA;
		const hkcdGsk_Vector4Shape* b = (const hkcdGsk_Vector4Shape*)shapeB;
		hkcdSupportingVertexPoints2( a->m_vertices, a->m_numVertices, b->m_vertices, b->m_numVertices, directionA, aTb, vertexAinAOut, vertexBinBOut, vertexBinAOut );
	}
};

template <class SHAPE_INTERFACE>
struct hkcdGskImpl : public hkcdGskBase
{
	public:
		template <class CACHE>
		hkcdGsk::GetClosestPointStatus getClosestPoint( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, CACHE* __restrict cache, hkcdGsk::GetClosestPointOutput& output );
	protected:
		__forceinline hkcdGsk::GetClosestPointStatus getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict verticesBinB, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output );
};

// src: PC_PDB_2019 (Geometry/Internal/Algorithms/Gsk/hkcdGskImpl.inl)
template <class SHAPE_INTERFACE>
// Q14: getClosestPointImpl (inlined here) uses a named transform reference, restores vertex ids 0 and 1 with setXYZ_W and id 2 with setW (uniform forms lose this caller's match), and computes the final separation by copying then subtracting. Inlined into this caller, this text differs from the separately verified 0x141517a30 source.
__forceinline hkcdGsk::GetClosestPointStatus hkcdGskImpl<SHAPE_INTERFACE>::getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict verticesBinB, hkPadSpu<int>& dimAInOut, hkPadSpu<int>& dimBInOut, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = dimAInOut;
	hkPadSpu<int> dimB = dimBInOut;

	hkVector4 closestPointSupport; closestPointSupport.setZero();

	// Transform B's simplex into A's space and preserve the vertex id in w.
	// src: Havok 2014.1 Common/Base/Math/Vector/hkVector4Util.inl
	hkVector4Util::transformPoints( input.m_aTb, verticesBinB, dimB, m_verticesBinA );
	m_verticesBinA[0].setXYZ_W( m_verticesBinA[0], verticesBinB[0] );
	m_verticesBinA[1].setXYZ_W( m_verticesBinA[1], verticesBinB[1] );
	m_verticesBinA[2].setW( verticesBinB[2] );

	hkSimdReal terminationEps; terminationEps.setFromFloat( 1e-5f );

	hkcdGsk::GetClosestPointStatus result = hkcdGsk::STATUS_OK_NOT_PENTRATING;

	while ( 1 )
	{
		const hkSimdReal terminationGrowthRate = hkSimdReal::fromFloat( input.m_terminationGrowthRate );
		terminationEps.mul( terminationGrowthRate );

		ReduceDimensionResult reduceDimensionResult = reduceDimension( dimA, dimB, closestPointSupport, true );

		{
			hkSimdReal supportLengthSquared;
			supportLengthSquared.setDot<3>( closestPointSupport, closestPointSupport );
			const hkSimdReal invSupportLength = supportLengthSquared.sqrtInverse();

			hkVector4 diff = m_verticesA[0];
			diff.sub( m_verticesBinA[0] );
			hkSimdReal projection;
			projection.setDot<3>( diff, closestPointSupport );
			closestPointSupport.mul( invSupportLength );
			hkSimdReal dist;
			dist.setMul( projection, invSupportLength );

			hkSimdReal terminationEpsQuad;
			terminationEpsQuad.setMul( terminationEps, terminationEps );
			hkSimdReal terminationEps4;
			terminationEps4.setMul( terminationEpsQuad, terminationEpsQuad );

			if ( reduceDimensionResult != REDUCE_DIMENSION_OK || dist < terminationEps || supportLengthSquared < terminationEps4 )
			{
				if ( input.m_handlePenetration.val() )
				{
					hkMonitorStream& stream = *(hkMonitorStream*)TlsGetValue( hkMonitorStream_m_instance );
					if ( stream.memoryAvailable() )
					{
						hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>( stream.getEnd() );
						h->m_commandAndMonitor = "TtPenetration";
						h->setTime();
						stream.m_end = reinterpret_cast<char*>( h + 1 );
					}
					hkVector4 handlePenetrationSupportOut;
					result = handlePenetration( shapeInterface, shapeA, shapeB, input.m_aTb, dimA, dimB, output, &handlePenetrationSupportOut );
					if ( stream.memoryAvailable() )
					{
						hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>( stream.getEnd() );
						h->m_commandAndMonitor = str_Et;
						h->setTime();
						stream.m_end = reinterpret_cast<char*>( h + 1 );
					}
				}
				else
				{
					// The cache holds at most four vertex ids.
					if ( dimA + dimB > 4 )
					{
						if ( dimA > dimB )
						{
							dimA = 3;
							dimB = 1;
						}
						else
						{
							dimA = 1;
							dimB = 3;
						}
					}
					result = hkcdGsk::STATUS_PENETRATING;
				}
				goto END_AND_EXPORT_CACHE;
			}
		}

		hkVector4 supportA; supportA.setNeg<4>( closestPointSupport );

		hkcdVertex newVertexA;
		hkcdVertex newVertexBinB;
		hkcdVertex newVertexBinA;
		shapeInterface->hkcdGsk_Vector4ShapeInterface::getSupportingVertices( shapeA, supportA, shapeB, input.m_aTb, &newVertexA, &newVertexBinB, &newVertexBinA );
		newVertexBinA.setW( newVertexBinB );

		hkVector4 ref; ref.set( input.m_coreCollisionTolerance, terminationEps, terminationEps, terminationEps );

		hkVector4 diff = newVertexA;
		diff.sub( newVertexBinA );
		hkVector4 diffA0 = newVertexA;
		diffA0.sub( m_verticesA[0] );
		hkVector4 diffA1 = newVertexA;
		diffA1.sub( m_verticesA[1] );
		hkVector4 diffA2 = newVertexA;
		diffA2.sub( m_verticesA[2] );
		hkVector4 diffB0 = newVertexBinA;
		diffB0.sub( m_verticesBinA[0] );
		hkVector4 diffB1 = newVertexBinA;
		diffB1.sub( m_verticesBinA[1] );
		hkVector4 diffB2 = newVertexBinA;
		diffB2.sub( m_verticesBinA[2] );

		hkVector4 dots;
		hkVector4Util::dot3_3vs3( closestPointSupport, diff, supportA, diffA0, closestPointSupport, diffB0, dots );
		hkVector4 dots2;
		hkVector4Util::dot3_4vs4( supportA, diffA1, supportA, diffA2, closestPointSupport, diffB1, closestPointSupport, diffB2, dots2 );

		const int mask = dots.greater( ref ).getMask<hkVector4ComparisonMask::MASK_XYZ>();
		hkVector4 ref2; ref2.setAll( terminationEps );
		const hkVector4Comparison shouldIgnore = dots2.less( ref2 );

		switch ( mask )
		{
			case 1:
			case 3:
			case 5:
			case 7:
			{
				output.m_distance = dots.getComponent<0>();
				output.m_normalInA = closestPointSupport;
				result = hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG;
				goto END_AND_EXPORT_CACHE;
			}
			case 6:
			{
				if ( dots.getComponent<2>() > dots.getComponent<1>() )
				{
					goto addVertexB;
				}
			}
			case 2:
			{
				if ( shouldIgnore.anyIsSet( (hkVector4ComparisonMask::Mask)hkcdGskBase_dimToMaskY[dimA] ) )
				{
					goto done;
				}
				m_verticesA[dimA].assign( newVertexA );
				++dimA;
				break;
			}
			case 4:
			{
			addVertexB:
				if ( shouldIgnore.anyIsSet( (hkVector4ComparisonMask::Mask)hkcdGskBase_dimToMaskZ[dimB] ) )
				{
					goto done;
				}
				m_verticesBinA[dimB].assign( newVertexBinA );
				++dimB;
				break;
			}
			default:
			{
			done:
				hkVector4 diff = m_verticesA[0];
				diff.sub( m_verticesBinA[0] );
				const hkSimdReal dist = diff.dot<3>( closestPointSupport );
				output.m_normalInA = closestPointSupport;
				output.m_distance = dist;
				hkVector4 pointAinA;
				if ( dimA == 1 )
				{
					pointAinA = m_verticesA[0];
				}
				else if ( dimB == 1 )
				{
					hkVector4 offset;
					offset.setMul( closestPointSupport, dist );
					pointAinA.setAdd( m_verticesBinA[0], offset );
				}
				else
				{
					pointAinA = m_closestPointOnEdgeA;
				}
				output.m_pointAinA = pointAinA;
				goto END_AND_EXPORT_CACHE;
			}
		}
	}

END_AND_EXPORT_CACHE:
	dimAInOut = dimA;
	dimBInOut = dimB;
	return result;
}

template <class SHAPE_INTERFACE>
template <class CACHE>
// Q14: getClosestPoint keeps the PDB order unpack (line 1114), inlined core (1116), pack (1118), with named projection, distance and tolerance locals and in-place subtractions.
hkcdGsk::GetClosestPointStatus hkcdGskImpl<SHAPE_INTERFACE>::getClosestPoint( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, CACHE* __restrict cache, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = 0;
	hkPadSpu<int> dimB = 0;
	hkcdVertex verticesBinB[3];

	shapeInterface->_unpackCache( cache, shapeA, shapeB, dimA, m_verticesA, dimB, verticesBinB );

	hkcdGsk::GetClosestPointStatus status = getClosestPointImpl( shapeInterface, shapeA, shapeB, input, verticesBinB, dimA, dimB, output );

	cache->pack( dimA, dimB, status, m_verticesA, m_verticesBinA );
	return status;
}

template hkcdGsk::GetClosestPointStatus hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPoint<hkcdGsk::Cache>( const hkcdGsk_Vector4ShapeInterface*, const void*, const void*, const hkcdGsk::GetClosestPointInput&, hkcdGsk::Cache* __restrict, hkcdGsk::GetClosestPointOutput& );
