// Functions of Havok/common/base/math/quaternion/hkQuaterniond in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141aac230  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1294
namespace ns_hkMath_twoSin {
// src: PC_PDB_2019 0x141aac230
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

__m128d twoSin(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *hkMath_hkSse_D_signMask, inX);
	__m128d sign_bit = _mm_and_pd( *hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *hkMath_hkSse_D_fourOverPi);

	__m128i one = *hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d swap_sign_bit = _mm_castsi128_pd(emm0);
	sign_bit = _mm_xor_pd(sign_bit, swap_sign_bit);

	__m128d xmm1 = *hkMath_hkSse_D_DP1;
	__m128d xmm2 = *hkMath_hkSse_D_DP2;
	__m128d xmm3 = *hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);

	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *hkMath_hkSse_doubleOne);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoSin

// @f4 0x141aac400  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1509
namespace ns_hkMath_twoCos {
// src: PC_PDB_2019 0x141aac400
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

__m128d twoCos(const __m128d& inX)
{

	__m128d x = _mm_andnot_pd( *hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *hkMath_hkSse_D_fourOverPi);

	__m128i one = *hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);
	emm2 = _mm_sub_epi32(emm2, two);

	__m128i emm0 = _mm_andnot_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit = _mm_castsi128_pd(emm0);

	__m128d xmm1 = *hkMath_hkSse_D_DP1;
	__m128d xmm2 = *hkMath_hkSse_D_DP2;
	__m128d xmm3 = *hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);

	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);
	y2 = _mm_and_pd(poly_mask, y2);
	y = _mm_andnot_pd(poly_mask, y);
	y = _mm_or_pd(y,y2);

	y = _mm_min_pd(y, *hkMath_hkSse_doubleOne);


	y = _mm_xor_pd(y, sign_bit);

	return y;
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoCos

