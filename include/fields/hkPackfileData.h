#pragma once
// The members of hkPackfileData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkPackfileData
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_topLevelObject;   // 0x10
    void *m_name;   // 0x18
    void *m_trackedObjects_m_map_m_elem;   // 0x20
    int m_trackedObjects_m_map_m_numElems;   // 0x28
    int m_trackedObjects_m_map_m_hashMod;   // 0x2c
    void *m_trackedTypes_m_map_m_elem;   // 0x30
    int m_trackedTypes_m_map_m_numElems;   // 0x38
    int m_trackedTypes_m_map_m_hashMod;   // 0x3c
    char pad40[0x8];
    void *m_packfileClassRegistry_m_pntr;   // 0x48
    unsigned int m_destructorsEnabled;   // 0x50
    char pad54[0x4];
    void *m_memory_m_data;   // 0x58
    int m_memory_m_size;   // 0x60
    int m_memory_m_capacityAndFlags;   // 0x64
    void *m_chunks_m_data;   // 0x68
    int m_chunks_m_size;   // 0x70
    int m_chunks_m_capacityAndFlags;   // 0x74
    void *m_exports_m_data;   // 0x78
    int m_exports_m_size;   // 0x80
    int m_exports_m_capacityAndFlags;   // 0x84
    void *m_imports_m_data;   // 0x88
    int m_imports_m_size;   // 0x90
    int m_imports_m_capacityAndFlags;   // 0x94
    void *m_postFinishObjects_m_data;   // 0x98
    int m_postFinishObjects_m_size;   // 0xa0
    int m_postFinishObjects_m_capacityAndFlags;   // 0xa4
};
}
