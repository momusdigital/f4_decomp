// The game's Havok build has no math constructors and no implicit SIMD to float conversions, and its hkSimdFloat32
// compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdGsk   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and hkMonitorStream.inl
class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		void setTime() { m_time0 = static_cast<hkUint32>( __rdtsc() ); }

		hkUint32 m_time0;
		hkUint32 m_time1;
	};

	static hkMonitorStream* getInstancePtr()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return hkMonitorStream__m_instance.getData();
	}

	static hkMonitorStream& getInstance() { return *getInstancePtr(); }

	char* getEnd() { return m_end.val(); }
	char* getCapacityMinus16() { return m_capacityMinus16.val(); }
	hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	void setEnd( char* ptr ) { m_end = ptr; }

protected:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (without its unused OBJECT parameter)
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd(reinterpret_cast<char*>(h + 1)); } }

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdVertex.h
class hkcdVertex : public hkVector4
{
public:
	void assign( hkVector4Parameter p ) { m_quad = p.m_quad; }
};

namespace hkcdGsk
{
	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h and hkcdGskData.inl
	// The two simplices between calls: the ids of their vertices, and their sizes and the last status in m_dimAb.
	struct Cache
	{
		void setDims( int dimA, int dimB, int userData )
		{
			m_dimAb = static_cast<hkUint8>( ( dimA << 6 ) | dimB | ( userData << 2 ) );
		}

		int getDimA() const { return m_dimAb >> 6; }
		int getDimB() const { return m_dimAb & 0x3; }

		// Keeps the vertex ids (the W of each vertex), A's first and then B's. Every id is written, the used ones last.
		// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 12532 B with plain inline with 10615 bytes differing.
		__forceinline void pack( int dimA, int dimB, int status, const hkcdVertex* __restrict verticesOfAinA,
				const hkcdVertex* __restrict verticesOfBinA )
		{
			hkUint8 a0 = static_cast<hkUint8>( verticesOfAinA[0].getInt16W() );
			hkUint8 a1 = static_cast<hkUint8>( verticesOfAinA[1].getInt16W() );
			hkUint8 a2 = static_cast<hkUint8>( verticesOfAinA[2].getInt16W() );
			hkUint8 b0 = static_cast<hkUint8>( verticesOfBinA[0].getInt16W() );
			hkUint8 b1 = static_cast<hkUint8>( verticesOfBinA[1].getInt16W() );
			hkUint8 b2 = static_cast<hkUint8>( verticesOfBinA[2].getInt16W() );

			m_vertexIds[0x3 & ( dimA + 2 )] = b2;

			m_vertexIds[0] = a0;
			m_vertexIds[1] = a1;
			m_vertexIds[2] = a2;

			m_vertexIds[dimA] = b0;
			m_vertexIds[dimA + 1] = b1;

			setDims( dimA, dimB, status );
		}

		const hkUint8* getVertexIdsA() const { return m_vertexIds; }
		const hkUint8* getVertexIdsB() const { return &m_vertexIds[getDimA()]; }

	protected:
		hkUint8 m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct GetClosestPointInput
	{
		hkTransform m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdReal m_coreCollisionTolerance;
		hkPadSpu<hkReal> m_terminationGrowthRate;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	struct GetClosestPointOutput
	{
		hkSimdReal m_distance;
		hkVector4 m_normalInA;
		hkVector4 m_pointAinA;
	};

	// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING,
		STATUS_PD_OUT_OF_MEMORY,
		STATUS_OK_FLAG,
		STATUS_PD_DISTANCE_TOO_BIG,
		STATUS_PENETRATING,
		STATUS_PD_UNSOLVABLE
	};

