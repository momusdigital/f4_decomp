#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkClass.h"
#include "types/hkStructureLayout.h"


// hkClassClass (not in the shared symbol map)
extern "C" const hkClass hkClassClass;

// hkError::messageWarning (not in the shared symbol map)
extern "C" int hkError_messageWarning( int id, const char* description, const char* file, int line );

// Warning text pieces in hkPackfileWriter.cpp
extern "C" const char str_Derived_class_will_not_be_serialized_unl[];
extern "C" const char str_All_saved_pointers_to_this_object_will_b[];
extern "C" const char str_Saved_file_will_not_generate_warnings_or[];


// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
	public:
		hkRelocationInfo() : m_pool(0) {}
		~hkRelocationInfo();

		struct Local
		{
			int m_fromOffset;
			int m_toOffset;
		};

		struct Global
		{
			int m_fromOffset;
			void* m_toAddress;
			const hkClass* m_toClass;
			hkBool32 m_related;
		};

		struct Finish
		{
			int m_fromOffset;
			const char* m_className;
		};

		struct Import
		{
			int m_fromOffset;
			const char* m_identifier;
		};

	public:
		hkArray<Local> m_local;
		hkArray<Global> m_global;
		hkArray<Finish> m_finish;
		hkArray<Import> m_imports;
		hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};


template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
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

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkSerializeMultiMap.h
template <typename KEY, typename VALUE, typename INDEXMAPTYPE=hkPointerMap<KEY,int> >
class hkSerializeMultiMap
{
	public:
		struct Value
		{
			VALUE value;
			int next;
		};

		hkBool32 insert( KEY k, const VALUE& v );

	protected:
		int getFreeIndex();

	public:
		hkArray<Value> m_valueChain;
		INDEXMAPTYPE m_indexMap;
		int m_freeChainStart;
};

// Havok 2014.1 hkSerializeMultiMap.inl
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
hkBool32 hkSerializeMultiMap<KEY,VALUE,INDEXMAPTYPE>::insert( KEY k, const VALUE& value )
{
	int chainIndex = m_indexMap.getWithDefault(k, -1);
	int thisIndex = getFreeIndex();
	Value& ref = m_valueChain[thisIndex];
	ref.value = value;
	ref.next = chainIndex;
	return m_indexMap.insert( k, thisIndex );
}

// Havok 2014.1 hkPackfileWriter.h
class hkPackfileWriter : public hkReferencedObject
{
	public:
		class AddObjectListener : public hkReferencedObject
		{
			public:
				typedef const void* ObjectPointer;
				typedef const hkClass* ClassPointer;
				virtual void addObjectCallback( ObjectPointer& objP, ClassPointer& klassP ) = 0;
		};

		struct Options
		{
			hkUint32 m_userTag;
			hkStructureLayout m_layout;
			hkBool m_writeMetaInfo;
			hkBool m_writeSerializedFalse;
			const char* m_contentsVersion;
			hkArray<hkUint16> m_truePredicates;
		};

		typedef const char* SectionTag;

		struct PendingWrite
		{
			const void* m_pointer;
			const hkClass* m_klass;
			const void* m_origPointer;
			const hkClass* m_origClass;
			int m_sectionIndex;
			int m_dataSize;
		};

	protected:
		enum { INDEX_IGNORE = -1, INDEX_IMPORT = -2, INDEX_ERROR = -3 };

		void addObject( const void* obj, const hkClass& k, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, SectionTag sectionTag );
		void addPendingWrite( const void* obj, const hkClass& k, const void* objo, const hkClass& ko, SectionTag sectionTag );
		int notDuplicateMetaData( const void* pointer, const hkClass* klass );
		hkUint32 sectionTagToIndex( SectionTag sectionTag );

	protected:
		hkArray<PendingWrite> m_pendingWrites;
		hkPointerMap<const void*, int> m_knownObjects;
		hkPointerMap<const void*, const char*> m_imports;
		hkPointerMap<const void*, const char*> m_exports;
		hkStringMap<const hkClass*> m_knownClasses;
		hkPointerMap<const void*, const void*> m_replacements;
		hkArray<char*> m_knownSections;
		hkStringMap<int> m_sectionTagToIndex;
		hkArray<hkVariant> m_objectsWithUnregisteredClass;
		hkInt32 m_contentsPtrPWIndex;
		hkInt32 m_contentsClassPWIndex;
		int m_numDataInstances;
		int m_numClassInstances;
		hkPointerMap<const void*, hkUint32> m_sectionOverrideByPointer;
		hkStringMap<hkUint32> m_sectionOverrideByType;
		hkSerializeMultiMap<const void*, int> m_pwIndexesFromReferencedPointer;
		Options m_startOptions;
};

