#pragma once
// The members of hknpCsJacRange by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpCsJacRange
{
    void *m_startBlock;   // 0x00
    unsigned short m_startByteLocation;   // 0x08
    unsigned short m_startBlockNumElements;   // 0x0a
    int m_numElements;   // 0x0c
    void *m_next;   // 0x10
    char pad18[0x8];
    unsigned char m_solverId;   // 0x20
    char pad21[0xf];
};
}
