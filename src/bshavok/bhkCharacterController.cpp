// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <type_traits>
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <atomic>
#include <new>
#include <utility>
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/Filter.h"
#include "shared/HashNode.h"
#include "shared/HashSlot.h"
#include "shared/InitializedOwner.h"
#include "shared/KeyReference.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/QueryFilterData.h"
#include "shared/ScatterTableEntry.h"
#include "shared/Shape.h"
#include "shared/SharedObject.h"
#include "shared/Walker.h"
#include "shared/hkObj.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "types/bhkNPCollisionObject.h"
#include "NiPointer.h"
#include "types/ScrapHeap.h"
#include "NiAVObject.h"
#include "types/bhkICharOrientationController.h"
#include "types/hknpCharacterStateManager.h"
#include "enums/BSContainer.h"
#include "enums/COL_LAYER.h"
#include "enums/SHAPE_TYPES.h"
#include "types/hknpCharacterState.h"

// @f4 0x141d959d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1199
namespace ns_hkMath_quadSin_bhkCharacterController {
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
__m128 hkMath_quadSin_bhkCharacterController(const __m128* inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *inX);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *inX);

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
}   // namespace ns_hkMath_quadSin_bhkCharacterController

// @f4 0x141d95b20  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_bhkCharacterController {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos_bhkCharacterController(__m128 inX)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_quadCos_bhkCharacterController

// @f4 0x141d95c50  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2110
namespace ns_hkMath_sin_bhkCharacterController {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadSinInl(const __m128& inX) {
    __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);
    sign_bit = _mm_xor_ps(swap_sign_bit, sign_bit);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

// src: PC_PDB_2019 0x141d95c50
float sin(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadSinInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_sin_bhkCharacterController

// @f4 0x141d95da0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_bhkCharacterController {
// hkMath::cos  // src: PDB 1.10.155 (bhkCharacterController.obj)
// Scalar cosine from the Havok SSE math library: reduce the angle to a
// quarter-wave, evaluate the sine and cosine polynomials, pick one and
// clamp the result to 1.0.
extern "C"
{
extern const __m128 hkMath_hkSse_sinCoeff0;   // -1.9515295891e-4
extern const __m128 hkMath_hkSse_sinCoeff1;   //  8.3321608736e-3
extern const __m128 hkMath_hkSse_sinCoeff2;   // -1.6666654611e-1
extern const __m128 hkMath_hkSse_cosCoeff0;   //  2.443315711809948e-5
extern const __m128 hkMath_hkSse_cosCoeff1;   // -1.388731625493765e-3
extern const __m128 hkMath_hkSse_cosCoeff2;   //  4.166664568298827e-2
extern const __m128 hkMath_hkSse_signMask;   // sign mask
extern const __m128 hkMath_hkSse_fourOverPi;   // 4 / pi
extern const __m128 hkMath_hkSse_DP1;   // DP1
extern const __m128 hkMath_hkSse_DP2;   // DP2
extern const __m128 hkMath_hkSse_DP3;   // DP3
extern const __m128 hkMath_hkSse_floatOne;   // 1.0
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5
extern const __m128i hkMath_hkSse_intOne;  // integer one
}

float hkMath_cos_bhkCharacterController(const float r)
{
    __m128 x = _mm_load_ss(&r);

    // absolute value; the cosine is even
    __m128 v1 = _mm_andnot_ps(hkMath_hkSse_signMask, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);

    // scale by 4/pi and keep the nearest even integer quadrant
    __m128i v3 = _mm_add_epi32(_mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, v1)), one);
    v3 = _mm_andnot_si128(one, v3);

    __m128 v4 = _mm_cvtepi32_ps(v3);
    __m128i epi = _mm_sub_epi32(v3, two);

    // extended precision reduction: x -= y * (DP1 + DP2 + DP3)
    __m128 v6 = _mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, v4), v1);
    v6 = _mm_add_ps(v6, _mm_mul_ps(hkMath_hkSse_DP2, v4));
    v6 = _mm_add_ps(v6, _mm_mul_ps(hkMath_hkSse_DP3, v4));

    // sign toggles for every other quadrant
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(epi, _mm_add_epi32(two, two)), 29);

    // polynomial selection mask
    __m128 polyMask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(epi, two), _mm_setzero_si128()));

    __m128 v8 = _mm_mul_ps(v6, v6);

    // cosine polynomial, 0 <= |x| <= pi/4
    __m128 cosPart = _mm_mul_ps(v8, hkMath_hkSse_cosCoeff0);
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_cosCoeff1);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_cosCoeff2);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_mul_ps(cosPart, v8);
    cosPart = _mm_sub_ps(cosPart, _mm_mul_ps(v8, hkMath_hkSse_floatHalf));
    cosPart = _mm_add_ps(cosPart, hkMath_hkSse_floatOne);

    // sine polynomial, pi/4 <= |x| <= pi/2
    __m128 sinPart = _mm_mul_ps(v8, hkMath_hkSse_sinCoeff0);
    sinPart = _mm_add_ps(sinPart, hkMath_hkSse_sinCoeff1);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(sinPart, hkMath_hkSse_sinCoeff2);
    sinPart = _mm_mul_ps(sinPart, v8);
    sinPart = _mm_add_ps(_mm_mul_ps(sinPart, v6), v6);

    __m128 result = _mm_or_ps(_mm_and_ps(polyMask, sinPart), _mm_andnot_ps(polyMask, cosPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    result = _mm_xor_ps(result, _mm_castsi128_ps(sign));
    return _mm_cvtss_f32(result);
}
}   // namespace ns_hkMath_cos_bhkCharacterController

// @f4 0x141d95f00  bshavok/bhkCharacterController.cpp:535
namespace ns_bhkCharacterState_update {
class bhkCharacterState;

// src: RTTI (slot 5 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterState_update(bhkCharacterState* object)
{
}
}   // namespace ns_bhkCharacterState_update

// @f4 0x141d95f10  bshavok/bhkCharacterController.cpp:541
namespace ns_bhkCharacterState_change {
class bhkCharacterState;

// src: RTTI (slot 6 of bhkCharacterState's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterState_change(bhkCharacterState* object)
{
}
}   // namespace ns_bhkCharacterState_change

// @f4 0x141d95f20  bshavok/bhkCharacterController.cpp:479
namespace ns_DamageImpactData_ctor_bhkCharacterController {
struct DamageImpactData;

struct DamageImpactData
{
	float kLocation_x;
	float kLocation_y;
	float kLocation_z;
	char pad0c[0x4];
	float kNormal_x;
	float kNormal_y;
	float kNormal_z;
	char pad1c[0x4];
	float kVelocity_x;
	float kVelocity_y;
	float kVelocity_z;
	char pad2c[0x4];
	unsigned __int64 spColObj;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

DamageImpactData* DamageImpactData_ctor(DamageImpactData* apThis)
{
	apThis->kLocation_x = NiPoint3_ZERO;
	apThis->kLocation_y = NiPoint3_ZERO_y;
	apThis->kLocation_z = NiPoint3_ZERO_z;
	apThis->kNormal_x = NiPoint3_ZERO;
	apThis->kNormal_y = NiPoint3_ZERO_y;
	apThis->kNormal_z = NiPoint3_ZERO_z;
	apThis->kVelocity_x = NiPoint3_ZERO;
	apThis->kVelocity_y = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	apThis->spColObj = 0;
	apThis->kVelocity_z = v0;
	return apThis;
}
}   // namespace ns_DamageImpactData_ctor_bhkCharacterController

// @f4 0x141d95fb0  bshavok/bhkCharacterController.cpp:489
namespace ns_DamageImpactData_ctor_bhkCharacterController_2 {
class bhkNPCollisionObject
{
public:
    void* vftable;
    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arOther) : ptr(arOther.ptr)
    {
        T* obj = arOther.ptr;
        if (obj)
            _InterlockedIncrement(&obj->refCount);
        ptr = obj;
    }

    T* ptr;
};

struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A(const NiPoint3A& arOther)
    {
        _mm_store_ps(f, _mm_load_ps(arOther.f));
    }
    union
    {
        __m128 value;
        float f[4];
    };
};

struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;

    DamageImpactData(const DamageImpactData& arSource);
};

// src: PC_PDB_2019 0x141d95fb0
DamageImpactData::DamageImpactData(const DamageImpactData& arSource)
    : kLocation(arSource.kLocation)
    , kNormal(arSource.kNormal)
    , kVelocity(arSource.kVelocity)
    , spColObj(arSource.spColObj)
{
}
}   // namespace ns_DamageImpactData_ctor_bhkCharacterController_2

// @f4 0x141d95ff0  bshavok/bhkCharacterController.cpp:497
namespace ns_DamageImpactData_operator_assign {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t DamageImpactData_operator_assign(uint64_t arg1, uint64_t arSource)
{
    if (!(arg1 == arSource)) {
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arSource + 0x30);
        if (!(value211 == value251)) {
            if (!(value251 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value251)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value251;
            if (!(value211 == 0)) {
                const uint32_t atomicValue521 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value211)->value));
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value211);
                    reinterpret_cast<NiRefObject*>(value211)->Invoke();
                }
            }
        }
        const __m128 value641 = _mm_load_ps(reinterpret_cast<const float*>(arSource));
        _mm_store_ps(reinterpret_cast<float*>(arg1), value641);
        const __m128 value701 = _mm_load_ps(reinterpret_cast<const float*>(arSource + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value701);
        const __m128 value781 = _mm_load_ps(reinterpret_cast<const float*>(arSource + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value781);
    }
    return arg1;
}
}   // namespace ns_DamageImpactData_operator_assign

// @f4 0x141d96060  bshavok/bhkCharacterController.cpp:1156
namespace ns_hknpBSMoveLimitModifier_getEnabledFunctions {
class hknpBSMoveLimitModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x141d96060
int hknpBSMoveLimitModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace ns_hknpBSMoveLimitModifier_getEnabledFunctions

// @f4 0x141d96070  bshavok/bhkCharacterController.cpp:1171
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpBSMoveLimitModifier_manifoldProcessCallback {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 4, MOVE_LIMIT = 0x08000000 };

    hkTransformf m_transform;
    hkUint32 m_flags;
};

class hknpMotion {
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

struct hknpCdBody {
    const hknpBody* m_body;
    const class hknpShape* m_shape;
    const hknpMotion* m_motion;
};

struct hknpManifold {
    unsigned char contactData[0xe0];
    hkVector4f m_inverseMassFactors[2];
};

class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hknpBSMoveLimitModifier {
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& threadContext,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& bodyA,
                                         const hknpCdBody& bodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x141d96070
void hknpBSMoveLimitModifier::manifoldProcessCallback(const hknpSimulationThreadContext&,
                                                     const hknpModifierSharedData&, const hknpCdBody& arCDBodyA,
                                                     const hknpCdBody& arCDBodyB, hknpManifold* __restrict apManifold)
{
    const hknpBody* const body1 = arCDBodyA.m_body;
    const bool limitedA = body1 && (body1->m_flags & hknpBody::MOVE_LIMIT);
    const hknpBody* const body2 = arCDBodyB.m_body;
    const bool limitedB = body2 && (body2->m_flags & hknpBody::MOVE_LIMIT);
    if (limitedA == limitedB) {
        return;
    }

    const float minimumMass = 95.0f;
    const unsigned int nonDynamic = hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED;
    if (limitedA && body2 && !(body2->m_flags & nonDynamic) && arCDBodyB.m_motion->getMass() > minimumMass) {
        apManifold->m_inverseMassFactors[1].setZero();
    } else if (limitedB && body1 && !(body1->m_flags & nonDynamic) && arCDBodyA.m_motion->getMass() > minimumMass) {
        apManifold->m_inverseMassFactors[0].setZero();
    }
}
}   // namespace ns_hknpBSMoveLimitModifier_manifoldProcessCallback
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d97b20  bshavok/bhkCharacterController.cpp:640
namespace ns_bhkCharacterControllerCinfo_SetManager {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x38.  src: reasoned
struct HavokReferenceOwner {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x38];
    LocalHkRefPtr object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner::SetReference(hkReferencedObject* apManager)
{
    object = apManager;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetManager

// @f4 0x141d97bb0  bshavok/bhkCharacterController.cpp:649
namespace ns_bhkCharacterControllerCinfo_ReleaseDefaultManager {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

extern hkReferencedObject* bhkCharacterControllerCinfo_pDefaultManager;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void bhkCharacterControllerCinfo_ReleaseDefaultManager()
{
    ScopedMemoryContext scope(0x35);
    hkReferencedObject* r = bhkCharacterControllerCinfo_pDefaultManager;
    if (r)
        r->Release();
}
}   // namespace ns_bhkCharacterControllerCinfo_ReleaseDefaultManager

// @f4 0x141d97c40  bshavok/bhkCharacterController.cpp:1219
namespace ns_bhkCharacterControllerCinfo_ReleaseDefaultShape {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// A static hkRefPtr (one reference-counted Havok object pointer).
extern hkReferencedObject* bhkCharacterControllerCinfo_spDefaultConvexShape;

// src: reasoned name (drops the static pointer's reference and clears it)
void ReleaseHavokReference()
{
    if (bhkCharacterControllerCinfo_spDefaultConvexShape)
        bhkCharacterControllerCinfo_spDefaultConvexShape->removeReference();
    bhkCharacterControllerCinfo_spDefaultConvexShape = 0;
}
}   // namespace ns_bhkCharacterControllerCinfo_ReleaseDefaultShape

// @f4 0x141d97ca0  bshavok/bhkCharacterController.cpp:1316
namespace ns_bhkCharacterController_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

struct hkVector4f {
  __m128 v;
  hkVector4f() {}
  hkVector4f(float x, float y, float z, float w) : v(_mm_setr_ps(x, y, z, w)) {}
  hkVector4f(const hkVector4f &o) : v(o.v) {}
  hkVector4f &operator=(const hkVector4f &o) {
    v = o.v;
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};

extern __m128 hkMath_hkSse_signMask, hkMath_hkSse_fourOverPi, hkMath_hkSse_intOne, hkMath_hkSse_DP1,
    hkMath_hkSse_DP2, hkMath_hkSse_DP3, hkMath_hkSse_floatHalf, hkMath_hkSse_cosCoeff0, hkMath_hkSse_cosCoeff1,
    hkMath_hkSse_cosCoeff2, hkMath_hkSse_floatOne, hkMath_hkSse_sinCoeff0, hkMath_hkSse_sinCoeff1, hkMath_hkSse_sinCoeff2;
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
extern NiPoint3 NiPoint3_ZERO;
extern float bhkCharacterController_fMaxSlopeDefaultS, DEG_TO_RAD_bhkCharacterController;

static __forceinline __m128 quadCos(const __m128 &inX) {
  __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
  __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);
  __m128i one = *(__m128i *)&hkMath_hkSse_intOne;
  __m128i two = _mm_add_epi32(one, one);
  __m128i four = _mm_add_epi32(two, two);
  __m128i emm2 = _mm_cvttps_epi32(y);
  emm2 = _mm_add_epi32(emm2, one);
  emm2 = _mm_andnot_si128(one, emm2);
  y = _mm_cvtepi32_ps(emm2);
  emm2 = _mm_sub_epi32(emm2, two);
  __m128i emm0 = _mm_andnot_si128(emm2, four);
  emm0 = _mm_slli_epi32(emm0, 29);
  __m128 sign_bit = _mm_castsi128_ps(emm0);
  __m128 xmm1 = hkMath_hkSse_DP1;
  __m128 xmm2 = hkMath_hkSse_DP2;
  __m128 xmm3 = hkMath_hkSse_DP3;
  xmm1 = _mm_mul_ps(y, xmm1);
  xmm2 = _mm_mul_ps(y, xmm2);
  xmm3 = _mm_mul_ps(y, xmm3);
  x = _mm_add_ps(x, xmm1);
  x = _mm_add_ps(x, xmm2);
  x = _mm_add_ps(x, xmm3);
  y = hkMath_hkSse_cosCoeff0;
  __m128 z = _mm_mul_ps(x, x);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
  y = _mm_mul_ps(y, z);
  y = _mm_mul_ps(y, z);
  __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
  y = _mm_sub_ps(y, tmp);
  y = _mm_add_ps(y, hkMath_hkSse_floatOne);
  __m128 y2 = _mm_load_ps((const float *)&hkMath_hkSse_sinCoeff0);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_mul_ps(y2, x);
  y2 = _mm_add_ps(y2, x);
  emm2 = _mm_and_si128(emm2, two);
  emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
  __m128 poly_mask = _mm_castsi128_ps(emm2);
  y2 = _mm_and_ps(poly_mask, y2);
  y = _mm_andnot_ps(poly_mask, y);
  y = _mm_or_ps(y, y2);
  y = _mm_min_ps(y, hkMath_hkSse_floatOne);
  y = _mm_xor_ps(y, sign_bit);
  return y;
}

static __forceinline __m128 quadSin(const __m128 &inX) {
  __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
  __m128 sign_bit = _mm_and_ps(hkMath_hkSse_signMask, inX);
  __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);
  __m128i one = *(__m128i *)&hkMath_hkSse_intOne;
  __m128i two = _mm_add_epi32(one, one);
  __m128i four = _mm_add_epi32(two, two);
  __m128i emm2 = _mm_cvttps_epi32(y);
  emm2 = _mm_add_epi32(emm2, one);
  emm2 = _mm_andnot_si128(one, emm2);
  y = _mm_cvtepi32_ps(emm2);
  __m128i emm0 = _mm_and_si128(emm2, four);
  emm0 = _mm_slli_epi32(emm0, 29);
  __m128 swap_sign_bit = _mm_castsi128_ps(emm0);
  sign_bit = _mm_xor_ps(sign_bit, swap_sign_bit);
  __m128 xmm1 = hkMath_hkSse_DP1;
  __m128 xmm2 = hkMath_hkSse_DP2;
  __m128 xmm3 = hkMath_hkSse_DP3;
  xmm1 = _mm_mul_ps(y, xmm1);
  xmm2 = _mm_mul_ps(y, xmm2);
  xmm3 = _mm_mul_ps(y, xmm3);
  x = _mm_add_ps(x, xmm1);
  x = _mm_add_ps(x, xmm2);
  x = _mm_add_ps(x, xmm3);
  y = hkMath_hkSse_cosCoeff0;
  __m128 z = _mm_mul_ps(x, x);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
  y = _mm_mul_ps(y, z);
  y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
  y = _mm_mul_ps(y, z);
  y = _mm_mul_ps(y, z);
  __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
  y = _mm_sub_ps(y, tmp);
  y = _mm_add_ps(y, hkMath_hkSse_floatOne);
  __m128 y2 = hkMath_hkSse_sinCoeff0;
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
  y2 = _mm_mul_ps(y2, z);
  y2 = _mm_mul_ps(y2, x);
  y2 = _mm_add_ps(y2, x);
  emm2 = _mm_and_si128(emm2, two);
  emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
  __m128 poly_mask = _mm_castsi128_ps(emm2);
  y2 = _mm_and_ps(poly_mask, y2);
  y = _mm_andnot_ps(poly_mask, y);
  y = _mm_or_ps(y, y2);
  y = _mm_min_ps(y, hkMath_hkSse_floatOne);
  y = _mm_xor_ps(y, sign_bit);
  return y;
}

static __forceinline float hkCos(const float r) {
  __m128 rr = _mm_load_ss(&r);
  return _mm_cvtss_f32(quadCos(rr));
}
static __forceinline float hkSin(const float r) {
  __m128 rr = _mm_load_ss(&r);
  return _mm_cvtss_f32(quadSin(rr));
}

struct FlagsT { unsigned short v; FlagsT() : v(0) {} };
struct SysPtr { void *p; SysPtr() : p(0) {} };
struct BodyId { unsigned v; BodyId() : v(0xFFFFFFFF) {} };
class NiCollisionObject {
public:
  virtual void DestroyNiCollisionObject();
  char base[0x10];

protected:
  NiCollisionObject();
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
  bhkNPCollisionObjectBase()  {}
  virtual void LockMotionImpl();
  FlagsT flags;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
  bhkNPCollisionObject()  {}
  virtual void CreateInstance();
  SysPtr system;
  BodyId systemBodyIdx;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
  bhkNPCollisionObjectUnlinked() {}
  virtual void UnlinkedPlaceholder();
};

struct BSTEventSourceArray {
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
  BSTEventSourceArray() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
};

struct BSTEventSourceLock {
  volatile BSSpinLock state;
  BSTEventSourceLock() {
    state.owningThread = 0;
    state.lockCount = 0;
  }
};
template <class T> struct BSTEventSource {
  BSTEventSourceLock lock;
  BSTEventSourceArray sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  BSTEventSource() : notifying(false) {}
};
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;

class hknpCharacterStateManager;
class hknpCharacterState {
public:
  enum hknpCharacterStateType { kStateOnGround };
};
class hknpCharacterContext {
public:
  hknpCharacterContext(const hknpCharacterStateManager *,
                       hknpCharacterState::hknpCharacterStateType);
  char data[0x60];
};
class BSBound {
public:
  BSBound();
  char data[0x30];
};

struct MemoryContext {
  volatile unsigned category;
};
extern __declspec(thread) MemoryContext etMemContextS;

struct hkStepInfo {
  float startTime, endTime, deltaTime, invDeltaTime;
};

struct hknpCharacterSurfaceInfo {
  bool isSurfaceDynamic;
  unsigned char supportedState;
  float surfaceDistanceExcess;
  hkVector4f surfaceNormal;
  hkVector4f surfaceVelocity;
  hknpCharacterSurfaceInfo(const hkVector4f &up)
      : isSurfaceDynamic(false), supportedState(2), surfaceDistanceExcess(0),
        surfaceNormal(up) {
    surfaceVelocity.v = _mm_setzero_ps();
  }
};

extern char BSTScatterTableKernel_deadbeef_uint_float, BSTScatterTableKernel_deadbeef_DamageImpactData;
template <char *Sentinel> struct HashMapStub {
  unsigned long long pad;
  unsigned capacity, freeCount, goodCount, pad2;
  void *sentinel;
  void *pad3;
  void *entries;
  HashMapStub() : freeCount(0), goodCount(0), pad2(0), sentinel(Sentinel), entries(0) {}
};

class bhkCharacterControllerCinfo {
public:
  char pad0[0x28];
  hknpCharacterState::hknpCharacterStateType state;
  char pad1[0x8];
  const hknpCharacterStateManager *stateManager;
  float stepHeight;
  char pad2[0xc];
  float center, height, radius;
  char pad3[4];
  float actorHeight;
  char pad4[0xc];
  hkVector4f rotCenter;
};

class bhkNPCollisionObject;
struct ShapePair {
  void *a, *b;
  ShapePair() : a(0), b(0) {}
};
class bhkICharOrientationController;
class hknpShape;
struct DamageImpactData;

class bhkCharacterController : public bhkNPCollisionObjectUnlinked,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
  bhkCharacterController(const bhkCharacterControllerCinfo &arInfo);
  virtual void GetKeepDistanceImpl();
  hkVector4f ForwardVec;
  hkStepInfo StepInfo;
  hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter,
      PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
  BSBound CollisionBound, BumperCollisionBound;
  NiPoint3 CachedLinearVelocity, RemainderDeltaWS;
  bhkICharOrientationController *pOrientationCtrl;
  hknpCharacterSurfaceInfo SurfaceInfo;
  hknpCharacterContext Context;
  unsigned iFlags;
  int eWantState;
  float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics,
      fCenter, fWaterHeight, fJumpHeight, fFallStartHeight, fFallTime, fGravity,
      fPitchAngle, fRollAngle, fPitchMult, fScale, fSwimFloatHeight,
      fActorHeight, fSpeedPct;
  unsigned iPushCount;
  int eShapeType, eSizedShapeType;
  ShapePair spShapes;
  float fRadius, fHeight, fDestRadius, fLODDistance;
  int eSize;
  unsigned iPriority;
  int iSupportCount;
  bhkNPCollisionObject *spSupportBody;
  float fBumpedForce;
  bhkNPCollisionObject *spBumpedBody, *spBumpedCharCollisionObject;
  HashMapStub<&BSTScatterTableKernel_deadbeef_uint_float> BumpedBodyIdExpirationM;
  void *pUserData;
  HashMapStub<&BSTScatterTableKernel_deadbeef_DamageImpactData> DamageImpacts;
  float fMaxSlope;
  unsigned eSupportMaterial;
  int eSupportLayer;
  float fStepHeight, StepHeightMod, StepHeightModTimer;
  const float fCastDepthC;
  unsigned iNumCollisions, uiStickyCollisionGroup;
  bool bAllSurfacesStopped, bStickyCollisions, bFakeSupport, bCalculatePitch,
      bUseBumper, bHasBumper, bInAirPreMove;
};

// src: PC_PDB_2019 0x141d97ca0
bhkCharacterController::bhkCharacterController(const bhkCharacterControllerCinfo &arInfo)
    : ForwardVec(1.0f, 0.0f, 0.0f, 0.0f), OutVelocity(g_vectorfConstants_2_m128_f32_0),
      InitialVelocity(g_vectorfConstants_2_m128_f32_0), VelocityMod(g_vectorfConstants_2_m128_f32_0),
      Direction(g_vectorfConstants_2_m128_f32_0), RotCenter(arInfo.rotCenter),
      PushDelta(g_vectorfConstants_2_m128_f32_0), FakeSupportStart(g_vectorfConstants_2_m128_f32_0),
      hkUp(0.0f, 0.0f, 1.0f, 0.0f), hkSupportNorm(g_vectorfConstants_2_m128_f32_0),
      CachedLinearVelocity(NiPoint3_ZERO), RemainderDeltaWS(NiPoint3_ZERO),
      pOrientationCtrl(0), SurfaceInfo(hkVector4f(0.0f, 0.0f, 1.0f, 0.0f)), Context(arInfo.stateManager, arInfo.state),
      iFlags(0), eWantState(0), fVelocityTime(0), fRotMod(0), fRotModTime(0),
      fCalculatePitchTimer(0), fAcrobatics(0), fCenter(arInfo.center),
      fWaterHeight(-FLT_MAX), fJumpHeight(0), fFallStartHeight(0),
      fFallTime(0), fGravity(1.0f), fPitchAngle(0), fRollAngle(0),
      fPitchMult(1.0f), fScale(1.0f), fSwimFloatHeight(0),
      fActorHeight(arInfo.actorHeight), fSpeedPct(0), iPushCount(0),
      eShapeType(2), eSizedShapeType(2), fRadius(arInfo.radius),
      fHeight(arInfo.height), fDestRadius(arInfo.radius), fLODDistance(-1.0f),
      eSize(0), iPriority(0), iSupportCount(0), spSupportBody(0),
      fBumpedForce(0), spBumpedBody(0), spBumpedCharCollisionObject(0),
      pUserData(0), fMaxSlope(hkCos(DEG_TO_RAD_bhkCharacterController * bhkCharacterController_fMaxSlopeDefaultS)),
      eSupportMaterial(0), eSupportLayer(0),
      fStepHeight(arInfo.stepHeight), StepHeightMod(0), StepHeightModTimer(0),
      fCastDepthC(fStepHeight / hkSin(fMaxSlope) * fMaxSlope), iNumCollisions(0), uiStickyCollisionGroup(0),
      bAllSurfacesStopped(false), bStickyCollisions(false), bFakeSupport(false),
      bCalculatePitch(true), bUseBumper(false), bHasBumper(false),
      bInAirPreMove(false) {
  StepInfo.deltaTime = 0;
  unsigned previous = etMemContextS.category;
  etMemContextS.category = previous;
}
}   // namespace ns_bhkCharacterController_ctor

