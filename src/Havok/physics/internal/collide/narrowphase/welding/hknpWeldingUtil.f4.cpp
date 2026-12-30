// Functions of Havok/physics/internal/collide/narrowphase/welding/hknpWeldingUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141900c50  Havok/physics/internal/collide/narrowphase/welding/hknpWeldingUtil.cpp:322
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpWeldingUtil_neighborWeld {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (layouts of the types below)
struct hknpShapeCollector;


namespace hkcdGsk
{
	struct Cache
	{
		hkUint8 m_vertexIds[4];   // 0x00
		hkUint8 m_dimAb;          // 0x04
	};
}

// src: PC_PDB_2019 hknpManifoldCollisionCache (hknpCollisionCache base)
struct hknpManifoldCollisionCache
{
	hkUint32 m_bodyA;             // 0x00
	hkUint32 m_bodyB;             // 0x04
	hkUint8 m_type;               // 0x08
	hkUint8 m_sizeDiv16;          // 0x09
	union
	{
		struct
		{
			hkUint8 m_edgeWeldingInfo;
			hkUint8 m_propertiesStartOffset;
		} m_gsk;
		hkUint16 m_data16;
	} m_scratch;                  // 0x0a
	hkUint16 m_linearTim;         // 0x0c
	hkUint16 m_qualityFlagsOrTriggerFlags; // 0x0e
	hkcdGsk::Cache m_gskCache;    // 0x10
};

// src: PC_PDB_2019 hkcdManifold4
struct hkcdManifold4
{
	int m_numPoints;              // 0x00
	hkReal m_minimumDistance;     // 0x04
	hkVector4f m_normal;          // 0x10
	hkVector4f m_weldNormal;      // 0x20
	hkReal m_distances[4];        // 0x30
	hkVector4f m_positions[4];    // 0x40

	// src: Havok 2014.1.0 hkcdManifold4.h
	__forceinline hkSimdFloat32 getMinimumDistance() const
	{
		return hkSimdFloat32::fromFloat( m_minimumDistance );
	}
};

// src: PC_PDB_2019 hknpManifoldBase
struct hknpManifoldBase : public hkcdManifold4
{
	hkVector4f m_gskPosition;                     // 0x80
	hkUint8 m_manifoldType;                       // 0x90
	hkUint8 m_useIncreasedIterations;             // 0x91
	hkUint8 m_isNewSurface;                       // 0x92
	hkUint8 m_isNewManifold;                      // 0x93
	int m_numVerticesOfQuad;                      // 0x94
	const hknpMaterial* m_materialB;              // 0x98
	hkUint32 m_shapeKeyA;                         // 0xa0
	hkUint32 m_shapeKeyB;                         // 0xa4
	hknpManifoldCollisionCache* m_collisionCache; // 0xa8
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory; // 0xb0
	hkVector4f m_comAOffset;                      // 0xc0
	hkVector4f m_comBOffset;                      // 0xd0
	hkVector4f m_invInertiaAndMassFactorA;        // 0xe0
	hkVector4f m_invInertiaAndMassFactorB;        // 0xf0
};

struct hknpManifold : public hknpManifoldBase
{
};



// src: Havok 2014.1.0 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:

		__forceinline T* begin();

	protected:

		__forceinline hkFixedArray() {}

		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

// src: Havok 2014.1.0 hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
	public:

		__forceinline hkLocalBuffer( int n, const char* what = 0 );

		__forceinline ~hkLocalBuffer();
};

template <typename T>
__forceinline hkLocalBuffer<T>::hkLocalBuffer( int capacity, const char* what )
{
	this->m_data = hkAllocateStack<T>( capacity );
	this->m_size = capacity;
}

template <typename T>
__forceinline hkLocalBuffer<T>::~hkLocalBuffer()
{
	hkDeallocateStack( this->m_data.val(), this->m_size );
}

template <typename T>
T* hkFixedArray<T>::begin()
{
	return m_data;
}

// src: Havok 2014.1.0 hkcdWeldingUtil.h
struct hkcdWeldingUtil
{
	struct Config
	{
		hkReal m_radiusA;      // 0x00
		hkReal m_tolerance;    // 0x04
	};