// @f4 0x141aac5b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1611
namespace ns_hkMath_twoSinCos {
// src: PC_PDB_2019 0x141aac5b0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128i hkMath_hkSse_intOne[1];
extern const __m128d hkMath_hkSse_D_sinCoeff0[1];
extern const __m128d hkMath_hkSse_D_sinCoeff1[1];
extern const __m128d hkMath_hkSse_D_sinCoeff2[1];
extern const __m128d hkMath_hkSse_D_sinCoeff3[1];
extern const __m128d hkMath_hkSse_D_sinCoeff4[1];
extern const __m128d hkMath_hkSse_D_sinCoeff5[1];
extern const __m128d hkMath_hkSse_D_cosCoeff0[1];
extern const __m128d hkMath_hkSse_D_cosCoeff1[1];
extern const __m128d hkMath_hkSse_D_cosCoeff2[1];
extern const __m128d hkMath_hkSse_D_cosCoeff3[1];
extern const __m128d hkMath_hkSse_D_cosCoeff4[1];
extern const __m128d hkMath_hkSse_D_cosCoeff5[1];
extern const __m128d hkMath_hkSse_D_fourOverPi[1];
extern const __m128d hkMath_hkSse_D_DP1[1];
extern const __m128d hkMath_hkSse_D_DP2[1];
extern const __m128d hkMath_hkSse_D_DP3[1];
extern const __m128d hkMath_hkSse_doubleHalf[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
}

namespace hkMath {

void twoSinCos(const __m128d& inX, __m128d& s, __m128d& c)
{

	__m128d x = _mm_andnot_pd( *hkMath_hkSse_D_signMask, inX);
	__m128d sign_bit_sin = _mm_and_pd( *hkMath_hkSse_D_signMask, inX);


	__m128d y = _mm_mul_pd(x, *hkMath_hkSse_D_fourOverPi);

	__m128i one = *hkMath_hkSse_intOne;
	__m128i two = _mm_add_epi32(one,one);
	__m128i four = _mm_add_epi32(two,two);

	__m128i emm2 = _mm_cvttpd_epi32(y);

	emm2 = _mm_add_epi32(emm2, one);
	emm2 = _mm_andnot_si128(one, emm2);
	y = _mm_cvtepi32_pd(emm2);

	__m128i emm4 = emm2;
	emm4 = _mm_sub_epi32(emm4, two);
	emm4 = _mm_andnot_si128(emm4, four);
	emm4 = _mm_slli_epi32(emm4, 29);
	emm4 = _mm_move_epi64(emm4);
	emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	__m128d sign_bit_cos = _mm_castsi128_pd(emm4);


	__m128i emm0 = _mm_and_si128(emm2, four);
	emm0 = _mm_slli_epi32(emm0, 29);
	emm0 = _mm_move_epi64(emm0);
	emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
	sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

	__m128d xmm1 = *hkMath_hkSse_D_DP1;
	__m128d xmm2 = *hkMath_hkSse_D_DP2;
	__m128d xmm3 = *hkMath_hkSse_D_DP3;
	xmm1 = _mm_mul_pd(y, xmm1);
	xmm2 = _mm_mul_pd(y, xmm2);
	xmm3 = _mm_mul_pd(y, xmm3);
	x = _mm_add_pd(x, xmm1);
	x = _mm_add_pd(x, xmm2);
	x = _mm_add_pd(x, xmm3);

	__m128d z = _mm_mul_pd(x,x);


	y = *hkMath_hkSse_D_cosCoeff0;
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff1);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff2);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff3);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff4);
	y = _mm_mul_pd(y, z);
	y = _mm_add_pd(y, *hkMath_hkSse_D_cosCoeff5);
	y = _mm_mul_pd(y, z);
	y = _mm_mul_pd(y, z);
	__m128d tmp = _mm_mul_pd(z, *(__m128d*)hkMath_hkSse_doubleHalf);
	y = _mm_sub_pd(y, tmp);
	y = _mm_add_pd(y, *hkMath_hkSse_doubleOne);


	__m128d y2 = *(__m128d*)hkMath_hkSse_D_sinCoeff0;
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff1);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff2);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff3);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff4);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_add_pd(y2, *hkMath_hkSse_D_sinCoeff5);
	y2 = _mm_mul_pd(y2, z);
	y2 = _mm_mul_pd(y2, x);
	y2 = _mm_add_pd(y2, x);


	emm2 = _mm_and_si128(emm2, two);
	emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
	emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
	__m128d poly_mask = _mm_castsi128_pd(emm2);


	__m128d ysin2 = _mm_and_pd(poly_mask, y2);
	__m128d ysin1 = _mm_andnot_pd(poly_mask, y);
	y2 = _mm_sub_pd(y2,ysin2);
	y = _mm_sub_pd(y, ysin1);

	xmm1 = _mm_add_pd(ysin1,ysin2);
	xmm2 = _mm_add_pd(y,y2);


	xmm1 = _mm_min_pd(xmm1, *hkMath_hkSse_doubleOne);
	xmm2 = _mm_min_pd(xmm2, *hkMath_hkSse_doubleOne);


	s = _mm_xor_pd(xmm1, sign_bit_sin);
	c = _mm_xor_pd(xmm2, sign_bit_cos);
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoSinCos

// @f4 0x141aac7d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1908
namespace ns_hkMath_twoAsin {
// src: PC_PDB_2019 0x141aac7d0
// Body: hkPlanarPrelude.h, transcribed against the pack's data symbols.

extern "C" {
extern const __m128d hkMath_hkSse_D_piOver4[1];
extern const __m128d hkMath_hkSse_doubleOne[1];
extern const __m128d hkMath_hkSse_D_signMask[1];
extern const __m128d linearLimit_hkQuaterniond[1];
extern const __m128d limit_hkQuaterniond[1];
extern const __m128d morebits_hkQuaterniond[1];
extern const __m128d R0_hkQuaterniond[1];
extern const __m128d R1_hkQuaterniond[1];
extern const __m128d R2_hkQuaterniond[1];
extern const __m128d R3_hkQuaterniond[1];
extern const __m128d R4_hkQuaterniond[1];
extern const __m128d S1_hkQuaterniond[1];
extern const __m128d S2_hkQuaterniond[1];
extern const __m128d S3_hkQuaterniond[1];
extern const __m128d S4_hkQuaterniond[1];
extern const __m128d P0_hkQuaterniond[1];
extern const __m128d P1_hkQuaterniond[1];
extern const __m128d P2_hkQuaterniond[1];
extern const __m128d P3_hkQuaterniond[1];
extern const __m128d P4_hkQuaterniond[1];
extern const __m128d P5_hkQuaterniond[1];
extern const __m128d Q1_hkQuaterniond[1];
extern const __m128d Q2_hkQuaterniond[1];
extern const __m128d Q3_hkQuaterniond[1];
extern const __m128d Q4_hkQuaterniond[1];
extern const __m128d Q5_hkQuaterniond[1];
}

namespace hkMath {

__m128d twoAsin(const __m128d& xx)
{


	__m128d a = _mm_andnot_pd( *hkMath_hkSse_D_signMask, xx); a = _mm_min_pd(*hkMath_hkSse_doubleOne,a);
	__m128d sign = _mm_and_pd(*hkMath_hkSse_D_signMask, xx);


	__m128d lessLimit = _mm_cmplt_pd(a,*linearLimit_hkQuaterniond);

	__m128d selectGT = _mm_cmpgt_pd(a, *limit_hkQuaterniond);


	__m128d zGT;
	{
		__m128d zz = _mm_sub_pd(*hkMath_hkSse_doubleOne, a);

		__m128d polR = _mm_mul_pd(*R0_hkQuaterniond, zz);
		polR = _mm_add_pd(polR, *R1_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *R2_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *R3_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);
		polR = _mm_add_pd(polR, *R4_hkQuaterniond);
		polR = _mm_mul_pd(polR, zz);

		__m128d polS = zz;
		polS = _mm_add_pd(polS, *S1_hkQuaterniond);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *S2_hkQuaterniond);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *S3_hkQuaterniond);
		polS = _mm_mul_pd(polS, zz);
		polS = _mm_add_pd(polS, *S4_hkQuaterniond);

		__m128d p = _mm_div_pd(polR,polS);
		zz = _mm_sqrt_pd(_mm_add_pd(zz,zz));
		zGT = _mm_sub_pd(*hkMath_hkSse_D_piOver4, zz);
		zz = _mm_sub_pd(_mm_mul_pd(zz,p),*morebits_hkQuaterniond);
		zGT = _mm_sub_pd(zGT,zz);
		zGT = _mm_add_pd(zGT, *hkMath_hkSse_D_piOver4);
	}


	__m128d zLT;
	{
		__m128d zz = _mm_mul_pd(a,a);

		__m128d polP = _mm_mul_pd(*(__m128d*)P0_hkQuaterniond, zz);
		polP = _mm_add_pd(polP, *P1_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *P2_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *P3_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *P4_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);
		polP = _mm_add_pd(polP, *P5_hkQuaterniond);
		polP = _mm_mul_pd(polP, zz);

		__m128d polQ = zz;
		polQ = _mm_add_pd(polQ, *Q1_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *Q2_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *Q3_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *Q4_hkQuaterniond);
		polQ = _mm_mul_pd(polQ, zz);
		polQ = _mm_add_pd(polQ, *Q5_hkQuaterniond);

		zLT = _mm_div_pd(polP,polQ);
		zLT = _mm_mul_pd(a,zLT);
		zLT = _mm_add_pd(a,zLT);
	}

	__m128d z;

	z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT),_mm_and_pd(selectGT, zGT));
	z = _mm_or_pd(_mm_andnot_pd(lessLimit, z),_mm_and_pd(lessLimit, a));


	z = _mm_xor_pd(z, sign);

	return z;
}
}  // namespace hkMath
}   // namespace ns_hkMath_twoAsin

