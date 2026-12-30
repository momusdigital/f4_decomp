// Functions of Umbra/Transformer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <immintrin.h>
#include <algorithm>
#include "BSTArray.h"
#include <math.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1428a8660
void UmbraMatrix4x4SetIdentity(float* matrix);

struct UmbraVector3
{
    float x;
    float y;
    float z;
};

struct SlotPair
{
    void* first;
    void* second;
};

struct UmbraTransformState
{
    float worldToCamera[16];
    float cameraToClip[16];
    SlotPair slots[22];
    uint8_t unk1E0[0x2c0];
    void* unk4A0;
    uint32_t unk4A8;
    uint8_t unk4AC[0xc4];
    void* unk570;
    void* unk578;

    void Umbra_Transformer_init(void* source, const UmbraVector3& scale, int a, int b, int c);
    UmbraTransformState* Umbra_Transformer_ctor_ImpCameraTransform(void* source, float scale, int a, int b, int c);
};

UmbraTransformState* UmbraTransformState::Umbra_Transformer_ctor_ImpCameraTransform(void* source, float scale, int a, int b, int c)
{
    UmbraMatrix4x4SetIdentity(worldToCamera);
    UmbraMatrix4x4SetIdentity(cameraToClip);
    int remaining = 21;
    int i = 0;
    do
    {
        slots[i].first = 0;
        slots[i].second = 0;
        ++i;
    } while (--remaining >= 0);
    unk4A0 = 0;
    unk4A8 = 0;
    unk570 = 0;
    unk578 = 0;
    UmbraVector3 extent;
    extent.x = scale;
    extent.y = scale;
    extent.z = scale;
    Umbra_Transformer_init(source, extent, a, b, c);
    return this;
}

// @f4 0x1428a8720
// src: PC_PDB_2019 0x1428a8720 (declaration types; members are read and written at byte offsets)

void Umbra_Matrix4x4_ident(uint8_t*);

uint64_t Umbra_Transformer_ctor(uint64_t a0)
{
    uint64_t v0;
    uint32_t v1;
    Umbra_Matrix4x4_ident((uint8_t*)a0);
    Umbra_Matrix4x4_ident((uint8_t*)(a0 + (uint64_t)0x40));
    v1 = 0x15;
    v0 = (a0 + (uint64_t)0x88);
    do {
        *(uint64_t*)((uint8_t*)(uint8_t*)v0 - 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)v0) = (uint64_t)0;
        v0 = (v0 + (uint64_t)0x10);
        v1 = (v1 - 1);
    } while (((int32_t)v1 >= 0));
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x4a0) = (uint64_t)0;
    ((uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x4a8))[0] = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x570) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x578) = (uint64_t)0;
    return a0;
}

// @f4 0x1428a9580
namespace ns_Umbra_Transformer_operator_assign {
struct ChannelValues {
  float x, y, z, w;
};

struct MatrixBlock {
  float m[16];
  MatrixBlock &operator=(const MatrixBlock &other) {
    const float *src = other.m;
    float *dst = m;
    for (size_t i = 0; i < 16; ++i)
      dst[i] = src[i];
    return *this;
  }
};
struct Weight {
  float value;
};
struct RenderStateBlock {
  MatrixBlock firstMatrix, secondMatrix;
  ChannelValues channels[22];
  __m128 vectors[22], secondaryVectors[22];
  float x, y, z, w, scale;
  bool enabled;
  __m128 direction;
  bool active;
  Weight weights[22];
  __m128 axisX, axisY, axisZ;
  bool flagsA, flagsB;
  __declspec(align(16)) float tailX;
  float tailY, tailZ, tailW, tailScale, tailBias, tailLimit;
  RenderStateBlock &operator=(const RenderStateBlock &source);
};

// src: reasoned from the render-state copies in the caller
RenderStateBlock &RenderStateBlock::operator=(const RenderStateBlock &source) {
  firstMatrix = source.firstMatrix;
  secondMatrix = source.secondMatrix;
  for (size_t i = 0; i < 22; ++i)
    channels[i] = source.channels[i];
  for (size_t i = 0; i < 22; ++i)
    vectors[i] = source.vectors[i];
  for (size_t i = 0; i < 22; ++i)
    secondaryVectors[i] = source.secondaryVectors[i];
  x = source.x;
  y = source.y;
  z = source.z;
  w = source.w;
  scale = source.scale;
  enabled = source.enabled;
  direction = source.direction;
  active = source.active;
  for (size_t i = 0; i < 22; ++i)
    weights[i] = source.weights[i];
  axisX = source.axisX;
  axisY = source.axisY;
  axisZ = source.axisZ;
  flagsA = source.flagsA;
  flagsB = source.flagsB;
  tailX = source.tailX;
  tailY = source.tailY;
  tailZ = source.tailZ;
  tailW = source.tailW;
  tailScale = source.tailScale;
  tailBias = source.tailBias;
  tailLimit = source.tailLimit;
  return *this;
}
}   // namespace ns_Umbra_Transformer_operator_assign

// @f4 0x1428ac0d0
void Umbra_Transformer_computeActivePlaneSet_2(void* a, void* b, int mode, __m128 first, __m128 second);

// Runs Umbra_Transformer_computeActivePlaneSet_2 in mode 0 with the two vectors.
void Umbra_Transformer_computeActivePlaneSet(void* a, void* b, __m128 first, __m128 second)
{
    Umbra_Transformer_computeActivePlaneSet_2(a, b, 0, first, second);
}

// @f4 0x1428ac850
namespace ns_Umbra_Transformer_frustumTestBounds_ActivePlaneSet {
struct PlaneSelection {
  int count;
  int indices[22];
};

struct CullingVolume {
  float transforms[2][16];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  int planeData[3];
  int activeCount;
  int selectionData[9];
  int activePlanes[22];
  __m128 boundsMin, boundsMax;

