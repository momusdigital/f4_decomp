#pragma once
// The members of Copier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct Copier
{
    void *m_todos_m_data;   // 0x00
    int m_todos_m_size;   // 0x08
    int m_todos_m_capacityAndFlags;   // 0x0c
    void *m_pointerPatchesFromHandle_m_valueChain_m_data;   // 0x10
    int m_pointerPatchesFromHandle_m_valueChain_m_size;   // 0x18
    int m_pointerPatchesFromHandle_m_valueChain_m_capacityAndFlags;   // 0x1c
    void *m_pointerPatchesFromHandle_m_indexMap_m_elem;   // 0x20
    int m_pointerPatchesFromHandle_m_indexMap_m_numElems;   // 0x28
    int m_pointerPatchesFromHandle_m_indexMap_m_hashMod;   // 0x2c
    int m_pointerPatchesFromHandle_m_freeChainStart;   // 0x30
    char pad34[0x4];
    void *m_liveInfoFromHandle_m_elem;   // 0x38
    int m_liveInfoFromHandle_m_numElems;   // 0x40
    int m_liveInfoFromHandle_m_hashMod;   // 0x44
    void *m_copyStack_m_data;   // 0x48
    int m_copyStack_m_size;   // 0x50
    int m_copyStack_m_capacityAndFlags;   // 0x54
    void *m_postFinishObjects_m_data;   // 0x58
    int m_postFinishObjects_m_size;   // 0x60
    int m_postFinishObjects_m_capacityAndFlags;   // 0x64
    void *m_classReg_m_pntr;   // 0x68
    void *m_trackedData_m_pntr;   // 0x70
    unsigned int m_allocatedOnHeap;   // 0x78
    unsigned int m_destroyOnCopy;   // 0x7c
};
}
