#pragma once
// The members of hkDataObjectNative by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDataObjectNative
{
    char pad00[0x8];
    unsigned int m_memSizeAndExternalCount;   // 0x08
    int m_count;   // 0x0c
    void *m_object_m_variant_m_object;   // 0x10
    void *m_object_m_variant_m_class;   // 0x18
    void *m_world;   // 0x20
    char m_hasOwnedRef_m_bool;   // 0x28
    char pad29[0x7];
};
}
