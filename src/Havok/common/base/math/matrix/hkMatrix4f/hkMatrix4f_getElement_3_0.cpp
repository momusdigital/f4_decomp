#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"




// src: PC_PDB_2019 0x14197de00
template <>
const hkSimdFloat32 hkMatrix4f::getElement<3, 0>() const {
    hkSimdFloat32 result;
    result.m_real = _mm_shuffle_ps(m_col0.m_quad, m_col0.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    return result;
}
