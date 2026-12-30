#pragma once
// The members of hkDataWorldDict by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDataWorldDict
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_tracker;   // 0x10
    void *m_allocator;   // 0x18
    char pad20[0x8];
    unsigned int m_typeManager_m_memSizeAndRefCount;   // 0x28
    char pad2c[0x4];
    void *m_typeManager_m_homogenousClass;   // 0x30
    char pad38[0x50];
    void *m_typeManager_m_classMap_m_map_m_elem;   // 0x88
    int m_typeManager_m_classMap_m_map_m_numElems;   // 0x90
    int m_typeManager_m_classMap_m_map_m_hashMod;   // 0x94
    char pad98[0x8];
    void *m_typeManager_m_typeMultiMap_m_map_m_elem;   // 0xa0
    int m_typeManager_m_typeMultiMap_m_map_m_numElems;   // 0xa8
    int m_typeManager_m_typeMultiMap_m_map_m_hashMod;   // 0xac
    void *m_typeManager_m_typeFreeList_m_free;   // 0xb0
    unsigned __int64 m_typeManager_m_typeFreeList_m_elementSize;   // 0xb8
    void *m_typeManager_m_typeFreeList_m_lastIncrementalBlock;   // 0xc0
    void *m_typeManager_m_typeFreeList_m_activeBlocks;   // 0xc8
    void *m_typeManager_m_typeFreeList_m_freeBlocks;   // 0xd0
    unsigned __int64 m_typeManager_m_typeFreeList_m_blockSize;   // 0xd8
    unsigned __int64 m_typeManager_m_typeFreeList_m_align;   // 0xe0
    unsigned __int64 m_typeManager_m_typeFreeList_m_numBlockElements;   // 0xe8
    void *m_typeManager_m_typeFreeList_m_top;   // 0xf0
    void *m_typeManager_m_typeFreeList_m_blockEnd;   // 0xf8
    void *m_typeManager_m_typeFreeList_m_elementAllocator;   // 0x100
    void *m_typeManager_m_typeFreeList_m_blockAllocator;   // 0x108
    unsigned __int64 m_typeManager_m_typeFreeList_m_totalNumElements;   // 0x110
    unsigned __int64 m_typeManager_m_typeFreeList_m_numFreeElements;   // 0x118
};
}