  __m128 sampleProduct(int id, __m128 lo, __m128 hi) const {
    __m128 mask = positiveCornerMasks[id];
    __m128 corner = _mm_or_ps(_mm_andnot_ps(mask, lo), _mm_and_ps(mask, hi));
    return _mm_mul_ps(corner, equations[id]);
  }
  struct PlaneGroup {
    __m128 samples[4];
  };
  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
};

bool Umbra_Transformer_frustumTestBounds_ActivePlaneSet(const CullingVolume &volume, const PlaneSelection *selection,
                   const __m128 &lowArg, const __m128 &highArg) {
  int count = volume.activeCount;
  const int *indices = volume.activePlanes;
  if (selection) {
    count = selection->count;
    indices = selection->indices;
  }
  if (!count)
    return true;
  const __m128 low = lowArg, high = highArg;
  const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
  const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
  const __m128 outside = _mm_or_ps(hi, lo);
  __m128 minimum = _mm_setzero_ps();
  while (count >= 4) {
    const int aIndex = indices[0];
    const int bIndex = indices[1];
    const int cIndex = indices[2];
    const int dIndex = indices[3];
    indices += 4;
    CullingVolume::PlaneGroup group;
    group.samples[0] = volume.sampleProduct(aIndex, low, high);
    group.samples[1] = volume.sampleProduct(bIndex, low, high);
    group.samples[2] = volume.sampleProduct(cIndex, low, high);
    group.samples[3] = volume.sampleProduct(dIndex, low, high);
    const __m128 a = volume.sum(group.samples[0]);
    const __m128 b = volume.sum(group.samples[1]);
    const __m128 c = volume.sum(group.samples[2]);
    const __m128 d = volume.sum(group.samples[3]);
    minimum =
        _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
    count -= 4;
  }
  switch (count) {
  case 3: {
    const int index = *indices;
    ++indices;
    const __m128 sign = volume.positiveCornerMasks[index];
    const __m128 corner =
        _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
    const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
    minimum = _mm_min_ps(minimum, volume.sum(product));
  }
  case 2: {
    const int index = *indices;
    ++indices;
    const __m128 sign = volume.positiveCornerMasks[index];
    const __m128 corner =
        _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
    const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
    minimum = _mm_min_ps(minimum, volume.sum(product));
  }
  case 1: {
    const int index = *indices;
    const __m128 sign = volume.positiveCornerMasks[index];
    const __m128 corner =
        _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
    const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
    minimum = _mm_min_ps(minimum, volume.sum(product));
  }
  }
  return !_mm_movemask_ps(
      _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside));
}
}   // namespace ns_Umbra_Transformer_frustumTestBounds_ActivePlaneSet

// @f4 0x1428acba0
namespace ns_Umbra_Transformer_frustumTestBounds {
namespace Umbra {
struct ActivePlaneSet {
    int count;
    int indices[22];
};

struct CullingVolume {
    float transforms[2][16];
    float planeCoefficients[22][4];
    __m128 equations[22];
    __m128 positiveCornerMasks[22];
    int planeData[3];
    int activeCount;
    int selectionData[9];
    int activePlanes[22];
    __m128 boundsMin, boundsMax;