// @f4 0x141d984f0  bshavok/bhkCharacterController.cpp:3141
namespace ns_bhkCharacterController_InitSDM {
extern int S3_bhkCharacterController;
extern unsigned char hknpBSMoveLimitModifier_vftable[];
extern unsigned char bhkCharacterController_uiBumperMaterialIDS[];
extern unsigned char BumperMaterialName[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager[];
extern void* BSTSingletonSDMBase_pinstanceS_hknpBSMoveLimitModifier;
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
extern void* BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer;
void* BSCRC32_GenerateCRC_char_ForceCaseMode(void*, void*, int, int);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_QString(void*);
void* bhkCharacterControllerShapeManager_ctor(void*);
void* atexit_atonexit(void (*)());
void atexit_bhkCharacterController_InitSDM_BumperMaterialName();

void bhkCharacterController_InitSDM()
{
    if ((S3_bhkCharacterController & 1) == 0)
    {
        S3_bhkCharacterController = S3_bhkCharacterController | 1;
        BSFixedString_ctor_char(BumperMaterialName, "CharacterBumper");
        atexit_atonexit(atexit_bhkCharacterController_InitSDM_BumperMaterialName);
    }
    void* result3 = BSFixedString_QString(BumperMaterialName);
    BSCRC32_GenerateCRC_char_ForceCaseMode(bhkCharacterController_uiBumperMaterialIDS, result3, 0 + 1, 0);
    if (BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager == 0)
    {
        void* result5 = bhkCharacterControllerShapeManager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager);
        BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = result5;
    }
    if (BSTSingletonSDMBase_pinstanceS_hknpBSMoveLimitModifier == 0)
    {
        BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer = hknpBSMoveLimitModifier_vftable;
        BSTSingletonSDMBase_pinstanceS_hknpBSMoveLimitModifier = &BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer;
    }
}
}   // namespace ns_bhkCharacterController_InitSDM

// @f4 0x141d985a0  bshavok/bhkCharacterController.cpp:3152
namespace ns_bhkCharacterController_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
void bhkCharacterControllerShapeManager_dtor(void*);

void bhkCharacterController_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager != 0)
    {
        bhkCharacterControllerShapeManager_dtor(BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager);
        BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = 0;
    }
}
}   // namespace ns_bhkCharacterController_KillSDM

// @f4 0x141d985d0  bshavok/bhkCharacterController.cpp:3373
namespace ns_bhkCharacterController_SetPosition_hkVector4f {
struct bhkCharacterController;

struct bhkCharacterController
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    void SetPosition();
};


void bhkCharacterController::SetPosition()
{
    vf52();
}
}   // namespace ns_bhkCharacterController_SetPosition_hkVector4f

// @f4 0x141d985e0  bshavok/bhkCharacterController.cpp:3364
namespace ns_bhkCharacterController_SetPosition_NiPoint3 {
extern float fBS2HkScaleSC_bhkCharacterController;

struct hkVector4 {
    __forceinline hkVector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    float x;
    float y;
    float z;
    float w;
};

class bhkCharacterController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void SetLinearVelocity(const hkVector4& velocity, bool activate, bool wake);

    void bhkCharacterController_SetPosition_NiPoint3(const NiPoint3& velocity);
};

// Sets the character velocity, converting to Havok units.
void bhkCharacterController::bhkCharacterController_SetPosition_NiPoint3(const NiPoint3& arPos) {
    float scale = fBS2HkScaleSC_bhkCharacterController;
#ifdef __clang__
    // The virtual implementation reads all four floats with an aligned ADDPS.
    alignas(16)
#endif
    hkVector4 hkp(scale * arPos.x, scale * arPos.y, scale * arPos.z, 0.0f);
    bool activate = true;
    SetLinearVelocity(hkp, activate, activate);
}
}   // namespace ns_bhkCharacterController_SetPosition_NiPoint3

// @f4 0x141d98640  bshavok/bhkCharacterController.cpp:3356
namespace ns_bhkCharacterController_SetPosition_NiPoint3A {
extern __m128 vBS2HkScaleSC_bhkCharacterController;   // vBS2HkScaleSC
extern __m128 DirectX_g_XMMask3;

class NiPoint3A : public NiPoint3
{
public:
    float w;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class bhkCharacterController
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl(const hkVector4f& arPos, bool abFlag1, bool abFlag2);   // slot 52, +0x1a0 (real name unknown)
    void SetPosition(const NiPoint3A& arPos);
};

// src: PC_PDB_2019 0x141d98640
void bhkCharacterController::SetPosition(const NiPoint3A& arPos)
{
    hkVector4f hkp;
    hkp.m_quad = _mm_and_ps(_mm_mul_ps(*(const __m128*)&arPos, vBS2HkScaleSC_bhkCharacterController), DirectX_g_XMMask3);
    SetPositionImpl(hkp, true, true);
}
}   // namespace ns_bhkCharacterController_SetPosition_NiPoint3A

// @f4 0x141d98680  bshavok/bhkCharacterController.cpp:3379
namespace ns_bhkCharacterController_SetTransform {
struct bhkCharacterController;

struct bhkCharacterController
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    void SetTransform();
};


void bhkCharacterController::SetTransform()
{
    vf56();
}
}   // namespace ns_bhkCharacterController_SetTransform

// @f4 0x141d98690  bshavok/bhkCharacterController.cpp:3384
namespace ns_bhkCharacterController_ClearPreviousStepCachedData {
struct bhkCharacterController;
struct bhkNPCollisionObject;
struct NiRefObject;
struct Object4;

struct bhkCharacterController
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    uint8_t pad8[0x388];
    Object4* spSupportBody; // +0x390
    uint8_t pad398[0x8];
    bhkNPCollisionObject* spBumpedBody; // +0x3a0
    NiRefObject* spBumpedCharCollisionObject; // +0x3a8
    void ClearPreviousStepCachedData();
};

struct bhkNPCollisionObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void bhkCharacterController::ClearPreviousStepCachedData()
{
    if (spBumpedBody != 0)
    {
        bhkNPCollisionObject* value = spBumpedBody;
        spBumpedBody = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (spBumpedCharCollisionObject != 0)
    {
        NiRefObject* value2 = spBumpedCharCollisionObject;
        spBumpedCharCollisionObject = 0;
        if (_InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
        {
            value2->vf1();
        }
    }
    if (spSupportBody != 0)
    {
        Object4* value3 = spSupportBody;
        spSupportBody = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    vf54();
}
}   // namespace ns_bhkCharacterController_ClearPreviousStepCachedData

// @f4 0x141d98ca0  bshavok/bhkCharacterController.cpp:1368
namespace ns_bhkCharacterController_SetWorld {
// src: PC_PDB_2019 0x141d98ca0
// bhkCharacterController::SetWorld (BSHavok/bhkCharacterController.cpp): moves the controller to another world (or out
// of the world). Leaving a world drops it from that world's per-update character list and clears its body's
// properties there; it is registered again in the new world if it was registered before, and a controller taken out
// of every world loses its cached velocity.

class bhkWorld;
class bhkCharacterController;

// src: PC_PDB_2019 (NiPoint3, with its member-wise assignment)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& aPt)
    {
        x = aPt.x;
        y = aPt.y;
        z = aPt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    hknpBodyId() {}
    explicit hknpBodyId(unsigned int auiSerialAndIndex) : m_serialAndIndex(auiSerialAndIndex) {}

    unsigned int m_serialAndIndex;
};

// src: PC_PDB_2019 (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: PC_PDB_2019 (hknpBodyManager)
class hknpBodyManager
{
public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld
{
public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        m_bodyManager.clearAllPropertiesFromBody(bodyId);
        m_threadSafetyCheck.releaseWriteAccess();
    }

    char m_baseData00[0x10];
    hknpBodyManager m_bodyManager;                 // 10
    char m_data11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;     // 690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arController);
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arController);

    void* pVtable;                  // 00
    char cNiObjectData08[0x58];
    hknpBSWorld* spWorldNP;         // 60 hkRefPtr<hknpBSWorld>
};

// src: PC_PDB_2019 (bhkICharOrientationController, reduced: virtual slot 12 takes the new world)
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void SetWorld(bhkWorld* apWorld);
};

// src: PC_PDB_2019 (bhkCharacterController, reduced)
class bhkCharacterController
{
public:
    enum
    {
        kCharacterControllerReference = 1001
    };

    virtual ~bhkCharacterController();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void SetWorldImpl(bhkWorld* apWorld) = 0;    // 63
    virtual bhkWorld* GetWorldImpl() const = 0;          // 64
    virtual hknpBodyId GetBodyIdImpl() const = 0;        // 65

    void SetWorld(bhkWorld* apWorld);
    void SetBSReference(unsigned int auiType, void* apReference);

    char cBaseData08[0x248];
    NiPoint3 CachedLinearVelocity;                       // 250
    NiPoint3 RemainderDeltaWS;                           // 25c
    bhkICharOrientationController* pOrientationCtrl;     // 268
};

void bhkCharacterController::SetWorld(bhkWorld* apWorld)
{
    bool bWasRegistered = false;
    bhkWorld* pOldWorld = GetWorldImpl();
    if (pOldWorld && pOldWorld != apWorld)
    {
        bWasRegistered = pOldWorld->UnregisterCharacterForNextUpdate(*this);
        hknpBSWorld* pWorldNP = pOldWorld->spWorldNP;
        if (pWorldNP)
        {
            hknpBodyId bodyId = GetBodyIdImpl();
            pWorldNP->clearAllPropertiesFromBody(bodyId);
        }
    }
    pOrientationCtrl->SetWorld(apWorld);
    SetWorldImpl(apWorld);
    if (bWasRegistered && GetWorldImpl())
    {
        GetWorldImpl()->RegisterCharacterForNextUpdate(*this);
    }
    else if (!apWorld)
    {
        CachedLinearVelocity = NiPoint3_ZERO;
    }
    SetBSReference(kCharacterControllerReference, this);
}
}   // namespace ns_bhkCharacterController_SetWorld

// @f4 0x141d98de0  bshavok/bhkCharacterController.cpp:1654
namespace ns_bhkCharacterController_Jump {
struct bhkCharacterController;

struct bhkCharacterController
{
	char pad00[0x304];
	unsigned int eWantState;
	char pad308[0x1c];
	float fJumpHeight;
    void Jump(float afArg1);
};

extern float fBS2HkScaleSC_bhkCharacterController;

void bhkCharacterController::Jump(float afHeight)
{
	float v0 = fBS2HkScaleSC_bhkCharacterController;
	eWantState = 1;
	fJumpHeight = v0 * afHeight;
}
}   // namespace ns_bhkCharacterController_Jump

// @f4 0x141d98e10  bshavok/bhkCharacterController.cpp:2509
namespace ns_bhkCharacterController_SetCollisionGroup {
// bhkCharacterController::SetCollisionGroup: moves the controller into another collision group. The group goes into the
// upper 16 bits of the body's collision filter info (the collision layer in the lower 16 bits stays) and into the
// filter info of every material of the shape's material properties (the property the combined shapes carry).

class NiRTTI;
class NiStream;
struct NiCloningProcess;
class NiAVObject;
struct NiUpdateData;
class bhkWorld;
class hknpShape;

// The collision filter info of a Havok body (Havok's hkCollisionFilterInfo): the collision layer in the lower 16 bits,
// free filter bits in the upper 16 bits. Returned through the hidden pointer (it has a destructor), passed by value in
// a register.
class CFilter
{
public:
    CFilter() : m_data(0) {}
    ~CFilter() {}

    hkUint32 m_data;
};

// The Gamebryo and Havok wrapper classes the shared headers do not carry yet. Virtuals are listed in vftable order with
// their slot offset; a slot without a name in the symbol map is unkXXX, and only this unit's target is defined.
class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();                                             // 00
    virtual void SetSceneGraphObject(NiAVObject* sceneGraphObject);           // 140
    virtual void UpdateWorldData(NiUpdateData& updateData) = 0;               // 148
    virtual void Initialize();                                                    // 150
    virtual void Convert();                                                    // 158
};

class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    virtual void LockMotionImpl() = 0;                                                // 160
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual void LockMotionImpl();                                                    // 160
    virtual void CreateInstance(bhkWorld& world);                             // 168
    virtual void AddToWorld(bhkWorld& world);                                 // 170
    virtual void RemoveFromWorld();                                           // 178
    virtual bool SetCollisionFilterInfo(CFilter filterInfo);                  // 180

    CFilter GetCollisionFilterInfo() const;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* sceneGraphObject);           // 140
};

// The character controllers' common base (its private virtuals, slots 49 up, are implemented by the leaf controllers
// and are not needed here).
class bhkCharacterController : public bhkNPCollisionObjectUnlinked
{
public:
    hknpShape* GetShape() const;

    void SetCollisionGroup(unsigned int aiGroup);
};

// Havok's container of keyed properties.
class hkRefCountedProperties : public hkReferencedObject
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

// The next-physics shape (virtuals omitted: none is called here).
class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;                       // 10
    hkUint8 m_numShapeKeyBits;              // 12
    hkUint8 m_dispatchType;                 // 13
    float m_convexRadius;                            // 14
    hkUint64 m_userData;                    // 18
    hkRefCountedProperties* m_properties;   // 20
};

// One entry of a shape's material properties: the collision filter info and the material of one sub-shape.
class hknpBSMaterial : public hkReferencedObject
{
public:
    hkUint32 uiFilterInfo;                  // 10
    hkUint32 uiMaterialCRC;                 // 14
};

class hknpBSMaterialProperties : public hkReferencedObject
{
public:
    hkArray<hknpBSMaterial> m_materials;    // 10
};

// The three 64-bit words of a material behind its vtable pointer: the reference-counted header of hkReferencedObject
// without the vtable, then the two material words.
struct hknpBSMaterialBody
{
    hkInt32 m_refCount;                      // 00
    hkInt32 m_memSize;                       // 04
    hkUint32 uiFilterInfo;                   // 08
    hkUint32 uiMaterialCRC;                  // 0c
};

