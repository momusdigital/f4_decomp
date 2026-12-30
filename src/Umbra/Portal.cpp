// Functions of Umbra/Portal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include <algorithm>
#include <string.h>
#include <float.h>

// @f4 0x1428a5de0
namespace ns_Umbra_Portal_getMinMax_Umbra_Vector3 {
// Packed blend weights for a compressed pair of transforms (reasoned name).
struct PackedBlendWeights {
    uint32_t header;     // top bits select the first axis
    uint16_t baseWeight;
    uint16_t pad6;
    uint32_t weightsLow;
    uint32_t weightsHigh;
};

extern __m128 Umbra_g_intScale;
extern float real_3f800000;

// Blends two float triples with packed weights, writing the two offset results.
void Umbra_Portal_getMinMax_Umbra_Vector3(const PackedBlendWeights* packed, const float* from, const float* to, float offset,
                   float* outMinus, float* outPlus)
{
    __declspec(align(16)) float cleared[4];
    _mm_store_ps(cleared, _mm_setzero_ps());
    const float step = offset;
    int a = (int)(packed->header >> 29 & 6) >> 1;
    _mm_store_ss(&offset, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed->baseWeight)), Umbra_g_intScale));
    __m128 w = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(packed->weightsHigh & 0xffff, packed->weightsHigh >> 16, packed->weightsLow & 0xffff, packed->weightsLow >> 16)), Umbra_g_intScale);
    const float one = real_3f800000;
    float base = offset;
    float r = (one - base) * from[a] + base * to[a];
    outPlus[a] = r;
    outMinus[a] = r;

    int b = (a + 1) % 3;
    int c = (b + 1) % 3;
    int idx = a;
    for (int k = 0; k < 2; k++) {
        idx = (idx + 1) % 3;
        float lo = w.m128_f32[2 * k];
        float hi = w.m128_f32[2 * k + 1];
        outMinus[idx] = (one - lo) * from[idx] + lo * to[idx] - step;
        outPlus[idx] = (one - hi) * from[idx] + hi * to[idx] + step;
    }
}
}   // namespace ns_Umbra_Portal_getMinMax_Umbra_Vector3

// @f4 0x1428aeda0
namespace ns_Umbra_Portal_getTargetCluster {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt0By3FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[0]) & 0x3ffffff;
}
}   // namespace ns_Umbra_Portal_getTargetCluster

// @f4 0x1428aedd0
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt0By3FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[0]) & 0x3ffffff;
}

// @f4 0x1428aef30
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt8ByFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[2]) & 0xfff;
}

// @f4 0x1428aef40
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightDwordAt8ByC(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[2]) >> 0xc;
}

// @f4 0x1428aef50
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAtCByFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[3]) & 0xfff;
}

// @f4 0x1428e4310
namespace ns_Umbra_Portal_getQuad_Vector3 {
struct QuadPoint {
    float coord[3];

    QuadPoint& operator=(const QuadPoint& other) {
        coord[0] = other.coord[0];
        coord[1] = other.coord[1];
        coord[2] = other.coord[2];
        return *this;
    }
};

struct QuadWeights {
    __m128 values;

