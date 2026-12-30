// Functions of Havok/cloth/cloth/action/simplewind/hclSimpleWindAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e249b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1199
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane math routine driven by constant tables.
__m128 hkMath_quadSin_hclSimpleWindAction(const __m128* input)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *input);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *input);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = hkMath_hkSse_DP1;
    __m128 reduce2 = hkMath_hkSse_DP2;
    __m128 reduce3 = hkMath_hkSse_DP3;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);
    y = _mm_xor_ps(y, signBit);
    return y;
}

// @f4 0x141e24b00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2110
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128 hkMath_hkSse_floatOne;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;

// Four-lane polynomial approximation of a periodic function of a scalar input.
__m128 hkMath_sin_hclSimpleWindAction(float input)
{
    __m128 value = _mm_load_ss(&input);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, value);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    quadrant = _mm_andnot_si128(one, _mm_add_epi32(quadrant, one));
    __m128 steps = _mm_cvtepi32_ps(quadrant);
    __m128i flip = _mm_slli_epi32(_mm_and_si128(quadrant, four), 29);
    __m128i useSine = _mm_cmpeq_epi32(_mm_and_si128(quadrant, two), _mm_setzero_si128());
    __m128 reduced = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, steps), magnitude),
        _mm_mul_ps(hkMath_hkSse_DP2, steps)), _mm_mul_ps(hkMath_hkSse_DP3, steps));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 cosPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_cosCoeff0), hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_add_ps(_mm_mul_ps(cosPoly, square), hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(_mm_mul_ps(cosPoly, square), square);
    cosPoly = _mm_add_ps(_mm_sub_ps(cosPoly, _mm_mul_ps(square, hkMath_hkSse_floatHalf)), hkMath_hkSse_floatOne);
    __m128 sinPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_sinCoeff0), hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_add_ps(_mm_mul_ps(sinPoly, square), hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(sinPoly, square), reduced), reduced);
    __m128 mask = _mm_castsi128_ps(useSine);
    __m128 result = _mm_or_ps(_mm_and_ps(mask, sinPoly), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_xor_ps(_mm_castsi128_ps(flip), sign));
}


// @f4 0x141e24d30  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.cpp:32
// An object with a float accumulator at +0x40.
struct Accumulator
{
	void* m_unk00;   // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
	void* m_unk18;   // 18
	void* m_unk20;   // 20
	void* m_unk28;   // 28
	void* m_unk30;   // 30
	void* m_unk38;   // 38
	float m_value;   // 40

	void hclSimpleWindAction_step(float a_delta);
	void hclSimpleWindAction_updateAirVelocity();
};

// Adds to the accumulator, then lets hclSimpleWindAction_updateAirVelocity act on the new value.
void Accumulator::hclSimpleWindAction_step(float a_delta)
{
	m_value += a_delta;
	hclSimpleWindAction_updateAirVelocity();
}

// @f4 0x141e24d50  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.cpp:47
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    char unk30;
};

void* hclSimpleWindAction_getCurrentAirVelocity(C* self)
{
    return &self->unk30;
}

// @f4 0x141e24ee0  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.cpp:52
class hclBSClothParameterizedWindAction;

unsigned int hclSimpleWindAction_getSpuDispatchId(const hclBSClothParameterizedWindAction*)
{
    return 0x1u;
}

