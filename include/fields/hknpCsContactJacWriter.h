#pragma once
// The members of hknpCsContactJacWriter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpCsContactJacWriter
{
    void *m_blockStream;   // 0x00
    void *m_currentBlock;   // 0x08
    int m_currentByteLocation;   // 0x10
    int m_currentBlockNumElems;   // 0x14
    void *m_tlAllocator;   // 0x18
    char m_finalized_m_bool;   // 0x20
    char pad21[0x3];
    int m_accessSize;   // 0x24
    int m_solveStateInfo_totalBytes;   // 0x28
    int m_solveStateInfo_maxNumPoints;   // 0x2c
};
}