// @f4 0x141aacfd0  Havok/common/base/math/quaternion/hkQuaterniond.cpp:26
namespace ns_hkQuaterniond_setAxisAngle_double {


class hkQuaterniond
{
public:
    void setAxisAngle(const hkVector4d& axis, double angle);
    void setAxisAngle(const hkVector4d& axis, const hkSimdDouble64& angle);
    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aacfd0
void hkQuaterniond::setAxisAngle(const hkVector4d& axis, double angle)
{
    hkSimdDouble64 a;
    a.setFromFloat(angle);
    setAxisAngle(axis, a);
}
}   // namespace ns_hkQuaterniond_setAxisAngle_double

// @f4 0x141aad000  Havok/common/base/math/quaternion/hkQuaterniond.cpp:15
namespace ns_hkQuaterniond_setAxisAngle_hkSimdDouble64 {
extern const __m128i hkMath_hkSse_intOne;
extern const __m128d hkMath_hkSse_D_sinCoeff0;
extern const __m128d hkMath_hkSse_D_sinCoeff1;
extern const __m128d hkMath_hkSse_D_sinCoeff2;
extern const __m128d hkMath_hkSse_D_sinCoeff3;
extern const __m128d hkMath_hkSse_D_sinCoeff4;
extern const __m128d hkMath_hkSse_D_sinCoeff5;
extern const __m128d hkMath_hkSse_D_cosCoeff0;
extern const __m128d hkMath_hkSse_D_cosCoeff1;
extern const __m128d hkMath_hkSse_D_cosCoeff2;
extern const __m128d hkMath_hkSse_D_cosCoeff3;
extern const __m128d hkMath_hkSse_D_cosCoeff4;
extern const __m128d hkMath_hkSse_D_cosCoeff5;
extern const __m128d hkMath_hkSse_D_fourOverPi;
extern const __m128d hkMath_hkSse_D_DP1;
extern const __m128d hkMath_hkSse_D_DP2;
extern const __m128d hkMath_hkSse_D_DP3;
extern const __m128d hkMath_hkSse_doubleHalf;
extern const __m128d hkMath_hkSse_doubleOne;
extern const __m128d hkMath_hkSse_D_signMask;
extern const __m128d g_vectordConstants_18_xy_m128d_f64_0;

__forceinline static void __cdecl axisSinCos(const __m128d& inX, __m128d& s, __m128d& c)
    {

        __m128d x = _mm_andnot_pd( hkMath_hkSse_D_signMask, inX);
        __m128d sign_bit_sin = _mm_and_pd( hkMath_hkSse_D_signMask, inX);

        __m128d y = _mm_mul_pd(x, hkMath_hkSse_D_fourOverPi);

        __m128i one = hkMath_hkSse_intOne;
        __m128i two = _mm_add_epi32(one,one);
        __m128i four = _mm_add_epi32(two,two);

        __m128i emm2 = _mm_cvttpd_epi32(y);

        emm2 = _mm_add_epi32(emm2, one);
        emm2 = _mm_andnot_si128(one, emm2);
        y = _mm_cvtepi32_pd(emm2);

        __m128i emm4 = emm2;
        emm4 = _mm_sub_epi32(emm4, two);
        emm4 = _mm_andnot_si128(emm4, four);
        emm4 = _mm_slli_epi32(emm4, 29);
        emm4 = _mm_move_epi64(emm4);
        emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

        __m128i emm0 = _mm_and_si128(emm2, four);
        emm0 = _mm_slli_epi32(emm0, 29);
        emm0 = _mm_move_epi64(emm0);
        emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

        __m128d xmm1 = hkMath_hkSse_D_DP1;
        __m128d xmm2 = hkMath_hkSse_D_DP2;
        __m128d xmm3 = hkMath_hkSse_D_DP3;
        xmm1 = _mm_mul_pd(y, xmm1);
        xmm2 = _mm_mul_pd(y, xmm2);
        xmm3 = _mm_mul_pd(y, xmm3);
        x = _mm_add_pd(x, xmm1);
        x = _mm_add_pd(x, xmm2);
        x = _mm_add_pd(x, xmm3);

        __m128d z = _mm_mul_pd(x,x);

        y = hkMath_hkSse_D_cosCoeff0;
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff1);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff2);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff3);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff4);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff5);
        y = _mm_mul_pd(y, z);
        y = _mm_mul_pd(y, z);
        __m128d tmp = _mm_mul_pd(z, hkMath_hkSse_doubleHalf);
        y = _mm_sub_pd(y, tmp);
        y = _mm_add_pd(y, hkMath_hkSse_doubleOne);

        __m128d y2 = hkMath_hkSse_D_sinCoeff0;
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff1);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff2);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff3);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff4);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff5);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_mul_pd(y2, x);
        y2 = _mm_add_pd(y2, x);

        emm2 = _mm_and_si128(emm2, two);
        emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
        emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
        __m128d poly_mask = _mm_castsi128_pd(emm2);

        __m128d ysin2 = _mm_and_pd(poly_mask, y2);
        __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
        y2 = _mm_sub_pd(y2,ysin2);
        y = _mm_sub_pd(y, ysin1);

        xmm1 = _mm_add_pd(ysin1,ysin2);
        xmm2 = _mm_add_pd(y,y2);

        xmm1 = _mm_min_pd(xmm1, hkMath_hkSse_doubleOne);
        xmm2 = _mm_min_pd(xmm2, hkMath_hkSse_doubleOne);

        s = _mm_xor_pd(xmm1, sign_bit_sin);
        c = _mm_xor_pd(xmm2, sign_bit_cos);
    }

