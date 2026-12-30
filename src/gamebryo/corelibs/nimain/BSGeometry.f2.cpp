// Functions of gamebryo/corelibs/nimain/BSGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141bb0f40  gamebryo/corelibs/nimain/BSGeometry.cpp:190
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
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) AlignedPoint {
  float x, y, z;
};
struct NiTransform {
  __m128 rows[3];
  NiPoint3 translation;
  float scale;
  AlignedPoint rotate(const NiPoint3 &v) const {
    AlignedPoint r;
    r.x = v.x * rows[0].m128_f32[0] + v.y * rows[1].m128_f32[0] +
          v.z * rows[2].m128_f32[0];
    r.y = v.x * rows[0].m128_f32[1] + v.y * rows[1].m128_f32[1] +
          v.z * rows[2].m128_f32[1];
    r.z = v.x * rows[0].m128_f32[2] + v.y * rows[1].m128_f32[2] +
          v.z * rows[2].m128_f32[2];
    return r;
  }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : center(NiPoint3_ZERO), radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
  void Update(const NiBound &, const NiTransform &);
  bool operator==(const NiBound &b) const {
    return center == b.center && radius == b.radius;
  }
};
struct Instance {
  void BSSkin_Instance_UpdateModelBound(NiBound &bound);
};
struct BSGeometry {
  char sceneState[0x70];
  NiTransform world;
  NiBound worldBound;
  char previousWorld[0x48];
  unsigned __int64 flags;
  char geometryState[0x10];
  NiBound modelBound;
  void *properties[2];
  Instance *skin;
  bool fixedBound() const { return ((flags >> 13) & 1) != 0; }
  bool boundUnchanged() const { return ((flags >> 30) & 1) != 0; }
  void setBoundUnchanged(bool b) {
    unsigned __int64 next = flags;
    if (b)
      next |= 1ull << 30;
    else
      next &= ~(1ull << 30);
    flags = next;
  }
  void UpdateWorldBound();
};
void BSGeometry::UpdateWorldBound() {
  NiBound &out = worldBound;
  NiBound previous = out;
  if (fixedBound() && previous.radius != 0)
    return;
  if (skin) {
    NiBound bound;
    skin->BSSkin_Instance_UpdateModelBound(bound);
    if (_isnan(bound.radius) || !_finite(bound.radius))
      bound = previous;
    AlignedPoint rotated = world.rotate(bound.center);
    __m128 p = _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set1_ps(world.scale));
    out.center.x = p.m128_f32[0];
    out.center.y = p.m128_f32[1];
    out.center.z = p.m128_f32[2];
    out.center += world.translation;
    out.radius = world.scale * bound.radius;
  } else
    out.Update(modelBound, world);
  if (boundUnchanged())
    setBoundUnchanged(previous == out);
}

// @f4 0x142aef0f0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_BSGeometry;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSGeometry()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_BSGeometry = factor / sqrtf(divisor);
}

// @f4 0x142aef110  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSGeometry;

void init_ISQRT_FACTOR_BSGeometry()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSGeometry = result;
}
