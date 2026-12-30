// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaUser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7eb90  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbLuaUser(const __m128* r)
{
    const __m128 estimate = _mm_rcp_ps(*r);
    const __m128 product = _mm_mul_ps(*r, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141a7ebb0  Havok/behavior/behavior/generator/script/lua/hkbLuaUser.cpp:19
void hkbLuaBase_registerFunction(void*, const char*, void (*)());
void hkbLuaUser_hklua_hkbGetRagdollBalanceErrorModelSpace();

void hkbLuaUser_openLuaUser(void* L)
{
    hkbLuaBase_registerFunction(L, "hkbGetRagdollBalanceErrorModelSpace", hkbLuaUser_hklua_hkbGetRagdollBalanceErrorModelSpace);
}
