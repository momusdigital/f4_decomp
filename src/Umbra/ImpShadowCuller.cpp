// Functions of Umbra/ImpShadowCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <float.h>
#include <stdint.h>
#include <emmintrin.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428a79b0
namespace ns_Umbra_ImpShadowCuller_ctor {
extern "C" void Umbra_ReceiverMaskCuller_ctor(void* self);
extern "C" void Umbra_Matrix4x4_ident(float* m);
extern "C" void vector_constructor_iterator(void* dst, uint32_t a, uint32_t b, const void* src);
extern "C" uint8_t Umbra_Vector4_ctor[];

struct Cls {
    uint8_t unk00[0x8110];
    uint8_t unk8110[0x590];
};

extern "C" void* Umbra_ImpShadowCuller_ctor(Cls* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    Umbra_ReceiverMaskCuller_ctor(self);
    uint8_t* rbx = base + 0x8110;
    Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx));
    Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx + 0x40));
    int edx = 0x15;
    uint8_t* rax = rbx + 0x88;
    do {
        --edx;
        *reinterpret_cast<uint64_t*>(rax - 8) = 0;
        *reinterpret_cast<uint64_t*>(rax) = 0;
        rax += 0x10;
    } while (edx >= 0);
    *reinterpret_cast<uint64_t*>(rbx + 0x4a0) = 0;
    *reinterpret_cast<uint32_t*>(rbx + 0x4a8) = 0;
    *reinterpret_cast<uint64_t*>(rbx + 0x570) = 0;
    *reinterpret_cast<uint64_t*>(rbx + 0x578) = 0;
    *reinterpret_cast<uint64_t*>(base + 0x86a0) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<uint64_t*>(base + 0x86a8) = 0;
    *reinterpret_cast<uint64_t*>(base + 0x86b0) = 0;
    int esi = 7;
    rbx = base + 0x8b78;
    *reinterpret_cast<uint16_t*>(base + 0x86b8) = 0;
    *(base + 0x86ba) = 0;
    *reinterpret_cast<uint32_t*>(base + 0x86c0) = 0;
    do {
        Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx - 0x4a8));
        Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx - 0x468));
        vector_constructor_iterator(rbx - 0x428, 0x10, 0x16, Umbra_Vector4_ctor);
        --esi;
        *reinterpret_cast<uint64_t*>(rbx - 8) = 0;
        *reinterpret_cast<uint32_t*>(rbx) = 0;
        *reinterpret_cast<uint64_t*>(rbx + 0xc8) = 0;
        *reinterpret_cast<uint64_t*>(rbx + 0xd0) = 0;
        rbx += 0x590;
    } while (esi >= 0);
    return self;
}
}   // namespace ns_Umbra_ImpShadowCuller_ctor