// src: PC_PDB_2019 0x141aad000
void setQuaternionAxisAngle(hkQuaterniond& rotation, hkVector4dParameter axis, hkSimdDouble64Parameter angle)
{
    const hkSimdDouble64 halfAngle = hkSimdDouble64::convert(_mm_mul_pd(angle.m_real, g_vectordConstants_18_xy_m128d_f64_0));
    hkSimdDouble64 sine, cosine;
    axisSinCos(halfAngle.m_real, sine.m_real, cosine.m_real);
    hkVector4d scaled;
    scaled.setMul(axis, sine);
    rotation.m_vec.setXYZ_W(scaled, cosine);
}
}   // namespace ns_hkQuaterniond_setAxisAngle_hkSimdDouble64

// @f4 0x141aad310  Havok/common/base/math/quaternion/hkQuaterniond.cpp:86
namespace ns_hkQuaterniond_setFromEulerAngles_double {



class hkQuaterniond
{
public:
    void setFromEulerAngles(double roll, double pitch, double yaw);
    void setFromEulerAngles(const hkSimdDouble64& roll, const hkSimdDouble64& pitch,
                            const hkSimdDouble64& yaw);

    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aad310
void hkQuaterniond::setFromEulerAngles(double roll, double pitch, double yaw)
{
    setFromEulerAngles(hkSimdDouble64(roll), hkSimdDouble64(pitch), hkSimdDouble64(yaw));
}
}   // namespace ns_hkQuaterniond_setFromEulerAngles_double

// @f4 0x141aadd90  Havok/common/base/math/quaternion/hkQuaterniond.cpp:138
namespace ns_hkQuaterniond_set {
// src: PC_PDB_2019 0x141aadd90


struct __declspec(align(16)) hkVector4d {
    double m_xy[2];
    double m_zw[2];

    __forceinline const double& at(int32_t i) const {
        return (i < 2) ? m_xy[i] : m_zw[i - 2];
    }
};

struct hkRotationd {
    hkVector4d m_col[3];

    __forceinline const double& operator()(int32_t r, int32_t c) const {
        return m_col[c].at(r);
    }
};

struct __declspec(align(32)) hkQuaterniond {
    __m128d m_xy;
    __m128d m_zw;

    void LocalSet(const hkRotationd& r);
};

static __forceinline double sqrt_d(double v) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&v)));
}