	struct MotionWeldConfig;

	static hkResult __cdecl motionWeldCvxVsCvx( const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4* weldedNormalInOut );

	static __forceinline void _applyModifiedNormal( hkVector4Parameter newNormal, hkSimdRealParameter radiusA, hkcdManifold4* __restrict manifoldBInOut );
};

// src: Havok 2014.1.0 hkcdWeldingUtil.h (declaration); body after the 2013.2 hkcdWeldingUtil.inl, with the
// 2014 manifold's distance loop and minimum distance as the PDB's inline record shows
// @f4-second-body 0x141782130
__forceinline void hkcdWeldingUtil::_applyModifiedNormal( hkVector4Parameter newNormal, hkSimdRealParameter radiusA, hkcdManifold4* __restrict manifoldBInOut )
{
	// Point on Aw
	hkVector4* __restrict pOnBs = manifoldBInOut->m_positions;
	hkVector4 planeB = manifoldBInOut->m_normal;

	hkSimdReal product = manifoldBInOut->m_normal.dot<3>( newNormal );
	hkVector4 projDirection; projDirection.setAddMul( planeB, newNormal, -product );

	// Ensure distance is positive
	product.setAbs( product );

	hkVector4 minDist4; minDist4.setConstant<HK_QUADREAL_MAX>();
	const int numPoints = manifoldBInOut->m_numPoints;
	for ( int i = 0; i < numPoints; i += 4 )
	{
		hkVector4 newDistances; newDistances.load<4>( &manifoldBInOut->m_distances[i] );
		hkVector4 radiusCorrectedDistance; radiusCorrectedDistance.setAdd( newDistances, radiusA );

		// Move points on B to their projection points (relating to the point on A and the welded normal)
		pOnBs[0].setAddMul( pOnBs[0], projDirection, radiusCorrectedDistance.getComponent<0>() );
		pOnBs[1].setAddMul( pOnBs[1], projDirection, radiusCorrectedDistance.getComponent<1>() );
		pOnBs[2].setAddMul( pOnBs[2], projDirection, radiusCorrectedDistance.getComponent<2>() );
		pOnBs[3].setAddMul( pOnBs[3], projDirection, radiusCorrectedDistance.getComponent<3>() );

		// Scale distances to projected length
		radiusCorrectedDistance.mul( product );
		newDistances.setSub( radiusCorrectedDistance, radiusA );
		minDist4.setMin( minDist4, newDistances );
		newDistances.store<4>( &manifoldBInOut->m_distances[i] );
	}
	minDist4.horizontalMin<4>().store<1>( &manifoldBInOut->m_minimumDistance );
	manifoldBInOut->m_normal = newNormal;
}

// src: Havok 2013.2 hk1AxisSweep.cpp hkRealToOrderedUint (same expression; the bit read written as a cast); PC_PDB_2019 0x141901810
// @f4-second-body 0x141901810
__forceinline hkUint32 hkRealToOrderedUint(const hkReal& in)
{
	hkInt32 i = *reinterpret_cast<const hkInt32*>( &in );
	return ( hkUint32( i >> 31 ) | hkUint32( 0x80000000 ) ) ^ hkUint32( i );
}

// src: PC_PDB_2019 hknpWeldingUtil
struct hknpWeldingUtil : public hkcdWeldingUtil
{
	enum motionWeldSetupResult
	{
		MOTION_WELD_SETUP_OK = 0,
		MOTION_WELD_SETUP_NO_SHAPE = 1,
		MOTION_WELD_SETUP_NO_VERTICES = 2,
		MOTION_WELD_SETUP_PENETRATING = 3
	};

	// src: PC_PDB_2019 hknpWeldingUtil::ManifoldData
	struct ManifoldData
	{
		hkVector4f m_triangleNormal;  // 0x00
		hkVector4f m_normal;          // 0x10
		hkVector4f m_gskPosition;     // 0x20
		union
		{
			hkUint32 m_asInt;
			hkReal m_asFloat;
		} m_distance;                 // 0x30
		hkUint8 m_dimB;               // 0x34
		hkBool m_isTriangleOrQuad;    // 0x35
		hknpManifold* m_manifold;     // 0x38
		hkUint16 m_weldedBy;          // 0x40

