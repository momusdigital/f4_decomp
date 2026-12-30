#pragma once
// The members of hkTrackerScanSnapshot by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkTrackerScanSnapshot
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_blocks_m_data;   // 0x10
    int m_blocks_m_size;   // 0x18
    int m_blocks_m_capacityAndFlags;   // 0x1c
    void *m_blockMap_m_map_m_elem;   // 0x20
    int m_blockMap_m_map_m_numElems;   // 0x28
    int m_blockMap_m_map_m_hashMod;   // 0x2c
    void *m_rawSnapshot_m_mem;   // 0x30
    void *m_rawSnapshot_m_allocations_m_data;   // 0x38
    int m_rawSnapshot_m_allocations_m_size;   // 0x40
    int m_rawSnapshot_m_allocations_m_capacityAndFlags;   // 0x44
    void *m_rawSnapshot_m_providers_m_data;   // 0x48
    int m_rawSnapshot_m_providers_m_size;   // 0x50
    int m_rawSnapshot_m_providers_m_capacityAndFlags;   // 0x54
    char pad58[0x18];
    void *m_rawSnapshot_m_callTree_m_nodes_m_data;   // 0x70
    int m_rawSnapshot_m_callTree_m_nodes_m_size;   // 0x78
    int m_rawSnapshot_m_callTree_m_nodes_m_capacityAndFlags;   // 0x7c
    void *m_rawSnapshot_m_callTree_m_allocator;   // 0x80
    int m_rawSnapshot_m_callTree_m_rootNode;   // 0x88
    int m_rawSnapshot_m_callTree_m_firstFreeNode;   // 0x8c
    void *m_references_m_data;   // 0x90
    int m_references_m_size;   // 0x98
    int m_references_m_capacityAndFlags;   // 0x9c
    void *m_blockFreeList_m_free;   // 0xa0
    unsigned __int64 m_blockFreeList_m_elementSize;   // 0xa8
    void *m_blockFreeList_m_lastIncrementalBlock;   // 0xb0
    void *m_blockFreeList_m_activeBlocks;   // 0xb8
    void *m_blockFreeList_m_freeBlocks;   // 0xc0
    unsigned __int64 m_blockFreeList_m_blockSize;   // 0xc8
    unsigned __int64 m_blockFreeList_m_align;   // 0xd0
    unsigned __int64 m_blockFreeList_m_numBlockElements;   // 0xd8
    void *m_blockFreeList_m_top;   // 0xe0
    void *m_blockFreeList_m_blockEnd;   // 0xe8
    void *m_blockFreeList_m_elementAllocator;   // 0xf0
    void *m_blockFreeList_m_blockAllocator;   // 0xf8
    unsigned __int64 m_blockFreeList_m_totalNumElements;   // 0x100
    unsigned __int64 m_blockFreeList_m_numFreeElements;   // 0x108
    void *m_layoutCalc_m_pntr;   // 0x110
    void *m_traceMap_m_map_m_elem;   // 0x118
    int m_traceMap_m_map_m_numElems;   // 0x120
    int m_traceMap_m_map_m_hashMod;   // 0x124
    void *m_traceText_m_data;   // 0x128
    int m_traceText_m_size;   // 0x130
    int m_traceText_m_capacityAndFlags;   // 0x134
    void *m_typeText_m_data;   // 0x138
    int m_typeText_m_size;   // 0x140
    int m_typeText_m_capacityAndFlags;   // 0x144
    void *m_memSysStatistics_m_data;   // 0x148
    int m_memSysStatistics_m_size;   // 0x150
    int m_memSysStatistics_m_capacityAndFlags;   // 0x154
};
}
