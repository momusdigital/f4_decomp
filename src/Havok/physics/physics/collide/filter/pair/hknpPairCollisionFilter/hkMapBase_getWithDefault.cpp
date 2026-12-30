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
			inline static hkBool32 isValid( Key key ) { return key.m_bodyIdA.isValid() && key.m_bodyIdB.isValid(); }
			inline static hkBool32 equal( Key key0, Key key1 ) { return key0.m_bodyIdA == key1.m_bodyIdA && key0.m_bodyIdB == key1.m_bodyIdB; }
		};
};

// Havok 2014.1 hkMap.cxx
// src: PC_PDB_2019 0x1418ec6a0
template < typename KEY, typename VAL, typename OPS >
VAL hkMapBase<KEY,VAL,OPS>::getWithDefault( KEY key, VAL def ) const
{
	if( m_hashMod > 0 )
	{
		for( unsigned i = OPS::hash(key, m_hashMod);
			OPS::isValid( m_elem[i].key );
			i = (i+1) & m_hashMod)
		{
			if( OPS::equal( m_elem[i].key, key ) )
			{
				return m_elem[i].val;
			}
		}
	}
	return def;
}

template unsigned int hkMapBase<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations>::getWithDefault( hknpPairCollisionFilter::Key key, unsigned int def ) const;
