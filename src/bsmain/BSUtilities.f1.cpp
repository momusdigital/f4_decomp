// Functions of bsmain/BSUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3A.h"
#include <xmmintrin.h>

// @f4 0x141c93b60  bsmain/BSUtilities.cpp:207
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;
extern __m128 DirectX_g_XMIdentityR3;

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

struct NiPoint4 {
    union {
        __m128 v;
        float xyz[4];
    };

    __m128 get() const { return _mm_load_ps(xyz); }
    void put(__m128 value) { v = value; }
    NiPoint4 &normalize() {
        __m128 direction = get();
        PackedFloat4 squares = _mm_mul_ps(direction, direction);
        PackedFloat4 yz = permute<0x99>(squares);
        PackedFloat4 sum = _mm_add_ss(squares, yz);
        sum = _mm_add_ss(sum, permute<0x55>(yz));
        __m128 length = _mm_sqrt_ps(permute<0>(sum));
        __m128 unit = _mm_div_ps(direction, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        unit = _mm_and_ps(unit, nonzero);
        v = _mm_and_ps(unit, finite);
        return *this;
    }
    NiPoint4 crossFrom(const NiPoint4 &other) const {
        __m128 byzx = permute<0xc9>(other.v);
        __m128 azxy = permute<0xd2>(v);
        __m128 ayzx = permute<0xd2>(azxy);
        __m128 bzxy = permute<0xc9>(byzx);
        __m128 positive = _mm_mul_ps(azxy, byzx);
        __m128 negative = _mm_mul_ps(ayzx, bzxy);
        NiPoint4 result;
        result.v = _mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3);
        return result;
    }
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};

class BSUtilities {
public:
    static void GetRotationZToVector(const NiPoint3A& arVector, NiMatrix3& arRotation);
};

// src: PC_PDB_2019 0x141c93b60
void BSUtilities::GetRotationZToVector(const NiPoint3A& apVector, NiMatrix3& arResult) {
    const NiPoint4 &input = reinterpret_cast<const NiPoint4&>(apVector);
    NiPoint4 *axes = arResult.entry;
    NiPoint4 T[2];
    NiPoint4 &normal = T[0];
    NiPoint4 &tangent = T[1];
    NiPoint4 unit = input;
    unit.normalize();
    __m128 reversed = _mm_sub_ps(_mm_setzero_ps(), unit.get());
    _mm_store_ps(normal.xyz, unit.v);
    tangent.put(_mm_max_ps(_mm_move_ss(reversed, reversed), unit.get()));
    if (!(tangent.xyz[0] > tangent.xyz[1]) && !(tangent.xyz[0] > tangent.xyz[2])) {
        tangent.xyz[0] = 0.0f;
        tangent.xyz[1] = -normal.xyz[2];
        tangent.xyz[2] = normal.xyz[1];
    } else if (!(tangent.xyz[1] > tangent.xyz[0]) && !(tangent.xyz[1] > tangent.xyz[2])) {
        tangent.xyz[0] = -normal.xyz[2];
        tangent.xyz[1] = 0.0f;
        tangent.xyz[2] = normal.xyz[0];
    } else {
        tangent.xyz[0] = -normal.xyz[1];
        tangent.xyz[1] = normal.xyz[0];
        tangent.xyz[2] = 0.0f;
    }
    // Complete the orthonormal frame from the least-aligned coordinate axis.
    tangent.normalize();
    NiPoint4 side = unit.crossFrom(tangent);
    side.normalize();
    NiPoint4 up = unit.crossFrom(side);
    up.normalize();
    __m128 r0 = up.get();
    __m128 r1 = side.get();
    __m128 r2 = unit.get();
    __m128 r3 = DirectX_g_XMIdentityR3;
    __m128 t1 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 t3 = _mm_shuffle_ps(r0, r1, 0xee);
    __m128 t2 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 t4 = _mm_shuffle_ps(r2, r3, 0xee);
    axes[0].v = _mm_shuffle_ps(t1, t2, 0x88);
    axes[1].v = _mm_shuffle_ps(t1, t2, 0xdd);
    axes[2].v = _mm_shuffle_ps(t3, t4, 0x88);
}