// @f4 0x1428a8ee0
namespace ns_Umbra_ImpShadowCuller_operator_assign {
extern "C" void Umbra_ReceiverMaskCuller_operator_assign(void* self, void* other);
extern "C" void* Umbra_Transformer_operator_assign(void* self, const void* other);

struct Cls {
    uint8_t unk00[0x80f0];
    uint8_t unk80f0[0x10];
    uint8_t unk8100[0x10];
    uint8_t unk8110[0x590];
    uint8_t unk86a0[0x10];
    uint8_t unk86b0[0x8];
    uint8_t unk86b8[0x4];
    uint8_t unk86bc[0x4];
    uint8_t unk86c0[0x10];
    uint8_t unk86d0[0x2c80];
    uint32_t unk_b350;
};

extern "C" Cls* Umbra_ImpShadowCuller_operator_assign(Cls* self, Cls* other)
{
    Umbra_ReceiverMaskCuller_operator_assign(self, other);
    *reinterpret_cast<__m128*>(self->unk80f0) = *reinterpret_cast<__m128*>(other->unk80f0);
    *reinterpret_cast<__m128*>(self->unk8100) = *reinterpret_cast<__m128*>(other->unk8100);
    Umbra_Transformer_operator_assign(self->unk8110, other->unk8110);
    *reinterpret_cast<uint32_t*>(self->unk86a0) = *reinterpret_cast<uint32_t*>(other->unk86a0);
    *reinterpret_cast<uint32_t*>(self->unk86a0 + 4) = *reinterpret_cast<uint32_t*>(other->unk86a0 + 4);
    *reinterpret_cast<uint32_t*>(self->unk86a0 + 8) = *reinterpret_cast<uint32_t*>(other->unk86a0 + 8);
    *reinterpret_cast<uint32_t*>(self->unk86a0 + 0xc) = *reinterpret_cast<uint32_t*>(other->unk86a0 + 0xc);
    *reinterpret_cast<uint32_t*>(self->unk86b0) = *reinterpret_cast<uint32_t*>(other->unk86b0);
    *reinterpret_cast<uint32_t*>(self->unk86b0 + 4) = *reinterpret_cast<uint32_t*>(other->unk86b0 + 4);
    self->unk86b8[0] = other->unk86b8[0];
    self->unk86b8[1] = other->unk86b8[1];
    self->unk86b8[2] = other->unk86b8[2];
    *reinterpret_cast<uint32_t*>(self->unk86bc) = *reinterpret_cast<uint32_t*>(other->unk86bc);
    *reinterpret_cast<uint32_t*>(self->unk86c0) = *reinterpret_cast<uint32_t*>(other->unk86c0);
    uint8_t* dst = self->unk86d0;
    ptrdiff_t delta = reinterpret_cast<uint8_t*>(other) - reinterpret_cast<uint8_t*>(self);
    for (int i = 0; i < 8; ++i) {
        Umbra_Transformer_operator_assign(dst, dst + delta);
        dst += 0x590;
    }
    self->unk_b350 = other->unk_b350;
    return self;
}
}   // namespace ns_Umbra_ImpShadowCuller_operator_assign

// @f4 0x1428ad7a0
namespace ns_Umbra_ImpShadowCuller_getBuffer {
struct Object;

struct Memberf0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf0];
	Memberf0_Object kf0;
};

void Umbra_ImpReceiverMaskBuffer_init(unsigned __int64, void*, Object*);

unsigned int Umbra_ImpShadowCuller_getBuffer(Object* apThis, unsigned __int64 auiArg1)
{
	Umbra_ImpReceiverMaskBuffer_init(auiArg1, &apThis->kf0, apThis);
	return 0;
}
}   // namespace ns_Umbra_ImpShadowCuller_getBuffer