	GetClosestPointStatus __cdecl getClosestPoint( const void*, const hkcdVertex* vertsA, int numVertsA, const void*,
			const hkcdVertex* vertsB, int numVertsB,
			const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output );
}

namespace hkcdTriangleUtil
{
	// src: Havok 2014.1.0 SDK, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
	inline void __cdecl calcNonUnitNormal( hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal )
	{
		hkVector4 vAB; vAB.setSub( vB, vA );
		hkVector4 vAC; vAC.setSub( vC, vA );
		normal.setCross( vAB, vAC );
	}
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 12528 B with plain inline with 10721 bytes differing.
__forceinline hkBool32 __cdecl hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB,
		hkVector4Parameter vC, hkVector4Parameter vN, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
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

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectPointTriangle.inl
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 12504 B with plain inline with 10769 bytes differing.
__forceinline hkBool32 __cdecl hkcdIntersectPointTriangle( hkVector4Parameter vP, hkVector4Parameter vA, hkVector4Parameter vB,
		hkVector4Parameter vC, hkSimdRealParameter tolerance, hkVector4* __restrict baryOut )
{
	hkVector4 vN;
	hkcdTriangleUtil::calcNonUnitNormal( vA, vB, vC, vN );

	return hkcdIntersectPointTriangle( vP, vA, vB, vC, vN, tolerance, baryOut );
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 11272 B with plain inline with 9971 bytes differing.
__forceinline void hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B,
		hkVector4Parameter dB, hkSimdReal& tOut, hkSimdReal& uOut )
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
		t = ( S1 * D2 - S2 * R );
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

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/ClosestPoint/hkcdClosestPointSegmentSegment.inl
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 11220 B with plain inline with 9798 bytes differing.
__forceinline hkVector4Comparison hkcdClosestPointSegmentSegment( hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B,
		hkVector4Parameter dB, hkVector4& closestPointAout, hkVector4& closestAminusClosestBout, hkSimdReal& distanceSquaredOut )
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

extern const hkVector4ComparisonMask::Mask hkcdGskBase_dimToMaskY[4];   // hkcdGskBase::dimToMaskY
extern const hkVector4ComparisonMask::Mask hkcdGskBase_dimToMaskZ[4];   // hkcdGskBase::dimToMaskZ
extern const hkInt8 hkcdGskBase_maskToIndex[];   // hkcdGskBase::maskToIndex
extern const hkInt8 hkcdGskBase_vertexToEdgeLut[];   // hkcdGskBase::vertexToEdgeLut

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/SupportingVertex/hkcdSupportingVertex.inl
// The vertices of A and B farthest along the direction and against it, four vertices at a time. The numbers of vertices are
// multiples of 4.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 8912 B with plain inline with 7885 bytes differing.
__forceinline void __cdecl hkcdSupportingVertexPoints2(
	const hkcdVertex* __restrict fvA, int numVerticesA,
	const hkcdVertex* __restrict fvB, int numVerticesB,
	hkVector4Parameter directionA, const hkTransform& aTb,
	hkcdVertex* __restrict vertexAinAOut,
	hkcdVertex* __restrict vertexBinBOut,
	hkVector4* __restrict vertexBinAOut )
{
	hkVector4 negDir; negDir.setNeg<4>( directionA );
	hkVector4 directionB; directionB._setRotatedInverseDir( aTb.getRotation(), negDir );

	hk4xVector4 bestVertA; bestVertA.moveLoad( fvA );
	hk4xVector4 bestVertB; bestVertB.moveLoad( fvB );

	hk4xSingle directionAVec; directionAVec.setVector( directionA );
	hk4xSingle directionBVec; directionBVec.setVector( directionB );

	hk4xReal bestDotA; bestDotA.setDot<3>( directionAVec, bestVertA );
	hk4xReal bestDotB; bestDotB.setDot<3>( directionBVec, bestVertB );

	fvA += 4;
	fvB += 4;

	int a = numVerticesA - 4;
	int b = numVerticesB - 4;

	int maxNum = hkMath::min2( a, b );

	while ( maxNum > 0 )
	{
		hk4xVector4 vertA; vertA.moveLoad( fvA );
		hk4xVector4 vertB; vertB.moveLoad( fvB );

		hk4xReal dotA; dotA.setDot<3>( directionAVec, vertA );
		hk4xReal dotB; dotB.setDot<3>( directionBVec, vertB );

		hk4xVector4 bA; bA.setBroadcast( bestDotA );
		hk4xVector4 bB; bB.setBroadcast( bestDotB );

		hk4xMask compA; dotA.greater( bA, compA );
		hk4xMask compB; dotB.greater( bB, compB );

		bestDotA.setSelect( compA, dotA, bestDotA );
		bestVertA.setSelect( compA, vertA, bestVertA );
		bestDotB.setSelect( compB, dotB, bestDotB );
		bestVertB.setSelect( compB, vertB, bestVertB );

		fvA += 4;
		fvB += 4;
		a -= 4;
		b -= 4;
		maxNum -= 4;
	}

	while ( a > 0 )
	{
		hk4xVector4 vertA; vertA.moveLoad( fvA );
		hk4xReal dotA; dotA.setDot<3>( directionAVec, vertA );
		hk4xVector4 bA; bA.setBroadcast( bestDotA );
		hk4xMask compA; dotA.greater( bA, compA );

		bestDotA.setSelect( compA, dotA, bestDotA );
		bestVertA.setSelect( compA, vertA, bestVertA );

		fvA += 4;
		a -= 4;
	}

	while ( b > 0 )
	{
		hk4xVector4 vertB; vertB.moveLoad( fvB );
		hk4xReal dotB; dotB.setDot<3>( directionBVec, vertB );
		hk4xVector4 bB; bB.setBroadcast( bestDotB );
		hk4xMask compB; dotB.greater( bB, compB );
		bestDotB.setSelect( compB, dotB, bestDotB );
		bestVertB.setSelect( compB, vertB, bestVertB );

		fvB += 4;
		b -= 4;
	}

	// the best of the four of A
	hkVector4 bestA;
	{
		hkVector4Comparison cmp1gt0 = bestDotA.getReal<1>().greater( bestDotA.getReal<0>() );
		hkVector4Comparison cmp3gt2 = bestDotA.getReal<3>().greater( bestDotA.getReal<2>() );

		hkSimdReal bestDotA01; bestDotA01.setSelect( cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>() );
		hkVector4 bestVertA01; bestVertA01.setSelect( cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>() );
		hkSimdReal bestDotA23; bestDotA23.setSelect( cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>() );
		hkVector4 bestVertA23; bestVertA23.setSelect( cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>() );

		hkVector4Comparison a01GTa23 = bestDotA01.greater( bestDotA23 );
		bestA.setSelect( a01GTa23, bestVertA01, bestVertA23 );
	}

	// the best of the four of B
	hkVector4 bestB;
	{
		hkVector4Comparison cmp1gt0 = bestDotB.getReal<1>().greater( bestDotB.getReal<0>() );
		hkVector4Comparison cmp3gt2 = bestDotB.getReal<3>().greater( bestDotB.getReal<2>() );

		hkSimdReal bestDotB01; bestDotB01.setSelect( cmp1gt0, bestDotB.getReal<1>(), bestDotB.getReal<0>() );
		hkVector4 bestVertB01; bestVertB01.setSelect( cmp1gt0, bestVertB.getVector<1>(), bestVertB.getVector<0>() );
		hkSimdReal bestDotB23; bestDotB23.setSelect( cmp3gt2, bestDotB.getReal<3>(), bestDotB.getReal<2>() );
		hkVector4 bestVertB23; bestVertB23.setSelect( cmp3gt2, bestVertB.getVector<3>(), bestVertB.getVector<2>() );

		hkVector4Comparison b01GTb23 = bestDotB01.greater( bestDotB23 );
		bestB.setSelect( b01GTb23, bestVertB01, bestVertB23 );
	}

	vertexBinAOut->_setTransformedPos( aTb, bestB );
	vertexAinAOut->assign( bestA );
	vertexBinBOut->assign( bestB );
}

// Q14: every __restrict below that is on a function of the game stands on a pointer parameter that the shared map's decorated name of that function carries (this function, the
// helpers, handlePenetration, getSupportingVertices, pack, _unpackCache, hkcdSupportingVertexPoints2). No byte of this function needs them but the interface's; without them the helpers no longer bind to their game
// copies, and without the interface's the text is refused (the override no longer matches the base).
// src: PC_PDB_2019 0x141517a30 (class and members)
class hkcdGskBase
{
public:
	class ShapeInterface
	{
	public:
		// src: Havok 2014.1.0 SDK, HK_DECLARE_CLASS_ALLOCATOR
		static void __cdecl operator delete( void* p, hk_size_t nbytes )
		{
			if ( p )
			{
				hkMemoryRouter::getInstance().heap().blockFree( p, sizeof( ShapeInterface ) );
			}
		}