// @f4 0x141e24ef0  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.cpp:39
namespace ns_hclSimpleWindAction_updateAirVelocity {
extern const __m128 hkMath_hkSse_sinCoeff0;
extern const __m128 hkMath_hkSse_sinCoeff1;
extern const __m128 hkMath_hkSse_sinCoeff2;
extern const hkVector4f hkMath_hkSse_cosCoeff0;
extern const __m128 hkMath_hkSse_cosCoeff1;
extern const __m128 hkMath_hkSse_cosCoeff2;
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_fourOverPi;
extern const __m128 hkMath_hkSse_DP1;
extern const __m128 hkMath_hkSse_DP2;
extern const __m128 hkMath_hkSse_DP3;
extern const __m128 hkMath_hkSse_floatOne;
extern const hkVector4f hkMath_hkSse_floatHalf;
extern const __m128 hkMath_hkSse_intOne;
extern const float real_3f800000;
extern const float real_40000000;
extern const float real_40490fdb;
extern const float real_3f000000;

// hclSimpleWindAction::_updateAirVelocity
// src: PC_PDB_2019 0x141e24ef0
class hclSimpleWindAction
{
public:
    void _updateAirVelocity();

private:
    char m_action[16];           // hclAction base
    hkVector4f m_windDirection;  // 0x10
    float m_windMinSpeed;        // 0x20
    float m_windMaxSpeed;        // 0x24
    float m_windFrequency;       // 0x28
    float m_maximumDrag;         // 0x2c
    hkVector4f m_airVelocity;    // 0x30
    float m_currentTime;         // 0x40
};

void hclSimpleWindAction::_updateAirVelocity()
{
    // Angle of the wind oscillation at the current time.
    float phase = m_currentTime * m_windFrequency * real_40000000 * real_40490fdb;

    __m128 input = _mm_load_ss(&phase);
    __m128 signMask = hkMath_hkSse_signMask;
    __m128 signBits = _mm_and_ps(signMask, input);
    __m128 angle = _mm_andnot_ps(signMask, input);

    // Reduce the angle to the first quadrant and count the quadrant.
    __m128i one = _mm_castps_si128(hkMath_hkSse_intOne);
    __m128i two = _mm_add_epi32(one, one);
    __m128i quad = _mm_andnot_si128(
        one,
        _mm_add_epi32(
            _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, angle)),
            one));
    __m128 quadF = _mm_cvtepi32_ps(quad);
    __m128i quadrantBits = _mm_and_si128(quad, two);

    __m128 xValue = _mm_add_ps(
        _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, quadF), angle),
            _mm_mul_ps(hkMath_hkSse_DP2, quadF)),
        _mm_mul_ps(hkMath_hkSse_DP3, quadF));

    hkVector4f x;
    x.m_quad = xValue;
    hkVector4f x2;
    x2.setMul(x, x);

    // Taylor expansion of the cosine.
    hkVector4f halfX2;
    halfX2.setMul(x2, hkMath_hkSse_floatHalf);
    hkVector4f cosine;
    cosine.setMul(x2, hkMath_hkSse_cosCoeff0);
    cosine.m_quad = _mm_add_ps(cosine.m_quad, hkMath_hkSse_cosCoeff1);
    cosine.m_quad = _mm_mul_ps(cosine.m_quad, x2.m_quad);
    cosine.m_quad = _mm_add_ps(cosine.m_quad, hkMath_hkSse_cosCoeff2);
    cosine.m_quad = _mm_mul_ps(cosine.m_quad, x2.m_quad);
    cosine.m_quad = _mm_mul_ps(cosine.m_quad, x2.m_quad);
    cosine.m_quad = _mm_sub_ps(cosine.m_quad, halfX2.m_quad);
    cosine.m_quad = _mm_add_ps(cosine.m_quad, hkMath_hkSse_floatOne);

    // Taylor expansion of the sine.
    hkVector4f sine;
    sine.m_quad = _mm_mul_ps(x2.m_quad, hkMath_hkSse_sinCoeff0);
    sine.m_quad = _mm_add_ps(sine.m_quad, hkMath_hkSse_sinCoeff1);
    sine.m_quad = _mm_mul_ps(sine.m_quad, x2.m_quad);
    sine.m_quad = _mm_add_ps(sine.m_quad, hkMath_hkSse_sinCoeff2);
    sine.m_quad = _mm_mul_ps(sine.m_quad, x2.m_quad);
    sine.m_quad = _mm_mul_ps(sine.m_quad, x.m_quad);
    sine.m_quad = _mm_add_ps(sine.m_quad, x.m_quad);

    __m128i evenQuadrant = _mm_cmpeq_epi32(quadrantBits, _mm_setzero_si128());
    __m128 resultSign = _mm_xor_ps(
        _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(_mm_add_epi32(two, two), quad), 29)),
        signBits);

    __m128 trig = _mm_or_ps(
        _mm_andnot_ps(_mm_castsi128_ps(evenQuadrant), cosine.m_quad),
        _mm_and_ps(sine.m_quad, _mm_castsi128_ps(evenQuadrant)));
    trig = _mm_min_ps(trig, hkMath_hkSse_floatOne);
    trig = _mm_xor_ps(trig, resultSign);

    // Map the oscillation onto the wind speed range.
    float speed = (_mm_cvtss_f32(trig) + real_3f800000) * real_3f000000;
    speed = speed * (m_windMaxSpeed - m_windMinSpeed) + m_windMinSpeed;
    m_airVelocity.m_quad = _mm_mul_ps(_mm_set1_ps(speed), m_windDirection.m_quad);
}
}   // namespace ns_hclSimpleWindAction_updateAirVelocity