// @f4 0x1428aef60
namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs {
struct Object {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* Umbra_ImpShadowCuller_getVisibleStaticObjs(Object* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs

// @f4 0x1428aef80
namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs_2 {
struct Object {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* Umbra_ImpShadowCuller_getVisibleStaticObjs_2(Object* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs_2

// @f4 0x1428b0ad0
// 168 B: batch setup over a qword size table; per-element 0x590-byte records at
// self+0x86d0, count stored at self+0x86c0.
struct Rec { unsigned char data[0x590]; };
struct Out { unsigned a; unsigned b; unsigned c; };

struct S {
    unsigned char pad0[0x86c0];
    unsigned count86c0;
    unsigned char pad1[0xC];
    Rec recs[1];
};

// Placeholder callee (Q9 debt): 6 args read from the call site.
extern void Umbra_Transformer_init(Rec* rec, unsigned long long size, Out* out, int zero, int one, int zero2);

// src: reasoned name (batch record setup)
bool Umbra_ImpShadowCuller_initCascades(S* self, unsigned long long* items, int count)
{
    Out o;
    self->count86c0 = count;
    for (int i = 0; i < count; ++i) {
        unsigned long long v = items[i];
        if (v == 0)
            return false;
        o.a = 0;
        o.b = 0;
        o.c = 0;
        Umbra_Transformer_init(&self->recs[i], (v + 3) & ~(unsigned long long)3, &o, 0, 1, 0);
    }
    return true;
}

// @f4 0x1428b0bd0
void Umbra_ReceiverMaskCuller_init(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, float a7);

// Forwards the arguments and marks the object as built.  src: reasoned name
void Umbra_ImpShadowCuller_initReceiverMask(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, float a7)
{
    Umbra_ReceiverMaskCuller_init(self, a2, a3, a4, a5, a6, a7);
    *(uint8_t*)((char*)self + 0x86b8) = 1;
}

// @f4 0x1428b0c20
namespace ns_Umbra_ImpShadowCuller_isAABBActive {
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
};

class ImpShadowCuller {
public:
  __forceinline bool testActivePlanes(__m128 low, __m128 high,
                                      ActivePlaneSet *selection) const {
    const CullingVolume &volume = cullingVolume;
    int count = volume.activeCount;
    const int *indices = volume.activePlanes;
    if (selection) {
      count = selection->count;
      indices = selection->indices;
    }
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
      const __m128 a = volume.sum(_mm_mul_ps(volume.choose(aMask, low, high),
                                             volume.equations[aIndex]));
      const __m128 bMask = volume.positiveCornerMasks[bIndex];
      const __m128 b = volume.sum(_mm_mul_ps(volume.choose(bMask, low, high),
                                             volume.equations[bIndex]));
      const __m128 cMask = volume.positiveCornerMasks[cIndex];
      const __m128 c = volume.sum(_mm_mul_ps(volume.choose(cMask, low, high),
                                             volume.equations[cIndex]));
      const __m128 dMask = volume.positiveCornerMasks[dIndex];
      const __m128 d = volume.sum(_mm_mul_ps(volume.choose(dMask, low, high),
                                             volume.equations[dIndex]));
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
    return static_cast<bool>(
        _mm_movemask_ps(
            _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)) == 0);
  }

  __m128 cameraTransforms[4];
  __m128 shadowTransform[4];
  __m128 shadowProjection[4];
  __m128 viewportScale, viewportLimit, depthScale;
  unsigned short depth[128][128];
  __m128 viewport[2];
  CullingVolume cullingVolume;
  int shadowParameters[22];
  bool hasDepthBuffer;

  __forceinline bool testDepth(__m128 low, __m128 high) const {
    const __m128 columnX = shadowTransform[0];
    const __m128 columnY = shadowTransform[1];
    const __m128 columnZ = shadowTransform[2];
    const __m128 columnW = shadowTransform[3];
    const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
    const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
    const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
    const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
    const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
    const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
    __m128 lx = _mm_mul_ps(lxLane, columnX);
    __m128 ly = _mm_mul_ps(lyLane, columnY);
    __m128 lz = _mm_mul_ps(lzLane, columnZ);
    __m128 hx = _mm_mul_ps(hxLane, columnX);
    __m128 hy = _mm_mul_ps(hyLane, columnY);
    __m128 hz = _mm_mul_ps(hzLane, columnZ);
    __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly),
           mz = _mm_cmplt_ps(hz, lz);
    __m128 minimum = _mm_add_ps(
        _mm_add_ps(_mm_add_ps(columnW, CullingVolume::choose(mx, lx, hx)),
                   CullingVolume::choose(my, ly, hy)),
        CullingVolume::choose(mz, lz, hz));
    __m128 maximum = _mm_add_ps(
        _mm_add_ps(_mm_add_ps(columnW, CullingVolume::choose(mx, hx, lx)),
                   CullingVolume::choose(my, hy, ly)),
        CullingVolume::choose(mz, hz, lz));

    __m128i bounds, projectedDepth;
    _mm_store_si128(&bounds, _mm_setzero_si128());
    projectedDepth.m128i_i32[0] = 0;

    // Round the upper bounds outward for the half-open scan.
    __m128 rect = _mm_movelh_ps(minimum, maximum);
    rect =
        _mm_add_ps(_mm_mul_ps(rect, viewportScale),
                   _mm_add_ps(viewportScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
    rect = _mm_min_ps(viewportLimit, _mm_max_ps(_mm_setzero_ps(), rect));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), depthScale);
    z = _mm_min_ps(depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
    _mm_store_si128(&projectedDepth, _mm_cvttps_epi32(z));

    for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
      for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
        if (projectedDepth.m128i_i32[0] < depth[y][x])
          return true;
    return false;
  }
};
} // namespace Umbra

bool Umbra_ImpShadowCuller_isAABBActive(const Umbra::ImpShadowCuller *culler, __m128 low,
                   __m128 high, Umbra::ActivePlaneSet *planes) {
  return culler->testActivePlanes(low, high, planes) &&
         (!culler->hasDepthBuffer || culler->testDepth(low, high));
}
}   // namespace ns_Umbra_ImpShadowCuller_isAABBActive

// @f4 0x1428b1eb0
struct VisibilityBuffer {
  __m128 view[4];
  __m128 columns[4];
  __m128 viewParameters[4];
  __m128 screenScale, screenLimit, depthScale;
  unsigned short depths[128][128];
  unsigned char visibilityState[0x5c8];
  bool enabled;
};

static inline __m128 selectLanes(__m128 mask, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(mask, yes), _mm_andnot_ps(mask, no));
}

bool Umbra_ImpShadowCuller_isAABBActiveMask(const VisibilityBuffer &buffer, const __m128 &low,
                   const __m128 &high) {
  if (buffer.enabled) {
    const __m128 columnX = buffer.columns[0];
    const __m128 columnY = buffer.columns[1];
    const __m128 columnZ = buffer.columns[2];
    const __m128 columnW = buffer.columns[3];
    const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
    const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
    const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
    const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
    const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
    const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
    __m128 lx = _mm_mul_ps(lxLane, columnX);
    __m128 ly = _mm_mul_ps(lyLane, columnY);
    __m128 lz = _mm_mul_ps(lzLane, columnZ);
    __m128 hx = _mm_mul_ps(hxLane, columnX);
    __m128 hy = _mm_mul_ps(hyLane, columnY);
    __m128 hz = _mm_mul_ps(hzLane, columnZ);
    __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly),
           mz = _mm_cmplt_ps(hz, lz);
    __m128 minimum =
        _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, hx, lx)),
                              selectLanes(my, hy, ly)),
                   selectLanes(mz, hz, lz));
    __m128 maximum =
        _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, lx, hx)),
                              selectLanes(my, ly, hy)),
                   selectLanes(mz, lz, hz));

    __m128i bounds, depth;
    _mm_store_si128(&bounds, _mm_setzero_si128());
    depth.m128i_i32[0] = 0;

    // Round the upper bounds outward for the half-open scan.
    __m128 rect = _mm_movelh_ps(minimum, maximum);
    rect = _mm_add_ps(
        _mm_mul_ps(rect, buffer.screenScale),
        _mm_add_ps(buffer.screenScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
    rect = _mm_min_ps(buffer.screenLimit, _mm_max_ps(_mm_setzero_ps(), rect));
    __m128 z =
        _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), buffer.depthScale);
    z = _mm_min_ps(buffer.depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
    _mm_store_si128(&depth, _mm_cvttps_epi32(z));

    for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
      for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
        if (depth.m128i_i32[0] < buffer.depths[y][x])
          // The depth test and the disabled buffer share the visible exit.
          goto visible;
    return false;
  }