		virtual ~ShapeInterface() {}
		virtual void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA, const void* __restrict shapeB,
				const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut,
				hkVector4* vertexBinAout ) const = 0;
	};

	enum ReduceDimensionResult
	{
		REDUCE_DIMENSION_OK,
		REDUCE_DIMENSION_PENETRATION
	};

	enum NextCase
	{
		NEXT_IS_POINT_TRIANGLE,
		NEXT_IS_PENETRATION,
		NEXT_IS_EDGE_EDGE
	};

protected:
	template <int CHECK_ORIENTATION>
	int _checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut );

	template <int SIGN>
	static int __cdecl process_point_edge( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, int dimB,
			hkVector4* __restrict support );

	NextCase _processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, hkBool32 comingFromEdgeEdge,
			hkVector4* __restrict supportOut );

	ReduceDimensionResult reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkVector4& support, bool assumeStaticOjbects );

	static int __cdecl findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots,
			const hkSimdReal& sign );

	static int __cdecl findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra, const hkSimdReal& sign,
			bool assumeStaticOjbects );

	hkcdGsk::GetClosestPointStatus handlePenetration( const ShapeInterface* shapeInterface, const void* shapeA, const void* shapeB,
			const hkTransform& aTb, hkPadSpu<int>& dimA, hkPadSpu<int>& dimB, hkcdGsk::GetClosestPointOutput& output,
			hkVector4* __restrict supportOut );

	hkVector4 m_checkTriangleDots;
	hkPadSpu<int> m_lastDimB;
	hkcdVertex m_verticesA[4];
	hkcdVertex m_verticesBinA[4];
	hkVector4 m_support;
	hkVector4 m_closestPointOnEdgeA;
};

// src: PC_PDB_2019 0x1415178b0 (function and parameter names)
// The search behind findClosestTriangle: of the faces the point is not behind, keeps dropping the farther one of each
// neighbouring pair and returns the first one left, or -1.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 12292 B with plain inline with 10609 bytes differing.
__forceinline int __cdecl hkcdGskBase::findClosestTriangleBackup( const hkVector4& a0, const hkVector4* tetra, const hkVector4& oldDots,
		const hkSimdReal& sign )
{
	int second = 1;
	int last = 2;

	int mask = oldDots.greaterEqualZero().getMask();

	for ( int first = 0; first < 3; second = last, last = first, first++ )
	{
		if ( ( hkVector4Comparison::getMaskForComponent( first ) & mask ) && ( hkVector4Comparison::getMaskForComponent( second ) & mask ) )
		{
			hkVector4 edge0; edge0.setSub( tetra[first], tetra[last] );
			hkVector4 edge1; edge1.setSub( tetra[second], tetra[last] );
			hkVector4 diffA0; diffA0.setSub( a0, tetra[last] );
			hkVector4 diffT3; diffT3.setSub( tetra[3], tetra[last] );

			hkSimdReal dotA0 = diffA0.dot<3>( edge0 );
			hkSimdReal dotA1 = diffA0.dot<3>( edge1 );

			hkSimdReal dotApex0 = diffT3.dot<3>( edge0 );
			hkSimdReal dotApex1 = diffT3.dot<3>( edge1 );

			if ( dotA0 * dotApex1 < dotA1 * dotApex0 )
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( second );
			}
			else
			{
				mask &= ~hkVector4Comparison::getMaskForComponent( first );
			}
		}
	}

	if ( mask & hkVector4ComparisonMask::MASK_XYZ ) return hkVector4Comparison_maskToFirstIndex[mask];

	return -1;
}

// src: PC_PDB_2019 0x141517420 (function, parameter and local names)
// Finds which of the three faces around the apex tetra[3] the point a0 is closest to: -1 when a0 is too close to all of
// them, and 3 (keep the base) when the objects may move and a0 does not project into the base.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 11744 B with plain inline with 10276 bytes differing.
__forceinline int __cdecl hkcdGskBase::findClosestTriangle( const hkVector4& a0, const hkVector4* __restrict tetra,
		const hkSimdReal& sign, bool assumeStaticOjbects )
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

	hkVector4 absDots; absDots.setAbs( dots );
	hkVector4 dotsSquared; dotsSquared.setMul( dots, absDots );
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

	hkVector4 dotsCopy = dots;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 12512 B with it (exact), 12508 B without it with 8080 bytes differing.
	int bestTri = findClosestTriangleBackup( a0, tetra, dotsCopy, sign );
	return bestTri;
}

// src: PC_PDB_2019 0x14150e7d0 (function, parameter and local names)
// Tests the point a against the three edges of the triangle b and returns the mask of the edges it lies inside of. With the
// orientation check on it also gives the normal, turned towards A, in supportOut.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 11148 B with plain inline with 9838 bytes differing.
template <int CHECK_ORIENTATION>
__forceinline int hkcdGskBase::_checkTriangleBoundaries( const hkVector4& a, hkVector4* __restrict b, hkVector4* __restrict supportOut )
{
	hkVector4 edge0; edge0.setSub( b[2], b[1] );
	hkVector4 edge1; edge1.setSub( b[0], b[2] );
	hkVector4 edge2; edge2.setSub( b[1], b[0] );

	hkVector4 support; support.setCross( edge0, edge1 );

	hkVector4 dots;
	{
		hkVector4 pt0; pt0.setSub( a, b[1] );
		hkVector4 pt1; pt1.setSub( a, b[2] );
		hkVector4 pt2; pt2.setSub( a, b[0] );
		hkVector4 a0; a0.setCross( pt0, edge0 );
		hkVector4 a1; a1.setCross( pt1, edge1 );
		hkVector4 a2; a2.setCross( pt2, edge2 );

		hkVector4Util::dot3_3vs3( a0, support, a1, support, a2, support, dots );
	}

	int mask = dots.lessZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();

	if ( CHECK_ORIENTATION )
	{
		hkVector4 pt0; pt0.setSub( m_verticesA[0], m_verticesBinA[0] );
		if ( mask == hkVector4ComparisonMask::MASK_XYZ )
		{
			if ( support.dot<3>( pt0 ).isLessZero() )
			{
				support.setNeg<4>( support );
				hkMath::swapAligned( b[0], b[1] );
				dots.setPermutation<hkVectorPermutation::YXZW>( dots );
			}
		}
		*supportOut = support;
	}

	m_checkTriangleDots = dots;
	return mask;
}

