// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1408c9750  game/ai/combat/CombatMathUtilities.cpp:1469
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  NiPoint3 cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }
  NiPoint3 unit() const {
    NiPoint3 n(*this);
    float length = sqrtf(n.dot(n));
    if (length > 1.0e-6f) {
      float inverse = 1.0f / length;
      n.x *= inverse;
      n.y *= inverse;
      n.z *= inverse;
    } else {
      n.x = 0.0f;
      n.y = 0.0f;
      n.z = 0.0f;
    }
    return n;
  }
};

struct ScrapPointStorage {
  void *heap;
  NiPoint3 *data;
  unsigned int capacity;
};
struct ScrapPoints {
  ScrapPointStorage storage;
  BSTArrayBase items;
  unsigned int size() const { return items.size; }
  bool empty() const { return !items.size; }
  struct Iterator {
    const NiPoint3 *p;
    Iterator(const NiPoint3 *address) : p(address) {}
    const NiPoint3 &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Iterator begin() const { return empty() ? 0 : storage.data; }
  Iterator end() const { return empty() ? 0 : storage.data + size(); }
};

extern const NiPoint3 NiPoint3_ZERO, NiPoint3_UNIT_Z;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern void BSUtilities_RotateVector_2(const NiPoint3 &, float angle, NiPoint3 &result,
                          int axis);
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float angle);

struct BoxAttributes {
  unsigned short flags;
  unsigned char group, options;
  BoxAttributes() : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType), options(0) {}
};

struct BoxAxis {
  float x, y, z, w;
  BoxAxis &operator=(__m128 v) {
    x = v.m128_f32[0];
    y = v.m128_f32[1];
    z = v.m128_f32[2];
    w = v.m128_f32[3];
    return *this;
  }
  BoxAxis &operator=(const BoxAxis &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};

struct Box {
  BoxAttributes attributes;
  __declspec(align(16)) BoxAxis axes[3];
  NiPoint3 center, extent;

  void setRotation(float angle) {
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    axes[0] = right;
    axes[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DirectX_g_XMNegateX);
    axes[2] = DirectX_g_XMIdentityR2;
  }
};

void CombatMathUtilities_CreateBoundingBox(const ScrapPoints &arLocationArray, float afDirection,
                   const NiPoint3 &arOffset, Box &arBox) {
  NiPoint3 center = NiPoint3_ZERO;
  for (const NiPoint3 &point : arLocationArray)
    center += point;
  center = center * (1.0f / arLocationArray.items.size);

  NiPoint3 minimum = NiPoint3_ZERO, maximum = NiPoint3_ZERO;
  const NiPoint3 forward(sinf(afDirection), cosf(afDirection), 0.0f);
  const NiPoint3 right = forward.cross(NiPoint3_UNIT_Z).unit();
  for (const NiPoint3 &point : arLocationArray) {
    const NiPoint3 offset = point - center;
    NiPoint3 local;
    local.x = offset.dot(right);
    local.y = offset.dot(forward);
    local.z = offset.z;
    minimum = NiPoint3(minimum.x < local.x ? minimum.x : local.x,
                       minimum.y < local.y ? minimum.y : local.y,
                       minimum.z < local.z ? minimum.z : local.z);
    maximum = NiPoint3(maximum.x > local.x ? maximum.x : local.x,
                       maximum.y > local.y ? maximum.y : local.y,
                       maximum.z > local.z ? maximum.z : local.z);
  }
  const NiPoint3 hi = maximum + arOffset;
  NiPoint3 lo = minimum;
  lo -= arOffset;
  Box box;
  const NiPoint3 span = hi - lo;
  box.extent.x = span.x * 0.5f;
  box.extent.y = span.y * 0.5f;
  box.extent.z = span.z * 0.5f;
  BSUtilities_RotateVector_2((lo + hi) * 0.5f, -afDirection, box.center, 2);
  const NiPoint3 worldCenter = box.center + center;
  box.setRotation(-afDirection);
  box.center = worldCenter;
  arBox = box;
}
