#pragma once
// The members of hknpSolverSchedulerTask by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpSolverSchedulerTask
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_solverStepInfo;   // 0x10
    unsigned char m_data_m_processType_m_storage;   // 0x18
    unsigned char m_data_m_grid;   // 0x19
    unsigned char m_data_m_gridEntryIndex;   // 0x1a
    unsigned char m_data_m_cellA;   // 0x1b
    unsigned char m_data_m_cellB;   // 0x1c
    unsigned char m_data_m_launchAB;   // 0x1d
    unsigned short m_data_m_pad;   // 0x1e
    unsigned char m_subStep;   // 0x20
    unsigned char m_microStep;   // 0x21
    char pad22[0xe];
};
}