// src: PC_PDB_2019 0x141515e70 (function, parameter and local names)
// Point against edge: returns how many vertices of the edge are still needed and gives the support direction.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 12096 B with plain inline with 10679 bytes differing.
template <int SIGN>
__forceinline int __cdecl hkcdGskBase::process_point_edge( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB, int dimB,
		hkVector4* __restrict support )
{
	hkVector4 edge; edge.setSub( vertexB[1], vertexB[0] );
	hkVector4 a; a.setSub( vertexB[1], vertexA[0] );
	hkVector4 b; b.setSub( vertexB[0], vertexA[0] );
	hkSimdReal adot = a.dot<3>( edge );
	hkSimdReal bdot = b.dot<3>( edge );

	if ( ( adot * bdot ).isLessZero() )
	{
		hkVector4 s; s.setMul( b, adot );
		hkSimdReal edgeLen2 = edge.lengthSquared<3>();
		s.subMul( a, bdot );
		hkVector4 c; c.setCross( edge, s );
		hkSimdReal invEdgeLen2; invEdgeLen2.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>( edgeLen2 );
		if ( SIGN > 0 )
		{
			support->setCross( edge, c );
		}
		else
		{
			support->setCross( c, edge );
		}
		support->mul( invEdgeLen2 );
		return 2;
	}
	else
	{
		hkVector4 newVertexB; newVertexB.setSelect( adot.lessEqualZero(), vertexB[1], vertexB[0] );
		dimB = 1;   // Q14: never read again, kept for the bytes; the library object stores it too. 12512 B with it (exact), 12508 B without it with 8215 bytes differing.
		if ( SIGN > 0 )
		{
			support->setSub( vertexA[0], newVertexB );
		}
		else
		{
			support->setSub( newVertexB, vertexA[0] );
		}
		vertexB[0] = newVertexB;
		return 1;
	}
}

// src: PC_PDB_2019 0x1415165b0 (function, parameter and local names)
// Edge against triangle: either the edge goes through the triangle, or one point of it is closest to the inside of the
// triangle, or one edge of the triangle is dropped and an edge / edge case is left.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 10040 B with plain inline with 9125 bytes differing.
__forceinline hkcdGskBase::NextCase hkcdGskBase::_processEdgeTriangle( hkVector4* __restrict vertexA, hkVector4* __restrict vertexB,
		hkBool32 comingFromEdgeEdge, hkVector4* __restrict supportOut )
{
	if ( comingFromEdgeEdge )
	{
		hkVector4 edge0; edge0.setSub( vertexB[1], vertexB[2] );
		hkVector4 edge1; edge1.setSub( vertexB[0], vertexB[2] );

		hkVector4 normal; normal.setCross( edge0, edge1 );

		hkVector4 diff0; diff0.setSub( vertexA[0], vertexB[0] );
		hkVector4 diff1; diff1.setSub( vertexA[1], vertexB[0] );

		hkSimdReal dot0 = normal.dot<3>( diff0 );
		hkSimdReal dot1 = normal.dot<3>( diff1 );
		hkSimdReal dot0Sqrd = dot0 * dot0;
		hkSimdReal dot1Sqrd = dot1 * dot1;
		if ( ( dot0 * dot1 ).isLessZero() )
		{
			{
				hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( vertexA[0], vertexA[1], a );
				hkSimdReal noTolerance; noTolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], noTolerance, 0 ) )
				{
					return NEXT_IS_PENETRATION;
				}
			}

			// Q14: the point against triangle test below jumps back here, as in the library object. As an if / else the
			// function is 12512 B with 5610 bytes differing (12512 B, exact, with the jump).
