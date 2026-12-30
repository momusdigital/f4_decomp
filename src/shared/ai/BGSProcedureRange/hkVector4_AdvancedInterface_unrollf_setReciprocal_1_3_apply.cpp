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

namespace hkMath
{
	extern "C" __declspec(align(16)) const int hkMath_hkSse_floatTwo[4];
}

#undef _mm_set_ps1
#define _mm_set_ps1(x) (xmm_7f7fffee7f7fffee7f7fffee7f7fffee)
#define hkSse_floatTwo hkMath_hkSse_floatTwo

#include "hkPlanarPrelude.h"

#undef hkSse_floatTwo
#undef _mm_set_ps1

// src: PC_PDB_2019 0x140026ef0
void hkVector4_AdvancedInterface_unrollf_setReciprocal_1_3_apply(hkQuadFloat32& self, hkVector4fParameter a)
{
	hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>::apply(self, a);
}