// hkPackfileWriter::SECTION_TAG_TYPES (not in the shared symbol map)
extern "C" hkPackfileWriter::SectionTag hkPackfileWriter_SECTION_TAG_TYPES;

// Static helpers in hkPackfileWriter.cpp (not in the shared symbol map):
// finds the exact class of an object through the registry
extern "C" const hkClass* getExactClass( const void* obj, const hkClass& klass, const hkVtableClassRegistry* reg );
// collects the pointers an object holds
extern "C" void chasePointers( const void* obj, const hkClass* klass, hkRelocationInfo& reloc, hkBool writeSerializedFalse );

// src: PC_PDB_2019 0x1417c6b80
void hkPackfileWriter::addObject( const void* pointerIn, const hkClass& klassIn, const hkVtableClassRegistry* classRegistry, AddObjectListener* addListener, SectionTag sectionTag )
{
	if ( m_knownObjects.hasKey( pointerIn ) )
	{
		return;
	}

	const hkClass* exactClass = getExactClass( pointerIn, klassIn, classRegistry );
	if ( exactClass )
	{
		AddObjectListener::ObjectPointer pointer = pointerIn;
		AddObjectListener::ClassPointer klass = exactClass;
		if ( addListener )
		{
			addListener->addObjectCallback( pointer, klass );
		}
		if ( pointer )
		{
			if ( !notDuplicateMetaData( pointer, klass ) )
			{
				return;
			}
			if ( pointerIn != pointer && m_knownObjects.hasKey( pointer ) )
			{
				return;
			}
			m_knownObjects.insert( pointerIn, m_pendingWrites.getSize() );
			if ( pointer != pointerIn )
			{
				m_knownObjects.insert( pointer, m_pendingWrites.getSize() );
				m_replacements.insert( pointer, pointerIn );
			}
			addPendingWrite( pointer, *klass, pointerIn, klassIn, sectionTag );

			hkRelocationInfo relocs;
			chasePointers( pointer, klass, relocs, m_startOptions.m_writeSerializedFalse );

			for ( int i = 0; i < relocs.m_global.getSize(); ++i )
			{
				const hkRelocationInfo::Global& global = relocs.m_global[i];
				void* globalAddress = global.m_toAddress;
				const hkClass* globalClass = global.m_toClass;
				if ( globalClass && globalAddress )
				{
					if ( global.m_related && !m_sectionOverrideByPointer.hasKey( globalAddress ) )
					{
						m_sectionOverrideByPointer.insert( globalAddress, m_sectionOverrideByPointer.getWithDefault( pointer, sectionTagToIndex( sectionTag ) ) );
					}
					addObject( globalAddress, *globalClass, classRegistry, addListener, sectionTag );
					if ( pointer != globalAddress )
					{
						int pwi = m_knownObjects.getWithDefault( globalAddress, -1 );
						if ( pwi != -1 )
						{
							m_pwIndexesFromReferencedPointer.insert( pointer, pwi );
						}
					}
				}
			}
			addObject( klass, hkClassClass, classRegistry, addListener, hkPackfileWriter_SECTION_TAG_TYPES );
		}
		else
		{
			m_knownObjects.insert( pointerIn, INDEX_IGNORE );
		}
	}
	else
	{
		{
			char assertBuf[512];
			hkErrStream ostr( assertBuf, sizeof( assertBuf ) );
			ostr << "Found an un-registered class derived from " << klassIn.getName() << str_Derived_class_will_not_be_serialized_unl << str_All_saved_pointers_to_this_object_will_b << str_Saved_file_will_not_generate_warnings_or;
			hkError_messageWarning( 0xabbaabba, assertBuf, "Packfile\\hkPackfileWriter.cpp", 0x113 );
		}
		m_knownObjects.insert( pointerIn, INDEX_IGNORE );
		hkVariant v = { const_cast<void*>( pointerIn ), &klassIn };
		m_objectsWithUnregisteredClass.pushBack( v );
	}
}