    QuadWeights() {
        _mm_store_ps(values.m128_f32, _mm_setzero_ps());
    }
};

struct PackedQuad {
    unsigned entry : 29;
    unsigned face : 3;
    unsigned short plane;
    unsigned short reserved;
    unsigned minWeights;
    unsigned maxWeights;
};

extern __m128 Umbra_g_intScale;

static float interpolate(float low, float high, float weight) {
    return (1.0f - weight) * low + weight * high;
}

void Umbra_Portal_getQuad_Vector3(const PackedQuad& packed, const QuadPoint& low, const QuadPoint& high,
                   float margin, QuadPoint& first, QuadPoint& second, QuadPoint& third, QuadPoint& fourth) {
    QuadWeights weights;
    float t;
    int axis = (int(packed.face) & 6) / 2;
    const __m128 plane = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed.plane)), Umbra_g_intScale);
    _mm_store_ss(&t, plane);
    const unsigned lower = packed.minWeights;
    const unsigned upper = packed.maxWeights;
    const __m128i quantized = _mm_set_epi32(upper & 0xffff, upper >> 16, lower & 0xffff, lower >> 16);
    weights.values = _mm_mul_ps(_mm_cvtepi32_ps(quantized), Umbra_g_intScale);
    first.coord[axis] = third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], t);
    axis = (axis + 1) % 3;
    first.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[0]) - margin;
    third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[1]) + margin;
    axis = (axis + 1) % 3;
    first.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[2]) - margin;
    third.coord[axis] = interpolate(low.coord[axis], high.coord[axis], weights.values.m128_f32[3]) + margin;

    const int face = packed.face;
    const int middle = ((face >> 1) + 1) % 3;
    const int last = ((face >> 1) + 2) % 3;
    second = first;
    second.coord[last] = third.coord[last];
    fourth = first;
    fourth.coord[middle] = third.coord[middle];
}
}   // namespace ns_Umbra_Portal_getQuad_Vector3

// @f4 0x14290a130
struct Node
{
    uint32_t bits;              // 0x00 (split axis * 2 in bits 29..31)
    uint32_t split : 16;        // 0x04
    uint32_t extra : 16;
    uint16_t lo1;               // 0x08
    uint16_t hi1;               // 0x0a
    uint16_t lo2;               // 0x0c
    uint16_t hi2;               // 0x0e
};

void Umbra_Portal_getIntMinMax_Umbra_Vector4i(const Node* node, int* hi, int* lo)
{
    int axis = (int)((node->bits >> 29) & 6) / 2;
    hi[axis] = lo[axis] = node->split;
    int axis1 = (1 << axis) & 3;
    hi[axis1] = node->hi1;
    lo[axis1] = node->lo1;
    int axis2 = (1 << axis1) & 3;
    hi[axis2] = node->hi2;
    lo[axis2] = node->lo2;
}

// @f4 0x14290a1c0
namespace ns_Umbra_Portal_getMinMax_Umbra_Vector4 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Packed blend weights for a compressed pair of transforms (reasoned name).
struct PackedBlendWeights {
    uint32_t header;     // top bits select the first axis
    uint16_t baseWeight;
    uint16_t pad6;
    uint32_t weightsLow;
    uint32_t weightsHigh;
};

extern __m128 Umbra_g_intScale;
extern float real_3f800000;

// Blends two float triples with packed weights, writing the two offset results.
void Umbra_Portal_getMinMax_Umbra_Vector4(const PackedBlendWeights* packed, const float* from, const float* to, float offset,
                   float* outMinus, float* outPlus)
{
    __declspec(align(16)) float cleared[4];
    _mm_store_ps(cleared, _mm_setzero_ps());
    const float step = offset;
    int a = (int)(packed->header >> 29 & 6) >> 1;
    _mm_store_ss(&offset, _mm_mul_ps(_mm_cvtepi32_ps(_mm_set1_epi32(packed->baseWeight)), Umbra_g_intScale));
    __m128 w = _mm_mul_ps(_mm_cvtepi32_ps(_mm_set_epi32(packed->weightsHigh & 0xffff, packed->weightsHigh >> 16, packed->weightsLow & 0xffff, packed->weightsLow >> 16)), Umbra_g_intScale);
    const float one = real_3f800000;
    float base = offset;
    float r = (one - base) * from[a] + base * to[a];
    outPlus[a] = r;
    outMinus[a] = r;

    int b = (a + 1) % 3;
    int c = (b + 1) % 3;
    int idx = a;
    for (int k = 0; k < 2; k++) {
        idx = (idx + 1) % 3;
        float lo = w.m128_f32[2 * k];
        float hi = w.m128_f32[2 * k + 1];
        outMinus[idx] = (one - lo) * from[idx] + lo * to[idx] - step;
        outPlus[idx] = (one - hi) * from[idx] + hi * to[idx] + step;
    }
}
}   // namespace ns_Umbra_Portal_getMinMax_Umbra_Vector4
