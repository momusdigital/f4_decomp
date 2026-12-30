#pragma once
// The members of hknpHBPTreeVsTreeTask by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpHBPTreeVsTreeTask
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_context;   // 0x10
    int m_treePairIndex;   // 0x18
    char pad1c[0x4];
    void *m_bodyPairsStream_m_allocator;   // 0x20
    int m_bodyPairsStream_m_numTotalElements;   // 0x28
    char pad2c[0x4];
    void *m_bodyPairsStream_m_blockStreamPpu;   // 0x30
    char m_bodyPairsStream_m_partiallyFreed_m_bool;   // 0x38
    char m_bodyPairsStream_m_zeroNewBlocks_m_bool;   // 0x39
    char m_bodyPairsStream_m_isLocked_m_bool;   // 0x3a
    char m_bodyPairsStream_m_spuWronglySentConsumedBlockStreamBack_m_bool;   // 0x3b
    char pad3c[0x4];
    void *m_bodyPairsStream_m_blocks_m_data;   // 0x40
    int m_bodyPairsStream_m_blocks_m_size;   // 0x48
    int m_bodyPairsStream_m_blocks_m_capacityAndFlags;   // 0x4c
    int m_bodyPairsStream_m_blocks_m_padding;   // 0x50
    char pad54[0xcc];
};
}
