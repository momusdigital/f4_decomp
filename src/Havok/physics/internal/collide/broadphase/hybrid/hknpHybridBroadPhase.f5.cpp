// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhase in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141794460  Havok/physics/internal/collide/broadphase/hybrid/hknpHybridBroadPhaseUtils.cxx:618
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridBroadPhaseUtils_insertToLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155
struct __declspec( align( 16 ) ) hkAabb16
{
	union
	{
		struct
		{
			hkUint16 m_min[3];
			hkUint16 m_key;
			hkUint16 m_max[3];
			hkUint16 m_key1;
		};
		__m128i m_quad;
	};

	void setEmpty()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xFFFF;
		m_max[0] = m_max[1] = m_max[2] = 0;
		m_key = m_key1 = 0;
	}

	void setKey( hkUint32 key )
	{
		m_key = hkUint16( key );
		m_key1 = hkUint16( key >> 16 );
	}

	void getKey( hkUint32& key ) const
	{
		key = ( hkUint32( m_key1 ) << 16 ) | hkUint32( m_key );
	}

	void getCenter( hkUint32 c[3] ) const
	{
		c[0] = ( m_min[0] >> 1 ) + ( m_max[0] >> 1 );
		c[1] = ( m_min[1] >> 1 ) + ( m_max[1] >> 1 );
		c[2] = ( m_min[2] >> 1 ) + ( m_max[2] >> 1 );
	}

	void includePoint( const hkUint32 c[3] )
	{
		m_max[0] = hkMath::max2( m_max[0], c[0] );
		m_max[1] = hkMath::max2( m_max[1], c[1] );
		m_max[2] = hkMath::max2( m_max[2], c[2] );
		m_min[0] = hkMath::min2( m_min[0], c[0] );
		m_min[1] = hkMath::min2( m_min[1], c[1] );
		m_min[2] = hkMath::min2( m_min[2], c[2] );
	}

	void includeAabb( const hkAabb16& in )
	{
		m_max[0] = hkMath::max2( m_max[0], in.m_max[0] );
		m_max[1] = hkMath::max2( m_max[1], in.m_max[1] );
		m_max[2] = hkMath::max2( m_max[2], in.m_max[2] );
		m_min[0] = hkMath::min2( m_min[0], in.m_min[0] );
		m_min[1] = hkMath::min2( m_min[1], in.m_min[1] );
		m_min[2] = hkMath::min2( m_min[2], in.m_min[2] );
	}
};


// src: PDB 1.10.155
class hknpShape;
class hknpBody
{
public:
	hkVector4f m_transform[4];                   // 0x00
	unsigned int m_flags;                        // 0x40
	unsigned int m_collisionFilterInfo;          // 0x44
	const hknpShape* m_shape;                         // 0x48
	hkAabb16 m_aabb;                             // 0x50
	hknpBodyId m_id;                             // 0x60
	hknpBodyId m_nextAttachedBodyId;             // 0x64
	unsigned int m_motionId;                     // 0x68
	unsigned int m_broadPhaseId;                 // 0x6C
	unsigned short m_materialId;                 // 0x70
	unsigned char m_qualityId;                   // 0x72
	unsigned char m_timAngle;                    // 0x73
	unsigned short m_maxTimDistance;             // 0x74
	unsigned short m_maxContactDistance;         // 0x76
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;  // 0x78
	unsigned short m_radiusOfComCenteredBoundingSphere;       // 0x7C
	unsigned char m_spuFlags;                    // 0x7E
	unsigned char m_shapeSizeDiv16;              // 0x7F
	unsigned __int64 m_motionToBodyRotation;     // 0x80
	unsigned __int64 m_userData;                 // 0x88

	void setTreeLeafIdx( unsigned int leafIdx )
	{
		m_broadPhaseId &= 0xE0000000;
		m_broadPhaseId |= leafIdx;
	}
};

template <typename T>
class hkLocalArray : public hkArray< T >
{
public:
	hkLocalArray( int capacity )
		: m_initialCapacity( capacity )
	{
		this->m_data = capacity ? hkAllocateStack< T >( capacity, "hkLocalArray" ) : 0;
		this->m_capacityAndFlags = capacity | hkArray< T >::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	~hkLocalArray()
	{
		hkDeallocateStack< T >( m_localMemory, m_initialCapacity );
	}

	int m_initialCapacity;
	T* m_localMemory;
};

template <typename KEY, typename IDX, typename AABB>
class hknpHybridAabbTree
{
public:
	class LeafData
	{
	public:
		int m_numAabbs;                              // 0x00
		unsigned int m_age;                          // 0x04
		__declspec( align( 16 ) ) AABB m_aabbs[31];  // 0x10

		AABB& expandOne()
		{
			return m_aabbs[ m_numAabbs++ ];
		}

		void addFooter()
		{
			AABB& footer = m_aabbs[ m_numAabbs ];
			footer.m_min[0] = 0xFFFF;
			footer.m_min[1] = 0x7FFF;
			footer.m_min[2] = 0x7FFF;
			footer.m_max[0] = footer.m_max[1] = footer.m_max[2] = 0;
			AABB& footer1 = m_aabbs[ m_numAabbs + 1 ];
			footer1.m_min[0] = 0xFFFF;
			footer1.m_min[1] = 0x7FFF;
			footer1.m_min[2] = 0x7FFF;
			footer1.m_max[0] = footer1.m_max[1] = footer1.m_max[2] = 0;
		}
	};