    static __m128 sum(__m128 product) {
        const __m128 x = _mm_shuffle_ps(product, product, 0);
        const __m128 y = _mm_shuffle_ps(product, product, 0x55);
        const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
        const __m128 w = _mm_shuffle_ps(product, product, 0xff);
        return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
    }
    static __m128 choose(__m128 sign, __m128 low, __m128 high) {
        return _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
    }
    static __m128 dot(__m128 a, __m128 b) {
        return sum(_mm_mul_ps(a, b));
    }
};

class ImpShadowCuller {
public:
    __forceinline bool testActivePlanes(__m128 low, __m128 high, ActivePlaneSet *selection) const {
    const CullingVolume &volume = cullingVolume;
    int count = volume.activeCount;
    const int *indices = volume.activePlanes;
    const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
    const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
    if (!count)
        return true;
    const __m128 outside = _mm_or_ps(hi, lo);
    __m128 minimum = _mm_setzero_ps();
    while (count >= 4) {
        const int aIndex = indices[0];
        const int bIndex = indices[1];
        const int cIndex = indices[2];
        const int dIndex = indices[3];
        indices += 4;
        const __m128 aMask = volume.positiveCornerMasks[aIndex];
        const __m128 a = volume.dot(volume.choose(aMask, low, high), volume.equations[aIndex]);
        const __m128 bMask = volume.positiveCornerMasks[bIndex];
        const __m128 b = volume.dot(volume.choose(bMask, low, high), volume.equations[bIndex]);
        const __m128 cMask = volume.positiveCornerMasks[cIndex];
        const __m128 c = volume.dot(volume.choose(cMask, low, high), volume.equations[cIndex]);
        const __m128 dMask = volume.positiveCornerMasks[dIndex];
        const __m128 d = volume.dot(volume.choose(dMask, low, high), volume.equations[dIndex]);
        minimum = _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
        count -= 4;
    }
    switch (count) {
    case 3: {
        const int index = *indices;
        ++indices;
        const __m128 sign = volume.positiveCornerMasks[index];
        const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
        const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
        minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 2: {
        const int index = *indices;
        ++indices;
        const __m128 sign = volume.positiveCornerMasks[index];
        const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
        const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
        minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 1: {
        const int index = *indices;
        const __m128 sign = volume.positiveCornerMasks[index];
        const __m128 corner = _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
        const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
        minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    }
    return static_cast<bool>(_mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)) ==
                              0);
}
    bool Umbra_Transformer_frustumTestBounds(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const;
    CullingVolume cullingVolume;
};

// src: PDB 1.10.155
bool ImpShadowCuller::Umbra_Transformer_frustumTestBounds(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const {
    return testActivePlanes(lowArg, highArg, selection);
}
}
}   // namespace ns_Umbra_Transformer_frustumTestBounds

// @f4 0x1428acef0
void Umbra_Transformer_frustumTestBoundsFully_ActivePlaneSet(void* object, int index, __m128 a, __m128 b);

// Forwards two vectors by value with index 0.
void Umbra_Transformer_frustumTestBoundsFully(void* object, const __m128& a, const __m128& b)
{
    Umbra_Transformer_frustumTestBoundsFully_ActivePlaneSet(object, 0, a, b);
}

// @f4 0x1428aede0
namespace ns_Umbra_Transformer_getThreadId {
struct Obj {
    char m_pad_0x0[0x580];
    int m_value;
};

int Umbra_Transformer_getThreadId(Obj* self) { return self->m_value; }
}   // namespace ns_Umbra_Transformer_getThreadId

// @f4 0x1428af050
void* Umbra_Transformer_getWorldToClip(void* self) {
    return self;
}

// @f4 0x1428af070
namespace ns_Umbra_Transformer_getXSplits {
struct Obj {
    char m_pad_0x0[0x588];
    int m_value;
};

int Umbra_Transformer_getXSplits(Obj* self) { return self->m_value; }
}   // namespace ns_Umbra_Transformer_getXSplits

// @f4 0x1428b9130
namespace ns_Umbra_Transformer_transformBox_m128i {
extern "C" {
extern __declspec(align(16)) const float xmm_3f8000003f8000003f8000003f800000[4], xmm_42000000420000004200000042000000[4],
    xmm_4203ffff4203ffff4200000042000000[4];
extern const __m128i xmm_80000000800000008000000080000000, xmm_0000000000000000ffffffffffffffff;
}
namespace Umbra {
class Vector4i {
public:
  __m128i lanes;
};

class Transformer {
  __m128 matrix[4];
  __declspec(align(16)) float clipColumns[4][4];

public:
  void transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax, bool clipNear,
                    const Vector4i &scissor, float &area) const;
};

static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}

static __forceinline void inverseWeights(const __m128 &w, const __m128 &farW,
                                         __m128 &invW, __m128 &invFarW) {
  const __m128 &nearZero = _mm_cmpeq_ps(_mm_setzero_ps(), w);
  invW = _mm_rcp_ps(_mm_or_ps(
      _mm_and_ps(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
      _mm_andnot_ps(nearZero, w)));
  const __m128 farZero = _mm_cmpeq_ps(_mm_setzero_ps(), farW);
  invFarW = _mm_rcp_ps(select(farZero, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000), farW));
}

static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
  return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}

static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
  return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}

// src: TWIN Umbra::Transformer::transformBox
void Transformer::transformBox(Vector4i &rect, __m128 boxMin, __m128 boxMax,
                               bool clipNear, const Vector4i &scissor,
                               float &area) const {
  const __m128 extent = _mm_sub_ps(boxMax, boxMin);
  const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0),
                               _mm_load_ps(clipColumns[0]));
  const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55),
                               _mm_load_ps(clipColumns[1]));
  const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa),
                               _mm_load_ps(clipColumns[2]));
  __m128 origin = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa),
                                        _mm_load_ps(clipColumns[2])),
                             _mm_load_ps(clipColumns[3]));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55),
                                         _mm_load_ps(clipColumns[1])));
  origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0),
                                         _mm_load_ps(clipColumns[0])));

  const __m128 right = _mm_add_ps(dx, origin);
  const __m128 diagonal = _mm_add_ps(right, dy);
  const __m128 top = _mm_add_ps(origin, dy);
  const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
  const __m128 lowB = _mm_unpacklo_ps(right, top);
  const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
  const __m128 highB = _mm_unpackhi_ps(right, top);
  const __m128 x = _mm_unpacklo_ps(lowA, lowB);
  const __m128 y = _mm_unpackhi_ps(lowA, lowB);
  const __m128 w = _mm_unpackhi_ps(highA, highB);
  const __m128 farX = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0), x);
  const __m128 farY = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0x55), y);
  const __m128 farW = _mm_add_ps(_mm_shuffle_ps(dz, dz, 0xff), w);

  __m128 invW, invFarW;
  inverseWeights(w, farW, invW, invFarW);
  const __m128 px = _mm_mul_ps(invW, x);
  const __m128 py = _mm_mul_ps(invW, y);
  const __m128 fx = _mm_mul_ps(invFarW, farX);
  const __m128 fy = _mm_mul_ps(invFarW, farY);

  __m128 lower, upper;
  if (clipNear &&
      _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
    const __m128 &nxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), x);
    const __m128 nxBelow = _mm_cmplt_ps(x, w);
    const __m128 &nyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), y);
    const __m128 nyBelow = _mm_cmplt_ps(y, w);
    const __m128 &fxAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
        farX);
    const __m128 fxBelow = _mm_cmplt_ps(farX, farW);
    const __m128 &fyAbove = _mm_cmplt_ps(
        _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
        farY);
    const __m128 fyBelow = _mm_cmplt_ps(farY, farW);
    const __m128 nxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), x),
        nxBelow);
    const __m128 nyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w), y),
        nyBelow);
    const __m128 fxInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
            farX),
        fxBelow);
    const __m128 fyInside = _mm_and_ps(
        _mm_cmplt_ps(
            _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW),
            farY),
        fyBelow);
    const __m128 nxLo =
        select(nxAbove, select(nxInside, px, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    const __m128 nyLo =
        select(nyAbove, select(nyInside, py, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    const __m128 fxLo =
        select(fxAbove, select(fxInside, fx, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    const __m128 fyLo =
        select(fyAbove, select(fyInside, fy, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)),
               _mm_set1_ps(-1.0f));
    lower = minimumXY(_mm_min_ps(nxLo, fxLo), _mm_min_ps(nyLo, fyLo));
    const __m128 nxHi =
        select(nxBelow, select(nxInside, px, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    const __m128 nyHi =
        select(nyBelow, select(nyInside, py, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    const __m128 fxHi =
        select(fxBelow, select(fxInside, fx, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    const __m128 fyHi =
        select(fyBelow, select(fyInside, fy, _mm_set1_ps(-1.0f)),
               _mm_load_ps(xmm_3f8000003f8000003f8000003f800000));
    upper = maximumXY(_mm_max_ps(nxHi, fxHi), _mm_max_ps(nyHi, fyHi));
  } else {
    lower = minimumXY(_mm_min_ps(px, fx), _mm_min_ps(py, fy));
    upper = maximumXY(_mm_max_ps(px, fx), _mm_max_ps(py, fy));
  }

  lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
  upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
  const __m128 limits = _mm_movelh_ps(lower, upper);
  const __m128 normalized = _mm_max_ps(
      _mm_min_ps(limits, _mm_load_ps(xmm_3f8000003f8000003f8000003f800000)), _mm_set1_ps(-1.0f));
  const __m128 size =
      _mm_sub_ps(_mm_movehl_ps(normalized, normalized), normalized);
  _mm_store_ss(&area, _mm_mul_ps(_mm_shuffle_ps(size, size, 0x55), size));
  area *= 0.25f;

  const __m128i &bounds = _mm_load_si128(&scissor.lanes);
  const __m128i screen = _mm_cvttps_epi32(
      _mm_add_ps(_mm_mul_ps(_mm_load_ps(xmm_42000000420000004200000042000000), limits),
                 _mm_load_ps(xmm_4203ffff4203ffff4200000042000000)));
  const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
  const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
  const __m128i smaller =
      _mm_or_si128(_mm_and_si128(greater, _mm_load_si128(&scissor.lanes)),
                   _mm_andnot_si128(greater, screen));
  const __m128i larger =
      _mm_or_si128(_mm_and_si128(greater, screen),
                   _mm_andnot_si128(greater, _mm_load_si128(&scissor.lanes)));
  _mm_store_si128(&rect.lanes, _mm_castps_si128(_mm_or_ps(
                                   _mm_andnot_ps(_mm_castsi128_ps(leftTop),
                                                 _mm_castsi128_ps(smaller)),
                                   _mm_and_ps(_mm_castsi128_ps(xmm_0000000000000000ffffffffffffffff),
                                              _mm_castsi128_ps(larger)))));
}
} // namespace Umbra
}   // namespace ns_Umbra_Transformer_transformBox_m128i

// @f4 0x1428fc280
struct PlaneList {
  int count, indices[22];
};
struct ClipPlanes {
  __m128 transformData[30];
  __m128 planes[22], signMasks[22];
  float camera[3];
  int count;
  unsigned char cameraState[0x24];
  int indices[22];

  static __m128 select(const __m128 &mask, const __m128 &low,
                       const __m128 &high) {
    return _mm_or_ps(_mm_and_ps(mask, low), _mm_andnot_ps(mask, high));
  }
  __m128 distance(int index, const __m128 &low, const __m128 &high) const {
    const __m128 &plane = planes[index];
    const __m128 &mask = signMasks[index];
    __m128 point = select(mask, low, high);
    __m128 products = _mm_mul_ps(point, plane);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(products, products, 0),
                            _mm_shuffle_ps(products, products, 0x55));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(products, products, 0xaa));
    return _mm_add_ps(sum, _mm_shuffle_ps(products, products, 0xff));
  }
};

// src: reasoned from the frustum plane tests on the box support vertices
bool BoxIntersectsClipPlanes(const ClipPlanes &clip, const PlaneList *active,
                             const __m128 &low, const __m128 &high) {
  __m128 minimum = _mm_set1_ps(1.0f);
  int count = clip.count;
  const int *index = clip.indices;
  if (active) {
    count = active->count;
    index = active->indices;
  }
  while (count >= 4) {
    int ia = *index++;
    int ib = *index++;
    int ic = *index++;
    int id = *index++;
    __m128 a = clip.distance(ia, low, high);
    __m128 b = clip.distance(ib, low, high);
    __m128 c = clip.distance(ic, low, high);
    __m128 d = clip.distance(id, low, high);
    minimum =
        _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));

    count -= 4;
  }
  switch (count) {
  case 3: {
    int i = *index++;
    __m128 value = clip.distance(i, low, high);
    minimum = _mm_min_ps(minimum, value);
  }
  case 2: {
    int i = *index++;
    __m128 value = clip.distance(i, low, high);
    minimum = _mm_min_ps(minimum, value);
  }
  case 1: {
    int i = *index++;
    __m128 value = clip.distance(i, low, high);
    minimum = _mm_min_ps(minimum, value);
  }
  }
  return _mm_movemask_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps())) == 0;
}

// @f4 0x1428fc590
namespace ns_Umbra_Transformer_getFrustumCorner {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
    FrustumPoint cross(const FrustumPoint& rhs) const {
        return FrustumPoint(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
    float dot(const FrustumPoint& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    FrustumPoint operator*(float scale) const {
        return FrustumPoint(x * scale, y * scale, z * scale);
    }
    FrustumPoint operator+(const FrustumPoint& rhs) const {
        return FrustumPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    FrustumPoint operator/(float divisor) const {
        return *this * (1.0f / divisor);
    }
    FrustumPoint operator-() const {
        return FrustumPoint(-x, -y, -z);
    }
};

struct FrustumPlane {
    float x, y, z, constant;
    FrustumPlane(const FrustumPlane& v) : x(v.x), y(v.y), z(v.z), constant(v.constant) {}
    FrustumPoint normal() const {
        return FrustumPoint(x, y, z);
    }
};

struct ViewFrustum {
    float matrices[2][4][4];
    FrustumPlane planes[6];
    FrustumPoint Umbra_Transformer_getFrustumCorner(int corner) const;
};

FrustumPoint ViewFrustum::Umbra_Transformer_getFrustumCorner(int corner) const {
    const FrustumPlane a = planes[corner >> 2];
    const FrustumPlane b = planes[2 + ((corner >> 1) & 1)];
    const FrustumPlane c = planes[4 + (corner & 1)];
    const FrustumPoint bc = b.normal().cross(c.normal());
    const FrustumPoint ca = c.normal().cross(a.normal());
    const FrustumPoint ab = a.normal().cross(b.normal());
    // The three plane equations give the corner in homogeneous form.
    const FrustumPoint weightedNormal = bc * a.constant + ca * b.constant + ab * c.constant;
    return -weightedNormal / a.normal().dot(bc);
}
}   // namespace ns_Umbra_Transformer_getFrustumCorner

// @f4 0x1428fc860
uint64_t Umbra_Transformer_getFrustumCorner(uint64_t, uint64_t, uint64_t);

uint64_t * Umbra_Transformer_getNearPlaneQuad(uint64_t argument1,uint64_t *argument2)

{

  uint32_t *frustumCorner;

  uint8_t value2 [16];

  *argument2 = 0;

  argument2[1] = 0;

  argument2[2] = 0;

  argument2[3] = 0;

  argument2[4] = 0;

  argument2[5] = 0;

  frustumCorner = (uint32_t *)Umbra_Transformer_getFrustumCorner((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(0));

  *(uint32_t *)argument2 = *frustumCorner;

  *(uint32_t *)((int64_t)argument2 + 4) = frustumCorner[1];

  *(uint32_t *)(argument2 + 1) = frustumCorner[2];

  frustumCorner = (uint32_t *)Umbra_Transformer_getFrustumCorner((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(1));

  *(uint32_t *)((int64_t)argument2 + 0xc) = *frustumCorner;

  *(uint32_t *)(argument2 + 2) = frustumCorner[1];

  *(uint32_t *)((int64_t)argument2 + 0x14) = frustumCorner[2];

  frustumCorner = (uint32_t *)Umbra_Transformer_getFrustumCorner((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(3));

  *(uint32_t *)(argument2 + 3) = *frustumCorner;

  *(uint32_t *)((int64_t)argument2 + 0x1c) = frustumCorner[1];

  *(uint32_t *)(argument2 + 4) = frustumCorner[2];

  frustumCorner = (uint32_t *)Umbra_Transformer_getFrustumCorner((uint64_t)(argument1),(uint64_t)(value2),(uint64_t)(2));

  *(uint32_t *)((int64_t)argument2 + 0x24) = *frustumCorner;

  *(uint32_t *)(argument2 + 5) = frustumCorner[1];

  *(uint32_t *)((int64_t)argument2 + 0x2c) = frustumCorner[2];

  return argument2;

}

// @f4 0x1428fc930
namespace ns_Umbra_Transformer_init_ImpCameraTransform {
namespace Umbra {
template <class T> static const T &lesser(const T &a, const T &b) {
    return a <= b ? a : b;
}

class Vector3 {
public:
    float x, y, z;
    float dot(const Vector3 &o) const { return x * o.x + y * o.y + z * o.z; }
    float norm() const {
        float square = y * y;
        square += x * x;
        square += z * z;
        return sqrtf(square);
    }
};

struct Vector4 {
    Vector3 v;
    float w;
    Vector4() {}
    Vector4(float a, float b, float c, float d) {
        v.x = a;
        v.y = b;
        v.z = c;
        w = d;
    }
    Vector4 operator-(const Vector4 &p) const {
        return Vector4(v.x - p.v.x, v.y - p.v.y, v.z - p.v.z, w - p.w);
    }
    Vector3 normal() const {
        Vector3 result = {v.x, v.y, v.z};
        return result;
    }

    float norm() const { return v.norm(); }
    void normalize() {
        float factor = 1.f / norm();
        v.x *= factor;
        v.y *= factor;
        v.z *= factor;
        w *= factor;
    }
};

struct Matrix4x4 {
    union {
        float row[4][4];
        float elements[16];
    };
    float det() const;  // det
    void transpose();  // transpose
    void copyFrom(const Matrix4x4 &rhs) {
        float *dest = elements;
        for (int i = 0; i < 16; ++i)
            dest[i] = rhs.elements[i];
    }
    Vector4 plane(int i) const {
        Vector4 r(row[i][0], row[i][1], row[i][2], row[i][3]);
        return r;
    }
};

class ImpCameraTransform {
public:
    Matrix4x4 transform;
    Vector4 userPlanes[16];
    Vector3 position;
    int numUserPlanes;
    int projectionType;
    char cameraParameters[0x60];
    bool dirty;
    void update() const;  // update
};

class Vector4i {
public:
    int left, top, right, bottom;
};

struct Vector2i {
    int components[2];
    Vector2i(int x, int y) { components[0] = x; components[1] = y; }
    Vector2i() {}
    int &operator[](int i) { return components[i]; }
};

static inline void pickAutomaticGrid(int count, Vector2i &out) {
    Vector2i optimal(1, 1);
    int best = count * count;
    for (int x = 1; x <= 4; ++x) {
        for (int difference = 2; difference >= 0; --difference) {
            int y = x - difference;
            int excess = x * y - count;
            if (excess >= 0 && excess < best) {
                optimal = Vector2i(x, y);
                best = excess;
                if (excess == 0) {
                    out = optimal;
                    return;
                }
            }
        }
    }
    out = optimal;
}

class Transformer {
public:
    Matrix4x4 clip, transpose;
    Vector4 planes[22];
    char cachedPlanes[0x2c0];
    Vector3 camera;
    int numPlanes, projectionType;
    bool reflected;
    __m128 prediction;
    bool usePrediction;
    char planeCache[0x7f];
    __m128 cameraPlane;
    bool finiteFar, orthographic;
    char clipState[0x1e];
    int threadIndex, threadCount, requestedColumns;
    void init(const ImpCameraTransform &, Vector3, int, int, int);
    void setScissor(const Vector4i &);  // setScissor
};

// src: PC_PDB_2019 0x1428fc930
void Transformer::init(const ImpCameraTransform &camera, Vector3 prediction,
                       int index, int count, int columns) {
    threadIndex = index;
    threadCount = count;
    requestedColumns = columns;
    if (camera.dirty)
        camera.update();
    usePrediction = prediction.dot(prediction) > 0;
    __m128 vector = {prediction.x, prediction.y, prediction.z, 0};
    this->prediction = vector;
    projectionType = camera.projectionType;
    this->camera = camera.position;

    const Matrix4x4 &transform = camera.transform;
    clip.copyFrom(transform);
    reflected = clip.det() < 0.f;
    numPlanes = 6 + camera.numUserPlanes;
    transpose.copyFrom(transform);
    transpose.transpose();

    planes[0] = clip.plane(2);
    planes[1] = clip.plane(3) - clip.plane(2);
    planes[0].normalize();
    finiteFar = planes[1].normal().norm() > 0.f &&
                planes[0].normal().dot(planes[1].normal()) < 0.f;

    Vector3 projection = clip.plane(3).v;
    orthographic = projection.x == 0 && projection.y == 0 && projection.z == 0;
    const Vector4 &nearPlane = planes[0];
    Vector3 normal = nearPlane.v;
    float plane[4] = {normal.x, normal.y, normal.z, -normal.dot(this->camera)};
    cameraPlane = _mm_loadu_ps(plane);
    for (int i = 0; i < camera.numUserPlanes; ++i)
        planes[6 + i] = camera.userPlanes[i];

    Vector2i dimensions;
    int width;
    if (columns) {
        width = lesser(columns, count);
        dimensions[0] = width;
        dimensions[1] = (count - 1 + width) / width;
    } else {
        pickAutomaticGrid(count, dimensions);
        width = dimensions[0];
    }
    int height = dimensions[1];
    int tilesX = 4 / width, extraX = 4 % width;
    int tilesY = 4 / height, extraY = 4 % height;
    int x = index / height, y = index % height;
    int right = x + 1, bottom = y + 1;
    if (index + height < width * height && index + height >= count)
        ++right;
    {
        Vector4i rect = {(x * tilesX + lesser(extraX, x)) * 16,
                         (y * tilesY + lesser(extraY, y)) * 16,
                         (right * tilesX + lesser(extraX, right)) * 16,
                         (bottom * tilesY + lesser(extraY, bottom)) * 16};
        setScissor(rect);
    }
}
}
}   // namespace ns_Umbra_Transformer_init_ImpCameraTransform

// @f4 0x1428fcee0
namespace ns_Umbra_Transformer_init_Vector4 {
// Umbra::Vector4 - the plane vector the transformer works on (src: PDB 1.10.155).
struct Vector4
{
    float x, y, z, w;
};

// Umbra::Transformer, only the state init() touches is named
// (src: PDB 1.10.155; member names src: reasoned).
struct Transformer
{
    char    m_Unknown00[0x80];
    Vector4 m_Vertices[22];      // 0x80  input planes, component copy
    __m128  m_PlaneCopy[22];     // 0x1e0 the same planes as full vectors
    __m128  m_SignMask[22];      // 0x340 per-component "component > 0" mask
    char    m_Unknown4a0[0x0c];
    int     m_VertexCount;       // 0x4ac
    char    m_Unknown4b0[0x10];
    __m128  m_Zero;              // 0x4c0
    unsigned char m_Dirty;       // 0x4d0
    char    m_Pad4d1[3];
    int     m_Order[22];         // 0x4d4
    __m128  m_LimitNeg;          // 0x530
    __m128  m_LimitPos;          // 0x540
    char    m_Unknown550[0x30];
    int     m_State580;          // 0x580
    int     m_State584;          // 0x584

    void init(Vector4* vertices, int count);
};

// Umbra::Transformer::init (src: PDB 1.10.155)
void Transformer::init(Vector4* vertices, int count)
{
    m_State584 = 1;
    m_State580 = 0;
    m_Zero = _mm_setzero_ps();
    m_Dirty = 0;
    m_VertexCount = count;

    for (int i = 0; i < count; ++i)
    {
        m_Vertices[i] = vertices[i];
        m_Order[i] = i;

        __m128 v = _mm_loadu_ps(&m_Vertices[i].x);
        m_PlaneCopy[i] = v;
        m_SignMask[i] = _mm_cmplt_ps(_mm_setzero_ps(), v);
    }

    m_LimitNeg = _mm_set_ps(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f);
    m_LimitPos = _mm_set_ps(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
}
}   // namespace ns_Umbra_Transformer_init_Vector4

// @f4 0x1428fd590
namespace ns_Umbra_Transformer_transformClipXYToRaster {
namespace Umbra
{
class Vector2
{
 public:
    float x;
    float y;
};

class Vector2i
{
 public:
    Vector2i(int ax, int ay) : i(ax), j(ay)
    {
    }

    int i;
    int j;
};

class Transformer
{
 public:
    Vector2i transformClipXYToRaster(const Vector2& clip, bool roundUp) const;
};

// src: PDB 1.10.155 0x1428fd590 (Umbra::Transformer::transformClipXYToRaster)
Vector2i Transformer::transformClipXYToRaster(const Vector2& clip, bool roundUp) const
{
    int bias = roundUp ? 1 : 0;
    return Vector2i((int)(clip.x * 32.0f + 32.0f + bias), (int)(clip.y * 32.0f + 32.0f + bias));
}
}
}   // namespace ns_Umbra_Transformer_transformClipXYToRaster

// @f4 0x1428fd5e0
namespace ns_Umbra_Transformer_updateFrustumPlanes {
template <class T> const T &componentMin(const T &a, const T &b) {
  return a <= b ? a : b;
}
template <class T> const T &componentMax(const T &a, const T &b) {
  return a >= b ? a : b;
}

struct FrustumPoint {
  float x, y, z;
  static FrustumPoint min(const FrustumPoint &a, const FrustumPoint &b) {
    return FrustumPoint(componentMin(a.x, b.x), componentMin(a.y, b.y),
                        componentMin(a.z, b.z));
  }
  static FrustumPoint max(const FrustumPoint &a, const FrustumPoint &b) {
    return FrustumPoint(componentMax(a.x, b.x), componentMax(a.y, b.y),
                        componentMax(a.z, b.z));
  }

  FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
};
struct Bounds {
  FrustumPoint low, high;
  Bounds()
      : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  void grow(const FrustumPoint &point) {
    low = FrustumPoint::min(low, point);
    high = FrustumPoint::max(high, point);
  }
};
struct FrustumPlane {
  float x, y, z, constant;
};
struct __declspec(align(16)) HomogeneousPoint {
  float x, y, z, w;
  HomogeneousPoint(const FrustumPoint &v) : x(v.x), y(v.y), z(v.z), w(1.0f) {}
  __m128 load() const { return _mm_load_ps(&x); }
};
struct ViewFrustum {
  float matrices[2][4][4];
  FrustumPlane planes[22];
  __m128 packed[22];
  __m128 positive[22];
  int clipState[3];
  int count;
  unsigned char clipping[0x20];
  bool unbounded;
  int order[22];
  __m128 minimum, maximum;
  unsigned char projection[0x10];
  bool hasFarPlane;
  FrustumPoint Umbra_Transformer_getFrustumCorner(int corner) const;
  void Umbra_Transformer_updateFrustumPlanes();
};
extern const __m128 xmm_38d1b71738d1b71738d1b71738d1b717;

void ViewFrustum::Umbra_Transformer_updateFrustumPlanes() {
  for (int i = 0; i < count; ++i) {
    order[i] = i;
    __m128 p = _mm_loadu_ps(&planes[i].x);
    packed[i] = p;
    positive[i] = _mm_cmpgt_ps(p, _mm_setzero_ps());
  }
  if (!unbounded && hasFarPlane) {
    Bounds bounds;
    for (int i = 0; i < 8; ++i) {

      bounds.grow(Umbra_Transformer_getFrustumCorner(i));
    }
    minimum = HomogeneousPoint(bounds.low).load();
    maximum = HomogeneousPoint(bounds.high).load();
    __m128 margin = _mm_mul_ps(_mm_sub_ps(maximum, minimum), xmm_38d1b71738d1b71738d1b71738d1b717);
    minimum = _mm_sub_ps(
        minimum, _mm_or_ps(_mm_and_ps(positive[1], margin),
                           _mm_andnot_ps(positive[1], _mm_setzero_ps())));
    maximum = _mm_add_ps(maximum,
                         _mm_or_ps(_mm_andnot_ps(positive[1], margin),
                                   _mm_and_ps(positive[1], _mm_setzero_ps())));
  } else {
    minimum = _mm_set1_ps(-FLT_MAX);
    maximum = _mm_set1_ps(FLT_MAX);
  }
}
}   // namespace ns_Umbra_Transformer_updateFrustumPlanes

// @f4 0x1428ffe90
namespace ns_Umbra_Transformer_getMinDeviceZ {
struct Transformer
{
    __m128 row0;
    __m128 row1;
    __m128 zPlane;
    __m128 wPlane;
    __m128 frustumState[48];
    __m128 selectionMask;
};

__declspec(align(16)) struct ProjectedZW
{
    float z;
    float w;
};

float Umbra_Transformer_getMinDeviceZ(const Transformer* transformer, const __m128* minPoint, const __m128* maxPoint)
{
    __m128 mask = transformer->selectionMask;
    __m128 minVal = *minPoint;
    __m128 zRow = transformer->zPlane;
    __m128 wRow = transformer->wPlane;
    ProjectedZW projected = { 0.0f, 0.0f };

    __m128 corner = _mm_or_ps(_mm_and_ps(minVal, mask), _mm_andnot_ps(mask, *maxPoint));
    __m128 zProd = _mm_mul_ps(zRow, corner);
    __m128 wProd = _mm_mul_ps(wRow, corner);

    __m128 zSum = _mm_shuffle_ps(zProd, zProd, 0x55);
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0x00));
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0xaa));
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0xff));

    __m128 wSum = _mm_shuffle_ps(wProd, wProd, 0x55);
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0x00));
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0xaa));
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0xff));

    __m128 packed = _mm_unpacklo_ps(zSum, wSum);
    _mm_store_ps(reinterpret_cast<float*>(&projected), packed);

    if (projected.z <= 0.0f)
    {
        return 0.0f;
    }
    return projected.z / projected.w;
}
}   // namespace ns_Umbra_Transformer_getMinDeviceZ

