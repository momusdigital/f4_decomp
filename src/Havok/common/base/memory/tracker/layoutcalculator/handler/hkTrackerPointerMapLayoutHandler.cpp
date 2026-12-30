// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPointerMapLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkTrackerTypeTreeCache.h"

// @f4 0x141ac5710  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPointerMapLayoutHandler.cpp:41
// Havok 2014.1 hkSubString.h

struct hkSubString

{

	hkBool operator==(const char* rhs) const;

	const char* m_start;

	const char* m_end;

};

// Havok 2014.1 hkTrackerTypeTreeNode.h

class hkTrackerTypeTreeNode

{

	public:

		enum Type

		{

			TYPE_UNKNOWN,

			TYPE_POINTER,

			TYPE_REFERENCE,

			TYPE_CLASS_TEMPLATE,

			TYPE_INT8,

			TYPE_INT16,

			TYPE_INT32,

			TYPE_INT64,

			TYPE_UINT8,

			TYPE_UINT16,

			TYPE_UINT32,

			TYPE_UINT64,

			TYPE_FLOAT32,

			TYPE_FLOAT64,

			TYPE_BOOL,

			TYPE_VOID,

			TYPE_NAMED,

			TYPE_ENUM,

			TYPE_CLASS,

			TYPE_ARRAY,

			TYPE_INT_VALUE,

			TYPE_END,

		};

		Type m_type;

		hkSubString m_name;

		int m_dimension;

		const hkTrackerTypeTreeNode* m_contains;

		const hkTrackerTypeTreeNode* m_next;

};

// Havok 2014.1 hkTrackerTypeTreeCache.h


// Havok 2014.1 hkCachedHashMap.h



// Havok 2014.1 hkStringMap.h

template <typename V, typename Allocator = hkContainerHeapAllocator>

class hkStringMap

{

	protected:

		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;

};

// Havok 2014.1 hkStorageStringMap.h

template <typename V, typename Allocator = hkContainerHeapAllocator>

class hkStorageStringMap : public hkStringMap<V, Allocator>

{

};

// Havok 2014.1 hkTrackerLayoutCalculator.h

class hkTrackerTypeLayout;

struct hkTrackerLayoutBlock

{

	__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkTrackerLayoutBlock)); return obj; }

	__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkTrackerLayoutBlock)); } }

	hkTrackerLayoutBlock(

		const hkTrackerTypeTreeNode* type,

		const void* start,

		hk_size_t size,

		int arraySize = -1 )

		: m_type(type), m_start(start), m_size(size), m_arraySize(arraySize)

	{}

	const hkTrackerTypeTreeNode* m_type;

	const void* m_start;

	hk_size_t m_size;

	int m_arraySize;

	hkArray< const void* > m_references;

};

class hkTrackerLayoutCalculator;

class hkTrackerLayoutHandler : public hkReferencedObject

{

	public:

		virtual void getReferences(

			hkTrackerLayoutBlock* curBlock,

			const void* curData,

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc,

			hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks ) = 0;

		virtual hk_size_t getSize(

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc ) = 0;

};

class hkTrackerLayoutCalculator : public hkReferencedObject

{

	public:

		typedef hkTrackerTypeTreeNode Node;

		hk_size_t calcTypeSize(const Node* type);

		hkTrackerTypeTreeCache* getTypeCache() const { return m_typeCache; }

	protected:

		hkPointerMap<const Node*, const hkTrackerTypeLayout*> m_layoutMap;

		hkPointerMap<const Node*, int> m_reportedType;

		hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;

		hkStorageStringMap<hkTrackerLayoutHandler*> m_handlers;

		hkPointerMap<const Node*, hk_size_t> m_sizeMap;

};

// Havok 2014.1 hkTrackerPointerMapLayoutHandler.h

class hkTrackerPointerMapLayoutHandler : public hkTrackerLayoutHandler

{

	public:

		virtual void getReferences(

			hkTrackerLayoutBlock* curBlock,

			const void* curData,

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc,

			hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks );

		virtual hk_size_t getSize(

			const hkTrackerTypeTreeNode* curType,

			hkTrackerLayoutCalculator* layoutCalc );

};

// hkMultiMap<hkUlong,hkUlong>::getMemSize, the instance hkPointerMultiMap uses (not bound in the shared map)

int hkMultiMap_getMemSize(const void* map);

// src: PC_PDB_2019 0x141ac5710

void hkTrackerPointerMapLayoutHandler::getReferences(

	hkTrackerLayoutBlock* curBlock,

	const void* curData,

	const hkTrackerTypeTreeNode* curType,

	hkTrackerLayoutCalculator* layoutCalc,

	hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks )

{

	typedef hkMapBase<hkUlong, hkUlong> MapType;

	const hkTrackerTypeTreeNode* keyType = curType->m_contains;

	const hkTrackerTypeTreeNode* valueType = keyType->m_next;

	hkTrackerTypeTreeCache* typeCache = layoutCalc->getTypeCache();

	const bool keyIsPointer = keyType->m_type == hkTrackerTypeTreeNode::TYPE_POINTER;

	const bool valueIsPointer = valueType->m_type == hkTrackerTypeTreeNode::TYPE_POINTER;

	if (curType->m_name == "hkPointerMultiMap")

	{

		// hkMultiMap has the same storage as hkMapBase (Pair* m_elem, m_numElems, m_hashMod); hkMultiMap.h has no iterator

		const MapType* map = (const MapType*)curData;

		const void* start = map->getMemStart();

		const hk_size_t memSize = hkMultiMap_getMemSize(curData);

		if (memSize == 0)

		{

			return;

		}

		curBlock->m_references.pushBack(start);

		const hkTrackerTypeTreeNode* bufferType = typeCache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkPointerMultiMap", false);

		hkTrackerLayoutBlock* block = new hkTrackerLayoutBlock(bufferType, start, memSize);

		newBlocks.pushBack(block);

		if (keyIsPointer || valueIsPointer)

		{

			layoutCalc->calcTypeSize(keyType);

			for (MapType::Iterator it = map->getIterator(); map->isValid(it); it = map->getNext(it))

			{

				if (keyIsPointer)

				{

					block->m_references.pushBack((const void*)map->getKey(it));

				}

				if (valueIsPointer)

				{

					block->m_references.pushBack((const void*)map->getValue(it));

				}

			}

		}

	}

	else

	{

		const MapType* map = (const MapType*)curData;

		const void* start = map->getMemStart();

		const hk_size_t memSize = map->getMemSize();

		if (memSize == 0)

		{

			return;

		}

		curBlock->m_references.pushBack(start);

		const hkTrackerTypeTreeNode* bufferType = typeCache->newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED, "buffer_hkPointerMap", false);

		hkTrackerLayoutBlock* block = new hkTrackerLayoutBlock(bufferType, start, memSize);

		newBlocks.pushBack(block);

		if (keyIsPointer || valueIsPointer)

		{

			layoutCalc->calcTypeSize(keyType);

			for (MapType::Iterator it = map->getIterator(); map->isValid(it); it = map->getNext(it))

			{

				if (keyIsPointer)

				{

					block->m_references.pushBack((const void*)map->getKey(it));

				}

				if (valueIsPointer)

				{

					block->m_references.pushBack((const void*)map->getValue(it));

				}

			}

		}

	}

}

// @f4 0x141ac5b90  Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerPointerMapLayoutHandler.cpp:189
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkSubString_operator_eq_char(void*, void*, const char*);

int hkTrackerPointerMapLayoutHandler_getSize(void* apArg1, Object* apArg2)
{
    __int64 tmp;
    hkSubString_operator_eq_char(&apArg2->m8, &tmp, "hkPointerMultiMap");
    return 0x10;
}