void hkQuaterniond::LocalSet(const hkRotationd& r)
{
    double trace = r.m_col[0].m_xy[0] + r.m_col[1].m_xy[1] + r.m_col[2].m_zw[0];
    __declspec(align(32)) double q[4];

    if (trace > 0.0) {
        double s = sqrt_d(trace + 1.0);
        double t = 0.5 / s;
        q[0] = (r.m_col[1].m_zw[0] - r.m_col[2].m_xy[1]) * t;
        q[1] = (r.m_col[2].m_xy[0] - r.m_col[0].m_zw[0]) * t;
        q[2] = (r.m_col[0].m_xy[1] - r.m_col[1].m_xy[0]) * t;
        q[3] = s * 0.5;
    } else {
        const int32_t next[3] = { 1, 2, 0 };
        int32_t i = 0;
        if (r.m_col[1].m_xy[1] > r.m_col[0].m_xy[0]) {
            i = 1;
        }
        if (r.m_col[2].m_zw[0] > r(i, i)) {
            i = 2;
        }
        int32_t j = next[i];
        int32_t k = next[j];

        double s = sqrt_d(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        double t = 0.5 / s;
        q[i] = s * 0.5;
        q[3] = (r(k, j) - r(j, k)) * t;
        q[j] = (r(j, i) + r(i, j)) * t;
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    m_xy = _mm_load_pd(&q[0]);
    m_zw = _mm_load_pd(&q[2]);
}
}   // namespace ns_hkQuaterniond_set

// @f4 0x141aaf230  Havok/common/base/math/quaternion/hkQuaterniond.cpp:120
namespace ns_hkQuaterniond_getAngleSr {
extern __declspec(align(16)) const long long linearLimit_hkQuaterniond[2];
extern __declspec(align(16)) const long long limit_hkQuaterniond[2];
extern __declspec(align(16)) const long long morebits_hkQuaterniond[2];
extern __declspec(align(16)) const long long R0_hkQuaterniond[2];
extern __declspec(align(16)) const long long R1_hkQuaterniond[2];
extern __declspec(align(16)) const long long R2_hkQuaterniond[2];
extern __declspec(align(16)) const long long R3_hkQuaterniond[2];
extern __declspec(align(16)) const long long R4_hkQuaterniond[2];
extern __declspec(align(16)) const long long S1_hkQuaterniond[2];
extern __declspec(align(16)) const long long S2_hkQuaterniond[2];
extern __declspec(align(16)) const long long S3_hkQuaterniond[2];
extern __declspec(align(16)) const long long S4_hkQuaterniond[2];
extern __declspec(align(16)) const long long P0_hkQuaterniond[2];
extern __declspec(align(16)) const long long P1_hkQuaterniond[2];
extern __declspec(align(16)) const long long P2_hkQuaterniond[2];
extern __declspec(align(16)) const long long P3_hkQuaterniond[2];
extern __declspec(align(16)) const long long P4_hkQuaterniond[2];
extern __declspec(align(16)) const long long P5_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q1_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q2_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q3_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q4_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q5_hkQuaterniond[2];
extern __declspec(align(16)) const long long hkMath_hkSse_doubleOne[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_signMask[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_piOver4[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_piOver2[2];

struct hkSimdDouble64 {
    __m128d m_real;
    __forceinline hkSimdDouble64 abs() const {
        hkSimdDouble64 r;
        r.m_real = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(m_real), 1), 1));
        return r;
    }
};

struct hkVector4d {
    __m128d xy;
    __m128d zw;
    __forceinline hkSimdDouble64 getComponent3() const {
        hkSimdDouble64 r;
        r.m_real = _mm_unpackhi_pd(zw, zw);
        return r;
    }
};

static __forceinline __m128d twoAsin(__m128d xx)
{
    __m128d a = _mm_andnot_pd(*(const __m128d*)hkMath_hkSse_D_signMask, xx);
    a = _mm_min_pd(*(const __m128d*)hkMath_hkSse_doubleOne, a);
    __m128d sign = _mm_and_pd(*(const __m128d*)hkMath_hkSse_D_signMask, xx);
    __m128d lessLimit = _mm_cmplt_pd(a, *(const __m128d*)linearLimit_hkQuaterniond);
    __m128d selectGT = _mm_cmpgt_pd(a, *(const __m128d*)limit_hkQuaterniond);

    __m128d zGT;
    {
        __m128d zz = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_doubleOne, a);
        __m128d polR = _mm_mul_pd(*(const __m128d*)R0_hkQuaterniond, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R1_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R2_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R3_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R4_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        __m128d polS = zz;
        polS = _mm_add_pd(polS, *(const __m128d*)S1_hkQuaterniond);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S2_hkQuaterniond);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S3_hkQuaterniond);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S4_hkQuaterniond);
        __m128d p = _mm_div_pd(polR, polS);
        zz = _mm_sqrt_pd(_mm_add_pd(zz, zz));
        zGT = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_D_piOver4, zz);
        zz = _mm_sub_pd(_mm_mul_pd(zz, p), *(const __m128d*)morebits_hkQuaterniond);
        zGT = _mm_sub_pd(zGT, zz);
        zGT = _mm_add_pd(zGT, *(const __m128d*)hkMath_hkSse_D_piOver4);
    }

    __m128d zLT;
    {
        __m128d zz = _mm_mul_pd(a, a);
        __m128d polP = _mm_mul_pd(*(const __m128d*)P0_hkQuaterniond, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P1_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P2_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P3_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P4_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P5_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        __m128d polQ = zz;
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q1_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q2_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q3_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q4_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q5_hkQuaterniond);
        zLT = _mm_div_pd(polP, polQ);
        zLT = _mm_mul_pd(a, zLT);
        zLT = _mm_add_pd(a, zLT);
    }

    __m128d z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT), _mm_and_pd(selectGT, zGT));
    z = _mm_or_pd(_mm_andnot_pd(lessLimit, z), _mm_and_pd(lessLimit, a));
    return _mm_xor_pd(z, sign);
}

