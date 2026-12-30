#pragma once
// The members of hkMemoryRouter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMemoryRouter
{
    char pad00[0x8];
    void *m_stack_m_impl;   // 0x08
    int m_stack_m_slabSize;   // 0x10
    char pad14[0x4];
    void *m_stack_m_cur;   // 0x18
    void *m_stack_m_end;   // 0x20
    void *m_stack_m_firstNonLifoEnd;   // 0x28
    void *m_stack_m_cachedEmptySlab;   // 0x30
    void *m_stack_m_slabAllocator;   // 0x38
    void *m_stack_m_largeAllocator;   // 0x40
    void *m_stack_m_internalAllocator;   // 0x48
    void *m_temp;   // 0x50
    void *m_heap;   // 0x58
    void *m_debug;   // 0x60
    void *m_solver;   // 0x68
    void *m_userData;   // 0x70
    unsigned int m_refObjLocalStore;   // 0x78
    char pad7c[0x4];
};
}
