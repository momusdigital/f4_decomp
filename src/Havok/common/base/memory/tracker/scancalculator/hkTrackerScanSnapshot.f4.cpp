// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkTrackerLayoutCalculator.h"

// @f4 0x141aba650  Havok/common/base/memory/tracker/scancalculator/hkTrackerScanSnapshot.cpp:43





class hkMemorySnapshot
{
public:
    hkMemorySnapshot(hkMemoryAllocator* allocator);

    uint64_t m_mem;
    uint64_t m_allocations_m_data;
    uint64_t unk10;
    uint64_t m_providers_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t m_callTree_m_nodes_m_data;
    uint64_t unk48;
    uint64_t m_callTree_m_allocator;
    uint64_t unk58;
};

class hkFreeList
{
public:
    hkFreeList(uint64_t elementSize, uint64_t alignment, uint64_t blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);

    uint64_t m_free;
    uint64_t m_elementSize;
    uint64_t m_lastIncrementalBlock;
    uint64_t m_activeBlocks;
    uint64_t m_freeBlocks;
    uint64_t m_blockSize;
    uint64_t m_align;
    uint64_t m_numBlockElements;
    uint64_t m_top;
    uint64_t m_blockEnd;
    uint64_t m_elementAllocator;
    uint64_t m_blockAllocator;
    uint64_t m_totalNumElements;
    uint64_t m_numFreeElements;
};


class hkTrackerScanSnapshot : public hkReferencedObject
{
public:
    struct Block
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    hkTrackerScanSnapshot();
    virtual ~hkTrackerScanSnapshot();

    hkArray<Block*> m_blocks;
    hkPointerMap<const void*, Block*> m_blockMap;
    hkMemorySnapshot m_rawSnapshot;
    hkArray<char> m_memSysStatistics;
    hkFreeList m_blockFreeList;
    hkTrackerLayoutCalculator* m_layoutCalc;
    hkPointerMap<uint64_t, int> m_traceMap;
    hkArray<char> m_traceText;
    hkArray<Block*> m_references;
    hkArray<uint64_t> m_callStackIds;
};

// src: PC_PDB_2019 0x141aba650
hkTrackerScanSnapshot::hkTrackerScanSnapshot()
    : m_rawSnapshot(0),
      m_blockFreeList(sizeof(Block), sizeof(void*), 4096, 0, 0),
      m_layoutCalc(0)
{
}
