#pragma once
// The members of hkInspectProcess by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkInspectProcess
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0xc];
    char m_selectable_m_bool;   // 0x18
    char pad19[0x7];
    void *m_inStream;   // 0x20
    void *m_outStream;   // 0x28
    void *m_displayHandler;   // 0x30
    void *m_processHandler;   // 0x38
    void *m_autoUpdateList_m_data;   // 0x40
    int m_autoUpdateList_m_size;   // 0x48
    int m_autoUpdateList_m_capacityAndFlags;   // 0x4c
    void *m_vdb;   // 0x50
    void *m_cache;   // 0x58
};
}
