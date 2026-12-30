// Functions of Havok/common/serialize/version/hkVersionPatchManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"

// @f4 0x1417f51f0  Havok/common/serialize/version/hkVersionPatchManager.cpp:317
// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.cpp:316 (recomputePatchDependencies)
// src: PC_PDB_2019 0x1417f51f0

// src: Havok 2013.2 Common/Base/Container/StringMap/hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();
		void insert( hkUlong key, hkUlong val );
		hkUlong getWithDefault( hkUlong key, hkUlong def ) const;

	protected:
		struct Elem
		{
			hkUlong hash;
			hkUlong key;
			hkUlong value;
		};
		Elem* m_elem;
		int m_numElems;
		int m_hashMod;
		Operations m_ops;
};

template <typename V, typename Allocator=hkContainerHeapAllocator>
class hkStringMap
{
	public:
		hkStringMap()
		{
		}
		__forceinline void insert( const char* key, V val )
		{
			m_map.insert( hkUlong(key), hkUlong(val) );
		}
		__forceinline V getWithDefault( const char* key, V def ) const
		{
			return (V)m_map.getWithDefault( hkUlong(key), hkUlong(def) );
		}

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok 2013.2 Common/Serialize/Util/hkSerializeMultiMap.h
template <typename KEY, typename VALUE, typename INDEXMAPTYPE=hkPointerMap<KEY,int> >
class hkSerializeMultiMap
{
	protected:
		int getFreeIndex();

	public:
		struct Value
		{
			// HK_DECLARE_POD_TYPE_IF_POD(VALUE), expanded as in hkTraitIsPod.h
			hkBool::CompileTimeTrueType operator== (const hkTrait::TraitBool< hkTrait::IsPodType< VALUE >::result >&) const;

			Value() : next(-1) {}
			VALUE value;
			int next;
		};

		hkSerializeMultiMap() : m_freeChainStart(-1) {}
		int getFirstIndex( KEY k ) const;
		const VALUE& getValue( int i ) const { return m_valueChain[i].value; }
		int getNextIndex( int i ) const { return m_valueChain[i].next; }
		hkBool32 insert( KEY k, const VALUE& v );

	public:
		hkArray<Value> m_valueChain;
		INDEXMAPTYPE m_indexMap;
		int m_freeChainStart;
};

// src: Havok 2013.2 Common/Serialize/Util/hkSerializeMultiMap.inl
template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY,VALUE,INDEXMAPTYPE>::getFreeIndex()
{
	int i;
	if( m_freeChainStart != -1 )
	{
		i = m_freeChainStart;
		m_freeChainStart = m_valueChain[m_freeChainStart].next;
	}
	else
	{
		i = m_valueChain.getSize();
		m_valueChain.expandOne();
	}
	return i;
}

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
int hkSerializeMultiMap<KEY,VALUE,INDEXMAPTYPE>::getFirstIndex( KEY k ) const
{
	return m_indexMap.getWithDefault(k, -1);
}

template <typename KEY, typename VALUE, typename INDEXMAPTYPE>
hkBool32 hkSerializeMultiMap<KEY,VALUE,INDEXMAPTYPE>::insert( KEY k, const VALUE& value )
{
	int chainIndex = m_indexMap.getWithDefault(k, -1);
	int thisIndex = getFreeIndex();
	Value& ref = m_valueChain[thisIndex];
	ref.value = value;
	ref.next = chainIndex;
	return m_indexMap.insert( k, thisIndex );
}

// src: Havok 2013.2 Common/Serialize/Version/hkVersionPatchManager.h
class hkVersionPatchManager : public hkReferencedObject
{
	public:
		enum PatchType
		{
			PATCH_INVALID,
			PATCH_MEMBER_ADDED,
			PATCH_MEMBER_REMOVED,
			PATCH_MEMBER_RENAMED,
			PATCH_MEMBER_DEFAULT_SET,
			PATCH_FUNCTION,
			PATCH_CAST,
			PATCH_DEPENDS,
			PATCH_PARENT_SET,
			PATCH_END
		};
		struct PatchInfo
		{
			struct Component
			{
				PatchType type;
				const void* patch;
			};
			const char* oldName;
			const char* newName;
			hkInt32 oldVersion;
			hkInt32 newVersion;
			const Component* component;
			hkInt32 numComponent;
		};
		struct DependsPatch
		{
			const char* name;
			hkInt32 version;
		};