static __forceinline __m128d twoAcos(__m128d xx)
{
    __m128d x = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_D_piOver2, twoAsin(xx));
    return x;
}

struct hkQuaterniond {
    hkVector4d m_vec;
    hkSimdDouble64 getAngleSr() const;
};

// src: PC_PDB_2019 0x141aaf230
hkSimdDouble64 hkQuaterniond::getAngleSr() const
{
    hkSimdDouble64 w = m_vec.getComponent3().abs();
    __m128d acos = twoAcos(w.m_real);
    hkSimdDouble64 r;
    r.m_real = _mm_add_pd(acos, acos);
    return r;
}
}   // namespace ns_hkQuaterniond_getAngleSr

// @f4 0x141aaf4e0  Havok/common/base/math/quaternion/hkQuaterniond.cpp:143
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141aaf4e0
void setQuaterniondFlippedRotation(hkQuaterniond& rotation, hkVector4dParameter axis)
{
    hkVector4d perpendicular;
    hkVector4dUtil::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize<3>();
    perpendicular.setXYZ_0(perpendicular);
    rotation.m_vec = perpendicular;
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141aaf730  Havok/common/base/math/vector/hkVector4d.inl:381
namespace ns_hkVector4d_getIndexOfMaxComponent_3 {
extern "C" const unsigned char hkVector4Comparison_maskToLastIndex_2[16];
extern "C" const __declspec(align(16)) __int64 hkVector4dComparison_maskToComparison_2[2];

struct Quad4d
{
    __m128d xy;
    __m128d zw;
};

struct Cmp4d
{
    Quad4d m_mask;

    __forceinline void setAnd(const Cmp4d& a, const Cmp4d& b)
    {
        m_mask.xy = _mm_and_pd(a.m_mask.xy, b.m_mask.xy);
        m_mask.zw = _mm_and_pd(a.m_mask.zw, b.m_mask.zw);
    }

    __forceinline void setXyz()
    {
        const __m128d zeros = _mm_setzero_pd();
        const __m128d ones = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_setzero_si128(), _mm_setzero_si128()));
        (void)zeros;
        m_mask.xy = ones;
        m_mask.zw = _mm_load_pd(reinterpret_cast<const double*>(hkVector4dComparison_maskToComparison_2));
    }

    __forceinline int getIndexOfLastComponentSet() const
    {
        int yx = _mm_movemask_pd(m_mask.xy);
        int wz = _mm_movemask_pd(m_mask.zw);
        int xyzw = yx | (wz << 2);
        return hkVector4Comparison_maskToLastIndex_2[xyzw];
    }
};

struct hkVector4d
{
    __declspec(align(32)) Quad4d m_quad;

    __forceinline __m128d horizontalMax3() const
    {
        const __m128d xy = _mm_max_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
        const __m128d xyz = _mm_max_pd(xy, m_quad.zw);
        return _mm_shuffle_pd(xyz, xyz, 0);
    }

    __forceinline void setHorizontalMax3(const hkVector4d& v)
    {
        __m128d a = v.horizontalMax3();
        m_quad.xy = a;
        m_quad.zw = a;
    }

    __forceinline Cmp4d greaterEqual(const hkVector4d& a) const
    {
        Cmp4d comp;
        comp.m_mask.xy = _mm_cmpge_pd(m_quad.xy, a.m_quad.xy);
        comp.m_mask.zw = _mm_cmpge_pd(m_quad.zw, a.m_quad.zw);
        return comp;
    }

    int getIndexOfMaxComponent3() const;
};

// src: PC_PDB_2019 0x141aaf730
int hkVector4d::getIndexOfMaxComponent3() const
{
    hkVector4d ma;
    ma.setHorizontalMax3(*this);
    Cmp4d isMax = greaterEqual(ma);
    Cmp4d xyzMask;
    xyzMask.setXyz();
    isMax.setAnd(isMax, xyzMask);
    return isMax.getIndexOfLastComponentSet();
}
}   // namespace ns_hkVector4d_getIndexOfMaxComponent_3