// @f4 0x142914cb0
// src: PC_PDB_2019 0x142914cb0 (declaration types; members are read and written at byte offsets)

bool Umbra_Transformer_frustumTestBoundsZeroPlane(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    return ((uint32_t)_mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_min_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a2), *(__m128*)(a0 + 0x340)), _mm_andnot_ps(*(__m128*)(a0 + 0x340), *(__m128*)(a1))), *(__m128*)(a0 + 0x550)), 0xff)), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x350), *(__m128*)(a1))), *(__m128*)(a0 + 0x1f0)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x360), *(__m128*)(a1))), *(__m128*)(a0 + 0x200)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x370), *(__m128*)(a1))), *(__m128*)(a0 + 0x210)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x380), *(__m128*)(a1))), *(__m128*)(a0 + 0x220)), 0xff))), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0x55), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0x0)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0xaa)), _mm_shuffle_ps(_mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), _mm_mul_ps(_mm_or_ps(_mm_and_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a2)), _mm_andnot_ps(*(__m128*)(a0 + 0x390), *(__m128*)(a1))), *(__m128*)(a0 + 0x230)), 0xff))), _mm_setzero_ps())) == 0);
}

// @f4 0x142916e70
namespace ns_Umbra_Transformer_transformPortal {
extern "C" {
extern __declspec(align(16)) const float xmm_bf800000bf800000bf800000bf800000[4], xmm_42000000420000004200000042000000[4], xmm_4203ffff4203ffff4200000042000000[4];
extern const __m128i xmm_80000000800000008000000080000000, xmm_0000000000000000ffffffffffffffff;
}
namespace Umbra {
class Vector4i {
  public:
    int x, y, z, w;
};
struct VQuad {
    __m128 x, y, w, extrusion;
};
class Transformer {
    __m128 matrix[4];
    __m128 clipColumns[4];

