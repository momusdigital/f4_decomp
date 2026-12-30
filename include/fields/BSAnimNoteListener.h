#pragma once
// The members of BSAnimNoteListener by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSAnimNoteListener
{
    char pad00[0x8];
    void *ReceiverA_m_pBase;   // 0x08
    unsigned short ReceiverA_m_usMaxSize;   // 0x10
    unsigned short ReceiverA_m_usSize;   // 0x12
    unsigned short ReceiverA_m_usESize;   // 0x14
    unsigned short ReceiverA_m_usGrowBy;   // 0x16
};
}