		bool operator<( const ManifoldData& other ) const;
	};

	static motionWeldSetupResult __cdecl setupMotionWeldConfigBodyB( const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifold& manifold,
		const hkSimdFloat32& motionWeldAccuracy, MotionWeldConfig* motionConfig, hkcdVertex* vertexBufferB, hknpShapeCollector* leafShapeCollector );

	static void __cdecl neighborWeld( hknpManifold* manifolds, ManifoldData* extraDatas, int manifoldStriding, int numManifolds,
		const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpShapeCollector* leafShapeCollector,
		const hkcdWeldingUtil::Config& config, hkcdWeldingUtil::MotionWeldConfig* motionConfig );
};

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 hkSort.h (hkAlgorithm::less, verbatim)
	/// function object that routes calls to operator<
	template<typename T>
	class less
	{
		public:

			__forceinline hkBool32 operator() ( const T& a, const T& b )
			{
				return ( a < b );
			}
	};

	// src: Havok 2014.1.0 hkSort.h (declarations, verbatim)
	/// quick sort. You supply the functor, see hkAlgorithm::less for an example functor.
	template<typename T, typename L>
	__forceinline	void __cdecl quickSort(T *pArr, int iSize, L cmpLess);

	template<typename T>
	__forceinline	void __cdecl quickSort(T *pArr, int iSize)
	{
		quickSort( pArr, iSize, less<T>() );
	}

	template< typename T, typename L >
	void __cdecl quickSortRecursive(T *pArr, int d, int h, L cmpLess);

	// src: Havok 2014.1.0 hkSort.inl (verbatim)
	template<typename T, typename L>
	void __cdecl quickSort(T *pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int	low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr,low,high, cmpLess);
		}
	}
}