// src: PC_PDB_2019 0x141d98e10
void bhkCharacterController::SetCollisionGroup(unsigned int aiGroup)
{
    CFilter info = GetCollisionFilterInfo();
    const hkUint32 ifilter = aiGroup << 16;
    info.m_data = (info.m_data & 0xffff) | ifilter;
    SetCollisionFilterInfo(info);

    hknpShape* shape = GetShape();
    hknpBSMaterialProperties* materials = shape && shape->m_properties ?
        static_cast<hknpBSMaterialProperties*>(shape->m_properties->accessProperty(0xf601)) : 0;
    int i = 0;
    if (materials)
    {
        for (; i < materials->m_materials.getSize(); ++i)
        {
            // Q14: the material is addressed through its words (the reference-count word of material i, the filter info
            // 8 bytes behind it), which keeps the data pointer as the base and the byte offset as the index of the store.
            hknpBSMaterialBody& body = *reinterpret_cast<hknpBSMaterialBody*>(
                &reinterpret_cast<hkUint64*>(materials->m_materials.begin())[i * 3 + 1]);
            body.uiFilterInfo = (body.uiFilterInfo & 0xffff) | ifilter;
        }
    }
}
}   // namespace ns_bhkCharacterController_SetCollisionGroup

// @f4 0x141d98eb0  bshavok/bhkCharacterController.cpp:3283
namespace ns_bhkCharacterController_SetOrientationController {
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();   // 0x00
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual bool IsOwned();            // 0x50
};

struct bhkCharacterController
{
    char pad000[0x268];
    bhkICharOrientationController* controller;  // 0x268

    void bhkCharacterController_SetOrientationController(bhkICharOrientationController* replacement);
};

// Replaces the controller, deleting the old one when it is owned and not the replacement.
void bhkCharacterController::bhkCharacterController_SetOrientationController(bhkICharOrientationController* arNewController)
{
    if (controller && controller->IsOwned() && controller != arNewController)
        delete controller;
    controller = arNewController;
}
}   // namespace ns_bhkCharacterController_SetOrientationController

// @f4 0x141d98f20  bshavok/bhkCharacterController.cpp:3453
namespace ns_bhkCharacterController_ReleaseCachedCollisionObjects {
class bhkCharacterController;

class bhkCharacterController
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
public:
    void ReleaseCachedCollisionObjects();
};

void bhkCharacterController_ClearPreviousStepCachedData();

void bhkCharacterController::ReleaseCachedCollisionObjects()
{
	bhkCharacterController_ClearPreviousStepCachedData();
	V76();
}
}   // namespace ns_bhkCharacterController_ReleaseCachedCollisionObjects

// @f4 0x141d98f60  bshavok/bhkCharacterController.cpp:3305
namespace ns_bhkCharacterController_SetTrueState {
struct Pair {
    uint32_t a;
    uint32_t b;
};

struct hknpCharacterContext {
    uint32_t hknpCharacterContext_getState();
};

struct BSSpinLock {
    void BSTEventSource_bhkCharacterStateChangeEvent_Notify(Pair* p);
};

struct bhkCharacterController {
    char pad0[0xe0];
    BSSpinLock list;
    char pad1[0x2a0 - 0xe0 - sizeof(BSSpinLock)];
    hknpCharacterContext sub;
    char pad2[0x2c0 - 0x2a0 - sizeof(hknpCharacterContext)];
    uint32_t Context_m_currentState;
    char pad3[0x304 - 0x2c4];
    volatile uint32_t state;

    void bhkCharacterController_SetTrueState(uint32_t newState);
};

void bhkCharacterController::bhkCharacterController_SetTrueState(uint32_t aeType)
{
    uint32_t old = state;
    state = aeType;
    if (aeType != hknpCharacterState::HK_CHARACTER_MAX_STATE_ID) {
        Pair p;
        uint32_t r = sub.hknpCharacterContext_getState();
        uint32_t s = state;
        Context_m_currentState = s;
        p.b = s;
        p.a = r;
        list.BSTEventSource_bhkCharacterStateChangeEvent_Notify(&p);
        state = 0xb;
    }
    state = old;
}
}   // namespace ns_bhkCharacterController_SetTrueState

// @f4 0x141d98ff0  bshavok/bhkCharacterController.cpp:3091
namespace ns_bhkCharacterController_SetSize {
struct bhkCharacterController;
class bhkICharOrientationController;

struct bhkCharacterController
{
	char pad00[0x268];
	bhkICharOrientationController* pOrientationCtrl;
    void SetSize(float afArg1);
};

class bhkICharOrientationController
{

public:
	virtual void V0();
	virtual void V1(bhkCharacterController*, float);
};

void bhkCharacterController::SetSize(float afNewSize)
{
	pOrientationCtrl->V1(this, afNewSize);
}
}   // namespace ns_bhkCharacterController_SetSize

// @f4 0x141d99010  bshavok/bhkCharacterController.cpp:1546
namespace ns_bhkCharacterController_GetRadius {
class hknpShape
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int32_t GetKind();

    uint8_t unk08[0xc];
    float m_convexRadius;
};

struct bhkCharacterController
{
    uint8_t unk00[0x360];
    hknpShape* target;
    uint8_t unk368[8];
    float fRadius;

    float bhkCharacterController_GetRadius();
};

float bhkCharacterController::bhkCharacterController_GetRadius()
{
    float result = fRadius;
    if (target && target->GetKind() == 3)
    {
        result = target->m_convexRadius;
    }
    return result;
}
}   // namespace ns_bhkCharacterController_GetRadius

// @f4 0x141d99080  bshavok/bhkCharacterController.cpp:1497
namespace ns_bhkCharacterController_SetShapeType {
// Fallout 4 x64: bhkCharacterController_SetShapeType = bhkCharacterController::SetShapeType (94 bytes)
// src: PDB 1.10.155 bhkCharacterController::SetShapeType

// hkVector4f: 4-component vector from hkmath.  src: PDB 1.10.155
struct hkVector4f {
    float x, y, z, w;
};

// SHAPE_TYPES enum of the character controller.  src: PDB 1.10.155
typedef int SHAPE_TYPES;

// hknpShape: physics shape object.  src: PDB 1.10.155
struct hknpShape;

// hkRefPtr<hknpShape>: reference-counted shape pointer.  src: PDB 1.10.155
struct hkRefPtr {
    hknpShape* m_pntr;
};

// The virtual interface of the character controller: only the slots the
// function reaches are named; the rest pad the table.  src: PDB 1.10.155
struct bhkCharacterController_vtbl {
    virtual void Reserved00() {}  // 0x000
    virtual void Reserved01() {}
    virtual void Reserved02() {}
    virtual void Reserved03() {}
    virtual void Reserved04() {}
    virtual void Reserved05() {}
    virtual void Reserved06() {}
    virtual void Reserved07() {}
    virtual void Reserved08() {}
    virtual void Reserved09() {}
    virtual void Reserved10() {}
    virtual void Reserved11() {}
    virtual void Reserved12() {}
    virtual void Reserved13() {}
    virtual void Reserved14() {}
    virtual void Reserved15() {}
    virtual void Reserved16() {}
    virtual void Reserved17() {}
    virtual void Reserved18() {}
    virtual void Reserved19() {}
    virtual void Reserved20() {}
    virtual void Reserved21() {}
    virtual void Reserved22() {}
    virtual void Reserved23() {}
    virtual void Reserved24() {}
    virtual void Reserved25() {}
    virtual void Reserved26() {}
    virtual void Reserved27() {}
    virtual void Reserved28() {}
    virtual void Reserved29() {}
    virtual void Reserved30() {}
    virtual void Reserved31() {}
    virtual void Reserved32() {}
    virtual void Reserved33() {}
    virtual void Reserved34() {}
    virtual void Reserved35() {}
    virtual void Reserved36() {}
    virtual void Reserved37() {}
    virtual void Reserved38() {}
    virtual void Reserved39() {}
    virtual void Reserved40() {}
    virtual void Reserved41() {}
    virtual void Reserved42() {}
    virtual void Reserved43() {}
    virtual void Reserved44() {}
    virtual void Reserved45() {}
    virtual void Reserved46() {}
    virtual void Reserved47() {}
    virtual void Reserved48() {}
    virtual void Reserved49() {}
    virtual void Reserved50() {}
    virtual void GetPositionImpl(hkVector4f* apOut, bool abExtra) {}  // 0x198 (slot 51)
    virtual void Reserved52() {}
    virtual void Reserved53() {}
    virtual void Reserved54() {}
    virtual void Reserved55() {}
    virtual void Reserved56() {}
    virtual void Reserved57() {}
    virtual void Reserved58() {}
    virtual void Reserved59() {}
    virtual void Reserved60() {}
    virtual void Reserved61() {}
    virtual void Reserved62() {}
    virtual void Reserved63() {}
    virtual void Reserved64() {}
    virtual void Reserved65() {}
    virtual void Reserved66() {}
    virtual void SetShapeImpl(hknpShape* apShape, hkVector4f* apPos) {}  // 0x218 (slot 67)
};

// bhkCharacterController key members from PDB 1.10.155
struct bhkCharacterController : bhkCharacterController_vtbl {
    char pad_0x0[0x34c];                // padding from vtable end (8) to eShapeType (0x354)
    unsigned int eShapeType;            // 0x354
    unsigned int eSizedShapeType;       // 0x358
    hkRefPtr spShapes[2];               // 0x360
    // GetShape is a non-virtual member reached directly
    hknpShape* GetShape();
    void SetShapeType(SHAPE_TYPES aeType);
};

// bhkCharacterController::GetShape  (0x14082c130)
__int64 bhkCharacterController_GetShape(__int64);

// bhkCharacterController::SetShapeType  // src: PDB 1.10.155
void bhkCharacterController::SetShapeType(SHAPE_TYPES aeType)
{
    if (eShapeType != aeType && aeType < ST_INVALID && spShapes[aeType].m_pntr != nullptr) {
        eShapeType = aeType;

        hkVector4f hkpos;
        GetPositionImpl(&hkpos, false);

        hknpShape* shape = (hknpShape*)bhkCharacterController_GetShape((__int64)this);
        SetShapeImpl(shape, &hkpos);
    }
}
}   // namespace ns_bhkCharacterController_SetShapeType

// @f4 0x141d99390  bshavok/bhkCharacterController.cpp:2533
namespace ns_bhkCharacterController_SetNiObject {
struct bhkCharacterController;

struct bhkCharacterController
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    void SetNiObject();
};


void bhkCharacterController::SetNiObject()
{
    vf40();
}
}   // namespace ns_bhkCharacterController_SetNiObject

