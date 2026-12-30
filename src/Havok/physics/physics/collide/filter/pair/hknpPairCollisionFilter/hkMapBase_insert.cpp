#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// Havok hknpPairCollisionFilter.h
class hknpPairCollisionFilter
{
	public:
		struct Key
		{
			hknpBodyId m_bodyIdA;
			hknpBodyId m_bodyIdB;
		};

		struct MapOperations
		{
			inline static unsigned hash( Key key, unsigned mod ) { return ( key.m_bodyIdB.valueUnchecked() * 2654435761U ) & mod; }
			inline static void invalidate( Key& key ) { key.m_bodyIdA = hknpBodyId(0x7fffffff); key.m_bodyIdB = hknpBodyId(0x7fffffff); }
			inline static hkBool32 isValid( Key key ) { return key.m_bodyIdA.isValid() && key.m_bodyIdB.isValid(); }
			inline static hkBool32 equal( Key key0, Key key1 ) { return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB; }
		};
};

typedef hknpPairCollisionFilter::Key PairKey;
typedef hknpPairCollisionFilter::MapOperations PairOps;

// Havok 2014.1 hkMap.cxx
// src: PC_PDB_2019 0x1418ec7f0
template <>
hkBool32 hkMapBase<PairKey, unsigned int, PairOps>::insert( hkMemoryAllocator& alloc, PairKey key, unsigned int val )
{
	{
		int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
		if( (numElems + numElems) > m_hashMod )
		{
			resizeTable(alloc, m_hashMod + m_hashMod + 2);
		}
	}

	unsigned i;
	hkBool32 isNewKey = true;
	for( i = PairOps::hash(key, m_hashMod);
		PairOps::isValid(m_elem[i].key);
		i = (i+1) & m_hashMod )
	{
		if( PairOps::equal( m_elem[i].key, key ) )
		{
			isNewKey = false;
			break;
		}
	}

	m_numElems += isNewKey;

	m_elem[i].key = key;
	m_elem[i].val = val;
	return isNewKey;
}
