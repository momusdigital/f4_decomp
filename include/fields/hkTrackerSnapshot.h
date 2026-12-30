#pragma once
// The members of hkTrackerSnapshot by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkTrackerSnapshot
{
    void *m_mem;   // 0x00
    void *m_classAllocations_m_data;   // 0x08
    int m_classAllocations_m_size;   // 0x10
    int m_classAllocations_m_capacityAndFlags;   // 0x14
    void *m_rawSnapshot_m_mem;   // 0x18
    void *m_rawSnapshot_m_allocations_m_data;   // 0x20
    int m_rawSnapshot_m_allocations_m_size;   // 0x28
    int m_rawSnapshot_m_allocations_m_capacityAndFlags;   // 0x2c
    void *m_rawSnapshot_m_providers_m_data;   // 0x30
    int m_rawSnapshot_m_providers_m_size;   // 0x38
    int m_rawSnapshot_m_providers_m_capacityAndFlags;   // 0x3c
    char pad40[0x18];
    void *m_rawSnapshot_m_callTree_m_nodes_m_data;   // 0x58
    int m_rawSnapshot_m_callTree_m_nodes_m_size;   // 0x60
    int m_rawSnapshot_m_callTree_m_nodes_m_capacityAndFlags;   // 0x64
    void *m_rawSnapshot_m_callTree_m_allocator;   // 0x68
    int m_rawSnapshot_m_callTree_m_rootNode;   // 0x70
    int m_rawSnapshot_m_callTree_m_firstFreeNode;   // 0x74
    void *m_memSysStatistics_m_data;   // 0x78
    int m_memSysStatistics_m_size;   // 0x80
    int m_memSysStatistics_m_capacityAndFlags;   // 0x84
};
}