		hkResult recomputePatchDependencies() const;
		int findLastPatchIndexForUid(hkUint64 uid, hkBool32 allowRenames = false) const;

		class UidFromClassVersion
		{
			public:
				hkUint64 get( const char* name, int ver ) const;
		};

		UidFromClassVersion* m_uidFromClassVersion;
		mutable hkArray<const PatchInfo*> m_patchInfos;
		mutable hkPointerMap<hkUint64, hkInt32> m_patchIndexFromUid;
};

hkBool32 isValidPatch(const hkVersionPatchManager::PatchInfo* patch);
int walkDependencies( int curIndex, hkArray<int>& order, const hkSerializeMultiMap<int,int>& incoming, int counter, hkArray<int>& pending, const hkArray<const hkVersionPatchManager::PatchInfo*>& patchInfos );
// findPatchIndexInDependencies (same unit)
hkBool32 findPatchIndexInDependencies(int indexToFind, int startIndex, const hkSerializeMultiMap<int, int>& incoming, hkPointerMap<int, int>& done);
// hkSerializeMultiMap<hkUint64, hkInt32>::getFirstIndex
int hkSerializeMultiMap_getFirstIndex_uint64(const hkSerializeMultiMap<hkUint64, hkInt32>& map, hkUint64 key);
// hkSerializeMultiMap<const char*, hkInt32>::getFirstIndex
int hkSerializeMultiMap_getFirstIndex_char(const hkSerializeMultiMap<const char*, hkInt32>& map, const char* key);

hkResult hkVersionPatchManager::recomputePatchDependencies() const
{
	hkPointerMap<hkUint64, hkInt32> idxNewSrcFromUid;
	const hkPointerMap<hkUint64, int>& idxSrcFromUid = m_patchIndexFromUid;
	hkSerializeMultiMap<hkUint64, hkInt32> idxDstFromUid;
	const hkVersionPatchManager::UidFromClassVersion* uidFromTuple = m_uidFromClassVersion;
	hkSerializeMultiMap<const char*, hkInt32> lastClassPatchIndexesFromClassName;
	{
		m_patchIndexFromUid.clear();
		for( int i = 0; i < m_patchInfos.getSize(); ++i )
		{
			const PatchInfo* p = m_patchInfos[i];
			if( !isValidPatch(p) )
			{
				return HK_FAILURE;
			}
			if( p->oldVersion != -1 )
			{
				hkUint64 uid = m_uidFromClassVersion->get(p->oldName, p->oldVersion);
				if( m_patchIndexFromUid.hasKey(uid) == false )
				{
					m_patchIndexFromUid.insert( uid, i );
				}
				else
				{
					return HK_FAILURE;
				}
				if( p->newVersion == -1 || (p->newName && hkString::strCmp(p->oldName, p->newName) != 0) )
				{
					lastClassPatchIndexesFromClassName.insert(p->oldName, i);
				}
			}
			else
			{
				hkUint64 uid = m_uidFromClassVersion->get(p->newName, p->newVersion);
				if( idxNewSrcFromUid.hasKey(uid) == false )
				{
					idxNewSrcFromUid.insert( uid, i );
				}
				else
				{
					return HK_FAILURE;
				}
			}
			if( p->newVersion != -1 )
			{
				hkUint64 newUid = uidFromTuple->get(p->newName ? p->newName : p->oldName, p->newVersion);
				idxDstFromUid.insert(newUid, i);
			}
		}
	}

	hkStringMap<int> patchIndexFromClassName;
	hkSerializeMultiMap<int, int> incoming;
	hkSerializeMultiMap<int, int> multiIncoming;
	for( int patchIndex = 0; patchIndex < m_patchInfos.getSize(); ++patchIndex )
	{
		const PatchInfo* pinfo = m_patchInfos[patchIndex];
		const char* curName = pinfo->oldName;
		int curVersion = pinfo->oldVersion;
		if( pinfo->oldVersion == -1 )
		{
			curName = pinfo->newName;
			curVersion = pinfo->newVersion;
			if( !curName || curVersion == -1 )
			{
				return HK_FAILURE;
			}
		}
		hkUint64 curUid = uidFromTuple->get( curName, curVersion );
		int curIdx;
		if( pinfo->oldVersion == -1 )
		{
			curIdx = idxNewSrcFromUid.getWithDefault(curUid, -1);
		}
		else
		{
			curIdx = idxSrcFromUid.getWithDefault( curUid, -1 );
			for( int it = hkSerializeMultiMap_getFirstIndex_uint64( idxDstFromUid, curUid );
				it != -1;
				it = idxDstFromUid.getNextIndex(it) )
			{
				int dstIdx = idxDstFromUid.getValue(it);
				incoming.insert( curIdx, dstIdx );
			}
		}

		for( int ci = 0; ci < pinfo->numComponent; ++ci )
		{
			const PatchInfo::Component& pc = pinfo->component[ci];
			if( pc.type == PATCH_DEPENDS )
			{
				const DependsPatch* dp = static_cast<const DependsPatch*>( pc.patch );
				hkUint64 dpUid = uidFromTuple->get( dp->name, dp->version );
				{
					int dpIdx = idxSrcFromUid.getWithDefault( dpUid, -1 );
					if( dpIdx != -1 )
					{
						incoming.insert( dpIdx, curIdx );
					}
				}

				for( int it = hkSerializeMultiMap_getFirstIndex_uint64( idxDstFromUid, dpUid );
					it != -1;
					it = idxDstFromUid.getNextIndex(it) )
				{
					int dpOutputIdx = idxDstFromUid.getValue(it);
					incoming.insert( curIdx, dpOutputIdx );
				}
			}
		}
		if( pinfo->oldVersion == -1 && hkSerializeMultiMap_getFirstIndex_char( lastClassPatchIndexesFromClassName, curName ) != -1 )
		{
			int it = hkSerializeMultiMap_getFirstIndex_char( lastClassPatchIndexesFromClassName, curName );
			if( it != -1 )
			{
				int curLastIdx = findLastPatchIndexForUid(curUid);
				if( curLastIdx == -1 )
				{
					int lastPatchIndex = patchIndexFromClassName.getWithDefault(curName, -1);
					if( lastPatchIndex != -1 )
					{
						return HK_FAILURE;
					}
					patchIndexFromClassName.insert(curName, patchIndex);
				}
				hkSerializeMultiMap<int, int>& dependencyMap = curLastIdx == -1 ? incoming : multiIncoming;
				for( ; it != -1; it = lastClassPatchIndexesFromClassName.getNextIndex(it) )
				{
					int prevIdx = lastClassPatchIndexesFromClassName.getValue(it);
					if( curLastIdx != prevIdx )
					{
						dependencyMap.insert( curIdx, prevIdx );
					}
				}
			}
		}
	}
	for( hkPointerMap<int, int>::Iterator it = multiIncoming.m_indexMap.getIterator(); multiIncoming.m_indexMap.isValid(it); it = multiIncoming.m_indexMap.getNext(it) )
	{
		int beginPatchIndex = multiIncoming.m_indexMap.getKey(it);
		for( int mi = multiIncoming.getFirstIndex(beginPatchIndex); mi != -1; mi = multiIncoming.getNextIndex(mi) )
		{
			hkPointerMap<int, int> done;
			int startIndex = multiIncoming.getValue(mi);
			if( !findPatchIndexInDependencies(beginPatchIndex, startIndex, incoming, done) )
			{
				incoming.insert(beginPatchIndex, startIndex);
			}
		}
	}

	hkArray<const PatchInfo*> allPatchInfos; allPatchInfos.swap(m_patchInfos);
	hkArray<int> order; order.setSize( allPatchInfos.getSize(), -1 );

	hkArray<int> pending;
	int counter = 0;
	for( int patchIndex = 0; patchIndex < allPatchInfos.getSize(); ++patchIndex )
	{
		counter = walkDependencies( patchIndex, order, incoming, counter, pending, allPatchInfos );
	}
	m_patchInfos.setSize(allPatchInfos.getSize());
	for( int patchIndex = 0; patchIndex < allPatchInfos.getSize(); ++patchIndex )
	{
		int correctIdx = order[patchIndex];
		if( correctIdx < 0 )
		{
			m_patchInfos.swap(allPatchInfos);
			return HK_FAILURE;
		}
		m_patchInfos[correctIdx] = allPatchInfos[patchIndex];
	}

	{
		m_patchIndexFromUid.clear();
		for( int i = 0; i < m_patchInfos.getSize(); ++i )
		{
			const PatchInfo* p = m_patchInfos[i];
			if( p->oldName )
			{
				hkUint64 uid = m_uidFromClassVersion->get( p->oldName, p->oldVersion );
				m_patchIndexFromUid.insert( uid, i );
			}
		}
	}
	return HK_SUCCESS;
}