// src: PC_PDB_2019 0x141900c50
void hknpWeldingUtil::neighborWeld( hknpManifold* manifolds, ManifoldData* extraDatas, int manifoldStriding, int numManifolds,
	const hknpCdBody& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpShapeCollector* leafShapeCollector,
	const hkcdWeldingUtil::Config& config, hkcdWeldingUtil::MotionWeldConfig* motionConfig )
{
	int firstNonFaceContact = 0;
	{
		hknpManifold* manifold = manifolds;
		for ( int i = 0; i < numManifolds; i++ )
		{
			ManifoldData& md = extraDatas[i];
			md.m_distance.m_asInt = hkRealToOrderedUint( md.m_distance.m_asFloat );
			md.m_manifold = manifold;
			md.m_weldedBy = hkUint16( i | 0x8000 );
			if ( md.m_dimB == 3 )
			{
				md.m_distance.m_asInt = 0;
				firstNonFaceContact++;
			}
			manifold = hkAddByteOffset( manifold, manifoldStriding );
		}
	}

	hkAlgorithm::quickSort( extraDatas, numManifolds );

	hkSimdReal tolerance; tolerance.setFromFloat( config.m_tolerance );
	hkLocalBuffer<hkcdVertex> vertexBufferB( 256 );

	for ( int i = 0; i < numManifolds; i++ )
	{
		ManifoldData* __restrict mdA = &extraDatas[i];
		const hknpManifold& manifoldA = *mdA->m_manifold;
		bool contactWasMotionWelded = false;

		if ( motionConfig && mdA->m_weldedBy >= i )
		{
			hkSimdReal distance = manifoldA.getMinimumDistance();
			if ( mdA->m_dimB != 3 || !manifoldA.m_collisionCache->m_scratch.m_gsk.m_edgeWeldingInfo )
			{
				bool distAboveThreshold = distance > tolerance * hkSimdReal::getConstant<HK_QUADREAL_INV_4>();
				hkSimdReal motionWeldAccuracy = tolerance;
				if ( mdA->m_isTriangleOrQuad )
				{
					motionWeldAccuracy = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
				}
				motionWeldSetupResult configResult = setupMotionWeldConfigBodyB( cdBodyA, cdBodyB, manifoldA, motionWeldAccuracy, motionConfig, vertexBufferB.begin(), leafShapeCollector );
				if ( configResult == MOTION_WELD_SETUP_OK )
				{
					hkVector4 weldedNormal = manifoldA.m_normal;
					hkResult result = motionWeldCvxVsCvx( *motionConfig, manifoldA.m_collisionCache->m_gskCache, &weldedNormal );
					if ( result == HK_SUCCESS )
					{
						bool closeToTriNormal = weldedNormal.dot<3>( mdA->m_triangleNormal ) > hkSimdReal::getConstant<HK_QUADREAL_1>() - hkSimdReal::getConstant<HK_QUADREAL_INV_15>();
						if ( distAboveThreshold || closeToTriNormal )
						{
							if ( distAboveThreshold && !closeToTriNormal )
							{
								contactWasMotionWelded = true;
							}
							mdA->m_normal = weldedNormal;
							if ( distance > tolerance * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() )
							{
								const_cast<hknpManifold&>( manifoldA ).m_manifoldType = 2;
								continue;
							}
							if ( contactWasMotionWelded )
							{
								continue;
							}
						}
					}
				}
				else if ( configResult == MOTION_WELD_SETUP_PENETRATING && distAboveThreshold )
				{
					const_cast<hknpManifold&>( manifoldA ).m_manifoldType = 2;
					continue;
				}
			}
		}

		hkVector4 planeA = mdA->m_normal;
		hkSimdReal planeOffset = mdA->m_gskPosition.dot<3>( planeA ) + tolerance;
		for ( int j = hkMath::max2( firstNonFaceContact, i + 1 ); j < numManifolds; j++ )
		{
			ManifoldData& manifold = extraDatas[j];
			if ( manifold.m_weldedBy < i || !manifold.m_isTriangleOrQuad )
			{
				continue;
			}
			// Q14: the neighbour's contact position copied into a local before the plane test
			hkVector4 position = manifold.m_gskPosition;
			hkSimdReal distance = planeA.dot<3>( position );
			if ( distance > planeOffset )
			{
				continue;
			}
			if ( manifold.m_dimB == 2 )
			{
				hkVector4 cross; cross.setCross( manifold.m_triangleNormal, manifold.m_normal );
				hkSimdReal dot = cross.dot<3>( mdA->m_triangleNormal );
				if ( dot * dot > hkSimdReal::getConstant<HK_QUADREAL_INV_255>() )
				{
					continue;
				}
			}
			else if ( manifold.m_dimB == 1 )
			{
				hkSimdReal dot = manifold.m_triangleNormal.dot<3>( mdA->m_triangleNormal );
				if ( dot * dot < hkSimdReal::getConstant<HK_QUADREAL_INV_2>() )
				{
					continue;
				}
			}
			manifold.m_weldedBy = hkUint16( i );

			hkSimdReal normalDotMaster = mdA->m_normal.dot<3>( manifold.m_normal );
			hkSimdReal triangleDotMaster = mdA->m_normal.dot<3>( manifold.m_triangleNormal );
			hkSimdReal triangleDotNormal = manifold.m_triangleNormal.dot<3>( manifold.m_normal );
			hkVector4 weldedNormal;
			weldedNormal.setSelect( triangleDotMaster.greater( normalDotMaster ), manifold.m_triangleNormal, manifold.m_normal );
			weldedNormal.setSelect( normalDotMaster.greater( triangleDotNormal ), mdA->m_normal, weldedNormal );
			manifold.m_normal = weldedNormal;
		}
	}

	for ( int i = 0; i < numManifolds; i++ )
	{
		const ManifoldData* __restrict md = &extraDatas[i];
		if ( !md->m_manifold->m_normal.equal( md->m_normal ).allAreSet<hkVector4ComparisonMask::MASK_XYZ>() )
		{
			hkSimdReal radiusA; radiusA.load<1>( &config.m_radiusA );
			_applyModifiedNormal( md->m_normal, radiusA, md->m_manifold );
		}
	}

}
}   // namespace ns_hknpWeldingUtil_neighborWeld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
