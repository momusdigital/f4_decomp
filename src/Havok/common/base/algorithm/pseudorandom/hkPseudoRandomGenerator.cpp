// Functions of Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "fields/hkPseudoRandomGenerator.h"
#include "shared/hkPseudoRandomGenerator.h"

// @f4 0x141891cc0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:16
extern float real_2f800000;

float hkPseudoRandomGenerator_getRandReal01(int64_t self)
{
  uint32_t value1;

  value1 = *(int *)&((fields::hkPseudoRandomGenerator *)self)->m_current * 0x19660d + 0x3c6ef35f;
  ((fields::hkPseudoRandomGenerator *)self)->m_current = value1;
  return (float)value1 * real_2f800000;
}

// @f4 0x141891cf0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:22
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkRotationf {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkPseudoRandomGenerator
{
public:
	hkFloat32 getRandReal01();

	// Q14: __forceinline is the SDK's own HK_FORCE_INLINE on these hkPseudoRandomGenerator.h inlines.
	__forceinline hkFloat32 getRandReal11()
	{
		return getRandReal01() * 2.0f - 1.0f;
	}

	__forceinline void getRandomVector11(hkVector4f& vecOut)
	{
		vecOut(0) = getRandReal11();
		vecOut(1) = getRandReal11();
		vecOut(2) = getRandReal11();
		vecOut(3) = getRandReal11();
	}

	__forceinline void getRandomRotation(hkQuaternionf& rotOut)
	{
		hkVector4f v;
		getRandomVector11(v);
		v.normalize<4>();
		rotOut.m_vec = v;
	}

	void getRandomRotation(hkRotationf& rotOut);

protected:
	hkUint32 m_seed;
	hkUint32 m_current;
};

// src: PC_PDB_2019 0x141891cf0
// Q14: the two sibling blocks reproduce the game's stack-slot sharing between v and q (the original inlines
// getRandomRotation(hkQuaternionf&) here, and q lands in v's slot at [rsp+0x20]); with q declared at function
// scope MSVC 2012 gives q its own slot (frame 0x60 instead of 0x50).
void hkPseudoRandomGenerator::getRandomRotation(hkRotationf& rotOut)
{
	hkVector4f n;
	{
		hkVector4f v;
		getRandomVector11(v);
		v.normalize<4>();
		n = v;
	}
	{
		hkQuaternionf q;
		q.m_vec = n;
		rotOut.set(q);
	}
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkRotationf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141891df0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:35
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkQuaternionf {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkPseudoRandomGenerator {
public:
	float getRandReal01();
	void getRandomRotation(hkQuaternionf& rotOut);

	unsigned int m_seed;
	unsigned int m_current;
};

// src: PC_PDB_2019 0x141891df0
void hkPseudoRandomGenerator::getRandomRotation(hkQuaternionf& rotOut)
{
	hkVector4f v;
	v(0) = getRandReal01() * 2.0f - 1.0f;
	v(1) = getRandReal01() * 2.0f - 1.0f;
	v(2) = getRandReal01() * 2.0f - 1.0f;
	v(3) = getRandReal01() * 2.0f - 1.0f;
	v.normalize<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	rotOut.m_vec = v;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkQuaternionf
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141891ee0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:47
namespace ns_hkPseudoRandomGenerator_getRandomVector11 {
class hkPseudoRandomGenerator;

class hkVector4f;

class hkVector4f
{
public:
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

class hkPseudoRandomGenerator
{
public:
    // src: PC_PDB_2019 0x141891cc0
    float getRandReal01();
    // src: PC_PDB_2019 0x141891ee0
    void getRandomVector11(hkVector4f&);
};

// src: PC_PDB_2019 0x141891ee0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkPseudoRandomGenerator::getRandomVector11(hkVector4f& vecOut)
{
    float amount;

    amount = getRandReal01();
    vecOut.unknown000 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    vecOut.unknown004 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    vecOut.unknown008 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    vecOut.unknown00c = amount * 2.0f - 1.0f;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVector11

// @f4 0x141891f80  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:56
namespace ns_hkPseudoRandomGenerator_getRandomVectorRange_float {
class hkPseudoRandomGenerator;

class hkVector4f;

class hkVector4f
{
public:
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

class hkPseudoRandomGenerator
{
public:
    // src: PC_PDB_2019 0x141891cc0
    float getRandReal01();
    // src: PC_PDB_2019 0x141891f80
    void getRandomVectorRange(float, hkVector4f&);
};

// src: PC_PDB_2019 0x141891f80 (function name)
// src: PDB 1.10.155 (parameter names)
void hkPseudoRandomGenerator::getRandomVectorRange(float maxValue, hkVector4f& vecOut)
{
    float scale;

    scale = getRandReal01();
    vecOut.unknown000 = (scale * 2.0f - 1.0f) * maxValue;
    scale = getRandReal01();
    vecOut.unknown004 = (scale * 2.0f - 1.0f) * maxValue;
    scale = getRandReal01();
    vecOut.unknown008 = (scale * 2.0f - 1.0f) * maxValue;
    scale = getRandReal01();
    vecOut.unknown00c = (scale * 2.0f - 1.0f) * maxValue;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVectorRange_float

// @f4 0x141892040  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:66
namespace ns_hkPseudoRandomGenerator_getRandomVector01 {
float hkPseudoRandomGenerator_getRandReal01(void* generator);

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

void hkPseudoRandomGenerator_getRandomVector01(hkPseudoRandomGenerator* generator, hkVector4f& vecOut)
{
    vecOut.x = hkPseudoRandomGenerator_getRandReal01(generator);
    vecOut.y = hkPseudoRandomGenerator_getRandReal01(generator);
    vecOut.z = hkPseudoRandomGenerator_getRandReal01(generator);
    vecOut.w = hkPseudoRandomGenerator_getRandReal01(generator);
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVector01

// @f4 0x1418920a0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:74
namespace ns_hkPseudoRandomGenerator_getRandomVectorRange {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 unknown000;
};

class hkPseudoRandomGenerator
{
public:
    void getRandomVector01(hkVector4f &result);
    void getRandomVectorRange(const hkVector4f &minimum, const hkVector4f &maximum, hkVector4f &result);
};

void hkPseudoRandomGenerator::getRandomVectorRange(const hkVector4f &min, const hkVector4f &max, hkVector4f &vecOut)
{
    hkVector4f t;
    getRandomVector01(t);
    vecOut.unknown000 = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(max.unknown000, min.unknown000), t.unknown000), min.unknown000);
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVectorRange

// @f4 0x1418920f0  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.cpp:81
extern const __m128 g_vectorfConstants_3_m128_f32_0;



// src: PC_PDB_2019 0x1418920f0
void hkPseudoRandomGenerator::getRandomPointInTriangle(hkVector4f const& A, hkVector4f const& B, hkVector4f const& C, hkVector4f& vecOut)
{
    float first = getRandReal01();
    __m128 u = _mm_shuffle_ps(_mm_load_ss(&first), _mm_load_ss(&first), 0);
    float second = getRandReal01();
    __m128 v = _mm_shuffle_ps(_mm_load_ss(&second), _mm_load_ss(&second), 0);
    __m128 one = g_vectorfConstants_3_m128_f32_0;
    __m128 mask = _mm_cmplt_ps(one, _mm_add_ps(v, u));
    u = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, u), mask), _mm_andnot_ps(mask, u));
    v = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, v), mask), _mm_andnot_ps(mask, v));
    __m128 w = _mm_sub_ps(_mm_sub_ps(one, u), v);
    __m128 result = _mm_mul_ps(A.m_quad, w);
    result = _mm_add_ps(result, _mm_mul_ps(B.m_quad, u));
    result = _mm_add_ps(result, _mm_mul_ps(C.m_quad, v));
    vecOut.m_quad = result;
}

// @f4 0x141892240  Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator.h:87
extern const float real_40000000;   // 2.0f
extern const float real_3f800000;   // 1.0f

// src: PC_PDB_2019 0x141892240
float hkPseudoRandomGenerator::getRandReal11() {
    return getRandReal01() * real_40000000 - real_3f800000;
}
