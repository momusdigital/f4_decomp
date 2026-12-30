#pragma once
// The members of hkMatrixfNm by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMatrixfNm
{
    void *m_elements_m_data;   // 0x00
    int m_elements_m_size;   // 0x08
    int m_elements_m_capacityAndFlags;   // 0x0c
    int m_numRows;   // 0x10
    int m_numCols;   // 0x14
};
}
