#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141fbffe0
template <>
void hkSimdFloat32::setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_MAX>(hkSimdFloat32Parameter value)
{
    hkSimdReal_AdvancedInterface::unrollf_setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_MAX>::apply(m_real, value);
}
