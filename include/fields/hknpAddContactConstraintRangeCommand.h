#pragma once
// The members of hknpAddContactConstraintRangeCommand by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpAddContactConstraintRangeCommand
{
    unsigned short m_sizePaddedTo16;   // 0x00
    unsigned char m_filterBits;   // 0x02
    unsigned char m_primaryType_m_storage;   // 0x03
    unsigned short m_secondaryType;   // 0x04
    char pad06[0x2];
    unsigned int m_bodyId_m_value;   // 0x08
    char pad0c[0x4];
    void *m_range_m_startBlock;   // 0x10
    unsigned short m_range_m_startByteLocation;   // 0x18
    unsigned short m_range_m_startBlockNumElements;   // 0x1a
    int m_range_m_numElements;   // 0x1c
    void *m_range_m_next;   // 0x20
    char pad28[0x8];
    unsigned char m_range_m_solverId;   // 0x30
    char pad31[0xf];
    void *m_range_m_tempsRange_m_startBlock;   // 0x40
    unsigned short m_range_m_tempsRange_m_startByteLocation;   // 0x48
    unsigned short m_range_m_tempsRange_m_startBlockNumElements;   // 0x4a
    int m_range_m_tempsRange_m_numElements;   // 0x4c
    int m_range_m_solveStateInfo_totalBytes;   // 0x50
    int m_range_m_solveStateInfo_maxNumPoints;   // 0x54
    char pad58[0x8];
    void *m_grid;   // 0x60
    int m_linkIndex;   // 0x68
    unsigned int m_sortKey;   // 0x6c
};
}
