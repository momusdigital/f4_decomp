#pragma once
// The members of hknpSolverData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpSolverData
{
    char pad00[0x10];
    void *m_jacMovingGrid_m_entries_m_data;   // 0x10
    int m_jacMovingGrid_m_entries_m_size;   // 0x18
    int m_jacMovingGrid_m_entries_m_capacityAndFlags;   // 0x1c
    void *m_jacFixedGrid_m_entries_m_data;   // 0x20
    int m_jacFixedGrid_m_entries_m_size;   // 0x28
    int m_jacFixedGrid_m_entries_m_capacityAndFlags;   // 0x2c
    void *m_jacConstraintsGrid_m_entries_m_data;   // 0x30
    int m_jacConstraintsGrid_m_entries_m_size;   // 0x38
    int m_jacConstraintsGrid_m_entries_m_capacityAndFlags;   // 0x3c
    void *m_contactSolverTempsStream_m_allocator;   // 0x40
    int m_contactSolverTempsStream_m_numTotalElements;   // 0x48
    char pad4c[0x4];
    void *m_contactSolverTempsStream_m_blockStreamPpu;   // 0x50
    char m_contactSolverTempsStream_m_partiallyFreed_m_bool;   // 0x58
    char m_contactSolverTempsStream_m_zeroNewBlocks_m_bool;   // 0x59
    char m_contactSolverTempsStream_m_isLocked_m_bool;   // 0x5a
    char m_contactSolverTempsStream_m_spuWronglySentConsumedBlockStreamBack_m_bool;   // 0x5b
    char pad5c[0x4];
    void *m_contactSolverTempsStream_m_blocks_m_data;   // 0x60
    int m_contactSolverTempsStream_m_blocks_m_size;   // 0x68
    int m_contactSolverTempsStream_m_blocks_m_capacityAndFlags;   // 0x6c
    int m_contactSolverTempsStream_m_blocks_m_padding;   // 0x70
    char pad74[0xcc];
    void *m_threadData_m_data;   // 0x140
    int m_threadData_m_size;   // 0x148
    int m_threadData_m_capacityAndFlags;   // 0x14c
    void *m_simulationContext;   // 0x150
    char pad158[0x8];
};
}
