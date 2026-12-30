#pragma once
// The members of hkTrackerLayoutCalculator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkTrackerLayoutCalculator
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_layoutMap_m_map_m_elem;   // 0x10
    int m_layoutMap_m_map_m_numElems;   // 0x18
    int m_layoutMap_m_map_m_hashMod;   // 0x1c
    void *m_reportedType_m_map_m_elem;   // 0x20
    int m_reportedType_m_map_m_numElems;   // 0x28
    int m_reportedType_m_map_m_hashMod;   // 0x2c
    void *m_typeCache_m_pntr;   // 0x30
    void *m_handlers_m_map_m_elem;   // 0x38
    int m_handlers_m_map_m_numElems;   // 0x40
    int m_handlers_m_map_m_hashMod;   // 0x44
    char pad48[0x8];
    void *m_sizeMap_m_map_m_elem;   // 0x50
    int m_sizeMap_m_map_m_numElems;   // 0x58
    int m_sizeMap_m_map_m_hashMod;   // 0x5c
};
}