// @f4 0x141ab06b0  Havok/common/base/math/vector/sse/hkssevector4util_d.inl:66
#pragma push_macro("K")
namespace ns_hkVector4UtilImpl_double_sinCos {
extern const __declspec(align(16)) double hkMath_hkSse_D_signMask[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_fourOverPi[2];
extern const __declspec(align(16)) double hkMath_hkSse_intOne[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP3[2];
extern const __declspec(align(16)) double hkMath_hkSse_doubleHalf[2];
extern const __declspec(align(16)) double hkMath_hkSse_doubleOne[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff0[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff3[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff4[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff5[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff0[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff3[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff4[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff5[2];

#define K(n) (*(const __m128d *)n)


template <typename T> struct hkVector4UtilImpl;

template <> struct hkVector4UtilImpl<double> {
    static void sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c);
};

// src: reasoned name, from the constant pools and the class layout
void hkVector4UtilImpl<double>::sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c) {
    const __m128d &inX = r.m_real;
    __m128d x = _mm_andnot_pd(K(hkMath_hkSse_D_signMask), inX);
    __m128d sign_bit_sin = _mm_and_pd(K(hkMath_hkSse_D_signMask), inX);
    __m128d y = _mm_mul_pd(x, K(hkMath_hkSse_D_fourOverPi));

    __m128i one = *(const __m128i *)hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i emm2 = _mm_cvttpd_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_pd(emm2);

    __m128i emm4 = emm2;
    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);
    emm4 = _mm_move_epi64(emm4);
    emm4 = _mm_shuffle_epi32(emm4, _MM_SHUFFLE(1, 3, 0, 2));
    __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    emm0 = _mm_move_epi64(emm0);
    emm0 = _mm_shuffle_epi32(emm0, _MM_SHUFFLE(1, 3, 0, 2));
    sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

    __m128d xmm1 = K(hkMath_hkSse_D_DP1);
    __m128d xmm2 = K(hkMath_hkSse_D_DP2);
    __m128d xmm3 = K(hkMath_hkSse_D_DP3);
    xmm1 = _mm_mul_pd(y, xmm1);
    xmm2 = _mm_mul_pd(y, xmm2);
    xmm3 = _mm_mul_pd(y, xmm3);
    x = _mm_add_pd(x, xmm1);
    x = _mm_add_pd(x, xmm2);
    x = _mm_add_pd(x, xmm3);

    __m128d z = _mm_mul_pd(x, x);

    y = K(hkMath_hkSse_D_cosCoeff0);
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff1));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff2));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff3));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff4));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff5));
    y = _mm_mul_pd(y, z);
    y = _mm_mul_pd(y, z);
    __m128d tmp = _mm_mul_pd(z, K(hkMath_hkSse_doubleHalf));
    y = _mm_sub_pd(y, tmp);
    y = _mm_add_pd(y, K(hkMath_hkSse_doubleOne));

    __m128d y2 = K(hkMath_hkSse_D_sinCoeff0);
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff1));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff2));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff3));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff4));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff5));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_mul_pd(y2, x);
    y2 = _mm_add_pd(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    emm2 = _mm_shuffle_epi32(emm2, _MM_SHUFFLE(1, 1, 0, 0));
    __m128d poly_mask = _mm_castsi128_pd(emm2);

    __m128d ysin2 = _mm_and_pd(poly_mask, y2);
    __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
    y2 = _mm_sub_pd(y2, ysin2);
    y = _mm_sub_pd(y, ysin1);

    xmm1 = _mm_add_pd(ysin1, ysin2);
    xmm2 = _mm_add_pd(y, y2);

    xmm1 = _mm_min_pd(xmm1, K(hkMath_hkSse_doubleOne));
    xmm2 = _mm_min_pd(xmm2, K(hkMath_hkSse_doubleOne));

    s.m_real = _mm_xor_pd(xmm1, sign_bit_sin);
    c.m_real = _mm_xor_pd(xmm2, sign_bit_cos);
}
}   // namespace ns_hkVector4UtilImpl_double_sinCos
#pragma pop_macro("K")