closest_edge:
			{
				hkVector4 edgeA; edgeA.setSub( vertexA[1], vertexA[0] );
				hkVector4 unusedPoint;
				hkSimdReal distSqr0;
				hkSimdReal distSqrEdge1;
				hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge0, unusedPoint, unusedPoint, distSqr0 );
				hkcdClosestPointSegmentSegment( vertexA[0], edgeA, vertexB[2], edge1, unusedPoint, unusedPoint, distSqrEdge1 );

				hkVector4Comparison edge1Closer = distSqr0.greater( distSqrEdge1 );
				hkVector4 newVertexB0; newVertexB0.setSelect( edge1Closer, vertexB[0], vertexB[1] );
				hkVector4 newVertexB1; newVertexB1 = vertexB[2];
				vertexB[0] = newVertexB0;
				vertexB[1] = newVertexB1;
				return NEXT_IS_EDGE_EDGE;
			}
		}

		hkVector4 closerVertexA; closerVertexA.setSelect( dot0Sqrd.less( dot1Sqrd ), vertexA[0], vertexA[1] );

		int edgeMask = _checkTriangleBoundaries<1>( closerVertexA, &vertexB[0], supportOut );   // Q14: spelled as the library object computes it; 12512 B with it (exact), 12496 B with plain vertexB with 10664 bytes differing
		if ( edgeMask == hkVector4ComparisonMask::MASK_XYZ )
		{
			vertexA[0] = closerVertexA;
			return NEXT_IS_POINT_TRIANGLE;
		}
		goto closest_edge;
	}
	else
	{
		hkVector4 oldDots = m_checkTriangleDots;
		{
			hkVector4 va0; va0.setSub( vertexA[0], vertexB[0] );
			hkVector4 va1; va1.setSub( vertexA[1], vertexB[0] );

			hkSimdReal dot0 = supportOut->dot<3>( va0 );
			hkSimdReal dot1 = supportOut->dot<3>( va1 );

			if ( ( dot0 * dot1 ).isLessZero() )
			{
				hkSimdReal a = dot0 / ( dot0 - dot1 );
				hkVector4 pointOnSurface; pointOnSurface.setInterpolate( vertexA[0], vertexA[1], a );
				hkSimdReal noTolerance; noTolerance.setZero();
				if ( hkcdIntersectPointTriangle( pointOnSurface, vertexB[0], vertexB[1], vertexB[2], noTolerance, 0 ) )
				{
					return NEXT_IS_PENETRATION;
				}
			}
		}

		int edgeMask = _checkTriangleBoundaries<0>( vertexA[1], &vertexB[0], supportOut );   // Q14: spelled as the library object computes it; 12512 B with it (exact), 12512 B with plain vertexB with 4489 bytes differing
		if ( edgeMask == hkVector4ComparisonMask::MASK_XYZ )
		{
			vertexA[0] = vertexA[1];
			return NEXT_IS_POINT_TRIANGLE;
		}

		if ( edgeMask == hkVector4ComparisonMask::MASK_YZ ) goto remove_b0;
		if ( edgeMask == hkVector4ComparisonMask::MASK_XZ ) goto remove_b1;
		if ( edgeMask == hkVector4ComparisonMask::MASK_XY ) goto keep_first_two;

		if ( edgeMask == hkVector4ComparisonMask::MASK_X )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<1>();
			hkSimdReal oldDot1 = oldDots.getComponent<2>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<1>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<2>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto keep_first_two; else goto remove_b1;
		}
		if ( edgeMask == hkVector4ComparisonMask::MASK_Y )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<2>();
			hkSimdReal oldDot1 = oldDots.getComponent<0>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<2>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<0>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto remove_b0; else goto keep_first_two;
		}
		if ( edgeMask == hkVector4ComparisonMask::MASK_Z )
		{
			hkSimdReal oldDot0 = oldDots.getComponent<0>();
			hkSimdReal oldDot1 = oldDots.getComponent<1>();
			hkSimdReal d0 = m_checkTriangleDots.getComponent<0>() - oldDot0;
			hkSimdReal d1 = m_checkTriangleDots.getComponent<1>() - oldDot1;
			if ( oldDot1 * d0 > oldDot0 * d1 ) goto remove_b1;
		}

remove_b0:
		vertexB[0] = vertexB[2];
		return NEXT_IS_EDGE_EDGE;

remove_b1:
		vertexB[1] = vertexB[2];

keep_first_two:
		return NEXT_IS_EDGE_EDGE;
	}
}

// src: PC_PDB_2019 0x14151c8e0 (function name)
// Drops the vertices of both simplices that do not support the closest points and gives the direction between these.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 4360 B with plain inline with 3959 bytes differing.
__forceinline hkcdGskBase::ReduceDimensionResult hkcdGskBase::reduceDimension( hkPadSpu<int>& dimA, hkPadSpu<int>& dimB,
		hkVector4& support, bool assumeStaticOjbects )
{
	hkVector4* vertsA;
	hkVector4* vertsB;
	hkVector4 vertA;
	hkSimdReal factor;

	while ( 1 )
	{
		switch ( ( dimA << 3 ) | dimB )
		{
			case ( 1 << 3 ) | 1:
point_point:
			{
				support.setSub( m_verticesA[0], m_verticesBinA[0] );
				break;
			}

			case ( 1 << 3 ) | 2:
point_edge:
			{
				dimB = process_point_edge<1>( m_verticesA, m_verticesBinA, dimB, &support );
				break;
			}

			case ( 2 << 3 ) | 1:
edge_point:
			{
				dimA = process_point_edge<-1>( m_verticesBinA, m_verticesA, dimA, &support );
				break;
			}

			case ( 1 << 3 ) | 3:
point_triangle:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesA[0], &m_verticesBinA[0], &support );
				if ( mask == hkVector4ComparisonMask::MASK_XYZ )
				{
					break;
				}

				int CI = hkcdGskBase_maskToIndex[mask];
				dimB = 2;

				if ( CI < 0 )
				{
					CI += 8;
					if ( CI >= 3 )
					{
						dimA = 1;
						dimB = 1;
						goto point_point;
					}
					m_verticesBinA[CI] = m_verticesBinA[2];
					goto point_edge;
				}

				int LI = hkcdGskBase_vertexToEdgeLut[CI];
				int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];

				hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[CI] );
				hkVector4 ledge; ledge.setSub( m_verticesBinA[LI], m_verticesBinA[CI] );
				hkVector4 uedge; uedge.setSub( m_verticesBinA[UI], m_verticesBinA[CI] );

				if ( diff.dot<3>( ledge ).isLessZero() )
				{
					m_verticesBinA[LI] = m_verticesBinA[2];
					if ( diff.dot<3>( uedge ).isLessZero() )
					{
						if ( UI == dimB )
						{
							UI = LI;
						}
						dimB = 1;
						m_verticesBinA[UI] = m_verticesBinA[1];
						goto point_point;
					}
				}
				else
				{
					m_verticesBinA[UI] = m_verticesBinA[2];
				}
				goto point_edge;
			}

			case ( 3 << 3 ) | 1:
