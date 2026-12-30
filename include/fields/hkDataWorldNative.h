#pragma once
// The members of hkDataWorldNative by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDataWorldNative
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_reg_m_pntr;   // 0x10
    void *m_vtable_m_pntr;   // 0x18
    void *m_infoReg_m_pntr;   // 0x20
    void *m_classes_m_map_m_elem;   // 0x28
    int m_classes_m_map_m_numElems;   // 0x30
    int m_classes_m_map_m_hashMod;   // 0x34
    char pad38[0x8];
    void *m_contents_m_object;   // 0x40
    void *m_contents_m_class;   // 0x48
    char m_accessSerializeIgnored_m_bool;   // 0x50
    char pad51[0xf];
    unsigned int m_typeManager_m_memSizeAndRefCount;   // 0x60
    char pad64[0x4];
    void *m_typeManager_m_homogenousClass;   // 0x68
    char pad70[0x50];
    void *m_typeManager_m_classMap_m_map_m_elem;   // 0xc0
    int m_typeManager_m_classMap_m_map_m_numElems;   // 0xc8
    int m_typeManager_m_classMap_m_map_m_hashMod;   // 0xcc
    char padd0[0x8];
    void *m_typeManager_m_typeMultiMap_m_map_m_elem;   // 0xd8
    int m_typeManager_m_typeMultiMap_m_map_m_numElems;   // 0xe0
    int m_typeManager_m_typeMultiMap_m_map_m_hashMod;   // 0xe4
    void *m_typeManager_m_typeFreeList_m_free;   // 0xe8
    unsigned __int64 m_typeManager_m_typeFreeList_m_elementSize;   // 0xf0
    void *m_typeManager_m_typeFreeList_m_lastIncrementalBlock;   // 0xf8
    void *m_typeManager_m_typeFreeList_m_activeBlocks;   // 0x100
    void *m_typeManager_m_typeFreeList_m_freeBlocks;   // 0x108
    unsigned __int64 m_typeManager_m_typeFreeList_m_blockSize;   // 0x110
    unsigned __int64 m_typeManager_m_typeFreeList_m_align;   // 0x118
    unsigned __int64 m_typeManager_m_typeFreeList_m_numBlockElements;   // 0x120
    void *m_typeManager_m_typeFreeList_m_top;   // 0x128
    void *m_typeManager_m_typeFreeList_m_blockEnd;   // 0x130
    void *m_typeManager_m_typeFreeList_m_elementAllocator;   // 0x138
    void *m_typeManager_m_typeFreeList_m_blockAllocator;   // 0x140
    unsigned __int64 m_typeManager_m_typeFreeList_m_totalNumElements;   // 0x148
    unsigned __int64 m_typeManager_m_typeFreeList_m_numFreeElements;   // 0x150
    void *m_buffer_m_data;   // 0x158
    int m_buffer_m_size;   // 0x160
    int m_buffer_m_capacityAndFlags;   // 0x164
};
}
