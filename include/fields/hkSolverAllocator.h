#pragma once
// The members of hkSolverAllocator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkSolverAllocator
{
    char pad00[0x8];
    void *m_bufferStart;   // 0x08
    void *m_bufferEnd;   // 0x10
    void *m_currentEnd;   // 0x18
    int m_numAllocatedBlocks;   // 0x20
    char pad24[0x4];
    unsigned __int64 m_peakUse;   // 0x28
    void *m_freeElems_m_data;   // 0x30
    int m_freeElems_m_size;   // 0x38
    int m_freeElems_m_capacityAndFlags;   // 0x3c
    char pad40[0x400];
    void *m_criticalSection_m_section_DebugInfo;   // 0x440
    long m_criticalSection_m_section_LockCount;   // 0x448
    long m_criticalSection_m_section_RecursionCount;   // 0x44c
    void *m_criticalSection_m_section_OwningThread;   // 0x450
    void *m_criticalSection_m_section_LockSemaphore;   // 0x458
    unsigned __int64 m_criticalSection_m_section_SpinCount;   // 0x460
};
}