triangle_point:
			{
				int mask = _checkTriangleBoundaries<1>( m_verticesBinA[0], &m_verticesA[0], &support );
				if ( mask == hkVector4ComparisonMask::MASK_XYZ )
				{
					break;
				}

				int CI = hkcdGskBase_maskToIndex[mask];
				dimA = 2;

				if ( CI < 0 )
				{
					CI += 8;
					if ( CI >= 3 )
					{
						dimA = 1;
						dimB = 1;
						goto point_point;
					}
					m_verticesA[CI] = m_verticesA[2];
					goto edge_point;
				}

				int LI = hkcdGskBase_vertexToEdgeLut[CI];
				int UI = hkcdGskBase_vertexToEdgeLut[CI + 2];

				hkVector4 diff; diff.setSub( m_verticesBinA[0], m_verticesA[CI] );
				hkVector4 ledge; ledge.setSub( m_verticesA[LI], m_verticesA[CI] );
				hkVector4 uedge; uedge.setSub( m_verticesA[UI], m_verticesA[CI] );

				if ( diff.dot<3>( ledge ).isLessZero() )
				{
					m_verticesA[LI] = m_verticesA[2];
					if ( diff.dot<3>( uedge ).isLessZero() )
					{
						if ( UI == dimA )
						{
							UI = LI;
						}
						dimA = 1;
						m_verticesA[UI] = m_verticesA[1];
						goto point_point;
					}
				}
				else
				{
					m_verticesA[UI] = m_verticesA[2];
				}
				goto edge_point;
			}

			case ( 3 << 3 ) | 2:
			{
				vertsA = m_verticesBinA;
				vertsB = m_verticesA;
				goto process_edge_triangle;
			}

			case ( 2 << 3 ) | 3:
			{
				vertsA = m_verticesA;
				vertsB = m_verticesBinA;

process_edge_triangle:
				NextCase nextcase = _processEdgeTriangle( vertsA, vertsB, m_lastDimB == 2, &support );
				switch ( nextcase )
				{
					case NEXT_IS_EDGE_EDGE:
						dimA = 2;
						dimB = 2;
						goto edge_edge;
					case NEXT_IS_PENETRATION:
						goto penetration;
					case NEXT_IS_POINT_TRIANGLE:
						if ( dimA == 2 )
						{
							dimA = 1;
						}
						else
						{
							dimB = 1;
						}
				}
				break;
			}

			case ( 2 << 3 ) | 2:
edge_edge:
			{
				hkVector4 a0 = m_verticesA[0];
				hkVector4 a1 = m_verticesA[1];
				hkVector4 b0 = m_verticesBinA[0];
				hkVector4 b1 = m_verticesBinA[1];
				hkVector4 edgeA; edgeA.setSub( a1, a0 );
				hkVector4 edgeB; edgeB.setSub( b1, b0 );

				support.setCross( edgeA, edgeB );
				hkVector4 planeB; planeB.setCross( support, edgeA );
				hkVector4 planeA; planeA.setCross( support, edgeB );

				hkVector4 a0minusB0; a0minusB0.setSub( a0, b0 );
				hkVector4 b1minusA0; b1minusA0.setSub( b1, a0 );
				hkVector4 b0minusA1; b0minusA1.setSub( b0, a1 );

				hkVector4 dots; hkVector4Util::dot3_4vs4( a0minusB0, planeA, b0minusA1, planeA, a0minusB0, planeB, b1minusA0, planeB,
						dots );
				hkVector4Comparison comp = dots.greaterZero();

				if ( comp.allAreSet() )
				{
					hkSimdReal a = dots.getComponent<0>();
					hkSimdReal b = dots.getComponent<1>();
					hkSimdReal r = a / ( a + b );
					hkSimdReal side = support.dot<3>( a0minusB0 );
					support.setFlipSign( support, side );
					m_closestPointOnEdgeA.setInterpolate( a0, a1, r );
					break;
				}

				int mask = comp.getMask();
				switch ( mask )
				{
					case hkVector4ComparisonMask::MASK_XZW:
						m_verticesA[0] = m_verticesA[1];
					case hkVector4ComparisonMask::MASK_YZW:
						dimA = 1;
						goto point_edge;
					case hkVector4ComparisonMask::MASK_XYZ:
						m_verticesBinA[0] = m_verticesBinA[1];
					case hkVector4ComparisonMask::MASK_XYW:
						dimB = 1;
						goto edge_point;
				}

				hkVector4 unusedOffset;
				hkSimdReal unusedDistance;
				hkVector4Comparison clampedEnds = hkcdClosestPointSegmentSegment( a0, edgeA, b0, edgeB, m_closestPointOnEdgeA,
						unusedOffset, unusedDistance );
				int result = clampedEnds.getMask();
				if ( result == 0 )
				{
					hkSimdReal side = support.dot<3>( a0minusB0 );
					support.setFlipSign( support, side );
					break;
				}

				if ( result & hkVector4ComparisonMask::MASK_X )
				{
					hkcdVertex v1 = m_verticesA[1];
					m_verticesA[0] = v1;
					dimA = 1;
				}
				else if ( result & hkVector4ComparisonMask::MASK_Y )
				{
					dimA = 1;
				}

				if ( result & hkVector4ComparisonMask::MASK_Z )
				{
					m_verticesBinA[0] = m_verticesBinA[1];
					dimB = 1;
				}
				else if ( result & hkVector4ComparisonMask::MASK_W )
				{
					dimB = 1;
				}
				continue;
			}

			case ( 1 << 3 ) | 4:
			{
				factor = hkSimdReal::getConstant( HK_QUADREAL_1 );
				vertA = m_verticesA[0];
				vertsB = &m_verticesBinA[0];
				goto process_tetra;
			}

			case ( 4 << 3 ) | 1:
			{
				factor = hkSimdReal::getConstant( HK_QUADREAL_MINUS1 );
				vertA = m_verticesBinA[0];
				vertsB = &m_verticesA[0];

process_tetra:
				int maxIndex = findClosestTriangle( vertA, vertsB, factor, assumeStaticOjbects );
				if ( maxIndex >= 0 )
				{
					vertsB[maxIndex] = vertsB[3];
					if ( dimA == 4 )
					{
						dimA = 3;
						goto triangle_point;
					}
					dimB = 3;
					goto point_triangle;
				}
				goto penetration;
			}

			default:
penetration:
				return REDUCE_DIMENSION_PENETRATION;
		}
		break;
	}

	m_lastDimB = dimB;
	return REDUCE_DIMENSION_OK;
}

// src: PDB 1.10.155 (class and members)
struct hkcdGsk_Vector4Shape
{
	// src: PDB 1.10.155 0x1415172a0
	// The ids are indices into the vertices.
	void convertVertexIdsToVertices( const hkUint8* ids, int numVerts, hkcdVertex* verticesOut ) const
	{
		do
		{
			int index = *( ids++ );
			*( verticesOut++ ) = m_vertices[index];
		}
		while ( --numVerts );
	}

	const hkcdVertex* m_vertices;
	int m_numVertices;
};