  public:
    unsigned char frustumState[0x434];
    bool mirrored;
    void transformPortal(Vector4i &rect, VQuad &quad, const __m128 &boxMin, const __m128 &boxMax,
                         int face, bool clipNear, const Vector4i &clip) const;
};
static __forceinline __m128 select(__m128 condition, __m128 yes, __m128 no) {
    return _mm_or_ps(_mm_and_ps(condition, yes), _mm_andnot_ps(condition, no));
}
static __forceinline __m128 safeReciprocal(__m128 w) {
    return _mm_rcp_ps(select(_mm_cmpeq_ps(_mm_setzero_ps(), w), _mm_set1_ps(1.0f), w));
}
static __forceinline __m128 minimumXY(__m128 x, __m128 y) {
    return _mm_min_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
static __forceinline __m128 maximumXY(__m128 x, __m128 y) {
    return _mm_max_ps(_mm_unpacklo_ps(x, y), _mm_unpackhi_ps(x, y));
}
struct ClipMask {
    __m128 above, below;
};
static __forceinline ClipMask clipMask(const __m128 &component, const __m128 weight,
                                       const __m128 negative) {
    ClipMask m;
    m.above = _mm_cmplt_ps(negative, component);
    m.below = _mm_cmplt_ps(component, weight);
    return m;
}
// src: REASONED Projects an extruded portal into a screen rectangle.
void Transformer::transformPortal(Vector4i &rect, VQuad &quad, const __m128 &boxMin,
                                  const __m128 &boxMax, int face, bool clipNear,
                                  const Vector4i &clip) const {
    __m128 origin =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0xaa), clipColumns[2]), clipColumns[3]);
    origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0x55), clipColumns[1]));
    origin = _mm_add_ps(origin, _mm_mul_ps(_mm_shuffle_ps(boxMin, boxMin, 0), clipColumns[0]));
    const __m128 extent = _mm_sub_ps(boxMax, boxMin);
    const __m128 dx = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0), clipColumns[0]);
    const __m128 dy = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0x55), clipColumns[1]);
    const __m128 dz = _mm_mul_ps(_mm_shuffle_ps(extent, extent, 0xaa), clipColumns[2]);
    __m128 across, up, depth;
    switch ((face >> 1) & 3) {
    case 0:
        depth = dx;
        across = dy;
        up = dz;
        break;
    case 1:
        depth = dy;
        across = dz;
        up = dx;
        break;
    default:
        depth = dz;
        across = dx;
        up = dy;
        break;
    }
    if ((face & 1) != mirrored) {
        __m128 swap = up;
        up = across;
        across = swap;
    }
    quad.extrusion = depth;
    const __m128 right = _mm_add_ps(across, origin);
    const __m128 diagonal = _mm_add_ps(right, up);
    const __m128 top = _mm_add_ps(up, origin);
    const __m128 lowB = _mm_unpacklo_ps(right, top);
    const __m128 lowA = _mm_unpacklo_ps(origin, diagonal);
    const __m128 highB = _mm_unpackhi_ps(right, top);
    const __m128 highA = _mm_unpackhi_ps(origin, diagonal);
    const __m128 x = _mm_unpacklo_ps(lowA, lowB);
    const __m128 y = _mm_unpackhi_ps(lowA, lowB);
    const __m128 z = _mm_unpacklo_ps(highA, highB);
    const __m128 w = _mm_unpackhi_ps(highA, highB);
    const __m128 farX = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0), x);
    const __m128 farY = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0x55), y);
    const __m128 farZ = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0xaa), z);
    const __m128 farW = _mm_add_ps(_mm_shuffle_ps(depth, depth, 0xff), w);
    quad.x = x;
    quad.y = y;
    quad.w = w;
    const __m128 invW = safeReciprocal(w);
    const __m128 nearScreenX = _mm_mul_ps(invW, x);
    const __m128 nearScreenY = _mm_mul_ps(invW, y);
    const __m128 invFarW = safeReciprocal(farW);
    const __m128 farScreenX = _mm_mul_ps(invFarW, farX);
    const __m128 farScreenY = _mm_mul_ps(invFarW, farY);
    const __m128 visible = _mm_or_ps(_mm_cmple_ps(z, w), _mm_cmple_ps(farZ, farW));

    if (!_mm_movemask_ps(_mm_and_ps(visible, _mm_cmple_ps(_mm_setzero_ps(), _mm_max_ps(w, farW))))) {
        const Vector4i empty = {};
        rect = empty;
        return;
    }
    __m128 limits;
    // A corner ray that crosses the near plane can cover either edge of the viewport.
    if (clipNear && _mm_movemask_ps(_mm_cmplt_ps(_mm_min_ps(w, farW), _mm_setzero_ps()))) {
        const __m128 &negativeW = _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), w);
        const ClipMask nearXMask = clipMask(x, w, negativeW);
        const ClipMask nearYMask = clipMask(y, w, negativeW);
        const __m128 &negativeFarW = _mm_xor_ps(_mm_castsi128_ps(_mm_load_si128(&xmm_80000000800000008000000080000000)), farW);
        const ClipMask farXMask = clipMask(farX, farW, negativeFarW);
        const ClipMask farYMask = clipMask(farY, farW, negativeFarW);
        const __m128 nearXInside = _mm_and_ps(nearXMask.above, nearXMask.below);
        const __m128 nearYInside = _mm_and_ps(nearYMask.above, nearYMask.below);
        const __m128 farXInside = _mm_and_ps(farXMask.above, farXMask.below);
        const __m128 farYInside = _mm_and_ps(farYMask.above, farYMask.below);
        const __m128 nearXMin =
            select(nearXMask.above, select(nearXInside, nearScreenX, _mm_set1_ps(1.0f)),
                   _mm_load_ps(xmm_bf800000bf800000bf800000bf800000));
        const __m128 nearYMin =
            select(nearYMask.above, select(nearYInside, nearScreenY, _mm_set1_ps(1.0f)),
                   _mm_load_ps(xmm_bf800000bf800000bf800000bf800000));
        const __m128 farXMin = select(farXMask.above, select(farXInside, farScreenX, _mm_set1_ps(1.0f)),
                                      _mm_load_ps(xmm_bf800000bf800000bf800000bf800000));
        const __m128 farYMin = select(farYMask.above, select(farYInside, farScreenY, _mm_set1_ps(1.0f)),
                                      _mm_load_ps(xmm_bf800000bf800000bf800000bf800000));
        const __m128 nearXMax =
            select(nearXMask.below, select(nearXInside, nearScreenX, _mm_load_ps(xmm_bf800000bf800000bf800000bf800000)),
                   _mm_set1_ps(1.0f));
        const __m128 nearYMax =
            select(nearYMask.below, select(nearYInside, nearScreenY, _mm_load_ps(xmm_bf800000bf800000bf800000bf800000)),
                   _mm_set1_ps(1.0f));
        const __m128 farXMax =
            select(farXMask.below, select(farXInside, farScreenX, _mm_load_ps(xmm_bf800000bf800000bf800000bf800000)),
                   _mm_set1_ps(1.0f));
        const __m128 farYMax =
            select(farYMask.below, select(farYInside, farScreenY, _mm_load_ps(xmm_bf800000bf800000bf800000bf800000)),
                   _mm_set1_ps(1.0f));
        __m128 upper = maximumXY(_mm_max_ps(nearXMax, farXMax), _mm_max_ps(nearYMax, farYMax));
        upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
        __m128 lower = minimumXY(_mm_min_ps(nearXMin, farXMin), _mm_min_ps(nearYMin, farYMin));
        lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
        limits = _mm_movelh_ps(lower, upper);
    } else {
        __m128 lower =
            minimumXY(_mm_min_ps(nearScreenX, farScreenX), _mm_min_ps(nearScreenY, farScreenY));
        lower = _mm_min_ps(lower, _mm_movehl_ps(lower, lower));
        __m128 upper =
            maximumXY(_mm_max_ps(nearScreenX, farScreenX), _mm_max_ps(nearScreenY, farScreenY));
        upper = _mm_max_ps(upper, _mm_movehl_ps(upper, upper));
        limits = _mm_movelh_ps(lower, upper);
    }
    const __m128i &bounds = _mm_load_si128(reinterpret_cast<const __m128i *>(&clip));
    const __m128i screen = _mm_cvttps_epi32(
        _mm_add_ps(_mm_mul_ps(_mm_load_ps(xmm_42000000420000004200000042000000), limits), _mm_load_ps(xmm_4203ffff4203ffff4200000042000000)));
    const __m128i &leftTop = _mm_set_epi32(0, 0, -1, -1);
    const __m128i greater = _mm_cmpgt_epi32(screen, bounds);
    const __m128i smaller =
        _mm_or_si128(_mm_and_si128(greater, _mm_load_si128(reinterpret_cast<const __m128i *>(&clip))),
                     _mm_andnot_si128(greater, screen));
    const __m128i larger = _mm_or_si128(
        _mm_and_si128(greater, screen),
        _mm_andnot_si128(greater, _mm_load_si128(reinterpret_cast<const __m128i *>(&clip))));
    _mm_store_si128(reinterpret_cast<__m128i *>(&rect),
                    _mm_castps_si128(_mm_or_ps(
                        _mm_andnot_ps(_mm_castsi128_ps(leftTop), _mm_castsi128_ps(smaller)),
                        _mm_and_ps(_mm_castsi128_ps(xmm_0000000000000000ffffffffffffffff), _mm_castsi128_ps(larger)))));
}
} // namespace Umbra
}   // namespace ns_Umbra_Transformer_transformPortal
