#pragma once
// The members of hkMonitorStream by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMonitorStream
{
    void *m_start_m_storage;   // 0x00
    void *m_end_m_storage;   // 0x08
    void *m_capacity_m_storage;   // 0x10
    void *m_capacityMinus16_m_storage;   // 0x18
    char m_isBufferAllocatedOnTheHeap_m_bool;   // 0x20
    char pad21[0x7];
};
}
