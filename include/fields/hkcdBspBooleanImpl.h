#pragma once
// The members of hkcdBspBooleanImpl by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkcdBspBooleanImpl
{
    void *m_operandToMerge_m_pntr;   // 0x00
    void *m_regions;   // 0x08
    void *m_regions2d;   // 0x10
    bool m_swapInputTrees;   // 0x18
    char pad19[0x17];
};
}