// src: PDB 1.10.155 (class and members)
struct hkcdGsk_Vector4ShapeInterface : public hkcdGskBase::ShapeInterface
{
	// src: PC_PDB_2019 0x14151a9b0
	// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 8924 B with plain inline with 7913 bytes differing.
	virtual __forceinline void getSupportingVertices( const void* __restrict shapeA, const hkVector4& directionA,
			const void* __restrict shapeB, const hkTransform& aTb, hkcdVertex* __restrict vertexAinAOut,
			hkcdVertex* __restrict vertexBinBOut, hkVector4* vertexBinAout ) const
	{
		const hkcdGsk_Vector4Shape* sA = static_cast<const hkcdGsk_Vector4Shape*>( shapeA );
		const hkcdGsk_Vector4Shape* sB = static_cast<const hkcdGsk_Vector4Shape*>( shapeB );

		hkcdSupportingVertexPoints2( sA->m_vertices, sA->m_numVertices, sB->m_vertices, sB->m_numVertices, directionA, aTb,
				vertexAinAOut, vertexBinBOut, vertexBinAout );
	}

	// src: PC_PDB_2019 0x1415170e0
	// Gets the vertices of both simplices back from the ids in the cache.
	void _unpackCache( const void* __restrict gskCache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
			hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB ) const
	{
		const hkcdGsk::Cache* cache = static_cast<const hkcdGsk::Cache*>( gskCache );
		const hkcdGsk_Vector4Shape* sA = static_cast<const hkcdGsk_Vector4Shape*>( shapeA );
		const hkcdGsk_Vector4Shape* sB = static_cast<const hkcdGsk_Vector4Shape*>( shapeB );
		dimA = cache->getDimA();
		dimB = cache->getDimB();
		sA->convertVertexIdsToVertices( cache->getVertexIdsA(), dimA, verticesOfAinA );
		sB->convertVertexIdsToVertices( cache->getVertexIdsB(), dimB, verticesOfBinB );
	}
};

// src: PC_PDB_2019 0x141517a30 (class and member); the template parameter's name is ours
template <typename SHAPE_INTERFACE>
class hkcdGskImpl : public hkcdGskBase
{
protected:
	hkcdGsk::GetClosestPointStatus getClosestPointImpl( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB,
			const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict vertsBinB, hkPadSpu<int>& dimAInout,
			hkPadSpu<int>& dimBInout, hkcdGsk::GetClosestPointOutput& output );

public:
	template <typename GSK_CACHE>
	hkcdGsk::GetClosestPointStatus getClosestPoint( const SHAPE_INTERFACE* shapeInterface, const void* shapeA, const void* shapeB,
			const hkcdGsk::GetClosestPointInput& input, GSK_CACHE* __restrict cache, hkcdGsk::GetClosestPointOutput& output );
};

