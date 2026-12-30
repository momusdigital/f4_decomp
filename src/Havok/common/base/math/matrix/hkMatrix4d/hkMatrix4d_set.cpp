#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141a7da30
extern const __m128d g_vectordConstants_3_xy_m128d_f64_0; // g_vectordConstants[HK_QUADREAL_1]

void hkMatrix4d::set(const hkQTransformd& qt)
{
    hkTransformd t;
    t.set(qt.getRotation(), qt.getTranslation());
    // set(t), with resetFourthRow's constant bound by address
    m_col0 = t.getColumn<0>();
    m_col1 = t.getColumn<1>();
    m_col2 = t.getColumn<2>();
    m_col3 = t.getTranslation();
    m_col0.zeroComponent<3>();
    m_col1.zeroComponent<3>();
    m_col2.zeroComponent<3>();
    hkSimdDouble64 one; one.m_real = g_vectordConstants_3_xy_m128d_f64_0;
    m_col3.setComponent<3>(one);
}
