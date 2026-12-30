#pragma once
// The members of hkFixedBlockStreamAllocator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkFixedBlockStreamAllocator
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_criticalSection_m_section_DebugInfo;   // 0x10
    long m_criticalSection_m_section_LockCount;   // 0x18
    long m_criticalSection_m_section_RecursionCount;   // 0x1c
    void *m_criticalSection_m_section_OwningThread;   // 0x20
    void *m_criticalSection_m_section_LockSemaphore;   // 0x28
    unsigned __int64 m_criticalSection_m_section_SpinCount;   // 0x30
    char pad38[0x8];
    void *m_blocks;   // 0x40
    void *m_freeList_m_data;   // 0x48
    int m_freeList_m_size;   // 0x50
    int m_freeList_m_capacityAndFlags;   // 0x54
    int m_capacity;   // 0x58
    int m_minFreeListSize;   // 0x5c
    char m_dontDeallocate_m_bool;   // 0x60
    char m_enableAllocationTimerInfo_m_bool;   // 0x61
    char pad62[0xe];
};
}