visible:
  return true;
}

// @f4 0x1428b2120
namespace ns_Umbra_ImpShadowCuller_isAABBActivePlanes {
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
    if (selection) {
        count = selection->count;
        indices = selection->indices;
    }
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
    bool isAABBActivePlanes(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const;
    __m128 transforms[15];
    unsigned short depth[128][128];
    __m128 viewport[2];
    CullingVolume cullingVolume;
};

// src: PDB 1.10.155
bool ImpShadowCuller::isAABBActivePlanes(__m128 lowArg, __m128 highArg, ActivePlaneSet *selection) const {
    return testActivePlanes(lowArg, highArg, selection);
}
}
}   // namespace ns_Umbra_ImpShadowCuller_isAABBActivePlanes

// @f4 0x1428b8660
// src: REASONED copies the observed fields in order.
void CopyDword0To86ACAnd4To86B0And8To86B4(uint32_t* dest, const uint32_t* src) {
    dest[8619] = src[0];
    dest[8620] = src[1];
    dest[8621] = src[2];
}

// @f4 0x1428b8a20
// Reasoned: records whether a value is at most 0xE580.
struct Umbra_ImpShadowCuller_setVisibleStaticObjs_Object
{
    void Umbra_ImpShadowCuller_setVisibleStaticObjs(int32_t value);

    uint8_t unk0000[0x86ba];
    bool    small; // 0x86ba
};

void Umbra_ImpShadowCuller_setVisibleStaticObjs_Object::Umbra_ImpShadowCuller_setVisibleStaticObjs(int32_t value)
{
    small = value <= 0xE580;
}
