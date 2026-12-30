#pragma once
// The members of hkDefaultMemoryTracker by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDefaultMemoryTracker
{
    char pad00[0x8];
    char m_trackingEnabled_m_bool;   // 0x08
    char pad09[0x7];
    void *m_deletedMap_m_map_m_elem;   // 0x10
    int m_deletedMap_m_map_m_numElems;   // 0x18
    int m_deletedMap_m_map_m_hashMod;   // 0x1c
    void *m_createdMap_m_map_m_elem;   // 0x20
    int m_createdMap_m_map_m_numElems;   // 0x28
    int m_createdMap_m_map_m_hashMod;   // 0x2c
    void *m_classAllocFreeList_m_free;   // 0x30
    unsigned __int64 m_classAllocFreeList_m_elementSize;   // 0x38
    void *m_classAllocFreeList_m_lastIncrementalBlock;   // 0x40
    void *m_classAllocFreeList_m_activeBlocks;   // 0x48
    void *m_classAllocFreeList_m_freeBlocks;   // 0x50
    unsigned __int64 m_classAllocFreeList_m_blockSize;   // 0x58
    unsigned __int64 m_classAllocFreeList_m_align;   // 0x60
    unsigned __int64 m_classAllocFreeList_m_numBlockElements;   // 0x68
    void *m_classAllocFreeList_m_top;   // 0x70
    void *m_classAllocFreeList_m_blockEnd;   // 0x78
    void *m_classAllocFreeList_m_elementAllocator;   // 0x80
    void *m_classAllocFreeList_m_blockAllocator;   // 0x88
    unsigned __int64 m_classAllocFreeList_m_totalNumElements;   // 0x90
    unsigned __int64 m_classAllocFreeList_m_numFreeElements;   // 0x98
    void *m_classAllocMap_m_map_m_elem;   // 0xa0
    int m_classAllocMap_m_map_m_numElems;   // 0xa8
    int m_classAllocMap_m_map_m_hashMod;   // 0xac
    void *m_nameTypeMap_m_map_m_elem;   // 0xb0
    int m_nameTypeMap_m_map_m_numElems;   // 0xb8
    int m_nameTypeMap_m_map_m_hashMod;   // 0xbc
    char padc0[0x8];
    void *m_assertOnRemove;   // 0xc8
    void *m_criticalSection_m_section_DebugInfo;   // 0xd0
    long m_criticalSection_m_section_LockCount;   // 0xd8
    long m_criticalSection_m_section_RecursionCount;   // 0xdc
    void *m_criticalSection_m_section_OwningThread;   // 0xe0
    void *m_criticalSection_m_section_LockSemaphore;   // 0xe8
    unsigned __int64 m_criticalSection_m_section_SpinCount;   // 0xf0
};
}
