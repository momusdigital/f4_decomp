// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkTrackerTypeTreeNode.h"
#include "types/hkTrackerTypeTreeCache.h"
#include "types/hkStackTracer.h"
#include "types/hkMemorySnapshot.h"
#include "types/hkFreeList.h"

// @f4 0x141ac0ee0  Havok/common/base/memory/tracker/scancalculator/hkTrackerScanCalculator.cpp:29


// Havok 2014.1 hkTrackerTypeTreeParser.h
class hkTrackerTypeTreeParser
{
	public:
		static const hkTrackerTypeTreeNode* __cdecl parseType(const char* typeName, hkTrackerTypeTreeCache& cache);
};

// Havok 2014.1 hkCurrentFunction.h
class hkCurrentFunctionUtil
{
	public:
		static void __cdecl getClassName(const char* methodName, char* className);
};

// Havok 2014.1 hkCachedHashMap.h
template <typename Operations, typename Allocator>
class hkCachedHashMap
{
	public:
		hkCachedHashMap(Operations ops = Operations());
		~hkCachedHashMap();
		void insert(hkUlong key, hkUlong val);
		hkUlong getWithDefault(hkUlong key, hkUlong def) const;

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
	public:
		__forceinline void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }
		__forceinline V getWithDefault(const char* key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

	protected:
		hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkDefaultMemoryTracker.h
class hkDefaultMemoryTracker
{
	public:
		struct ClassAlloc
		{
			const char* m_typeName;
			hk_size_t m_size;
			void* m_ptr;
			int m_flags;
		};
};




// Havok 2014.1 hkTrackerSnapshot.h
class hkTrackerSnapshot
{
	public:
		typedef hkDefaultMemoryTracker::ClassAlloc ClassAlloc;
		__forceinline const hkArrayBase<ClassAlloc>& getClassAllocs() const { return m_classAllocations; }

	protected:
		hkMemoryAllocator* m_mem;
		hkArrayBase<ClassAlloc> m_classAllocations;
		hkMemorySnapshot m_rawSnapshot;
		hkArrayBase<char> m_memSysStatistics;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
struct hkTrackerLayoutBlock
{
	__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkTrackerLayoutBlock)); return obj; }
	__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkTrackerLayoutBlock)); } }

	hkTrackerLayoutBlock(const hkTrackerTypeTreeNode* type, const void* start, hk_size_t size, int arraySize = -1 )
		: m_type(type), m_start(start), m_size(size), m_arraySize(arraySize)
	{}

	const hkTrackerTypeTreeNode* m_type;
	const void* m_start;
	hk_size_t m_size;
	int m_arraySize;
	hkArray< const void* > m_references;
};

// Havok 2014.1 hkTrackerLayoutCalculator.h
class hkTrackerLayoutCalculator : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		void getReferences( hkTrackerLayoutBlock* block, hkArray<const hkTrackerLayoutBlock*>::Temp& newBlocks);
		void setTypeSize(const Node* type, hk_size_t size);
		__forceinline hkTrackerTypeTreeCache* getTypeCache() const { return m_typeCache; }

	protected:
		hkPointerMap<const hkTrackerTypeTreeNode*, const void*> m_layoutMap;
		hkPointerMap<const hkTrackerTypeTreeNode*, int> m_reportedType;
		hkRefPtr<hkTrackerTypeTreeCache> m_typeCache;
};

// Havok 2014.1 hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
	public:
		typedef hkTrackerTypeTreeNode Node;

		struct Block
		{
			const Node* m_type;
			const hkUint8* m_start;
			hk_size_t m_size;
			int m_arraySize;
			int m_startReferenceIndex;
			int m_numReferences;
		};

		Block* addBlock(const Node* type, const void* start, hk_size_t size);
		__forceinline Block* getBlock(const void* start) const { return m_blockMap.getWithDefault(start, 0); }
		__forceinline const hkArray<Block*>& getBlocks() const { return m_blocks; }
		__forceinline hkArray<Block*>& getReferences() { return m_references; }

		hkTrackerScanSnapshot(const hkTrackerSnapshot* snapshot, hkTrackerLayoutCalculator* layoutCalc);

	protected:
		hkArray<Block*> m_blocks;
		hkPointerMap<const void*, Block*> m_blockMap;
		hkMemorySnapshot m_rawSnapshot;
		hkArray<Block*> m_references;
		hkFreeList m_blockFreeList;
		hkRefPtr<hkTrackerLayoutCalculator> m_layoutCalc;
		hkPointerMap<hkUlong, int> m_traceMap;
		hkArray<char> m_traceText;
		hkArray<char> m_typeText;
		hkArray<char> m_memSysStatistics;
};