// @f4 0x141d993a0  bshavok/bhkCharacterController.cpp:3411
namespace ns_bhkCharacterController_IsRBController {
struct bhkCharacterController;

typedef void (*bhkCharacterController_IsRBController_Method208)(bhkCharacterController* self, uint32_t* out);
typedef void* (*bhkCharacterController_IsRBController_Method210)(bhkCharacterController* self);

struct bhkCharacterController_IsRBController_VTable {
    uint8_t unk000[0x208];
    bhkCharacterController_IsRBController_Method208 method208;
    bhkCharacterController_IsRBController_Method210 method210;
};

struct bhkCharacterController {
    bhkCharacterController_IsRBController_VTable* vtable;
};

extern "C" bool bhkCharacterController_IsRBController(bhkCharacterController* self)
{
    uint32_t value;
    self->vtable->method208(self, &value);
    if (value != 0x7FFFFFFF) {
        void* result = self->vtable->method210(self);
        if (*(reinterpret_cast<uint8_t*>(result) + 0x72) == 0x10) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_bhkCharacterController_IsRBController

// @f4 0x141d99710  bshavok/bhkCharacterController.cpp:3297
namespace ns_bhkCharacterController_GetBSReference {
struct Info
{
	char pad00[0x60];
	void* handle;               // 0x60
};

struct Result
{
	void* data;
};

void* bhkCharacterController_FindBSReference(uint32_t id, void* handle, Result* result) throw();

class bhkCharacterController
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual Info* GetInfo();
	virtual void GetResult(Result* result);

	void* bhkCharacterController_GetBSReference(uint32_t id);
};

void* bhkCharacterController::bhkCharacterController_GetBSReference(uint32_t aiKey)
{
	void* handle = GetInfo() ? GetInfo()->handle : 0;
	Result body;
	GetResult(&body);
	if (handle)
		return bhkCharacterController_FindBSReference(aiKey, handle, &body);
	return 0;
}
}   // namespace ns_bhkCharacterController_GetBSReference

// @f4 0x141d99810  bshavok/bhkCharacterController.cpp:2453
// src: REASONED sets the field to the observed constant.
void SetDwordAt37CToBF800000(uint32_t* fields) {
    fields[223] = 0xbf800000;
}

// @f4 0x141d9a530  bshavok/bhkCharacterController.cpp:1766
namespace ns_bhkCharacterController_MoveImmobile {
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

struct NiPoint3A {
    float x, y, z, alignment;
};
struct MoveData {
    NiPoint3A Angle, Displacement;
    float fTime, fCurrMoveSpeed;
    bool bVisible, bDeferMove, ForceAllowZTranslation;
};
enum MOVE_RESULTS { NoMovement };
class hknpCharacterState {
public:
    enum hknpCharacterStateType { InAir = 2 };
};
class hknpCharacterContext {
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

struct BSSpinLock { unsigned char storage[88]; };
struct BSBound { unsigned char storage[48]; };
struct hknpCharacterSurfaceInfo { unsigned char storage[48]; };
struct hkStepInfo { float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime; };
struct NiPoint3 { float x, y, z; };

class bhkICharOrientationController;
class bhkCharacterController {
public:
    virtual void Unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocity(const hkVector4f& velocity);
    MOVE_RESULTS Move(MoveData& arData);
    void ClearHurtfulHits();
    MOVE_RESULTS MoveImmobile(MoveData& arData, bool abAllowFalling);

    unsigned char collisionObjectState[40];
    BSSpinLock moveFinishEvents, nonSupportContactEvents, stateChangeEvents;
    hkVector4f ForwardVec;
    hkStepInfo StepInfo;
    hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter;
    hkVector4f PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
    BSBound CollisionBound, BumperCollisionBound;
    NiPoint3 CachedLinearVelocity, RemainderDeltaWS;
    bhkICharOrientationController* pOrientationCtrl;
    hknpCharacterSurfaceInfo SurfaceInfo;
    hknpCharacterContext Context;
};

// src: PC_PDB_2019 0x141d9a530
MOVE_RESULTS bhkCharacterController::MoveImmobile(MoveData& arData, bool abAllowFalling)
{
    MOVE_RESULTS result = NoMovement;
    if (abAllowFalling && Context.getState() == hknpCharacterState::InAir) {
        arData.Displacement.x = NiPoint3_ZERO;
        arData.Displacement.y = NiPoint3_ZERO_y;
        arData.Displacement.z = NiPoint3_ZERO_z;
        result = Move(arData);
    } else {
        SetLinearVelocity(g_vectorfConstants_2_m128_f32_0);
        ClearHurtfulHits();
    }
    return result;
}
}   // namespace ns_bhkCharacterController_MoveImmobile

// @f4 0x141d9a5e0  bshavok/bhkCharacterController.cpp:3444
namespace ns_bhkCharacterController_EnableStepHeightMod {
struct bhkCharacterController
{
    char pad[0x428];
    float StepHeightMod;    // 0x428
    float StepHeightModTimer;    // 0x42c
    void EnableStepHeightMod();
};

extern const float fStepHeightModifier_uValue_str;

void bhkCharacterController::EnableStepHeightMod()
{
    StepHeightMod = fStepHeightModifier_uValue_str;
    StepHeightModTimer = 4.0f;
}
}   // namespace ns_bhkCharacterController_EnableStepHeightMod

// @f4 0x141d9a610  bshavok/bhkCharacterController.cpp:3079
namespace ns_bhkCharacterController_Reset {
struct bhkICharOrientationController {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Reset();
};

// Clears bit 2 of the flags at +0x300 and the vector at +0x1E0, then resets the listener at +0x268.
void bhkCharacterController_Reset(char* object)
{
    *reinterpret_cast<uint32_t*>(object + 0x300) &= ~4u;
    *reinterpret_cast<__m128*>(object + 0x1E0) = _mm_setzero_ps();
    (*reinterpret_cast<bhkICharOrientationController**>(object + 0x268))->Reset();
}
}   // namespace ns_bhkCharacterController_Reset

// @f4 0x141d9a640  bshavok/bhkCharacterController.cpp:1664
namespace ns_bhkCharacterController_UpdateState {
extern "C" uint32_t hknpCharacterContext_getState(void* self);
extern "C" void BSTEventSource_bhkCharacterStateChangeEvent_Notify(void* self, void* arg);

struct bhkCharacterController {
    uint8_t unk00[0xe0];
    uint8_t field0e0[0x1e0];
    uint32_t Context_m_currentState;
    uint8_t unk2c4[0x40];
    uint32_t eWantState;
};

extern "C" void bhkCharacterController_UpdateState(bhkCharacterController* self)
{
    if (self->eWantState == hknpCharacterState::HK_CHARACTER_MAX_STATE_ID) {
        return;
    }
    uint32_t v = hknpCharacterContext_getState(&self->field0e0[0x1c0]);
    uint32_t edx = self->eWantState;
    self->Context_m_currentState = edx;
    struct {
        uint32_t a;
        uint32_t b;
    } arg;
    arg.a = v;
    arg.b = edx;
    BSTEventSource_bhkCharacterStateChangeEvent_Notify(&self->unk00[0xe0], &arg);
    self->eWantState = hknpCharacterState::HK_CHARACTER_MAX_STATE_ID;
}
}   // namespace ns_bhkCharacterController_UpdateState

// @f4 0x141d9a6a0  bshavok/bhkCharacterController.cpp:1683
namespace ns_bhkCharacterController_UpdateFalling {
// Partial layout of the character controller, enough for the fall timer.
struct bhkCharacterController
{
    uint8_t pad_000[0x158];
    float fDeltaTime; // hkStepInfo::m_deltaTime
    uint8_t pad_15C[0x32C - 0x15C];
    float fFallTime;

    void UpdateFalling(); // src: PDB 1.10.155
};

void bhkCharacterController::UpdateFalling() // src: PDB 1.10.155
{
    fFallTime = fDeltaTime + fFallTime;
}
}   // namespace ns_bhkCharacterController_UpdateFalling

// @f4 0x141d9a6c0  bshavok/bhkCharacterController.cpp:1693
struct bhkCharacterController {
    char unknown0[0x180];
    __m128 velocity;
    char unknown190[0x178];
    float fVelocityTime;
    void SetVelocityModifier(const __m128* input, float time);
};

extern float real_3f800000;
extern __m128 vBS2HkScaleSC_bhkCharacterController;
extern __m128 DirectX_g_XMMask3;

static inline __m128 SumOfSquares(__m128 v)
{
    __m128 sq = _mm_mul_ps(v, v);
    __m128 x = _mm_shuffle_ps(sq, sq, 0);
    __m128 y = _mm_shuffle_ps(sq, sq, 0x55);
    __m128 z = _mm_shuffle_ps(sq, sq, 0xaa);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Replaces the stored vector with the scaled, masked input when the input is longer and the time is positive.
void bhkCharacterController::SetVelocityModifier(const __m128* input, float time)
{
    if (time > 0.0f) {
        __m128 scale = _mm_set1_ps(real_3f800000 / time);
        __m128 v = _mm_and_ps(_mm_mul_ps(*input, vBS2HkScaleSC_bhkCharacterController), DirectX_g_XMMask3);
        v = _mm_mul_ps(v, scale);
        if (_mm_ucomigt_ss(SumOfSquares(v), SumOfSquares(velocity))) {
            fVelocityTime = time;
            velocity = v;
        }
    }
}

// @f4 0x141d9a750  bshavok/bhkCharacterController.cpp:1746
namespace ns_bhkCharacterController_ApplyVelocityMod {
struct bhkCharacterController
{
    uint8_t unk000[0x160];
    __m128 unk160;
    uint8_t unk170[0x10];
    __m128 unk180;
    uint8_t unk190[0x170];
    uint32_t iFlags;
    uint8_t unk304[0x4];
    float fVelocityTime;
};

extern "C" void bhkCharacterController_ApplyVelocityMod(bhkCharacterController* self)
{
    float value = self->fVelocityTime;
    __m128 zero = _mm_setzero_ps();
    if (value > 0.0f) {
        if ((self->iFlags & 0x1800) != 0) {
            return;
        }
        __m128 scale = _mm_set1_ps(value);
        __m128 result = _mm_add_ps(_mm_mul_ps(scale, self->unk180), self->unk160);
        self->unk160 = result;
        return;
    }
    self->unk180 = zero;
}
}   // namespace ns_bhkCharacterController_ApplyVelocityMod

// @f4 0x141d9a850  bshavok/bhkCharacterController.cpp:2459
namespace ns_bhkCharacterController_SetSupportBody {
// A reference-counted object that frees itself.  src: reasoned name
struct bhkNPCollisionObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x390.  src: reasoned name
struct bhkCharacterController {
    char unknown000[0x390];
    bhkNPCollisionObject* spSupportBody;

    void bhkCharacterController_SetSupportBody(bhkNPCollisionObject* other);
};

// Takes a reference to the new object and releases the old one.
void bhkCharacterController::bhkCharacterController_SetSupportBody(bhkNPCollisionObject* apSupportBody)
{
    bhkNPCollisionObject* old = spSupportBody;
    if (old != apSupportBody) {
        if (apSupportBody)
            _InterlockedIncrement(&apSupportBody->refCount);
        spSupportBody = apSupportBody;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_bhkCharacterController_SetSupportBody

// @f4 0x141d9a890  bshavok/bhkCharacterController.cpp:2465
namespace ns_bhkCharacterController_GetSupportBody {
class bhkNPCollisionObject;
struct bhkCharacterController {
    char m_pad_0x0[0x390];
    bhkNPCollisionObject* spSupportBody;
    bhkNPCollisionObject* GetSupportBody();
};

bhkNPCollisionObject* bhkCharacterController::GetSupportBody() { return spSupportBody; }
}   // namespace ns_bhkCharacterController_GetSupportBody

// @f4 0x141d9a8a0  bshavok/bhkCharacterController.cpp:2471
namespace ns_bhkCharacterController_SetBumpedBody {
// A reference-counted object that frees itself.  src: reasoned name
struct bhkNPCollisionObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x3a0.  src: reasoned name
struct bhkCharacterController {
    char unknown000[0x3a0];
    bhkNPCollisionObject* spBumpedBody;

    void bhkCharacterController_SetBumpedBody(bhkNPCollisionObject* other);
};

// Takes a reference to the new object and releases the old one.
void bhkCharacterController::bhkCharacterController_SetBumpedBody(bhkNPCollisionObject* apBumpedBody)
{
    bhkNPCollisionObject* old = spBumpedBody;
    if (old != apBumpedBody) {
        if (apBumpedBody)
            _InterlockedIncrement(&apBumpedBody->refCount);
        spBumpedBody = apBumpedBody;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_bhkCharacterController_SetBumpedBody

// @f4 0x141d9a8e0  bshavok/bhkCharacterController.cpp:2477
namespace ns_bhkCharacterController_GetBumpedBody {
class bhkNPCollisionObject;
struct bhkCharacterController {
    char m_pad_0x0[0x3a0];
    bhkNPCollisionObject* spBumpedBody;
    bhkNPCollisionObject* GetBumpedBody();
};

bhkNPCollisionObject* bhkCharacterController::GetBumpedBody() { return spBumpedBody; }
}   // namespace ns_bhkCharacterController_GetBumpedBody

// @f4 0x141d9a8f0  bshavok/bhkCharacterController.cpp:2483
namespace ns_bhkCharacterController_SetBumpedCharacterController {
// A reference-counted object that frees itself.  src: reasoned name
struct bhkNPCollisionObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x3a8.  src: reasoned name
struct bhkCharacterController {
    char unknown000[0x3a8];
    bhkNPCollisionObject* spBumpedCharCollisionObject;

    void bhkCharacterController_SetBumpedCharacterController(bhkNPCollisionObject* other);
};

// Takes a reference to the new object and releases the old one.
void bhkCharacterController::bhkCharacterController_SetBumpedCharacterController(bhkNPCollisionObject* apCollisionObj)
{
    bhkNPCollisionObject* old = spBumpedCharCollisionObject;
    if (old != apCollisionObj) {
        if (apCollisionObj)
            _InterlockedIncrement(&apCollisionObj->refCount);
        spBumpedCharCollisionObject = apCollisionObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_bhkCharacterController_SetBumpedCharacterController

// @f4 0x141d9a930  bshavok/bhkCharacterController.cpp:2488
namespace ns_bhkCharacterController_GetBumpedCharacterController {
class bhkNPCollisionObject;
struct bhkCharacterController {
    char m_pad_0x0[0x3a8];
    bhkNPCollisionObject* spBumpedCharCollisionObject;
    void* GetBumpedCharacterController();
};

void* bhkCharacterController::GetBumpedCharacterController() { return spBumpedCharCollisionObject; }
}   // namespace ns_bhkCharacterController_GetBumpedCharacterController

// @f4 0x141d9b5c0  bshavok/bhkCharacterController.cpp:2421
namespace ns_bhkCharacterController_ClearHurtfulHits {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t MemoryManager_Instance_uiinitFence;

extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    int refCount;   // 0x08
};

struct DamageImpactData
{
    char pad00[0x30];
    NiRefObject* spBody;    // 0x30
};

struct DamageImpactEntry
{
    void* key;                  // 0x00
    DamageImpactData* value;    // 0x08
    DamageImpactEntry* next;    // 0x10
};

struct DamageImpactMap
{
    char pad00[0xc];
    uint32_t capacity;          // 0x0c
    uint32_t freeCount;         // 0x10
    uint32_t freeIdx;           // 0x14
    char pad18[0x10];
    DamageImpactEntry* entries; // 0x28
};

class bhkCharacterController
{
public:
    void ClearHurtfulHits() throw();

    char pad00[0x3e8];
    DamageImpactMap DamageImpacts;
};

// src: PC_PDB_2019 0x141d9b5c0
void bhkCharacterController::ClearHurtfulHits() throw()
{
    ScopedMemoryContext scope(0x35);
    DamageImpactMap& map = DamageImpacts;
    if (map.entries)
    {
        uint32_t n = map.capacity;
        if (n)
        {
            DamageImpactEntry* e = map.entries;
            do
            {
                n--;
                if (e->next)
                {
                    DamageImpactData* d = e->value;
                    if (d)
                    {
                        NiRefObject* body = d->spBody;
                        if (body && AtomicDecrement((long*)&body->refCount) == 0)
                            body->DeleteThis();
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Instance_cbuffer.Deallocate(d, true);
                    }
                    e->next = 0;
                }
                e++;
            } while (n);
        }
    }
    else
        map.capacity = 0;
    map.freeCount = map.capacity;
    map.freeIdx = map.capacity;
}
}   // namespace ns_bhkCharacterController_ClearHurtfulHits

// @f4 0x141d9b6c0  bshavok/bhkCharacterController.cpp:3291
namespace ns_bhkCharacterController_SetNoSim {
struct bhkICharOrientationController {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Changed();
};

// Sets or clears flag 0x20000 of the object's flags (+0x300) and tells its listener (+0x268).
void bhkCharacterController_SetNoSim(char* object, bool abNoSim)
{
    if (abNoSim) {
        *reinterpret_cast<uint32_t*>(object + 0x300) |= 0x20000;
        (*reinterpret_cast<bhkICharOrientationController**>(object + 0x268))->Changed();
    } else {
        *reinterpret_cast<uint32_t*>(object + 0x300) &= ~0x20000u;
        (*reinterpret_cast<bhkICharOrientationController**>(object + 0x268))->Changed();
    }
}
}   // namespace ns_bhkCharacterController_SetNoSim

// @f4 0x141d9b700  bshavok/bhkCharacterController.cpp:1224
namespace ns_bhkCharacterController_FindBSReference {
// Havok 2014.1 types, as far as this function needs them.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hkBitFieldStorage
{
    hkArray<hkUint32> m_words;
    int m_numBits;
};

struct hkBitField
{
    hkBitFieldStorage m_storage;

    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }
};

class hknpBodyManager
{
public:
    // One property's values for all bodies, with a bit per body that has one.
    struct PropertyBuffer
    {
        int m_propertySize;
        int m_capacity;
        hkBitField m_occupancy;
        void** m_properties;
    };

    char pad[0x58];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap; // 0x58, by property key

    // The address of a body's value for a property, or null when the body has none.
    __forceinline void* const* getProperty(hknpBodyId id, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
            return 0;
        if ((unsigned int)buffer->m_occupancy.getSize() <= id.value() || !buffer->m_occupancy.get(id.value()))
            return 0;
        return &buffer->m_properties[id.value()];
    }
};

class hknpBSWorld
{
public:
    hknpBodyManager m_bodyManager; // 0x000
    char pad[0x690 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    const hknpBodyManager& getBodyManager() const { return m_bodyManager; }

    __forceinline void* const* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).acquireReadAccess();
        void* const* p = getBodyManager().getProperty(id, key);
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).releaseReadAccess();
        return p;
    }
};

class bhkCharacterController
{
public:
    static void* FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
};

// The game object stored on a physics body under a property key, or null.
// src: PC_PDB_2019 0x141d9b700
void* bhkCharacterController::FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId)
{
    const hknpBodyId id = arBodyId;
    if (id.isValid())
    {
        void* const* pProperty = apWorld->getBodyProperty(id, (unsigned short)aiKey);
        if (pProperty)
            return *pProperty;
    }
    return 0;
}
}   // namespace ns_bhkCharacterController_FindBSReference

// @f4 0x141d9b7c0  bshavok/bhkCharacterController.cpp:1244
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkCharacterController_IsHurtfulBody {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern float bhkCharacterController_fMinHurtfulMass; // Minimum mass for a dynamic body to hurt a character.

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };
    char transform[0x40];
    unsigned int flags;
    unsigned int collisionFilterInfo;
};

class hknpMotion {
public:
    char centerOfMassAndOrientation[0x20];
    hkHalf inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

class bhkCharacterController {
public:
    static bool IsHurtfulBody(const hknpBody& body, const hknpMotion& motion);
};

// src: PC_PDB_2019 0x141d9b7c0
bool bhkCharacterController::IsHurtfulBody(const hknpBody& arBody, const hknpMotion& arBodyMotion)
{
    enum { LayerMask = 0x7F, ProjectileLayer = 6 };
    return (arBody.flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) &&
           (((arBody.flags & hknpBody::IS_DYNAMIC) && !(arBody.flags & hknpBody::IS_KEYFRAMED) &&
             arBodyMotion.getMass() >= bhkCharacterController_fMinHurtfulMass) ||
            (arBody.collisionFilterInfo & LayerMask) == ProjectileLayer);
}
}   // namespace ns_bhkCharacterController_IsHurtfulBody
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d9b830  bshavok/bhkCharacterController.cpp:2958
namespace ns_bhkCharacterController_CheckLayerForGoodPos {
// Tells whether a kind (1 to 39) is enabled by a set of four switches; kinds outside that range are always enabled.

// Four on/off switches.
struct CheckGoodType {
    bool bCheckDangerous;
    bool bCheckActors;
    bool bCheckGround;
    bool bCheckEnvironment;
};

bool bhkCharacterController_CheckLayerForGoodPos(int aeLayer, const CheckGoodType* arCheckType)
{
    bool enabled = true;
    switch (aeLayer) {
    case L_CLUTTER:
    case L_WEAPON:
    case L_PROJECTILE:
    case L_SPELL:
    case L_PROPS:
    case L_WATER:
    case L_NONCOLLIDABLE:
    case L_PORTAL:
    case L_DEBRIS_SMALL:
    case L_DEBRIS_LARGE:
    case L_ACOUSTIC_SPACE:
    case L_SHELLCASING:
    case L_CLUTTER_LARGE:
    case L_AVOIDBOX:
    case L_COLLISIONBOX:
    case L_CAMERASPHERE:
    case L_DOORDETECTION:
    case L_CONEPROJECTILE:
    case L_CAMERA:
        enabled = false;
        break;
    case L_TRIGGER:
    case L_TRAP:
    case L_CLOUDTRAP:
    case L_ACTORZONE:
    case L_PROJECTILEZONE:
    case L_GASTRAP:
        enabled = arCheckType->bCheckDangerous;
        break;
    case L_BIPED:
    case L_CHARCONTROLLER:
    case L_DEADBIP:
    case L_BIPED_NO_CC:
        enabled = arCheckType->bCheckActors;
        break;
    case L_GROUND:
        enabled = arCheckType->bCheckGround;
        break;
    case L_STATIC:
    case L_ANIMSTATIC:
    case L_TRANSPARENT:
    case L_TREES:
    case L_TERRAIN:
    case L_TRANSPARENT_SMALL:
    case L_INVISIBLE_WALL:
    case L_TRANSPARENT_SMALL_ANIM:
    case L_STAIRHELPER:
        enabled = arCheckType->bCheckEnvironment;
        break;
    }
    return enabled;
}
}   // namespace ns_bhkCharacterController_CheckLayerForGoodPos

// @f4 0x141d9c690  bshavok/bhkCharacterController.cpp:3073
namespace ns_bhkCharacterController_GetCharController {
class hknpBSWorld;
void bhkCharacterController_FindBSReference(int, void*, void*);

void bhkCharacterController_GetCharController(void* apWorld, void* arBodyId)
{
    bhkCharacterController_FindBSReference(0x3e9, apWorld, arBodyId);
}
}   // namespace ns_bhkCharacterController_GetCharController

// @f4 0x141d9c6b0  bshavok/bhkCharacterController.cpp:3396
uint64_t BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Add(uint64_t, uint64_t);

void bhkCharacterController_HoldCollisionObjectResources(uint64_t self, uint64_t apDeferredReleaseColObjs)
{
    if (!(apDeferredReleaseColObjs == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(self + 0x390);
        if (!(value281 == 0)) {
            BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Add(apDeferredReleaseColObjs, self + 0x390);
        }
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(self + 0x3a0);
        if (!(value491 == 0)) {
            BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Add(apDeferredReleaseColObjs, self + 0x3a0);
        }
        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(self + 0x3a8);
        if (!(value701 == 0)) {
            BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Add(apDeferredReleaseColObjs, self + 0x3a8);
        }
    }
}

// @f4 0x141d9c720  bshavok/bhkCharacterController.cpp:1339
namespace ns_bhkCharacterController_Init {

// Character setup description filled in by the caller.  // src: PDB 1.10.155
class bhkWorld;
struct bhkCharacterControllerCinfo
{
    void** vftable;                 // 0x000
    NiAVObject* pObject;            // 0x008
    void* iColFilter;               // 0x010
    bhkWorld* pWorld;                   // 0x018
    float fAcrobatics;              // 0x020
    float fGravity;                 // 0x024
    int eStartState;                // 0x028
    char unk02c[0x04];
    NiAVObject* spNiShape;                // 0x030
    hknpCharacterStateManager* spManager;                // 0x038
    float fStepHeight;              // 0x040
    float fScale;                   // 0x044
    int eShapeType;                 // 0x048
    unsigned int iPriority;         // 0x04C
    float fCenter;                  // 0x050
    float fHeight;                  // 0x054
    float fRadius;                  // 0x058
    float fDestRadius;              // 0x05C
    float fActorHeight;             // 0x060
    unsigned int uiFlags;           // 0x064
    char unk068[0x08];
    char RotCenter[0x10];           // 0x070
    void* spShapes[2];              // 0x080
    char unk090[0x03];
    bool bHasBumper;                // 0x093
};

// The parts of the character controller this function touches.  // src: PDB 1.10.155
class bhkCharacterController
{
public:
    void** vftable;                                 // 0x000
    char unk008[0x268 - 0x008];
    bhkICharOrientationController* pOrientationCtrl;  // 0x268
    char unk270[0x300 - 0x270];
    unsigned int iFlags;                            // 0x300
    int eWantState;                                 // 0x304
    char unk308[0x318 - 0x308];
    float fAcrobatics;                              // 0x318
    char unk31c[0x330 - 0x31c];
    float fGravity;                                 // 0x330
    char unk334[0x384 - 0x334];
    unsigned int iPriority;                         // 0x384
    char unk388[0x441 - 0x388];
    bool bHasBumper;                                // 0x441

protected:
    void Init(bhkCharacterControllerCinfo const& arInfo);  // src: PC_PDB_2019 0x141d9c720
};

// Per-thread memory-context id, saved and restored around the setup.  // src: reasoned
extern __declspec(thread) int etMemContextS;

// Head of the engine memory context handed to the allocator, and its init fence.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Shared biped orientation controller used when the info asks for no new one.
extern bhkICharOrientationController* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;

void bhkCharacterController_InitShapes(bhkCharacterController*, bhkCharacterControllerCinfo const&);      // InitShapes
void MemoryManager_UpdateInitState(void*, unsigned int*);                                            // UpdateInitState
void* MemoryManager_Allocate(void*, unsigned int, unsigned int, bool);                        // Allocate
void* bhkQuadOrientationController_ctor(void*, bhkCharacterController*, NiAVObject*);                     // quad orientation controller ctor

typedef void (*InitPhysicsSystemImplFn)(bhkCharacterController*, bhkCharacterControllerCinfo const&);

// Saves the thread's memory-context id on construction.  // src: reasoned
struct ContextMarker
{
    int saved;

    ContextMarker()
        : saved(etMemContextS)
    {
        etMemContextS = 0x38;
    }
};

void bhkCharacterController::Init(bhkCharacterControllerCinfo const& arInfo)
{
    ContextMarker marker;

    if ( ((unsigned char)(arInfo.uiFlags >> 25) & 1) != 0 )
        iFlags |= 0x02000000;
    else
        iFlags &= ~0x02000000;

    if ( ((unsigned char)(arInfo.uiFlags >> 26) & 1) != 0 )
        iFlags |= 0x04000000;
    else
        iFlags &= ~0x04000000;

    if ( (arInfo.uiFlags & 1) != 0 )
        iFlags |= 1;
    else
        iFlags &= ~1;

    if ( ((unsigned char)(arInfo.uiFlags >> 19) & 1) != 0 )
        iFlags |= 0x00080000;
    else
        iFlags &= ~0x00080000;

    if ( ((unsigned char)(arInfo.uiFlags >> 30) & 1) != 0 )
        iFlags |= 0x40000000;
    else
        iFlags &= ~0x40000000;

    eWantState = arInfo.eStartState;
    fAcrobatics = arInfo.fAcrobatics;
    fGravity = arInfo.fGravity;
    iPriority = arInfo.iPriority;
    bHasBumper = arInfo.bHasBumper;

    bhkCharacterController_InitShapes(this, arInfo);
    ((InitPhysicsSystemImplFn)vftable[0x190 / 8])(this, arInfo);

    if ( (arInfo.uiFlags & 1) != 0 )
    {
        if ( MemoryManager_Instance_uiinitFence != 2 )
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        bhkICharOrientationController* ctrl =
            (bhkICharOrientationController*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xE0, 0x10, true);
        if ( ctrl )
            ctrl = (bhkICharOrientationController*)bhkQuadOrientationController_ctor(ctrl, this, arInfo.pObject);

        pOrientationCtrl = ctrl;
    }
    else
    {
        pOrientationCtrl = BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_bhkCharacterController_Init

// @f4 0x141d9cd50  bshavok/bhkCharacterController.cpp:2182
namespace ns_bhkCharacterController_SetSupportMaterial {
struct WorldLock
{
    void hknpThreadSafetyCheck_acquireReadAccess();
    void hknpThreadSafetyCheck_releaseReadAccess();
};

struct BodyEntry
{
    uint8_t unk00[0x44];
    uint32_t filterInfo;
    void* shape;
    uint8_t unk50[0x40];
};

struct PhysicsWorld
{
    uint8_t unk000[0x20];
    BodyEntry* bodies;
    uint8_t unk028[0x668];
    WorldLock lock;

    BodyEntry* GetBody(int32_t index)
    {
        lock.hknpThreadSafetyCheck_acquireReadAccess();
        BodyEntry* body = &bodies[index];
        lock.hknpThreadSafetyCheck_releaseReadAccess();
        return body;
    }
};

struct WorldHolder
{
    uint8_t unk00[0x60];
    PhysicsWorld* world;
};

namespace hknpCharacterProxy { struct Contact
{
    uint8_t unk00[0x28];
    int32_t bodyIndex;
    uint32_t shapeKey;
}; }

uint32_t bhkUtilFunctions_GetMaterialForShape(void* shape, uint32_t shapeKey);
bool bhkUtilFunctions_GetMaterialIsStairs(uint32_t material);

class bhkCharacterController
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocityImpl();
    virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl();
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl();
    virtual WorldHolder* GetWorldHolder();

protected:
    void SetSupportMaterial(const hknpCharacterProxy::Contact& point);
public:

    uint8_t unk008[0x2f8];
    uint32_t flags;
    uint8_t unk304[0x118];
    uint32_t material;
    uint32_t layer;
};

// Caches the material and layer of the body hit at the contact point, once. // src: PC_PDB_2019 0x141d9cd50
void bhkCharacterController::SetSupportMaterial(const hknpCharacterProxy::Contact& arResultC)
{
    if (material == 0 && arResultC.bodyIndex != 0x7fffffff)
    {
        PhysicsWorld* world = (*GetWorldHolder()).world;
        int32_t index = arResultC.bodyIndex;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        world->lock.hknpThreadSafetyCheck_acquireReadAccess();
        BodyEntry* body = &world->bodies[index];
        world->lock.hknpThreadSafetyCheck_releaseReadAccess();
        layer = body->filterInfo & 0x7f;
        material = bhkUtilFunctions_GetMaterialForShape(body->shape, arResultC.shapeKey);
        if (bhkUtilFunctions_GetMaterialIsStairs(material))
            flags |= 0x1000000;
        else
            flags &= ~0x1000000;
    }
}
}   // namespace ns_bhkCharacterController_SetSupportMaterial

// @f4 0x141d9dcd0  bshavok/bhkCharacterController.cpp:2547
namespace ns_bhkCharacterController_IsShapeConsideredPenetrating {
// src: PC_PDB_2019 0x141d9dcd0 (symbol map: bhkCharacterController::IsShapeConsideredPenetrating,
//      bhkUtilFunctions::GetMaterialForShape and GetMaterialIsStairs)

class hknpBSWorld;
class hknpShape;

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int shapeKey);
    bool GetMaterialIsStairs(unsigned int material);
}

class bhkCharacterController
{
protected:
    static bool IsShapeConsideredPenetrating(const hknpBSWorld* world, const hknpShape* shape, bool penetrating,
                                             bool alwaysPenetrating, unsigned int shapeKey);
};

bool bhkCharacterController::IsShapeConsideredPenetrating(const hknpBSWorld* apWorld, const hknpShape* apShape,
                                                          bool abPenetrating, bool abStairsMaterialOnly,
                                                          unsigned int auiShapeKey)
{
    bool result;
    if (!abPenetrating && abStairsMaterialOnly)
    {
        result = true;
    }
    else
    {
        result = abPenetrating;
        if (result && apShape && apWorld)
        {
            result = !bhkUtilFunctions::GetMaterialIsStairs(bhkUtilFunctions::GetMaterialForShape(apShape, auiShapeKey));
        }
    }
    return result;
}
}   // namespace ns_bhkCharacterController_IsShapeConsideredPenetrating

// @f4 0x141d9dd30  bshavok/bhkCharacterController.cpp:2875
bool bhkCharacterController_CheckLayerPenetration(int type)
{
    if (type == 4 || type == 5 || type == 6 || type == 7 ||
        type == 10 || type == 11 || type == 12 ||
        type == 16 || type == 17 ||
        type == 22 || type == 23 || type == 24 || type == 29)
    {
        return false;
    }
    return true;
}

// @f4 0x141d9dda0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:151
namespace ns_notImplementedClosestPoints_bhkCharacterController {
// Does nothing (an empty override or callback).
void notImplementedClosestPoints_bhkCharacterController()
{
}
}   // namespace ns_notImplementedClosestPoints_bhkCharacterController

// @f4 0x141d9ddb0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:162
namespace ns_nopClosestPoints_bhkCharacterController {
// Does nothing (an empty override or callback).
void nopClosestPoints_bhkCharacterController()
{
}
}   // namespace ns_nopClosestPoints_bhkCharacterController

// @f4 0x141d9ddc0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:173
namespace ns_notImplementedShapeCast_bhkCharacterController {
// Does nothing (an empty override or callback).
void notImplementedShapeCast_bhkCharacterController()
{
}
}   // namespace ns_notImplementedShapeCast_bhkCharacterController

// @f4 0x141d9ddd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:184
// Does nothing (an empty override or callback).
void nopShapeCast_bhkCharacterController()
{
}

// @f4 0x141d9dde0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_bhkCharacterController {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141d9dde0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_bhkCharacterController

// @f4 0x141d9e840  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_bhkCharacterController {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_bhkCharacterController(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_bhkCharacterController

// @f4 0x141d9ea80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_bhkCharacterController {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_bhkCharacterController(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_bhkCharacterController

// @f4 0x141d9edc0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
void hknpClosestPointFuncs_getClosestPointsFlipped_bhkCharacterController(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_bhkCharacterController(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_bhkCharacterController(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_bhkCharacterController(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_bhkCharacterController(object, source, count, context, value, index, flags, mode, data);
}

// @f4 0x141d9ee30  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_bhkCharacterController {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x141d9ee30
void hknpCastShapeFuncs_castShapeConvex_bhkCharacterController(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_bhkCharacterController
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d9fa00  bshavok/bhkCharacterController.cpp:514
namespace ns_bhkICharOrientationController_dtor {
// src: RTTI
class bhkICharOrientationController
{
public:
    bhkICharOrientationController() {}
    virtual ~bhkICharOrientationController();

    void bhkICharOrientationController_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void bhkICharOrientationController::bhkICharOrientationController_dtor()
{
    this->bhkICharOrientationController::bhkICharOrientationController();
}
}   // namespace ns_bhkICharOrientationController_dtor

// @f4 0x141d9fa20  bshavok/bhkCharacterController.cpp:518
namespace ns_bhkICharOrientationController_UpdateSupportedImpl {
class bhkICharOrientationController;

// src: RTTI (slot 11 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_UpdateSupportedImpl(bhkICharOrientationController* object)
{
}
}   // namespace ns_bhkICharOrientationController_UpdateSupportedImpl

// @f4 0x141d9fa30  bshavok/bhkCharacterController.cpp:522
namespace ns_bhkICharOrientationController_SetWorldImpl {
class bhkICharOrientationController;

// src: RTTI (slot 12 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_SetWorldImpl(bhkICharOrientationController* object)
{
}
}   // namespace ns_bhkICharOrientationController_SetWorldImpl

// @f4 0x141d9fa40  bshavok/bhkCharacterController.cpp:525


// src: RTTI (slot 13 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController::UpdateNoSimImpl()
{
}


// @f4 0x141d9fa50  bshavok/bhkCharacterController.cpp:529
namespace ns_bhkICharOrientationController_EnableNoSimImpl {
class bhkICharOrientationController;

// src: RTTI (slot 14 of bhkICharOrientationController's vtable, shared with 2 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void bhkICharOrientationController_EnableNoSimImpl(bhkICharOrientationController* object)
{
}
}   // namespace ns_bhkICharOrientationController_EnableNoSimImpl

// @f4 0x141d9fa60  bshavok/bhkCharacterController.cpp:456
namespace ns_GetCharacterBumperLayer {
struct Object;

struct Object
{
    int m0; // +0x0
};

extern int echarBumperLayer;
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
unsigned char bhkCollisionFilter_FindLayerByName(void*, void*, void*);

bool GetCharacterBumperLayer(Object* areBumperLayer)
{
    int tmp;
    void* value;
    void* result;
    unsigned char result2;
    void* result3;
    if (echarBumperLayer == 0)
    {
        value = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
        result = BSFixedString_ctor_char(&tmp, "L_CHARBUMPER");
        result2 = bhkCollisionFilter_FindLayerByName(value, result, &echarBumperLayer);
        result3 = BSFixedString_dtor(&tmp);
        if (result2 == 0)
        {
            goto L_73;
        }
        areBumperLayer->m0 = echarBumperLayer;
        return (echarBumperLayer != 0);
    }
    areBumperLayer->m0 = echarBumperLayer;
    L_73: ;
    return (echarBumperLayer != 0);
}
}   // namespace ns_GetCharacterBumperLayer

// @f4 0x141da0650  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator {
// A reference-counted object the array keeps pointers to.
struct bhkNPCollisionObject {
    void* dispatch;
    long m_uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    bhkNPCollisionObject* object;

    explicit ObjectPointer(bhkNPCollisionObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->m_uiRefCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator(ObjectPointerArray* array, bhkNPCollisionObject* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator

// @f4 0x141da06c0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_bhkNPCollisionObject_bhkCharacterController: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_bhkNPCollisionObject_bhkCharacterController(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x141da06e0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_bhkNPCollisionObject_BSIntToType_bhkCharacterController {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_bhkNPCollisionObject_BSIntToType_bhkCharacterController(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_bhkNPCollisionObject_BSIntToType_bhkCharacterController

// @f4 0x141da07b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_bhkCharacterController {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_bhkCharacterController(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_bhkCharacterController(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkCharacterController

// @f4 0x141da0870  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_DamageImpactData(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator

// @f4 0x141da0930  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_DamageImpactData_BSContainer {
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* initState);
extern void MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

__forceinline void BSFree(void* p, bool aligned) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, aligned);
}

struct bhkNPCollisionObject {
    virtual ~bhkNPCollisionObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct DamageImpactData {
    uint8_t unk00[0x30];
    bhkNPCollisionObject* spColObj;
};

struct ScatterEntry {
    void* key;
    DamageImpactData* value;
    ScatterEntry* next;
};

struct Deleter {};

struct ScatterTableBase {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    void KillTable(Deleter& fn, bool freeMem);
};

// src: PC_PDB_2019 0x141da0930
void ScatterTableBase::KillTable(Deleter& aFunctor, bool abFreeMemory) {
    ScatterEntry* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                DamageImpactData* d = cur->value;
                if (d) {
                    bhkNPCollisionObject* o = d->spColObj;
                    if (o) {
                        long c = _InterlockedDecrement(&o->refCount);
                        if (c == 0) {
                            o->DeleteThis();
                        }
                    }
                    BSFree(d, true);
                }
                cur->next = 0;
            }
            ++cur;
        }
        if (abFreeMemory) {
            BSFree(entries, false);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkNPCollisionObject_DamageImpactData_BSContainer

// @f4 0x141da0a40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_DamageImpactData_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_DamageImpactData(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_DamageImpactData(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_DamageImpactData(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DamageImpactData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_DamageImpactData_NoOpPreviousValueFunctor

// @f4 0x141da0bb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableKernel {
// Owner of the concurrent lookup table.  src: reasoned name — the routine reads a
// table pointer at +0x20 and waits on the owner between lookup attempts.
struct LookupOwner {
    uint8_t pad0[0x20];
    void* table;
};

// Compute a 32-bit hash of the key into out.  src: modding community.
void BSCRC32_GenerateCRC_uint64(uint32_t* out, void* key, int flags);

// Try one lookup attempt with the given hash; returns true when it succeeds.
// src: reasoned name (callee of BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableKernel).
bool BSTScatterTableKernel_SetAt_DamageImpactData(void* owner, void* table, uint32_t hash, void* key, uint64_t arg3, uint64_t arg4);

// Wait for the table to become available for another attempt.  src: reasoned name.
void BSTScatterTableBase_Rehash_DamageImpactData(void* owner);

// Repeatedly try the table lookup for a key, waiting between attempts until it succeeds.
// src: reasoned name (BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableKernel; no RTTI or string binds this address, Q9).
void BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableKernel(LookupOwner* self, void** aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    uint32_t bucketHash = hash;
    while (!BSTScatterTableKernel_SetAt_DamageImpactData(self, self->table, bucketHash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_DamageImpactData(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableKernel

// @f4 0x141da0c40  bsmain/bsnodevisitation.h:284
namespace ns_BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FindCharacterWorldObjFunctor_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = FindCharacterWorldObjFunctor_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_FindCharacterWorldObjFunctor

// @f4 0x141da0e00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_bhkCharacterController {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_bhkCharacterController(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_bhkCharacterController(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_bhkCharacterController(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_bhkCharacterController

// @f4 0x141da0f80  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:276
namespace ns_hknpBodyManager_getProperty_void {
struct hknpBodyId
{
    uint32_t value;
};

class hknpWorld;
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        hknpWorld* pad00;                // 0x00
        uint32_t* bitWords;         // 0x08
        char pad10[8];
        uint32_t numBits;           // 0x18
        uint32_t pad1c;
        void* data;                 // 0x20
    };

    template <class T>
    T* getProperty(hknpBodyId bodyId, unsigned short key) const;

    char pad00[0x48];
    char propertyMap[0x10];         // 0x48
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
};

// src: PC_PDB_2019 0x141da0f80
template <class T>
T* hknpBodyManager::getProperty(hknpBodyId bodyId, unsigned short key) const
{
    typedef hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > Map;
    PropertyBuffer* buffer = ((const Map*)propertyMap)->getWithDefault(key, 0);
    uint32_t id = bodyId.value;
    if (buffer && buffer->numBits > id)
    {
        if ((buffer->bitWords[(int)id >> 5] >> (id & 31)) & 1)
            return (T*)buffer->data + id;
    }
    return 0;
}

template void** hknpBodyManager::getProperty<void*>(hknpBodyId, unsigned short) const;
}   // namespace ns_hknpBodyManager_getProperty_void

// @f4 0x141da0ff0  Havok/physics/physics/dynamics/world/hknpWorld.inl:431
namespace ns_hknpWorld_setBodyProperty_void {
// addr: 0x14063fbd0
// src: public symbol names, PC_PDB_2019 0x14063fbd0

struct hknpBodyId {
    unsigned int m_value;
    hknpBodyId() {}
};

struct hknpThreadSafetyCheck {
    uint8_t unk00[8];
};

struct hknpBodyManager {
    uint8_t unk00[0x680];
};

void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
void hknpBodyManager_setProperty_void(hknpBodyManager* manager, hknpBodyId id, unsigned short key, const float& value) throw();

struct hknpWorld {
    uint8_t unk00[0x10];
    hknpBodyManager m_bodyManager;
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void hknpWorld_setBodyProperty_void(hknpBodyId bodyId, unsigned short key, const float& value);
};

struct WriteGuard {
    hknpThreadSafetyCheck& check;
    WriteGuard(hknpThreadSafetyCheck& c) : check(c) { hknpThreadSafetyCheck_acquireWriteAccess(&check); }
    ~WriteGuard() { hknpThreadSafetyCheck_releaseWriteAccess(&check); }
};

void hknpWorld::hknpWorld_setBodyProperty_void(hknpBodyId bodyId, unsigned short key, const float& value)
{
    WriteGuard guard(m_threadSafetyCheck);
    hknpBodyManager_setProperty_void(&m_bodyManager, bodyId, key, value);
}
}   // namespace ns_hknpWorld_setBodyProperty_void

// @f4 0x141da1060  Havok/physics/physics/dynamics/body/hknpBodyManager.inl:244
namespace ns_hknpBodyManager_setProperty_void {
// src: PC_PDB_2019 0x141da1060
// Stores a pointer property for one body, creating or growing the property's buffer first when needed.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerHeapAllocator
{
    class Allocator : public hkMemoryAllocator
    {
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

template <typename T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBitField
{
public:
    void set(int index) { m_storage.m_words[index >> 5] |= (1 << (index & 0x1f)); }

    struct Storage
    {
        hkArray<uint32_t> m_words;
    };
    Storage m_storage;
};

struct hknpBodyId
{
    uint32_t value() const { return m_serialAndIndex; }

    uint32_t m_serialAndIndex;
};

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

struct hknpBody
{
    uint8_t data[0x90];
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        static PropertyBuffer* construct(int propertySize, int capacity, const PropertyBuffer* source);
        static void destruct(PropertyBuffer* buffer);

        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        uint32_t m_numBodies;
        uint32_t pad1c;
        void* m_properties;
    };

    template <typename T>
    void setProperty(hknpBodyId bodyId, unsigned short key, const T& value);

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    uint8_t unk20[0x48 - 0x20];
    hkMapBase<unsigned short, PropertyBuffer*> m_propertyMap;
};

template <>
void hknpBodyManager::setProperty<void*>(hknpBodyId bodyId, unsigned short key, void* const& value)
{
    PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
    if (!buffer)
    {
        buffer = PropertyBuffer::construct(sizeof(void*), m_bodies.getCapacity(), 0);
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buffer);
    }
    else if (bodyId.value() >= buffer->m_numBodies)
    {
        PropertyBuffer* newBuffer = PropertyBuffer::construct(sizeof(void*), m_bodies.getCapacity(), buffer);
        PropertyBuffer::destruct(buffer);
        buffer = newBuffer;
        m_propertyMap.insert(hkContainerHeapAllocator_s_alloc, key, buffer);
    }
    buffer->m_occupancy.set(bodyId.value());
    ((void**)buffer->m_properties)[bodyId.value()] = value;
}
}   // namespace ns_hknpBodyManager_setProperty_void

// @f4 0x141da1140  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_hknpBody_ctor {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    const ScrapHeap* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSScrapArray_hknpBody_ctor(BSScrapArray* array, uint32_t auiReserveSize)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_hknpBody_ctor

// @f4 0x141da11b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPointer_bhkNPCollisionObject_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_NiPointer_bhkNPCollisionObject_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_NiPointer_bhkNPCollisionObject_ctor

// @f4 0x141da11e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkCharacterMoveFinishEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharacterMoveFinishEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharacterMoveFinishEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharacterMoveFinishEvent

// @f4 0x141da1200  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkCharacterStateChangeEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharacterStateChangeEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharacterStateChangeEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkCharacterStateChangeEvent

// @f4 0x141da1220  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkNonSupportContactEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkNonSupportContactEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkNonSupportContactEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkNonSupportContactEvent

// @f4 0x141da1240  bscore/BSTArray.inl:56
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_ctor {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    const ScrapHeap* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* arrayBase);

void BSTArrayBase_InitialReserve(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* BSTArray_hknpBody_BSScrapArrayAllocator_ctor(BSScrapArray* array, uint32_t aiReserveSize)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    BSTArrayBase_InitialReserve(&array->size, baseFunctor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_ctor

// @f4 0x141da12b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_ctor

// @f4 0x141da1300  bscore/bstevent.h:126
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141DA1300 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA1300();
};

// Starts unlocked with empty lists.
LockedLists141DA1300::LockedLists141DA1300() : flag(false)
{
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_ctor

// @f4 0x141da1370  bscore/bstevent.h:126
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
};

struct ArraySize
{
    uint32_t count;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(ArraySize* size);

struct Array
{
    ArrayStorage storage;
    ArraySize size;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct UnlockedLockState {};

struct BSSpinLock
{
    volatile uint32_t owner;
    volatile uint32_t depth;

    BSSpinLock& operator=(const UnlockedLockState&)
    {
        owner = 0;
        depth = 0;
        return *this;
    }
};

struct WorkLists
{
    BSSpinLock lock;
    Array pending;
    Array current;
    Array completed;
    bool active;

    WorkLists* BSTEventSource_bhkCharacterStateChangeEvent_ctor();
};

WorkLists* WorkLists::BSTEventSource_bhkCharacterStateChangeEvent_ctor()
{
    UnlockedLockState unlocked;
    lock = unlocked;
    pending.Array::Array();
    current.Array::Array();
    completed.Array::Array();
    active = false;
    return this;
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_ctor

// @f4 0x141da13e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_bhkNonSupportContactEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141DA13E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141DA13E0();
};

// Starts unlocked with empty lists.
LockedLists141DA13E0::LockedLists141DA13E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_bhkNonSupportContactEvent_ctor

// @f4 0x141da1690  bshavok/bhkCharacterController.cpp:669
namespace ns_FindCharacterWorldObjFunctor_ctor {
// Initializes a BSTArrayBase's element count.  src: shared header note
extern "C" void* BSTArrayBase_ctor(void* base);

// Sets the array's size through its allocator functor.  src: reasoned name
extern "C" bool BSTArrayBase_SetAllocSize(void* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t capacity, uint32_t count, uint32_t alignment);

// A scrap-array allocator whose block bookkeeping is shared with other threads: the scrap heap, the block,
// the capacity, the array base and two trailing link fields.  src: reasoned name
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;                  // 0x00
    void* data;                  // 0x08
    volatile uint32_t capacity;  // 0x10
    uint32_t pad14;              // 0x14
    BSTArrayBase base;           // 0x18
    volatile void* field20;      // 0x20
    volatile uint16_t field28;   // 0x28
};

// Builds the empty scrap array and reserves its initial storage.  src: reasoned name
void* ScrapArray_Init(BSScrapArrayAllocator* self)
{
    self->heap = NULL;
    self->data = NULL;
    self->capacity = 0;

    BSTArrayBase_ctor(&self->base);

    self->field20 = NULL;
    self->field28 = 0;

    BSTArrayBase_SetAllocSize(&self->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(self),
                  self->capacity, 15, 8);

    return self;
}
}   // namespace ns_FindCharacterWorldObjFunctor_ctor

// @f4 0x141da1710  bshavok/bhkCharacterController.cpp:64
namespace ns_bhkCharacterControllerShapeManager_ctor {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;

struct BSReadWriteLock;
extern "C" BSReadWriteLock* BSReadWriteLock_ctor(BSReadWriteLock* pLock);  // BSReadWriteLock::BSReadWriteLock
extern "C" void hkString_memSet(void* pDest, int value, unsigned int count); // hkString::memSet

struct ConvexKey
{
    float values[9];
};

struct CapsuleKey
{
    float values[7];
};

struct ShapeRef
{
    void* m_pntr;
};

#pragma pack(push, 4)
struct BSReadWriteLock
{
    union
    {
        struct
        {
            unsigned int uiWriterThread;
            volatile unsigned int uiLock;
        };
        volatile unsigned __int64 mPair;
    };
};

struct bhkCharacterControllerShapeManager
{
    unsigned int unused;
    ConvexKey ConvexShapeIndicesA[10];
    char pad168[4];
    ShapeRef ConvexShapesA[10];
    unsigned int uiCurrentConvexSlot;
    CapsuleKey CapsuleShapeIndicesA[10];
    char pad2dc[4];
    ShapeRef CapsuleShapesA[10];
    unsigned int uiCurrentCapsuleSlot;
    BSReadWriteLock Lock;
};
#pragma pack(pop)

// bhkCharacterControllerShapeManager::bhkCharacterControllerShapeManager  // src: PDB 1.10.155
bhkCharacterControllerShapeManager* bhkCharacterControllerShapeManager_ctor(bhkCharacterControllerShapeManager* self)
{
    BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = (unsigned __int64)self;

    self->ConvexShapesA[0].m_pntr = nullptr;
    self->ConvexShapesA[1].m_pntr = nullptr;
    self->ConvexShapesA[2].m_pntr = nullptr;
    self->ConvexShapesA[3].m_pntr = nullptr;
    self->ConvexShapesA[4].m_pntr = nullptr;
    self->ConvexShapesA[5].m_pntr = nullptr;
    self->ConvexShapesA[6].m_pntr = nullptr;
    self->ConvexShapesA[7].m_pntr = nullptr;
    self->ConvexShapesA[8].m_pntr = nullptr;
    self->ConvexShapesA[9].m_pntr = nullptr;
    self->uiCurrentConvexSlot = 0;

    self->CapsuleShapesA[0].m_pntr = nullptr;
    self->CapsuleShapesA[1].m_pntr = nullptr;
    self->CapsuleShapesA[2].m_pntr = nullptr;
    self->CapsuleShapesA[3].m_pntr = nullptr;
    self->CapsuleShapesA[4].m_pntr = nullptr;
    self->CapsuleShapesA[5].m_pntr = nullptr;
    self->CapsuleShapesA[6].m_pntr = nullptr;
    self->CapsuleShapesA[7].m_pntr = nullptr;
    self->CapsuleShapesA[8].m_pntr = nullptr;
    self->CapsuleShapesA[9].m_pntr = nullptr;
    self->uiCurrentCapsuleSlot = 0;

    BSReadWriteLock* pLock = BSReadWriteLock_ctor(&self->Lock);
    void* dest = self->ConvexShapeIndicesA;
    int fill = 0;
    unsigned int count = 0x168;
    (void)pLock->mPair;
    hkString_memSet(dest, fill, count);
    hkString_memSet(self->CapsuleShapeIndicesA, 0, 0x118);
    return self;
}
}   // namespace ns_bhkCharacterControllerShapeManager_ctor

// @f4 0x141da1860  bshavok/bhkNPCollisionObject.h:360
namespace ns_bhkNPCollisionObjectUnlinked_ctor_bhkCharacterController {
struct bhkNPCollisionObjectUnlinked
{
	void** pVtable;
	char pad08[0x10];
	unsigned short m_uFlags;
	char pad1a[0x6];
	unsigned __int64 spSystem;
	unsigned int uiSystemBodyIdx;
};
void NiCollisionObject_ctor(bhkNPCollisionObjectUnlinked* apThis);
extern void* bhkNPCollisionObjectUnlinked_vftable[];

bhkNPCollisionObjectUnlinked* bhkNPCollisionObjectUnlinked_ctor(bhkNPCollisionObjectUnlinked* apThis)
{
	NiCollisionObject_ctor(apThis);
	apThis->m_uFlags = 0;
	apThis->spSystem = 0;
	apThis->pVtable = bhkNPCollisionObjectUnlinked_vftable;
	apThis->uiSystemBodyIdx = 0xffffffff;
	return apThis;
}
}   // namespace ns_bhkNPCollisionObjectUnlinked_ctor_bhkCharacterController

// @f4 0x141da1990
namespace ns_BSScrapArray_hknpBody_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_hknpBody_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_hknpBody_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_hknpBody_dtor

// @f4 0x141da19d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharacterMoveFinishEvent {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_bhkCharacterMoveFinishEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::BSTArray_dtor_bhkCharacterMoveFinishEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_bhkCharacterMoveFinishEvent

// @f4 0x141da1a10  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharacterStateChangeEvent {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_bhkCharacterStateChangeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::BSTArray_dtor_bhkCharacterStateChangeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_bhkCharacterStateChangeEvent

// @f4 0x141da1a50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkNonSupportContactEvent {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_bhkNonSupportContactEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBhkNonSupportContactEventPtrArray::BSTArray_dtor_bhkNonSupportContactEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_bhkNonSupportContactEvent

// @f4 0x141da1a90  bscore/BSTArray.inl:155
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_hknpBody_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_hknpBody_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_dtor

// @f4 0x141da1ac0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);


// src: RTTI (class key)
class bhkNPCollisionObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};


// BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>
struct NiPointerbhkNPCollisionObjectArray : BSScrapArrayAllocator, BSTArrayBase {
    void BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: releases every item, frees the block, then runs the base destructor.
void NiPointerbhkNPCollisionObjectArray::BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_dtor()
{
    if (data) {
        NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<bhkNPCollisionObject>();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_dtor

// @f4 0x141da1b40
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_bhkCharacterMoveFinishEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_dtor

// @f4 0x141da1be0
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void DestroyArrays();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::DestroyArrays()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_dtor

// @f4 0x141da1c80
namespace ns_BSTEventSource_bhkNonSupportContactEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_bhkNonSupportContactEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_bhkNonSupportContactEvent_dtor

// @f4 0x141da1d50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DamageImpactData {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_DamageImpactData(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_DamageImpactData(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_DamageImpactData(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_DamageImpactData

// @f4 0x141da1eb0  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_bhkCharacterState_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141da1f10  Havok/common/base/types/hkrefptr.inl:61
struct hkRefPtr_hknpCapsuleShape_dtor_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

// Drops a reference held by the pointer: atomically decrements the low 16-bit count and destroys the object at zero.
void hkRefPtr_hknpCapsuleShape_dtor(hkRefPtr_hknpCapsuleShape_dtor_Object** pointer)
{
    hkRefPtr_hknpCapsuleShape_dtor_Object* object = *pointer;
    if (object && *((uint16_t*)&object->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = object->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            object->Destroy();
        }
    }
    *pointer = 0;
}

// @f4 0x141da1f70  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpCharacterStateManager_dtor {
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpCharacterStateManager_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpCharacterStateManager_dtor

// @f4 0x141da1fd0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpConvexShape_dtor_bhkCharacterController {
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpConvexShape_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_dtor_bhkCharacterController

// @f4 0x141da2030
namespace ns_FindCharacterWorldObjFunctor_dtor {
extern "C" {
    void BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_dtor(void* param);
}


struct RefCountedVTable {
    void* unk_0;
    void (*Release)(bhkNPCollisionObject* self);
};

struct FindCharacterWorldObjFunctor {
    uint64_t CollisionObjectA_pScrapHeap;
    uint64_t CollisionObjectA_pBuffer;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    bhkNPCollisionObject* spBumper;
};

void FindCharacterWorldObjFunctor_dtor(FindCharacterWorldObjFunctor* self) {
    bhkNPCollisionObject* rc = self->spBumper;
    if (rc != nullptr) {
        if (_InterlockedDecrement((long*)&rc->m_uiRefCount) == 0) {
            RefCountedVTable* vtable = *(RefCountedVTable**)rc;
            vtable->Release(rc);
        }
    }
    BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_dtor(self);
}
}   // namespace ns_FindCharacterWorldObjFunctor_dtor

// @f4 0x141da2060
namespace ns_bhkCharacterControllerShapeManager_dtor {
struct hkReferencedObject {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
inline void Release(hkReferencedObject* r) {
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
}
struct bhkCharacterControllerShapeManager {
    char pad[0x170]; hkReferencedObject* listA[10]; char pad2[0x2e0 - 0x1c0]; hkReferencedObject* listB[10];
    void bhkCharacterControllerShapeManager_dtor();
};
void bhkCharacterControllerShapeManager::bhkCharacterControllerShapeManager_dtor() {
    { hkReferencedObject** p = listB + 10; int i = 9; do { --p; Release(*p); *p = 0; } while (--i >= 0); }
    { hkReferencedObject** p = listA + 10; int i = 9; do { --p; Release(*p); *p = 0; } while (--i >= 0); }
    BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = 0;
}
}   // namespace ns_bhkCharacterControllerShapeManager_dtor

// @f4 0x141da21c0  bshavok/bhkCharacterController.h:135
namespace ns_DamageImpactData_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DamageImpactData_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_DamageImpactData_operator_new

// @f4 0x141da2210  bshavok/bhkQuadOrientationController.h:26
namespace ns_bhkQuadOrientationController_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* bhkQuadOrientationController_operator_new(size_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_bhkQuadOrientationController_operator_new

// @f4 0x141da2270  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterState.h:49
namespace ns_hknpCharacterState_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCharacterState_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpCharacterState_operator_new

// @f4 0x141da22a0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager.h:25
namespace ns_hknpCharacterStateManager_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpCharacterStateManager_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpCharacterStateManager_operator_new

// @f4 0x141da22d0  bshavok/bhkCharacterController.h:135
namespace ns_DamageImpactData_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DamageImpactData_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_DamageImpactData_operator_delete

// @f4 0x141da2310  bshavok/bhkCharacterController.h:474
namespace ns_bhkCharacterController_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharacterController_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_bhkCharacterController_operator_delete

// @f4 0x141da2350  bshavok/bhkCharacterController.h:171
namespace ns_bhkCharacterControllerCinfo_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkCharacterControllerCinfo_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_bhkCharacterControllerCinfo_operator_delete

// @f4 0x141da2390  bshavok/bhkCharacterController.h:150
namespace ns_hknpBSMoveLimitModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpBSMoveLimitModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpBSMoveLimitModifier_operator_delete

// @f4 0x141da23d0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterState.h:49
namespace ns_hknpCharacterState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct IndexedObject;

// Per-thread handler reached through the thread's TLS block.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void Unk01();
    virtual void Handle(IndexedObject* object, uint32_t index);
};

struct ThreadBlock
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* handler;
};

struct IndexedObject
{
    uint64_t unk00;
    uint16_t unk08;
    uint16_t index;

    void hknpCharacterState_operator_delete(size_t defaultIndex);
};

// Passes the object to the thread's handler with its own index, or the given one when it has none.
void IndexedObject::hknpCharacterState_operator_delete(size_t nbytes)
{
    size_t used = nbytes;
    if (index != 0xFFFF)
        used = index;
    ThreadBlock* block = static_cast<ThreadBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    block->handler->Handle(this, static_cast<uint32_t>(used));
}
}   // namespace ns_hknpCharacterState_operator_delete

// @f4 0x141da2420  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hknpCapsuleShape_operator_assign {
void hkRefPtr_hknpCapsuleShape_operator_assign(SharedObject** slot, SharedObject* e)
{
    if (e && e->owners) {
        long old;
        long updated;
        do {
            old = e->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&e->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hknpCapsuleShape_operator_assign

// @f4 0x141da24b0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpCharacterStateManager_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141da2540  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hknpConvexShape_operator_assign_bhkCharacterController(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141da25d0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hknpShape_operator_assign_bhkCharacterController {
struct hkReferencedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(hkReferencedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(hkReferencedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    hkReferencedObject* object;
};

void hkRefPtr_hknpShape_operator_assign_bhkCharacterController(RefPtr* self, RefPtr* rp)
{
    hkReferencedObject* incoming = rp->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    hkReferencedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = rp->object;
}
}   // namespace ns_hkRefPtr_hknpShape_operator_assign_bhkCharacterController

// @f4 0x141da2890  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_bhkNPCollisionObject {
struct Arg2;
class NiRefObject;

struct Arg2
{
	char pad00[0x30];
	NiRefObject* p30;
};

class NiRefObject
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_HashMapDeleter_operator_call_bhkNPCollisionObject(void*, void*, Arg2* apItem)
{
	if (apItem)
	{
	NiRefObject* p302 = apItem->p30;
	if (p302)
	{
	if (!_InterlockedDecrement(&p302->u8))
	{
	p302->V1();
	}
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apItem, true);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_bhkNPCollisionObject

// @f4 0x141da28f0  bshavok/bhkCharacterController.cpp:679
namespace ns_FindCharacterWorldObjFunctor_operator_call {
// src: PC_PDB_2019 0x141da28f0

namespace BSVisit
{
enum BSVisitControl
{
    BSVC_Continue = 0,
    BSVC_Skip = 1,
    BSVC_Abort = 2
};
}

class BSScrapArrayAllocator
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* p);

    T* pObject;
};

class CFilter
{
public:
    CFilter();
    unsigned int uiFilterInfo;
};

template <class T, class Allocator>
class BSTArray
{
public:
    template <class U>
    unsigned int Add(U item);

    void* data;
    unsigned int size;
    unsigned int capacity;
};

class hknpShape
{
public:
    virtual void V00();
    virtual void V01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual unsigned int GetShapeType() const;

    unsigned __int64 m_pad08;
    unsigned __int64 m_pad10;
    unsigned __int64 m_typeId;
    unsigned __int64 m_pad20;
    unsigned __int64 m_pad28;
    hknpShape* pChild;
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    const hknpShape* GetShape() const;
};

extern unsigned int bhkCharacterController_uiBumperMaterialIDS;

class FindCharacterWorldObjFunctor
{
public:
    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj);

    BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator> CollisionObjects;
    unsigned __int64 m_pad10;
    unsigned __int64 m_pad18;
    NiPointer<bhkNPCollisionObject> spFoundObject;
    bool bFoundMultiple;
    bool bFoundNothing;
};

BSVisit::BSVisitControl FindCharacterWorldObjFunctor::operator()(bhkNPCollisionObject* apColObj)
{
    if ((apColObj->GetCollisionFilterInfo().uiFilterInfo & 0x7F) != 0x1E)
        return BSVisit::BSVC_Continue;

    const hknpShape* pShape = apColObj->GetShape();

    if (!pShape || pShape->m_typeId != (unsigned __int64)bhkCharacterController_uiBumperMaterialIDS)
    {
        CollisionObjects.Add(apColObj);
        return BSVisit::BSVC_Continue;
    }

    if (pShape->GetShapeType() == 3 ||
        (pShape->GetShapeType() == 11 && pShape->pChild && pShape->pChild->GetShapeType() == 3))
    {
        if (spFoundObject.pObject)
            bFoundMultiple = true;
        else
            spFoundObject = apColObj;

        return BSVisit::BSVC_Continue;
    }

    bFoundNothing = true;

    return BSVisit::BSVC_Continue;
}
}   // namespace ns_FindCharacterWorldObjFunctor_operator_call

// @f4 0x141da29f0
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_DamageImpactData(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x141da2a40
namespace ns_DamageImpactData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// A reference counted object whose Release is the second virtual.
// src: reasoned name
struct NiRefObject {
    virtual void Destroy(uint32_t flags);  // slot 0
    virtual void Release();                // slot 1
    volatile long refCount;                // +0x08
};

// The object being destroyed; its payload sits at +0x30.
// src: reasoned name
struct Owned {
    char pad0[0x30];
    NiRefObject* payload;  // +0x30
};

// Destroys the object, releasing its payload and freeing the memory.
// src: reasoned name
void* DeleteOwned(Owned* self, uint32_t flags)
{
    NiRefObject* payload = self->payload;
    if (payload != NULL) {
        if (_InterlockedDecrement(&payload->refCount) == 0)
            payload->Release();
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_DamageImpactData_scalar_deleting_dtor

// @f4 0x141da2ab0
namespace ns_bhkCharacterController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterController_dtor(void*, int);

void* bhkCharacterController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharacterController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkCharacterController_scalar_deleting_dtor

// @f4 0x141da2b10
namespace ns_bhkCharacterControllerCinfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterControllerCinfo_dtor(void*, int);

void* bhkCharacterControllerCinfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharacterControllerCinfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkCharacterControllerCinfo_scalar_deleting_dtor

// @f4 0x141da2b70
namespace ns_bhkCharacterControllerShapeManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharacterControllerShapeManager_dtor(void*, int);

void* bhkCharacterControllerShapeManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharacterControllerShapeManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharacterControllerShapeManager_scalar_deleting_dtor

// @f4 0x141da2bd0
namespace ns_bhkCharacterState_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterState; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterState(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_bhkCharacterState_scalar_deleting_dtor

// @f4 0x141da2c30
namespace ns_bhkCharacterStateClimbing_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter thread-local index

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    char m_stackState[0x58];
    hkMemoryAllocator* m_heap;
};

// src: reasoned name (scalar deleting destructor of a Havok referenced object freed to the thread's heap with its
// recorded size)
hkReferencedObject* hkReferencedObject_ScalarDeletingDestructor(hkReferencedObject* object, unsigned int flags)
{
    object->hkBaseObject::~hkBaseObject();
    if (flags & 1) {
        int numBytes = object->m_memSizeAndFlags == 0xffff ? sizeof(hkReferencedObject) : object->m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(object, numBytes);
    }
    return object;
}
}   // namespace ns_bhkCharacterStateClimbing_scalar_deleting_dtor

// @f4 0x141da2c90
namespace ns_bhkCharacterStateFlying_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCharacterStateFlying; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCharacterStateFlying(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_bhkCharacterStateFlying_scalar_deleting_dtor

// @f4 0x141da2cf0
namespace ns_bhkICharOrientationController_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController() {}

    bhkICharOrientationController* bhkICharOrientationController_scalar_deleting_dtor(uint32_t destructionFlags);
};

bhkICharOrientationController* bhkICharOrientationController::bhkICharOrientationController_scalar_deleting_dtor(uint32_t destructionFlags)
{
    this->bhkICharOrientationController::~bhkICharOrientationController();
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_bhkICharOrientationController_scalar_deleting_dtor

// @f4 0x141da2d40
namespace ns_hknpBSMoveLimitModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpModifier_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_hknpBSMoveLimitModifier;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSMoveLimitModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  BSTSingletonSDMBase_pinstanceS_hknpBSMoveLimitModifier = 0;
  *argument1 = reinterpret_cast<uint64_t>(hknpModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpBSMoveLimitModifier_scalar_deleting_dtor

// @f4 0x141da2d90
namespace ns_hknpCharacterState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterState_scalar_deleting_dtor

// @f4 0x141da2df0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Add {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return this->data[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&this->data[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = this->data + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.


template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    // Copy, then re-read the source (it may alias), count, and store again: the game's code (0x141da2df0).
    NiPointer(const NiPointer& aRhs) : object(aRhs.object)
    {
        T* p = aRhs.object;
        if (p) {
            p->IncRefCount();
        }
        object = p;
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class bhkNPCollisionObject : public NiRefObject {
};

// src: PC_PDB_2019 0x141da2df0
template uint32_t BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>::Add(const NiPointer<bhkNPCollisionObject>&);
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_Add

// @f4 0x141da2e80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pAllocator;     // 00
    void* data;           // 08
    uint32_t capacity;    // 10
};
template <class T> class NiPointer { public: T* m_pObject; };
class bhkNPCollisionObject;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    uint32_t AddUninitialized();
};

// src: PC_PDB_2019 0x141da2e80
template <>
uint32_t BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::AddUninitialized() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    return BSTArrayBase::AddUninitialized(kFunctor, uiCapacity, sizeof(NiPointer<bhkNPCollisionObject>));
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator

// @f4 0x141da2ee0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DamageImpactData {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_DamageImpactData(uint64_t self,uint32_t auiCount)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)auiCount * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DamageImpactData

// @f4 0x141da2f90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharacterMoveFinishEvent {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_bhkCharacterMoveFinishEvent(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCharacterMoveFinishEvent

// @f4 0x141da2fc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkNonSupportContactEvent {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

void BSTArrayHeapAllocator_Deallocate(Object*, unsigned char);

void BSTArray_Clear_bhkNonSupportContactEvent(Object* apArg1, unsigned char abFreeMemory)
{
    if (apArg1->m0 != 0)
    {
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(apArg1, abFreeMemory);
        }
        apArg1->m10 = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkNonSupportContactEvent

// @f4 0x141da2ff0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_Clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_hknpBody_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char abFreeMemory)
{
    if (apArg1->m8 != 0)
    {
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, abFreeMemory);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_Clear

// @f4 0x141da3020  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_Clear {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char abFreeMemory)
{
    Object2* value7 = (Object2*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value6 = (Object2*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m8;
            int value2 = apArg1->m18;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value7 = value6;
    }
}
}   // namespace ns_BSTArray_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator_Clear

// @f4 0x141da3110  bshavok/bhkCharacterController.cpp:196
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_bhkCharacterControllerShapeManager_CreatePencilShape {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok thread-local monitor layout inferred from timer accesses at 0x141da3110.
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: PC_PDB_2019 (hkRelArray: a count and a byte offset from the array header to its elements)
template <typename T>
class hkRelArray
{
public:
    inline T* begin() { return hkAddByteOffset(reinterpret_cast<T*>(this), m_offset); }
    inline T& operator[](int i) { return begin()[i]; }
    inline void set(hkUint16 size, hkUint16 offset)
    {
        m_offset = offset;
        m_size = size;
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};

typedef hkVector4f hkcdVertex;

// src: PC_PDB_2019 (hknpShape, 0x30 bytes)
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    inline hknpShape(float convexRadius, hkUint8 dispatchType)
    {
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = dispatchType;
        m_userData = 0;
        m_convexRadius = convexRadius;
    }

    hkUint16 m_flags;            // 0x10
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    float m_convexRadius;        // 0x14
    hkUint64 m_userData;         // 0x18
    hkRefCountedProperties* m_properties;          // 0x20
    hkUint64 unk28;              // 0x28
};

// src: PC_PDB_2019 (hknpConvexShape, 0x40 bytes: m_vertices at 0x30)
class hknpConvexShape : public hknpShape
{
public:
    inline hknpConvexShape(int numVertices, float radius, int sizeOfBaseClass) : hknpShape(radius, 1)
    {
        m_vertices.set(hkUint16(numVertices), hkUint16(sizeOfBaseClass - 0x30));
    }

    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    hkUint32 unk34;                      // 0x34
    hkUint64 unk38;                      // 0x38
};

// src: PC_PDB_2019 (hknpConvexPolytopeShape, 0x50 bytes)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    inline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float radius,
                                  int sizeOfBaseClass)
        : hknpConvexShape(numVertices, radius, sizeOfBaseClass)
    {
        const int planesOffset = sizeOfBaseClass + numVertices * int(sizeof(hkVector4f));
        const int facesOffset = planesOffset + numFaces * int(sizeof(hkVector4f));
        const int indicesOffset = facesOffset + numFaces * int(sizeof(Face));
        m_planes.m_size = hkUint16(numFaces);
        m_planes.m_offset = hkUint16(planesOffset - 0x40);
        m_faces.m_size = hkUint16(numFaces);
        m_faces.m_offset = hkUint16(facesOffset - 0x44);
        m_indices.m_offset = hkUint16(indicesOffset - 0x48);
        m_indices.m_size = hkUint16(numIndices);
        m_flags = 0x103;
    }

    // Q14: Resolve the index buffer from its relative offset at each access.
    inline hkUint8* accessIndices()
    {
        return hkAddByteOffset(reinterpret_cast<hkUint8*>(&m_indices), m_indices.m_offset);
    }

    static int __cdecl calcConvexPolytopeShapeSize(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<Face> m_faces;          // 0x44
    hkRelArray<hkUint8> m_indices;     // 0x48
    hkUint32 unk4c;                    // 0x4c
};

static_assert(sizeof(hknpShape) == 0x30, "hknpShape");
static_assert(sizeof(hknpConvexShape) == 0x40, "hknpConvexShape");
static_assert(sizeof(hknpConvexPolytopeShape) == 0x50, "hknpConvexPolytopeShape");
static_assert(sizeof(hknpConvexPolytopeShape::Face) == 4, "Face");

namespace hknpConvexPolytopeShapeUtils
{
    float __cdecl findFaceSupportAngle(hknpConvexPolytopeShape::Face* faces, int numFaces, int* indices,
                                       hkVector4f* vertices, int faceIndex, const hkVector4f& plane);
}

// Default radius, Havok/game conversion factors and the two cached height offsets.
extern const float real_3ccccccd;
extern const float fHk2BSScaleSC_bhkCharacterController;
extern const float fBS2HkScaleSC_bhkCharacterController;
extern float bhkCharacterControllerShapeManager_CreatePencilShape_fDefaultHeightOffsetSC;
extern unsigned int bhkCharacterControllerShapeManager_CreatePencilShape_local_static_guard;
extern float bhkCharacterControllerShapeManager_CreatePencilShape_fDefaultHeightOffsetBS;

// src: PC_PDB_2019 (bhkCharacterControllerShapeManager, 0x340 bytes)
class bhkCharacterControllerShapeManager
{
private:
    hknpConvexShape* CreatePencilShape(NiPoint3A const& arTop, NiPoint3A const& arBottom, float afRadius,
                                       float afStepHeight, bool abShrinkConvex);
};

static inline void SetFacePlane(hkVector4f& arPlane, const hkVector4f& arBase, const hkVector4f& arA,
                                const hkVector4f& arB)
{
    hkVector4f edgeA;
    edgeA.setSub(arA, arBase);
    hkVector4f edgeB;
    edgeB.setSub(arB, arBase);
    hkVector4f cross;
    cross.setCross(edgeA, edgeB);
    hkVector4f normal;
    normal.setMul(cross, cross.lengthInverse<3>());
    normal.setPlaneConstant(arBase);
    arPlane = normal;
}

// src: PC_PDB_2019 0x141da3110
hknpConvexShape* bhkCharacterControllerShapeManager::CreatePencilShape(NiPoint3A const& arTop,
                                                                      NiPoint3A const& arBottom, float afRadius,
                                                                      float afStepHeight, bool abShrinkConvex)
{
    hkMonitorStream* const pStream = hkMonitorStream__m_instance.getData();
    if (pStream->m_end < pStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* const command = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        command->m_commandAndMonitor = "TtbhkCharacterControllerShapeManager::CreatePencilShape";
        command->m_time0 = hkUint32(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(command + 1);
    }

    // Two lazily initialized offsets, in Havok units and game units.
    unsigned int uiGuardFlags = bhkCharacterControllerShapeManager_CreatePencilShape_local_static_guard;
    float fDefaultHeightOffsetSC;
    if ((uiGuardFlags & 1) == 0)
    {
        fDefaultHeightOffsetSC = real_3ccccccd;
        bhkCharacterControllerShapeManager_CreatePencilShape_fDefaultHeightOffsetSC = fDefaultHeightOffsetSC;
        uiGuardFlags |= 1;
        bhkCharacterControllerShapeManager_CreatePencilShape_local_static_guard = uiGuardFlags;
    }
    else
    {
        fDefaultHeightOffsetSC = bhkCharacterControllerShapeManager_CreatePencilShape_fDefaultHeightOffsetSC;
    }
    float fDefaultHeightOffsetBS;
    if ((uiGuardFlags & 2) == 0)
    {
        fDefaultHeightOffsetBS = fHk2BSScaleSC_bhkCharacterController * fDefaultHeightOffsetSC;
        uiGuardFlags |= 2;
        bhkCharacterControllerShapeManager_CreatePencilShape_local_static_guard = uiGuardFlags;
        bhkCharacterControllerShapeManager_CreatePencilShape_fDefaultHeightOffsetBS = fDefaultHeightOffsetBS;
    }
    else
    {
        fDefaultHeightOffsetBS = bhkCharacterControllerShapeManager_CreatePencilShape_fDefaultHeightOffsetBS;
    }

    static const float afRingCos[8] = { 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f, 0.0f, 0.7071f };
    static const float afRingSin[8] = { 0.0f, 0.7071f, 1.0f, 0.7071f, 0.0f, -0.7071f, -1.0f, -0.7071f };

    // Q14: Construct each point from its components and retain the unshrunk radius for the tip.
    const float fFullRadius = fBS2HkScaleSC_bhkCharacterController * afRadius;
    float fRadius = fFullRadius;
    NiPoint3 kTop(arTop.x, arTop.y, arTop.z);
    NiPoint3 kBottom(arBottom.x, arBottom.y, arBottom.z);
    if (abShrinkConvex)
    {
        fRadius -= fDefaultHeightOffsetSC;
        kBottom.z += fDefaultHeightOffsetBS;
        kTop.z -= fDefaultHeightOffsetBS;
    }

    // Two rings of eight vertices, two tips and two duplicate vertices for SIMD alignment.
    const int iNumVertices = 20;
    const int iNumIndices = 80;
    const int iNumFaces = 24;
    const int iSize = hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(
        iNumVertices, iNumFaces, iNumIndices, sizeof(hknpConvexPolytopeShape));
    void* pBuffer = hkMemoryRouter::getInstance().heap().blockAlloc(iSize);
    hknpConvexPolytopeShape* const pShape = new (pBuffer) hknpConvexPolytopeShape(
        iNumVertices, iNumFaces, iNumIndices, 0.05f, sizeof(hknpConvexPolytopeShape));
    pShape->setMemorySizeAndFlags(iSize);
    const float fScale = fBS2HkScaleSC_bhkCharacterController;
    pShape->m_flags = 0x1c3;
    hkRelArray<hkcdVertex>& v = pShape->m_vertices;
    hkRelArray<hkVector4f>& planes = pShape->m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face>& faces = pShape->m_faces;

    // Bottom tip and lower ring.
    hkVector4f temp;
    temp(0) = kBottom.x * fScale;
    temp(1) = kBottom.y * fScale;
    temp(2) = fScale * kBottom.z - fRadius;
    temp(3) = 0.0f;
    v[0] = temp;

    temp(2) += afStepHeight + 0.1f;
    hkVector4f pnt;
    for (int i = 0; i < 8; ++i)
    {
        pnt = temp;
        pnt(0) += fRadius * afRingCos[i];
        pnt(1) += fRadius * afRingSin[i];
        v[1 + i] = pnt;
    }

    for (hkUint8 i = 0; i < 8; ++i)
    {
        const hkUint8 uiCurrent = hkUint8(i + 1);
        const hkUint8 uiNext = hkUint8(uiCurrent % 8 + 1);
        const hkVector4f base = v[0];
        SetFacePlane(planes[i], base, v[uiNext], v[uiCurrent]);
        pShape->accessIndices()[i * 3 + 0] = 0;
        pShape->accessIndices()[i * 3 + 1] = uiNext;
        pShape->accessIndices()[i * 3 + 2] = uiCurrent;
        faces[i].m_firstIndex = hkUint16(i * 3);
        faces[i].m_numIndices = 3;
    }

    // Q14: Scalar XYZ conversion order and the two half-radius steps match the upper ring and cap.
    temp(0) = kTop.x * fScale;
    temp(1) = kTop.y * fScale;
    temp(2) = kTop.z * fScale;
    temp(3) = 0.0f;
    temp(2) += fFullRadius * 0.5f;
    for (int i = 0; i < 8; ++i)
    {
        pnt = temp;
        pnt(0) = fRadius * afRingCos[i];
        pnt(1) = fRadius * afRingSin[i];
        v[9 + i] = pnt;
        v[9 + i].setInt24W(9 + i);
    }

    for (hkUint8 i = 0; i < 8; ++i)
    {
        const hkUint8 uiCurrent = hkUint8(i + 1);
        const hkUint8 uiNext = hkUint8(uiCurrent % 8 + 1);
        const hkVector4f base = v[uiCurrent];
        const hkUint8 uiNextTop = hkUint8(uiNext + 8);
        SetFacePlane(planes[8 + i], base, v[uiNextTop], v[uiCurrent + 8]);
        pShape->accessIndices()[24 + i * 4 + 0] = uiCurrent;
        pShape->accessIndices()[24 + i * 4 + 1] = uiNext;
        pShape->accessIndices()[24 + i * 4 + 2] = uiNextTop;
        pShape->accessIndices()[24 + i * 4 + 3] = hkUint8(uiCurrent + 8);
        faces[8 + i].m_firstIndex = hkUint16(24 + i * 4);
        faces[8 + i].m_numIndices = 4;
    }

    // Upper tip and cap triangles.
    temp(2) += fFullRadius * 0.5f;
    v[17] = temp;

    for (hkUint8 i = 0; i < 8; ++i)
    {
        const hkUint8 uiCurrent = hkUint8(i + 1);
        const hkUint8 uiNextTop = hkUint8(uiCurrent % 8 + 1 + 8);
        const hkVector4f base = v[17];
        SetFacePlane(planes[16 + i], base, v[8 + uiCurrent], v[uiNextTop]);
        pShape->accessIndices()[56 + i * 3 + 0] = 17;
        pShape->accessIndices()[56 + i * 3 + 1] = hkUint8(uiCurrent + 8);
        pShape->accessIndices()[56 + i * 3 + 2] = uiNextTop;
        faces[16 + i].m_firstIndex = hkUint16(56 + i * 3);
        faces[16 + i].m_numIndices = 3;
    }

    v[18] = v[17];
    v[19] = v[17];
    for (int i = 0; i < iNumVertices; ++i)
    {
        v[i].setInt24W(i);
    }

    // Calculate and quantize the face support angles.
    int intIndices[iNumIndices];
    for (int i = 0; i < iNumIndices; ++i)
    {
        intIndices[i] = pShape->accessIndices()[i];
    }
    for (int i = 0; i < iNumFaces; ++i)
    {
        const float fAngle = hknpConvexPolytopeShapeUtils::findFaceSupportAngle(
            faces.begin(), iNumFaces, intIndices, v.begin(), i, pShape->m_planes[i]);
        faces[i].m_minHalfAngle = hkUint8(hkMath::clamp(int(fAngle * 0.5f * 510.0f * 0.31830987f + 0.5f), 0, 255));
    }

    if (pStream->m_end < pStream->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        command->m_commandAndMonitor = "Et";
        command->m_time0 = hkUint32(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(command + 1);
    }
    return pShape;
}
}   // namespace ns_bhkCharacterControllerShapeManager_CreatePencilShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141da3d80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_DamageImpactData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_DamageImpactData(void* apArg1, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apBlock, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_DamageImpactData

// @f4 0x141da3e00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator {


class BSScrapArrayAllocator
{
public:
	ScrapHeap* pScrapHeap;  // 00
	void* pData;       // 08
	uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
	void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
	uint32_t uiSize;
};

// src: PC_PDB_2019 0x141da3e00
template <>
void BSTArray<NiPointer<bhkNPCollisionObject>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
	NiPointer<bhkNPCollisionObject>* pItem = static_cast<NiPointer<bhkNPCollisionObject>*>(pData) + aiStartIndex;
	if (aiCount) {
		size_t i = aiCount;
		do {
			pItem->~NiPointer<bhkNPCollisionObject>();
			++pItem;
		} while (--i);
	}
}
}   // namespace ns_BSTArray_DestructItems_NiPointer_bhkNPCollisionObject_BSScrapArrayAllocator

// @f4 0x141da3ed0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_bhkCharacterController_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_bhkCharacterController_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkCharacterController_2

// @f4 0x141da3f50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_DamageImpactData {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_DamageImpactData(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_DamageImpactData

// @f4 0x141da4480  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DamageImpactData {
template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;   // 10
};
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType EntryType;
    EntryType* GetNewEntry(EntryType* apTable);
    uint32_t uiPad0;        // 00
    uint32_t uiSize;        // 04
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;    // 0c
};
class bhkNPCollisionObject;
struct DamageImpactData;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> >, 8> ImpactTraits;

// src: PC_PDB_2019 0x141da4480
template <>
ImpactTraits::EntryType* BSTScatterTableKernel<ImpactTraits>::GetNewEntry(EntryType* apTable) {
    EntryType* pEntry = 0;
    if (uiFree != 0) {
        const uint32_t uiMask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & uiMask;
            EntryType* p = &apTable[uiLastFree];
            if (!p->pNext)
                pEntry = p;
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DamageImpactData

// @f4 0x141da4880  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_bhkNPCollisionObject_Hash_bhkCharacterController {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_bhkNPCollisionObject_Hash_bhkCharacterController(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkNPCollisionObject_Hash_bhkCharacterController

// @f4 0x141da4900  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_bhkCharacterControllerShapeManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager[];
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDM_InitSDM_bhkCharacterControllerShapeManager()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = bhkCharacterControllerShapeManager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_bhkCharacterControllerShapeManager

// @f4 0x141da4960  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_bhkCharacterControllerShapeManager {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager[];
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
void* bhkCharacterControllerShapeManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_bhkCharacterControllerShapeManager()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = bhkCharacterControllerShapeManager_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkCharacterControllerShapeManager

// @f4 0x141da49c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_InitialReserve {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_hknpBody_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int aiReserveSize)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_hknpBody_BSScrapArrayAllocator_InitialReserve

// @f4 0x141da4a50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_bhkCharacterControllerShapeManager {
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDM_KillSDM_bhkCharacterControllerShapeManager()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager != 0)
    {
        bhkCharacterControllerShapeManager_dtor(BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager);
        BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_bhkCharacterControllerShapeManager

// @f4 0x141da4a80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_bhkCharacterControllerShapeManager {
extern void* BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager;
void bhkCharacterControllerShapeManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_bhkCharacterControllerShapeManager()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager != 0)
    {
        bhkCharacterControllerShapeManager_dtor(BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager);
        BSTSingletonSDMBase_pinstanceS_bhkCharacterControllerShapeManager = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkCharacterControllerShapeManager

// @f4 0x141da4ab0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_DamageImpactData {
// Empty stub: returns immediately without touching any state.
void BSTScatterTableKernel_NoOpFunctor_DamageImpactData() {
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_DamageImpactData

// @f4 0x141da4ac0  bshavok/bhkCharacterController.h:294
namespace ns_bhkCharacterControllerCinfo_QAVObject {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *bhkCharacterControllerCinfo_QAVObject();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::bhkCharacterControllerCinfo_QAVObject()
{
    return form;
}
}   // namespace ns_bhkCharacterControllerCinfo_QAVObject

// @f4 0x141da4ad0  bshavok/bhkCharacterController.h:204
namespace ns_bhkCharacterControllerCinfo_QAcrobatics {
// Unknown class; bhkCharacterControllerCinfo_QAcrobatics returns the float stored at offset 0x20.  src: placeholder
struct bhkCharacterControllerCinfo
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   iColFilter;
    int   unk14;
    int   unk18;
    int   unk1C;
    float fAcrobatics;
    float QAcrobatics();
};

float bhkCharacterControllerCinfo::QAcrobatics()
{
    return fAcrobatics;
}
}   // namespace ns_bhkCharacterControllerCinfo_QAcrobatics

// @f4 0x141da4ae0  bshavok/bhkCharacterController.inl:16
namespace ns_bhkCharacterController_QActorHeight {
struct bhkCharacterController;

struct bhkCharacterController
{
    uint8_t pad0[0x348];
    float fActorHeight; // +0x348
    float QActorHeight();
};


float bhkCharacterController::QActorHeight()
{
    return fActorHeight;
}
}   // namespace ns_bhkCharacterController_QActorHeight

// @f4 0x141da4af0  bshavok/bhkCharacterController.h:320
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    float value;
};
float bhkCharacterControllerCinfo_QActorHeight(const Record* record)
{
    return record->value;
}

// @f4 0x141da4b00  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkCharacterControllerShapeManager_QBuffer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager[];

void* BSTSingletonSDMOpStaticBuffer_bhkCharacterControllerShapeManager_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_bhkCharacterControllerShapeManager;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkCharacterControllerShapeManager_QBuffer

// @f4 0x141da4b10  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer[];

void* BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_hknpBSMoveLimitModifier_QBuffer

// @f4 0x141da4b20  bshavok/bhkCharacterController.inl:116
namespace ns_bhkCharacterController_QBumpedForce {
struct bhkCharacterController;

struct bhkCharacterController
{
    uint8_t pad0[0x398];
    float fBumpedForce; // +0x398
    float QBumpedForce();
};


float bhkCharacterController::QBumpedForce()
{
    return fBumpedForce;
}
}   // namespace ns_bhkCharacterController_QBumpedForce

// @f4 0x141da4b30  bshavok/bhkCharacterController.cpp:673
namespace ns_FindCharacterWorldObjFunctor_QBumper {
class bhkNPCollisionObject;
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class FindCharacterWorldObjFunctor
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * spBumper;

    void * FindCharacterWorldObjFunctor_QBumper();
};

// FindCharacterWorldObjFunctor_QBumper: returns the pointer stored at offset 0x20 of the object.
void * FindCharacterWorldObjFunctor::FindCharacterWorldObjFunctor_QBumper()
{
    return this->spBumper;
}
}   // namespace ns_FindCharacterWorldObjFunctor_QBumper

// @f4 0x141da4b40  bshavok/bhkCharacterController.h:930
namespace ns_bhkCharacterController_QBumperMaterial {
extern unsigned int bhkCharacterController_uiBumperMaterialIDS;
unsigned int bhkCharacterController_QBumperMaterial()
{
    return bhkCharacterController_uiBumperMaterialIDS;
}
}   // namespace ns_bhkCharacterController_QBumperMaterial

// @f4 0x141da4b50  bshavok/bhkCharacterController.h:325
namespace ns_bhkCharacterControllerCinfo_QCalculateRotationCenter {
struct bhkCharacterControllerCinfo;

struct bhkCharacterControllerCinfo
{
    uint8_t pad0[0x97];
    unsigned char bCalculateRotationCenter; // +0x97
    int QCalculateRotationCenter();
};


int bhkCharacterControllerCinfo::QCalculateRotationCenter()
{
    return bCalculateRotationCenter;
}
}   // namespace ns_bhkCharacterControllerCinfo_QCalculateRotationCenter

// @f4 0x141da4b60  bshavok/bhkCharacterController.h:316
namespace ns_bhkCharacterControllerCinfo_QCenter {
// Object whose stored float this getter returns; fields named at their offsets.
struct bhkCharacterControllerCinfo {
    uint64_t unk00;
    uint64_t pObject;
    uint64_t unk10;
    uint64_t pWorld;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spNiShape;
    uint64_t spManager;
    uint64_t unk40;
    float eShapeType;
    float iPriority;
    float fCenter;
    float QCenter() const;
};

static_assert(offsetof(bhkCharacterControllerCinfo, fCenter) == 0x50, "field offset");

// Returns the float stored at offset 0x50.
float bhkCharacterControllerCinfo::QCenter() const
{
    return fCenter;
}
}   // namespace ns_bhkCharacterControllerCinfo_QCenter

// @f4 0x141da4b70  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_uint_float {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_uint_float(void*);

void BSTHashMapBase_QContainsKey_uint_float(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_uint_float(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_uint_float

// @f4 0x141da4b80  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_float_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntryUnsignedFloat {
    uint32_t key;
    uint32_t pad04;
    BSTScatterTableEntryUnsignedFloat* next;
};

struct BSTScatterTableKernelUnsignedFloat {
    uint8_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntryUnsignedFloat* pTerminator;

    bool QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x141da4b80
bool BSTScatterTableKernelUnsignedFloat::QContainsKey(BSTScatterTableEntryUnsignedFloat const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntryUnsignedFloat const* result = 0;
    if (apTable) {
        BSTScatterTableEntryUnsignedFloat const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_float_BSTScatterTableHeapAllocator

// @f4 0x141da4bd0  bscore/BSTScatterTable.h:1138
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry_uint_float_8 {
    uint32_t key;
    float value;
    BSTScatterTableEntry_uint_float_8* next;
};

struct BSTScatterTableBase_uint_float_8 {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_uint_float_8* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_uint_float_8* pTable;

    bool QContainsKeyImpl(const uint32_t& aKey) const;
};

// src: PC_PDB_2019 0x141da4bd0
bool BSTScatterTableBase_uint_float_8::QContainsKeyImpl(const uint32_t& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    BSTScatterTableEntry_uint_float_8* result = nullptr;
    if (pTable) {
        BSTScatterTableEntry_uint_float_8* entry = pTable + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}

// @f4 0x141da4e10  bshavok/bhkCharacterController.h:620
namespace ns_bhkCharacterController_QUseZ {
// src: PC_PDB_2019 0x141da4e10
// bhkCharacterController::QUseZ

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        STATE_DEFAULT = 0,
        STATE_QUERY = 4,
        STATE_LAST = 6
    };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
};

class bhkCharacterController
{
public:
    bool QUseZ() const;

private:
    unsigned char m_state[0x2A0];
    hknpCharacterContext Context;   // 0x2A0
};

bool bhkCharacterController::QUseZ() const
{
    const hknpCharacterState::hknpCharacterStateType state = Context.getState();
    return state >= hknpCharacterState::STATE_QUERY && state <= hknpCharacterState::STATE_LAST;
}
}   // namespace ns_bhkCharacterController_QUseZ

// @f4 0x141da4e30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_DamageImpactData {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class bhkNPCollisionObject;

// src: PC_PDB_2019
struct DamageImpactData;

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<bhkNPCollisionObject*, DamageImpactData*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<bhkNPCollisionObject*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141da4e30
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_DamageImpactData

// @f4 0x141da4f40  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_float_BSTScatterTableBase {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_RemoveAtImpl_float_Iterator(void*, void*);

void* BSTHashMapBase_RemoveAt_float_BSTScatterTableBase(Object* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_float_Iterator(&apArg1->m8, apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_float_BSTScatterTableBase

// @f4 0x141da4f80  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_bhkNPCollisionObject {
extern "C" bool BSTArrayBase_SetAllocSize(void* self, void* functor, unsigned int n, unsigned int allocSize, unsigned int elemSize);
extern "C" char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct Functor
{
    void* m_vtable;
    void* m_owner;
};

class BSTArray
{
public:
    bool SetAllocSize(unsigned int allocSize);
    char m_pad[0x10];
    unsigned int m_size;
};

// src: PC_PDB_2019 0x141da4f80
bool BSTArray::SetAllocSize(unsigned int aiAllocSize)
{
    unsigned int n = m_size;
    void* vt = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    Functor f;
    f.m_vtable = vt;
    f.m_owner = this;
    return BSTArrayBase_SetAllocSize((char*)this + 0x18, &f, n, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_bhkNPCollisionObject

// @f4 0x141da4fd0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_DamageImpactData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141da4fd0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_DamageImpactData(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator

// @f4 0x141da5120  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_DamageImpactData(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_DamageImpactData();  // grows the table
    void BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_DamageImpactData(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_DamageImpactData();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkNPCollisionObject_DamageImpactData_BSTScatterTableHeapAllocator

// @f4 0x141da5290  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpBSMaterial_pushBack {
extern void* hknpBSMaterial_vftable;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry {
    void* vtable;
    uint32_t flags;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct hknpBSMaterialTable {
    void* entries;
    int32_t count;
    uint32_t capacityBits;
};

struct hknpBSMaterial {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

void hkArrayBase_hknpBSMaterial_pushBack(hknpBSMaterialTable* table, void* alloc, hknpBSMaterial* t)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry* entry =
        (hknpBSMaterialEntry*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &hknpBSMaterial_vftable;
        entry->unk10 = t->unk10;
        entry->unk14 = t->unk14;
    }
    table->count++;
}
}   // namespace ns_hkArrayBase_hknpBSMaterial_pushBack

// @f4 0x141da5300  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpShapeInstance_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpShapeInstance_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpShapeInstance_reserve

// @f4 0x141da5510  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterState.h:61
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_enterState() {
}

// @f4 0x141da5520  gamebryo/corelibs/nimain/nismartpointer.h:191
namespace ns_NiPointer_bhkNPCollisionObject_getPtr {
// src: PC_PDB_2019 0x141da5520  bhkNPCollisionObject* NiPointer<bhkNPCollisionObject>::getPtr() const
struct NiPointer_bhkNPCollisionObject_getPtr
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* NiPointer_bhkNPCollisionObject_getPtr::getPtr() const
{
    return ptr;
}
}   // namespace ns_NiPointer_bhkNPCollisionObject_getPtr

// @f4 0x141da5530  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterState.h:64
// Empty stub: returns immediately without touching any state.
void hknpCharacterState_leaveState() {
}

// @f4 0x141da5540  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_pushBack {
extern void* hkContainerHeapAllocator_s_alloc;
extern void* hknpBSMaterial_vftable;

void hkArrayUtil_reserveMore(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry {
    void* vtable;
    uint32_t flags;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct hknpBSMaterialTable {
    void* entries;
    int32_t count;
    uint32_t capacityBits;
};

struct hknpBSMaterial {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

void hkArray_hknpBSMaterial_hkContainerHeapAllocator_pushBack(hknpBSMaterialTable* table, hknpBSMaterial* e)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry* entry =
        (hknpBSMaterialEntry*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &hknpBSMaterial_vftable;
        entry->unk10 = e->unk10;
        entry->unk14 = e->unk14;
    }
    table->count++;
}
}   // namespace ns_hkArray_hknpBSMaterial_hkContainerHeapAllocator_pushBack

// @f4 0x141da55c0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_bhkCharacterState_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class bhkCharacterState
{
public:
    virtual ~bhkCharacterState();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_bhkCharacterState_setAndDontIncrementRefCount(bhkCharacterState** slot, bhkCharacterState* e)
{
    bhkCharacterState* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_bhkCharacterState_setAndDontIncrementRefCount

// @f4 0x141da5630  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_setSize {
// A four-float SIMD vector whose last lane can also hold a packed integer.
union hkVector4f {
    __m128 quad;
    uint32_t lanes[4];
};

// A reference-counted object: the low half of the count word is the reference count, the high half is the
// allocation size (0 for objects that are not reference counted).
struct hknpShape {
    virtual ~hknpShape();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();  // 18

    union {
        long countWord;
        uint16_t countHalves[2];
    } refCount;  // 08
};

// A rotation in three columns and a translation in the fourth.
struct hkTransformf {
    hkVector4f columns[4];
};

// One 128-byte instance: a transform, a scale, the shared shape and two tags.
struct hknpShapeInstance {
    hkTransformf m_transform;        // 00
    hkVector4f m_scale;              // 40
    hknpShape* m_shape;    // 50
    uint16_t m_shapeTag;          // 58
    uint16_t m_destructionTag;    // 5A
    uint8_t padding[30];        // 5C
};

struct MemoryAllocator;

// Success or failure of a storage request.
struct ArrayResult {
    int value;
};

// The allocator arrays of this kind take their storage from.
extern MemoryAllocator hkContainerHeapAllocator_s_alloc;
// The unit-axis vectors (1,0,0,0), (0,1,0,0), (0,0,1,0), (0,0,0,1) and the all-ones vector.
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;

// Grows an array's storage to hold at least count items of itemSize bytes.
void hkArrayUtil_reserve(ArrayResult* result, MemoryAllocator* allocator, void* array, int count, int itemSize);
// Fills count bytes at dest with value.
void hkString_memSet(void* dest, int value, int count);

struct ShapeInstanceArray {
    hknpShapeInstance* data;   // 00
    int size;              // 08
    int capacityAndFlags;  // 0C

    void hkArray_hknpShapeInstance_hkContainerHeapAllocator_setSize(int count);
};

// Resizes the array to count items: releases the shapes of the items past the new end and default-constructs the
// new items.
void ShapeInstanceArray::hkArray_hknpShapeInstance_hkContainerHeapAllocator_setSize(int count)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = 2 * capacity;
        ArrayResult result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, count < doubled ? doubled : count, sizeof(hknpShapeInstance));
    }

    // Items past the new end drop their reference to the shape.
    hknpShapeInstance* removed = data + count;
    for (int i = size - count - 1; i >= 0; --i) {
        hknpShape* shape = removed[i].m_shape;
        if (shape && shape->refCount.countHalves[1] != 0) {
            // Atomically decrements the low 16 bits only; the last reference deletes the shape.
            long oldWord;
            long newWord;
            do {
                oldWord = shape->refCount.countWord;
                newWord = oldWord ^ ((oldWord ^ (oldWord - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&shape->refCount.countWord, newWord, oldWord) != oldWord);
            if ((uint16_t)newWord == 0) {
                shape->DeleteThis();
            }
        }
        removed[i].m_shape = NULL;
    }

    // New items start with an identity transform, unit scale, no shape, invalid tags and the default flags.
    int addCount = count - size;
    hknpShapeInstance* added = data + size;
    for (int i = 0; i < addCount; ++i) {
        hknpShapeInstance* instance = added + i;
        if (instance) {
            __m128 column0 = g_vectorfConstants_29_m128_f32_0;
            __m128 column1 = g_vectorfConstants_30_m128_f32_0;
            __m128 column2 = g_vectorfConstants_31_m128_f32_0;
            __m128 column3 = g_vectorfConstants_32_m128_f32_0;
            instance->m_transform.columns[0].quad = column0;
            instance->m_transform.columns[1].quad = column1;
            instance->m_transform.columns[2].quad = column2;
            instance->m_transform.columns[3].quad = column3;
            instance->m_scale.quad = g_vectorfConstants_3_m128_f32_0;
            hknpShape** shapeSlot = &instance->m_shape;
            *shapeSlot = NULL;
            instance->m_shapeTag = 0xffff;
            instance->m_destructionTag = 0xffff;
            // The flags live in the low 24 bits of the first column's last lane.
            instance->m_transform.columns[0].lanes[3] = 0x3f000040;
            hkString_memSet(instance->padding, 0, sizeof(instance->padding));
        }
    }
    size = count;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_setSize

// @f4 0x142af7b20  bshavok/bhkCharacterController.cpp:1211
namespace ns_init_bhkCharacterController_DownVecSC {
extern __m128 xmm_00000000bf8000000000000000000000;
extern __m128 bhkCharacterController_DownVecSC;

// src: REASONED; Copies the static scalar value.
void init_bhkCharacterController_DownVecSC() {
    bhkCharacterController_DownVecSC = xmm_00000000bf8000000000000000000000;
}
}   // namespace ns_init_bhkCharacterController_DownVecSC

// @f4 0x142af7b30  bshavok/bhkCharacterController.cpp:1210
namespace ns_init_bhkCharacterController_UpVecSC {
extern __m128 xmm_000000003f8000000000000000000000;
extern __m128 bhkCharacterController_UpVecSC;

// src: REASONED; Copies the static scalar value.
void init_bhkCharacterController_UpVecSC() {
    bhkCharacterController_UpVecSC = xmm_000000003f8000000000000000000000;
}
}   // namespace ns_init_bhkCharacterController_UpVecSC

// @f4 0x142af7b40  bshavok/bhkCharacterController.cpp:1213
namespace ns_init_bhkCharacterController_bUseCharacterRBS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bhkCharacterController_bUseCharacterRBS;   // INISetting "bUseCharacterRB:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhkCharacterController_bUseCharacterRBS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharacterRB:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void InitINISetting_bUseCharacterRB_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhkCharacterController_bUseCharacterRBS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bhkCharacterController_bUseCharacterRBS);
}
}   // namespace ns_init_bhkCharacterController_bUseCharacterRBS

// @f4 0x142af7c10  bshavok/bhkCharacterController.cpp:547
namespace ns_init_bhkCharacterControllerCinfo_spDefaultConvexShape {
void atexit_bhkCharacterControllerCinfo_spDefaultConvexShape();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_bhkCharacterControllerCinfo_spDefaultConvexShape()
{
    atexit_atonexit(atexit_bhkCharacterControllerCinfo_spDefaultConvexShape);
}
}   // namespace ns_init_bhkCharacterControllerCinfo_spDefaultConvexShape

// @f4 0x142af7c20  bshavok/bhkCharacterController.cpp:451
extern __m128 xmm_00000000000000003f8000003f800000;
extern __m128 CharNonVertSC;

// src: REASONED; Copies the static scalar value.
void init_CharNonVertSC() {
    CharNonVertSC = xmm_00000000000000003f8000003f800000;
}

// @f4 0x142af7c30  bshavok/bhkCharacterController.cpp:715
namespace ns_init_bAllowCharacterBumper {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAllowCharacterBumper;   // INISetting "bAllowCharacterBumper:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAllowCharacterBumper();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowCharacterBumper:HAVOK": registers it with the INISettingCollection.
// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at bAllowCharacterBumper)
void InitINISetting_bAllowCharacterBumper_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAllowCharacterBumper);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAllowCharacterBumper);
}
}   // namespace ns_init_bAllowCharacterBumper

// @f4 0x142af7c90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterController {
extern float fHk2BSScaleSC_bhkCharacterController;
extern float fBS2HkScaleSC_bhkCharacterController;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterController()
{
    fBS2HkScaleSC_bhkCharacterController = 1.0f / fHk2BSScaleSC_bhkCharacterController;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterController

// @f4 0x142af7cb0  bshavok/bhkCharacterController.cpp:446
namespace ns_init_fCheckDistanceSC {
extern float fBS2HkScaleSC_bhkCharacterController;
extern float fCheckDistanceSC;

// Derives one global setting from another at startup.
void init_fCheckDistanceSC()
{
    fCheckDistanceSC = fBS2HkScaleSC_bhkCharacterController * 32.0f;
}
}   // namespace ns_init_fCheckDistanceSC

// @f4 0x142af7e20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterController {
extern float fBS2HkScaleSC_bhkCharacterController;
extern float vBS2HkScaleSC_bhkCharacterController;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterController;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterController;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterController()
{
	vBS2HkScaleSC_bhkCharacterController = fBS2HkScaleSC_bhkCharacterController;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterController = fBS2HkScaleSC_bhkCharacterController;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterController = fBS2HkScaleSC_bhkCharacterController;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkCharacterController

// @f4 0x142af7e50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkCharacterController {
extern float fHk2BSScaleSC_bhkCharacterController;
extern float vHk2BSScaleSC_bhkCharacterController;
extern float vHk2BSScaleSC_m128_f32_1_bhkCharacterController;
extern float vHk2BSScaleSC_m128_f32_2_bhkCharacterController;

void init_bhkConvert_vHk2BSScaleSC_bhkCharacterController()
{
	vHk2BSScaleSC_bhkCharacterController = fHk2BSScaleSC_bhkCharacterController;
	vHk2BSScaleSC_m128_f32_1_bhkCharacterController = fHk2BSScaleSC_bhkCharacterController;
	vHk2BSScaleSC_m128_f32_2_bhkCharacterController = fHk2BSScaleSC_bhkCharacterController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkCharacterController

// @f4 0x142bfff20
namespace ns_atexit_bhkCharacterController_bUseCharacterRBS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhkCharacterController_bUseCharacterRBS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at bhkCharacterController_bUseCharacterRBS)
void DestroyINISetting_bUseCharacterRB_HAVOK()
{
	bhkCharacterController_bUseCharacterRBS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkCharacterController_bUseCharacterRBS));
	Setting_dtor(&bhkCharacterController_bUseCharacterRBS);
}
}   // namespace ns_atexit_bhkCharacterController_bUseCharacterRBS

// @f4 0x142bfff60
namespace ns_atexit_bhkCharacterController_fCharControllerWarpDistSqr {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhkCharacterController_fCharControllerWarpDistSqr;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fCharControllerWarpDistSqr:HAVOK" (the key of the setting at bhkCharacterController_fCharControllerWarpDistSqr)
void DestroyINISetting_fCharControllerWarpDistSqr_HAVOK()
{
	bhkCharacterController_fCharControllerWarpDistSqr = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkCharacterController_fCharControllerWarpDistSqr));
	Setting_dtor(&bhkCharacterController_fCharControllerWarpDistSqr);
}
}   // namespace ns_atexit_bhkCharacterController_fCharControllerWarpDistSqr

// @f4 0x142bfffa0
namespace ns_atexit_bhkCharacterControllerCinfo_spDefaultConvexShape {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* bhkCharacterControllerCinfo_spDefaultConvexShape;

// Releases the reference held at 0x146543e10 and clears it.
void atexit_bhkCharacterControllerCinfo_spDefaultConvexShape()
{
    if (bhkCharacterControllerCinfo_spDefaultConvexShape) {
        bhkCharacterControllerCinfo_spDefaultConvexShape->RemoveReference();
    }
    bhkCharacterControllerCinfo_spDefaultConvexShape = 0;
}
}   // namespace ns_atexit_bhkCharacterControllerCinfo_spDefaultConvexShape

// @f4 0x142c00000
namespace ns_atexit_bhkCharacterController_InitSDM_BumperMaterialName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BumperMaterialName;
void BSFixedString_dtor(void *object);

void atexit_bhkCharacterController_InitSDM_BumperMaterialName() { BSFixedString_dtor(&BumperMaterialName); }
}   // namespace ns_atexit_bhkCharacterController_InitSDM_BumperMaterialName

// @f4 0x142c00010
namespace ns_atexit_bAllowCharacterBumper {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bAllowCharacterBumper;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at bAllowCharacterBumper)
void DestroyINISetting_bAllowCharacterBumper_HAVOK()
{
	bAllowCharacterBumper = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAllowCharacterBumper));
	Setting_dtor(&bAllowCharacterBumper);
}
}   // namespace ns_atexit_bAllowCharacterBumper

// @f4 0x142c00050
namespace ns_atexit_fGoodPosCastCheckDepthS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fGoodPosCastCheckDepthS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGoodPosCastCheckDepth:HAVOK" (the key of the setting at fGoodPosCastCheckDepthS)
void DestroyINISetting_fGoodPosCastCheckDepth_HAVOK()
{
	fGoodPosCastCheckDepthS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fGoodPosCastCheckDepthS));
	Setting_dtor(&fGoodPosCastCheckDepthS);
}
}   // namespace ns_atexit_fGoodPosCastCheckDepthS

// @f4 0x142c00090
namespace ns_atexit_fGoodPosCheckDepthS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fGoodPosCheckDepthS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGoodPosCheckDepth:HAVOK" (the key of the setting at fGoodPosCheckDepthS)
void DestroyINISetting_fGoodPosCheckDepth_HAVOK()
{
	fGoodPosCheckDepthS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fGoodPosCheckDepthS));
	Setting_dtor(&fGoodPosCheckDepthS);
}
}   // namespace ns_atexit_fGoodPosCheckDepthS

// @f4 0x142c000d0
namespace ns_atexit_fStepHeightModifier {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fStepHeightModifier;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fStepHeightModifier:HAVOK" (the key of the setting at fStepHeightModifier)
void DestroyINISetting_fStepHeightModifier_HAVOK()
{
	fStepHeightModifier = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fStepHeightModifier));
	Setting_dtor(&fStepHeightModifier);
}
}   // namespace ns_atexit_fStepHeightModifier
