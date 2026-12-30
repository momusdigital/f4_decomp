#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

static_assert(sizeof(hkRotationf) == 3 * sizeof(hkVector4f), "Three rotation columns");
static_assert(sizeof(hkTransformf) == 4 * sizeof(hkVector4f), "Four transform columns");
static_assert(__alignof(hkTransformf) == 16, "SIMD column alignment");

// src: PC_PDB_2019 0x141507d30
void hkTransformf::get4x4ColumnMajor(hkFloat32* __restrict d) const
{
    hkVector4f columns[4];
    columns[0].load<4, HK_IO_SIMD_ALIGNED>(getColumn<0>().m_quad.m128_f32);
    columns[1].load<4, HK_IO_SIMD_ALIGNED>(getColumn<1>().m_quad.m128_f32);
    columns[2].load<4, HK_IO_SIMD_ALIGNED>(getColumn<2>().m_quad.m128_f32);
    columns[3].load<4, HK_IO_SIMD_ALIGNED>(getTranslation().m_quad.m128_f32);

    hkVector4f one;
    one.setConstant<HK_QUADREAL_1>();
    columns[0].zeroComponent<3>();
    columns[1].zeroComponent<3>();
    columns[2].zeroComponent<3>();
    columns[3].setW(one);
    columns[0].store<4, HK_IO_SIMD_ALIGNED>(d);
    columns[1].store<4, HK_IO_SIMD_ALIGNED>(d + 4);
    columns[2].store<4, HK_IO_SIMD_ALIGNED>(d + 8);
    columns[3].store<4, HK_IO_SIMD_ALIGNED>(d + 12);
}