	class Node
	{
	public:
		AABB m_volume;                 // 0x00
		IDX m_childIdx[2];             // 0x10
		int m_totalNumberOfLeafs;      // 0x18
	};

	class NodeManager
	{
	public:
		hkArray< Node > m_nodes;             // 0x00
		hkArray< IDX > m_freeList;           // 0x10

		Node& getNode( IDX idx ) { return m_nodes[ idx ]; }
		void reserveFreeListBy( unsigned int numNodes );
	};

	void deallocateLeafDataIdx( IDX idx )
	{
		m_freeLeafDataIdx.pushBack( idx );
		m_numLeaves--;
	}

	NodeManager m_nodeManager;                    // 0x00
	IDX m_rootNodeIdx;                            // 0x20
	int m_numLeaves;                              // 0x24
	int m_numObjects;                             // 0x28
	hkArray< LeafData > m_leafDatas;              // 0x30
	hkArray< IDX > m_freeLeafDataIdx;             // 0x40
	int m_numObjPerLeaf;                          // 0x50
};

namespace hkAlgorithm
{
	template <typename T>
	void insertionSort( T* base, int size );
}

class hknpHybridBroadPhaseUtils
{
public:
	static void insertToLeaf( hknpBodyId* idx, int numIdx, hknpBody* bodies,
		hknpHybridAabbTree< unsigned int, unsigned int, hkAabb16 >* tree, unsigned int leafNodeIdx );

	static void buildInternal( hknpHybridAabbTree< unsigned int, unsigned int, hkAabb16 >* tree,
		unsigned int leafNodeIdx, hkAabb16& localRootVolume, hknpBody* bodies, hknpBodyId* idxArray, int numObjects );
};

// The linker binds this call to 0x141793100. Clang must see only the
// declaration or it drops the bodies and idxArray arguments as unused.
#ifndef __clang__
// Q14: stand-in body for the same-unit tree builder; it only reads the root volume
void hknpHybridBroadPhaseUtils::buildInternal( hknpHybridAabbTree< unsigned int, unsigned int, hkAabb16 >* tree,
	unsigned int leafNodeIdx, hkAabb16& localRootVolume, hknpBody* bodies, hknpBodyId* idxArray, int numObjects )
{
	tree->m_nodeManager.getNode( leafNodeIdx ).m_volume = localRootVolume;
	tree->m_numObjects += numObjects;
}
#endif

// src: PC_PDB_2019 0x141794460
void hknpHybridBroadPhaseUtils::insertToLeaf( hknpBodyId* idx, int numIdx, hknpBody* bodies,
	hknpHybridAabbTree< unsigned int, unsigned int, hkAabb16 >* tree, unsigned int leafNodeIdx )
{
	typedef hknpHybridAabbTree< unsigned int, unsigned int, hkAabb16 > Tree;

	Tree::Node& leafNode = tree->m_nodeManager.getNode( leafNodeIdx );
	Tree::LeafData& thisLeafData = tree->m_leafDatas[ leafNode.m_childIdx[0] ];

	if ( thisLeafData.m_numAabbs < tree->m_numObjPerLeaf - numIdx )
	{
		for ( int i = 0; i < numIdx; i++ )
		{
			hknpBody& body = bodies[ (int)idx[i].m_value ];
			hkAabb16 aabb16 = body.m_aabb;
			aabb16.setKey( idx[i].m_value );
			body.setTreeLeafIdx( leafNodeIdx );
			thisLeafData.expandOne() = aabb16;
			hkAlgorithm::insertionSort( thisLeafData.m_aabbs, thisLeafData.m_numAabbs );
			thisLeafData.addFooter();

			leafNode.m_volume.includeAabb( aabb16 );
		}
	}
	else
	{
		int newSize = thisLeafData.m_numAabbs + numIdx;
		hkLocalArray< hknpBodyId > idxArray( newSize );

		hkAabb16 localRootVolume;
		localRootVolume.setEmpty();

		for ( int i = 0; i < thisLeafData.m_numAabbs; i++ )
		{
			const hkAabb16& aabb = thisLeafData.m_aabbs[i];
			hkUint32 c1[3];
			aabb.getCenter( c1 );
			localRootVolume.includePoint( c1 );
			hknpBodyId bid;
			aabb.getKey( bid.m_value );
			idxArray.pushBackUnchecked( bid );
		}

		// Q14: a pointer-sized counter gives the 64-bit entry test
		for ( hkLong iIdx = 0; iIdx < numIdx; iIdx++ )
		{
			hknpBodyId bid = idx[ iIdx ];
			const hknpBody& body = bodies[ bid.m_value ];
			hkUint32 c1[3];
			body.m_aabb.getCenter( c1 );
			localRootVolume.includePoint( c1 );
			idxArray.pushBackUnchecked( bid );
		}

		tree->deallocateLeafDataIdx( leafNode.m_childIdx[0] );
		tree->m_nodeManager.reserveFreeListBy( 2 * ( newSize / ( tree->m_numObjPerLeaf >> 2 ) ) + 1 );
		buildInternal( tree, leafNodeIdx, localRootVolume, bodies, idxArray.begin(), newSize );
	}
}
}   // namespace ns_hknpHybridBroadPhaseUtils_insertToLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