// src: PC_PDB_2019 0x141517a30
// The closest points of two convex shapes (GJK): starting from the cached simplices, reduces them to the closest features,
// asks both shapes for the vertices farthest along the direction between these and adds them, until no vertex brings the
// shapes closer. Overlapping shapes go to handlePenetration.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 391 B with plain inline with 377 bytes differing.
template <>
__forceinline hkcdGsk::GetClosestPointStatus hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPointImpl( const hkcdGsk_Vector4ShapeInterface* shapeInterface,
		const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input, const hkVector4* __restrict vertsBinB,
		hkPadSpu<int>& dimAInout, hkPadSpu<int>& dimBInout, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA = dimAInout;
	hkPadSpu<int> dimB = dimBInout;
	hkVector4 closestPointSupport; closestPointSupport.setZero();

	hkVector4Util::transformPoints( input.m_aTb, &vertsBinB[0], dimB, &m_verticesBinA[0] );
	m_verticesBinA[0].setW( vertsBinB[0] );
	m_verticesBinA[1].setW( vertsBinB[1] );
	m_verticesBinA[2].setW( vertsBinB[2] );

	hkSimdReal terminationEps; terminationEps.setFromFloat( 1e-5f );
	hkcdGsk::GetClosestPointStatus result = hkcdGsk::STATUS_OK_NOT_PENTRATING;

	while ( 1 )
	{
		hkcdVertex newVertexA;
		hkcdVertex newVertexBinB;
		hkcdVertex newVertexBinA;
		hkVector4 supportA;

		hkSimdReal terminationGrowthRate; terminationGrowthRate.setFromFloat( input.m_terminationGrowthRate );
		terminationEps = terminationEps * terminationGrowthRate;

		ReduceDimensionResult reduceDimensionResult = reduceDimension( dimA, dimB, closestPointSupport, true );

		{
			hkSimdReal supportLengthSquared = closestPointSupport.dot<3>( closestPointSupport );
			hkSimdReal invSupportLength = supportLengthSquared.sqrtInverse();
			hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
			hkSimdReal unscaledDist = diff.dot<3>( closestPointSupport );

			closestPointSupport.mul( invSupportLength );
			hkSimdReal dist = unscaledDist * invSupportLength;
			hkSimdReal terminationEpsQuad = terminationEps * terminationEps; terminationEpsQuad = terminationEpsQuad * terminationEpsQuad;

			if ( reduceDimensionResult != REDUCE_DIMENSION_OK || dist < terminationEps || supportLengthSquared < terminationEpsQuad )
			{
				if ( input.m_handlePenetration.val() )
				{
					hkVector4 handlePenetrationSupportOut;
					hkMonitorStream& stream = hkMonitorStream::getInstance();
					HK_TIMER_INTERN( stream, "Penetration", "T" );
					result = handlePenetration( shapeInterface, shapeA, shapeB, input.m_aTb, dimA, dimB, output,
							&handlePenetrationSupportOut );
					closestPointSupport = handlePenetrationSupportOut;
					HK_TIMER_INTERN( stream, "", "E" );
				}
				else
				{
					if ( dimA + dimB > 4 )
					{
						if ( dimA > dimB ) { dimA = 3; dimB = 1; }
						else { dimA = 1; dimB = 3; }
					}
					result = hkcdGsk::STATUS_PENETRATING;
				}
				goto end;
			}
		}

		supportA.setNeg<4>( closestPointSupport );

		shapeInterface->hkcdGsk_Vector4ShapeInterface::getSupportingVertices( shapeA, supportA, shapeB, input.m_aTb, &newVertexA,
				&newVertexBinB, &newVertexBinA );
		newVertexBinA.setW( newVertexBinB );

		{
			hkVector4 ref; ref.set( input.m_coreCollisionTolerance, terminationEps, terminationEps, terminationEps );
			hkVector4 epsVector; epsVector.setAll( terminationEps );
			hkVector4 diff; diff.setSub( newVertexA, newVertexBinA );
			hkVector4 diffA0; diffA0.setSub( newVertexA, m_verticesA[0] );
			hkVector4 diffA1; diffA1.setSub( newVertexA, m_verticesA[1] );
			hkVector4 diffA2; diffA2.setSub( newVertexA, m_verticesA[2] );
			hkVector4 diffB0; diffB0.setSub( newVertexBinA, m_verticesBinA[0] );
			hkVector4 diffB1; diffB1.setSub( newVertexBinA, m_verticesBinA[1] );
			hkVector4 diffB2; diffB2.setSub( newVertexBinA, m_verticesBinA[2] );

			hkVector4 supportCopy = closestPointSupport;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 12512 B with it (exact), 12508 B without it with 8297 bytes differing.
			hkVector4 dots; hkVector4Util::dot3_3vs3( supportCopy, diff, supportA, diffA0, supportCopy, diffB0, dots );
			hkVector4 dots2; hkVector4Util::dot3_4vs4( supportA, diffA1, supportA, diffA2, supportCopy, diffB1, supportCopy, diffB2,
					dots2 );

			hkVector4Comparison c = dots.greater( ref );
			hkVector4Comparison shouldIgnore = dots2.less( epsVector );
			int mask = c.getMask<hkVector4ComparisonMask::MASK_XYZ>();

			switch ( mask )
			{
				case 0:
					break;

				case hkVector4ComparisonMask::MASK_X:
				case hkVector4ComparisonMask::MASK_XY:
				case hkVector4ComparisonMask::MASK_XZ:
				case hkVector4ComparisonMask::MASK_XYZ:
				{
					output.m_distance = dots.getComponent<0>();
					output.m_normalInA = closestPointSupport;
					result = hkcdGsk::STATUS_PD_DISTANCE_TOO_BIG;
					goto end;
				}

				case hkVector4ComparisonMask::MASK_YZ:
					if ( dots.getComponent<2>() > dots.getComponent<1>() )
					{
						goto add_vertex_B;
					}

				case hkVector4ComparisonMask::MASK_Y:
					if ( !shouldIgnore.anyIsSet( hkcdGskBase_dimToMaskY[dimA] ) )
					{
						m_verticesA[dimA] = newVertexA;
						dimA = dimA + 1;
						continue;
					}
					break;

				case hkVector4ComparisonMask::MASK_Z:
add_vertex_B:
					if ( !shouldIgnore.anyIsSet( hkcdGskBase_dimToMaskZ[dimB] ) )
					{
						m_verticesBinA[dimB] = newVertexBinA;
						dimB = dimB + 1;
						continue;
					}
					break;
			}
		}
		break;
	}

	{
		hkVector4 diff; diff.setSub( m_verticesA[0], m_verticesBinA[0] );
		hkVector4 normalCopy = closestPointSupport;   // Q14: the PDB lists no such local, kept for the bytes (the library object has it); 12512 B with it (exact), 12508 B without it with 8293 bytes differing.
		hkSimdReal dist = diff.dot<3>( closestPointSupport );
		output.m_normalInA = closestPointSupport;
		output.m_distance = dist;

		hkVector4 pointAinA;
		if ( dimA == 1 )
		{
			pointAinA = m_verticesA[0];
		}
		else if ( dimB == 1 )
		{
			pointAinA.setAddMul( m_verticesBinA[0], normalCopy, dist );
		}
		else
		{
			pointAinA = m_closestPointOnEdgeA;
		}
		output.m_pointAinA = pointAinA;
	}

end:
	dimAInout = dimA;
	dimBInout = dimB;
	return result;
}

// src: PC_PDB_2019 0x14150ec40
// Reads the simplices from the cache, finds the closest points and writes the simplices back.
// Q14: forced inline, kept for the bytes; 12512 B with it (exact), 126 B with plain inline with 113 bytes differing.
template <>
template <>
__forceinline hkcdGsk::GetClosestPointStatus hkcdGskImpl<hkcdGsk_Vector4ShapeInterface>::getClosestPoint<hkcdGsk::Cache>( const hkcdGsk_Vector4ShapeInterface* shapeInterface,
		const void* shapeA, const void* shapeB, const hkcdGsk::GetClosestPointInput& input,
		hkcdGsk::Cache* __restrict cache, hkcdGsk::GetClosestPointOutput& output )
{
	hkPadSpu<int> dimA( 0 );
	hkPadSpu<int> dimB( 0 );
	hkcdVertex verticesBinB[3];

	shapeInterface->_unpackCache( cache, shapeA, shapeB, dimA, m_verticesA, dimB, verticesBinB );

	hkcdGsk::GetClosestPointStatus status = getClosestPointImpl( shapeInterface, shapeA, shapeB, input, verticesBinB, dimA, dimB, output );

	cache->pack( dimA, dimB, status, m_verticesA, m_verticesBinA );
	return status;
}

// src: PC_PDB_2019 0x14150b4e0
// The closest points of two convex hulls given by their vertices. The two pointers to the shapes are not used.
hkcdGsk::GetClosestPointStatus __cdecl hkcdGsk::getClosestPoint( const void*, const hkcdVertex* vertsA, int numVertsA, const void*,
		const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output )
{
	hkcdGsk_Vector4ShapeInterface shapeInterface;
	hkcdGsk_Vector4Shape shapeA = { vertsA, numVertsA };
	hkcdGsk_Vector4Shape shapeB = { vertsB, numVertsB };
	hkcdGskImpl<hkcdGsk_Vector4ShapeInterface> gsk;
	return gsk.getClosestPoint( &shapeInterface, &shapeA, &shapeB, input, cache, output );
}