// Havok 2014.1 hkTrackerScanCalculator.h
class hkTrackerScanCalculator
{
	protected:
		hkTrackerScanSnapshot* _createSnapshot(const hkTrackerSnapshot* snapshot, hkTrackerLayoutCalculator* layoutCalc);
		hkTrackerScanSnapshot* m_scanSnapshot;
};

// src: PC_PDB_2019 0x141ac0ee0
hkTrackerScanSnapshot* hkTrackerScanCalculator::_createSnapshot(const hkTrackerSnapshot* snapshotIn, hkTrackerLayoutCalculator* layoutCalc)
{
	m_scanSnapshot = new hkTrackerScanSnapshot(snapshotIn, layoutCalc);

	hkTrackerTypeTreeCache* typeCache = layoutCalc->getTypeCache();
	{
		hkStringMap<const hkTrackerTypeTreeNode*> typeFromName;
		const hkArrayBase<hkTrackerSnapshot::ClassAlloc>& classAllocs = snapshotIn->getClassAllocs();
		for (int i = 0; i < classAllocs.getSize(); i++)
		{
			const hkTrackerSnapshot::ClassAlloc& classAlloc = classAllocs[i];
			const char* typeName = classAlloc.m_typeName;
			const hkTrackerTypeTreeNode* type = typeFromName.getWithDefault(typeName, 0);
			if (!type)
			{
				if (typeName[0] == '!')
				{
					typeName = typeCache->newText(typeName + 1);
				}
				else
				{
					char* className = hkAllocateStack<char>(128);
					hkCurrentFunctionUtil::getClassName(typeName, className);
					typeName = typeCache->newText(className);
					hkDeallocateStack(className, 128);
				}
				type = hkTrackerTypeTreeParser::parseType(typeName, *typeCache);
				typeFromName.insert(typeName, type);
			}
			layoutCalc->setTypeSize(type, classAlloc.m_size);
			m_scanSnapshot->addBlock(type, classAlloc.m_ptr, classAlloc.m_size);
		}
	}

	{
		hkArray<const hkTrackerLayoutBlock*>::Temp newBlocks;
		hkArray<const hkTrackerLayoutBlock*>::Temp allBlocks;
		const hkArray<hkTrackerScanSnapshot::Block*>& blocks = m_scanSnapshot->getBlocks();
		for (int i = 0; i < blocks.getSize(); i++)
		{
			const hkTrackerScanSnapshot::Block* block = blocks[i];
			hkTrackerLayoutBlock* layoutBlock = new hkTrackerLayoutBlock(block->m_type, block->m_start, block->m_size, block->m_arraySize);
			allBlocks.pushBack(layoutBlock);
			layoutCalc->getReferences(layoutBlock, newBlocks);
		}
		for (int i = 0; i < newBlocks.getSize(); i++)
		{
			const hkTrackerLayoutBlock* layoutBlock = newBlocks[i];
			m_scanSnapshot->addBlock(layoutBlock->m_type, layoutBlock->m_start, layoutBlock->m_size);
		}
		allBlocks.append(newBlocks.begin(), newBlocks.getSize());
		newBlocks.clearAndDeallocate();

		hkArray<hkTrackerScanSnapshot::Block*>& references = m_scanSnapshot->getReferences();
		for (int i = 0; i < allBlocks.getSize(); i++)
		{
			const hkTrackerLayoutBlock* layoutBlock = allBlocks[i];
			hkTrackerScanSnapshot::Block* block = m_scanSnapshot->getBlock(layoutBlock->m_start);
			block->m_startReferenceIndex = references.getSize();
			for (int j = 0; j < layoutBlock->m_references.getSize(); j++)
			{
				hkTrackerScanSnapshot::Block* refBlock = m_scanSnapshot->getBlock(layoutBlock->m_references[j]);
				if (refBlock)
				{
					references.pushBack(refBlock);
				}
			}
			block->m_numReferences = references.getSize() - block->m_startReferenceIndex;
			delete layoutBlock;
		}
	}

	return m_scanSnapshot;
}
