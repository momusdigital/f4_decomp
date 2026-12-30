#include <emmintrin.h>
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <intrin.h>

extern "C" const __m128 xmm_7f7fffee7f7fffee7f7fffee7f7fffee;
#undef _mm_set_ps1
#define _mm_set_ps1(x) (xmm_7f7fffee7f7fffee7f7fffee7f7fffee)

#include "hkPlanarPrelude.h"

#undef _mm_set_ps1

// src: PC_PDB_2019 0x141fc0090
void hkSimdReal_AdvancedInterface_unrollf_setReciprocal_2_3_apply(hkSingleFloat32& self, hkSimdFloat32Parameter a)
{
	hkSimdReal_AdvancedInterface::unrollf_setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_HIGH>::apply(self, a);
}
