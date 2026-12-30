#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14197db70
void hkMatrix4f::set4x4RowMajor(const float* p)
{
    hkVector4f rows[4];
    rows[0].load<4, HK_IO_SIMD_ALIGNED>(p);
    rows[1].load<4, HK_IO_SIMD_ALIGNED>(p + 4);
    rows[2].load<4, HK_IO_SIMD_ALIGNED>(p + 8);
    rows[3].load<4, HK_IO_SIMD_ALIGNED>(p + 12);
    hkMatrix4f result;
    result.setRows(rows[0], rows[1], rows[2], rows[3]);
    *this = result;
}
