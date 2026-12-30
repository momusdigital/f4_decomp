#pragma once
// The members of hkbVariableBindingSet by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbVariableBindingSet
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_bindings_m_data;   // 0x10
    int m_bindings_m_size;   // 0x18
    int m_bindings_m_capacityAndFlags;   // 0x1c
    int m_indexOfBindingToEnable;   // 0x20
    char m_hasOutputBinding_m_bool;   // 0x24
    char m_initializedOffsets_m_bool;   // 0x25
    char pad26[0x2];
};
}
