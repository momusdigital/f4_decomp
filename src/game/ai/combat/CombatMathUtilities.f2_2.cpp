// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include "shared/CapsuleShape.h"
#include "shared/PointShape.h"
#include "shared/SphereShape.h"
#include "NiMatrix3.h"

// @f4 0x1409380e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Sphere_3 {

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x1409380e0
template <>
NiPoint3 CalculateSupport<
    SweptShape<Sphere>,
    Sphere>(
    const SweptShape<Sphere>& arShape1,
    const Sphere& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Sphere_3

// @f4 0x140938de0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Sphere {

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140938de0
template <>
NiPoint3 CalculateSupport<
    AABB,
    SweptShape<SweptShape<Sphere> >>(
    const AABB& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Sphere

// @f4 0x14093a5f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Sphere {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    NiPoint3 Unit() const
    {
        float lenSq = x * x + y * y + z * z;
        float len = sqrtf(lenSq);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            return NiPoint3(x * inv, y * inv, z * inv);
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

namespace CombatMathUtilities {
template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Box;
class Capsule;
class Cone;
class HalfSpace;

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arShape, const NiPoint3& arDirection);

static __forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection)
{
    return arSphere.Center + arDirection.Unit() * arSphere.fRadius;
}

template <class T>
__forceinline NiPoint3 CalculateSupportInline(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection)
{
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

static __forceinline NiPoint3 CalculateSupport(const SweptShape<Sphere>& arSweptShape, const NiPoint3& arDirection)
{
    return CalculateSupportInline(arSweptShape, arDirection);
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093a5f0
template <>
NiPoint3 CalculateSupport<
    Box,
    SweptShape<SweptShape<Sphere> >
>(
    const Box& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection)
{
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    return support1 - CalculateSupportInline(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Sphere

// @f4 0x14093bbb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Sphere {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    NiPoint3 Unit() const
    {
        float lenSq = x * x + y * y + z * z;
        float len = sqrtf(lenSq);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            return NiPoint3(x * inv, y * inv, z * inv);
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

namespace CombatMathUtilities {
template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Box;
class Capsule;
class Cone;
class HalfSpace;

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Capsule& arShape, const NiPoint3& arDirection);

static __forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection)
{
    return arSphere.Center + arDirection.Unit() * arSphere.fRadius;
}

template <class T>
__forceinline NiPoint3 CalculateSupportInline(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection)
{
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

static __forceinline NiPoint3 CalculateSupport(const SweptShape<Sphere>& arSweptShape, const NiPoint3& arDirection)
{
    return CalculateSupportInline(arSweptShape, arDirection);
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093bbb0
template <>
NiPoint3 CalculateSupport<
    Capsule,
    SweptShape<SweptShape<Sphere> >
>(
    const Capsule& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection)
{
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    return support1 - CalculateSupportInline(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Sphere

// @f4 0x14093c320  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Capsule;
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};

template<class T> class SweptShape {
public:
  unsigned shapeType;
  T shape;
  NiPoint3 sweep;
};

extern NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

inline NiPoint3 CalculateSupport(const SweptShape<Sphere>& shape, const NiPoint3& arDirection) {
  NiPoint3 support = CalculateSupport(shape.shape, arDirection);
  const NiPoint3& edge = shape.sweep;
  if (edge.dot(arDirection) > 0.0f) {
    support.x += edge.x;
    support.y += edge.y;
    support.z += edge.z;
  }
  return support;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093c320
NiPoint3 CalculateSupport<Capsule, SweptShape<Sphere> >(
    const Capsule& arShape1, const SweptShape<Sphere>& arShape2,
    const NiPoint3& arDirection)
{
  NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Sphere_2

// @f4 0x14093c760  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Capsule;
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};

extern NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093c760
NiPoint3 CalculateSupport<Capsule, Sphere>(const Capsule& arShape1, const Sphere& arShape2,
                                         const NiPoint3& arDirection)
{
  NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_Sphere

// @f4 0x14093d2b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Sphere {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    NiPoint3 Unit() const
    {
        float lenSq = x * x + y * y + z * z;
        float len = sqrtf(lenSq);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            return NiPoint3(x * inv, y * inv, z * inv);
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

namespace CombatMathUtilities {
template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Box;
class Capsule;
class Cone;
class HalfSpace;

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Cone& arShape, const NiPoint3& arDirection);

static __forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection)
{
    return arSphere.Center + arDirection.Unit() * arSphere.fRadius;
}

template <class T>
__forceinline NiPoint3 CalculateSupportInline(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection)
{
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

static __forceinline NiPoint3 CalculateSupport(const SweptShape<Sphere>& arSweptShape, const NiPoint3& arDirection)
{
    return CalculateSupportInline(arSweptShape, arDirection);
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093d2b0
template <>
NiPoint3 CalculateSupport<
    Cone,
    SweptShape<SweptShape<Sphere> >
>(
    const Cone& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection)
{
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    return support1 - CalculateSupportInline(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Sphere

// @f4 0x14093de20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_Sphere {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Cone;
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};

extern NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093de20
NiPoint3 CalculateSupport<Cone, Sphere>(const Cone& arShape1, const Sphere& arShape2,
                                         const NiPoint3& arDirection)
{
  NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_Sphere

// @f4 0x14093e970  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Sphere {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }

    NiPoint3 Unit() const
    {
        float lenSq = x * x + y * y + z * z;
        float len = sqrtf(lenSq);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            return NiPoint3(x * inv, y * inv, z * inv);
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

namespace CombatMathUtilities {
template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Box;
class Capsule;
class Cone;
class HalfSpace;

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const HalfSpace& arShape, const NiPoint3& arDirection);

static __forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection)
{
    return arSphere.Center + arDirection.Unit() * arSphere.fRadius;
}

template <class T>
__forceinline NiPoint3 CalculateSupportInline(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection)
{
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

static __forceinline NiPoint3 CalculateSupport(const SweptShape<Sphere>& arSweptShape, const NiPoint3& arDirection)
{
    return CalculateSupportInline(arSweptShape, arDirection);
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093e970
template <>
NiPoint3 CalculateSupport<
    HalfSpace,
    SweptShape<SweptShape<Sphere> >
>(
    const HalfSpace& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection)
{
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    return support1 - CalculateSupportInline(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Sphere

// @f4 0x14093ff20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Point_SweptShape_Sphere {

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const {
        return NiPoint3(x * s, y * s, z * s);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float Unitize() {
        float len = sqrtf(x * x + y * y + z * z);
        if (len > 1e-6f) {
            float inv = 1.0f / len;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return len;
    }
};

namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x14093ff20
template <>
NiPoint3 CalculateSupport<
    Point,
    SweptShape<SweptShape<Sphere> >>(
    const Point& arShape1,
    const SweptShape<SweptShape<Sphere> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = arShape1.Position;
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_Point_SweptShape_Sphere

// @f4 0x140940880  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Sphere {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 center;
  float radius;
};


inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
  NiPoint3 unit(arDirection);
  unit.Unitize();
  return arSphere.center + unit * arSphere.radius;
}

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x140940880
NiPoint3 CalculateSupport<Sphere, Sphere>(const Sphere& arShape1, const Sphere& arShape2,
                                         const NiPoint3& arDirection)
{
  NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
  return support1 - CalculateSupport(arShape2, -arDirection);
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Sphere_2

// @f4 0x140949b60  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_3 {
// CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Capsule>>,Point>: GJK intersection test.
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe. Q14: __forceinline loop twins (SupportLoop); throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  return (Dot(unit, c.segment.direction) > 0.0f ? c.segment.End()
                                               : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) +
         unit * c.radius;
}

static __forceinline NiPoint3 SupportLoop(const Capsule &c, const NiPoint3 &d) { return Support(c, d); }
__forceinline float DotS(const NiPoint3 &a, const NiPoint3 &b) { float fY = a.y * b.y; return a.x * b.x + fY + a.z * b.z; }
template <class T> __forceinline NiPoint3 SupportLoop(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = SupportLoop(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (DotS(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

extern NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> > &, const Point &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140949b60
bool CheckIntersection<SweptShape<SweptShape<Capsule> >, Point>(const SweptShape<SweptShape<Capsule> > &arShape1,
                                     const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = SupportLoop(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_3
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14096cd40  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_AABB_Capsule {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class AABB {
public:
  unsigned shapeType;
  NiPoint3 minimum, maximum;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0 ? maximum.x : minimum.x,
                    dir.y > 0 ? maximum.y : minimum.y,
                    dir.z > 0 ? maximum.z : minimum.z);
  }
};
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

template <class A, class B>
NiPoint3 CalculateSupport(const A &, const B &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096cd40
bool CheckIntersection<AABB, Capsule>(const AABB &arShape1,
                                      const Capsule &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 boxPoint = arShape1.Support(dir);
    simplex.Push(boxPoint - Support(arShape2, -dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_AABB_Capsule

// @f4 0x140970200  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_Box_Capsule {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return direction + start; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140970200
bool CheckIntersection<Box, Capsule>(const Box &arShape1,
                                     const Capsule &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = CalculateSupport(arShape1, dir);
    NiPoint3 opposite = Support(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Box_Capsule

// @f4 0x140972f50  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point_2 {
// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<Point>>: GJK intersection test (capsule vs swept point).
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe of the CombatMath family. Q14: __forceinline loop twin; throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T> inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (Dot(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  const NiPoint3 &kAxis = c.segment.direction;
  return (Dot(unit, kAxis) > 0.0f ? c.segment.start + c.segment.direction : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) + unit * c.radius;
}

extern NiPoint3 CalculateSupport(const Capsule &, const SweptShape<Point> &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140972f50
bool CheckIntersection<Capsule, SweptShape<Point> >(const Capsule &arShape1,
                                     const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point_2
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409736b0  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_AABB {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class AABB {
public:
  unsigned type;
  NiPoint3 minimum, maximum;
};
inline NiPoint3 CalculateSupport(const AABB &box, const NiPoint3 &d) {
  return NiPoint3(d.x > 0 ? box.maximum.x : box.minimum.x,
                  d.y > 0 ? box.maximum.y : box.minimum.y,
                  d.z > 0 ? box.maximum.z : box.minimum.z);
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  float projection = unit.dot(c.segment.direction);
  return (projection > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409736b0
bool CheckIntersection<Capsule, AABB>(const Capsule &arShape1,
                                     const AABB &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_AABB

// @f4 0x140973b50  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Box {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140973b50
bool CheckIntersection<Capsule, Box>(const Capsule &arShape1,
                                     const Box &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Box

// @f4 0x140973fc0  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Cone {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.Unitize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140973fc0
bool CheckIntersection<Capsule, Cone>(const Capsule &arShape1,
                                      const Cone &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Cone

// @f4 0x140974430  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_HalfSpace {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.Unitize();
    return result;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct PlaneEquation {
  NiPoint3 Normal;
  float fPosition;
};
class HalfSpace : public Shape {
public:
  PlaneEquation m_Plane;
  NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane,
                                 const NiPoint3 &direction) {
  NiPoint3 d = direction;
  if (d.dot(plane.m_Plane.Normal) < 0.0f) {
    NiPoint3 center = plane.Point;
    center += d * (real_46200000 / sqrtf(d.dot(d)));
    return center;
  } else {
    NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
    NiPoint3 forward = plane.m_Plane.Normal.cross(right);
    forward.Unitize();
    const float rightProjection = d.dot(right);
    right *= real_46200000 * (rightProjection > 0.0f   ? 1.0f
                              : rightProjection < 0.0f ? -1.0f
                                                       : 0.0f);
    const float forwardProjection = d.dot(forward);
    forward *= real_46200000 * (forwardProjection > 0.0f   ? 1.0f
                                : forwardProjection < 0.0f ? -1.0f
                                                           : 0.0f);
    return plane.Point + right + forward;
  }
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140974430
bool CheckIntersection<Capsule, HalfSpace>(const Capsule &arShape1,
                                           const HalfSpace &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_HalfSpace

// @f4 0x140977a30  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_Cone_Capsule {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.Unitize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977a30
bool CheckIntersection<Cone, Capsule>(const Cone &arShape1,
                                      const Capsule &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = CalculateSupport(arShape1, dir);
    NiPoint3 opposite = Support(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Cone_Capsule

// @f4 0x14097b320  game/ai/combat/CombatMathUtilities.cpp:1848
namespace ns_CombatMathUtilities_CheckIntersection_HalfSpace_Capsule {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }

  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p(*this);
    p.x *= scale;
    p.y *= scale;
    p.z *= scale;
    return p;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.Unitize();
    return result;
  }

  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  void Unitize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      const float inverse = 1.0f / length;
      x *= inverse;
      y *= inverse;
      z *= inverse;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct PlaneEquation {
  NiPoint3 Normal;
  float fPosition;
};
class HalfSpace : public Shape {
public:
  PlaneEquation m_Plane;
  NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane,
                                 const NiPoint3 &direction) {
  NiPoint3 d = direction;
  if (d.dot(plane.m_Plane.Normal) < 0.0f) {
    NiPoint3 center = plane.Point;
    center += d * (real_46200000 / sqrtf(d.dot(d)));
    return center;
  } else {
    NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
    NiPoint3 forward = plane.m_Plane.Normal.cross(right);
    forward.Unitize();
    const float rightProjection = d.dot(right);
    right *= real_46200000 * (rightProjection > 0.0f   ? 1.0f
                              : rightProjection < 0.0f ? -1.0f
                                                       : 0.0f);
    const float forwardProjection = d.dot(forward);
    forward *= real_46200000 * (forwardProjection > 0.0f   ? 1.0f
                                : forwardProjection < 0.0f ? -1.0f
                                                           : 0.0f);
    return plane.Point + right + forward;
  }
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return direction + start; }
  } segment;
  float radius;
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit(d);
  unit.Unitize();
  return (unit.dot(c.segment.direction) > 0.0f ? c.segment.End()
                                               : c.segment.Start()) +
         unit * c.radius;
}

NiPoint3 CalculateSupport(const Capsule &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097b320
bool CheckIntersection<HalfSpace, Capsule>(const HalfSpace &arShape1,
                                     const Capsule &arShape2) {
  Simplex simplex;
  {
    NiPoint3 first = CalculateSupport(arShape1, NiPoint3_UNIT_X);
    NiPoint3 second = CalculateSupport(arShape2, -NiPoint3_UNIT_X);
    simplex.Push(first - second);
  }
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = CalculateSupport(arShape1, dir);
    NiPoint3 opposite = Support(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_HalfSpace_Capsule

// @f4 0x14098af90  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);

template<>
// src: PC_PDB_2019 0x14098af90
float CalculateDistanceDispatcher2<SweptShape<Capsule>, Sphere>::CalculateDistance(
    const SweptShape<Capsule>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CalculateDistanceSquared(arShape1.baseShape.axis, capsule.axis);
    radius += arShape1.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Capsule_Sphere_2

// @f4 0x14098b610  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098b610
float CalculateDistanceDispatcher2<SweptShape<Point>, Sphere>::CalculateDistance(
    const SweptShape<Point>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule.axis, arShape1.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Point_Sphere_2

// @f4 0x14098b850  game/ai/combat/CombatMathUtilities.cpp:2091
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098b850
float CalculateDistanceDispatcher2<SweptShape<Sphere>, Sphere>::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Sphere& arShape2)
{
    Capsule capsule(arShape2, -arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule.axis, arShape1.baseShape.center);
    radius += arShape1.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_SweptShape_Sphere_2

// @f4 0x14098b950  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_AABB(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_AABB(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098baa0  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_AABB_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098bad0  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098bc40  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Box_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098bc70  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098bcb0  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098be30  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Capsule_Point(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098be70  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Capsule_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098c000  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Cone_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098c030  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098c320  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Point_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098c350  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Point_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098c380  game/ai/combat/CombatMathUtilities.cpp:2089
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Point_Capsule {
struct Point
{
    float x, y, z;
};

class Sphere
{
public:
    char pad[4];
    Point center;     // 0x04
    char pad10[0x20 - 0x10];
    float radius;               // 0x20
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const Point* a, const Point* b);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Point_Capsule(const Sphere* arShape1, const Sphere* arShape2)
{
    float distSq = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(&arShape2->center, &arShape1->center);
    float r = arShape2->radius;
    if (distSq <= r * r)
        return 0.0f;
    return sqrtf(distSq) - r;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Point_Capsule

// @f4 0x14098c3c0  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Point_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098ccc0  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);

template<>
// src: PC_PDB_2019 0x14098ccc0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Capsule> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CalculateDistanceSquared(capsule.axis, arShape2.baseShape.axis);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Capsule_2

// @f4 0x14098cf80  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098cf80
float CalculateDistanceDispatcher2<Sphere, SweptShape<Point> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Point>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule.axis, arShape2.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_Point_2

// @f4 0x14098d080  game/ai/combat/CombatMathUtilities.cpp:2090
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098d080
float CalculateDistanceDispatcher2<Sphere, SweptShape<Sphere> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule.axis, arShape2.baseShape.center);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_SweptShape_2

// @f4 0x14098d180  game/ai/combat/CombatMathUtilities.cpp:2089
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_AABB {
struct Sphere {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_AABB(const Sphere* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(arShape2, arShape1->center);
    float radius = arShape1->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_AABB

// @f4 0x14098d1c0  game/ai/combat/CombatMathUtilities.cpp:2089
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Box {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Box(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Box(const Sphere* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(arShape2, arShape1->center);
    float radius = arShape1->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Box

// @f4 0x14098d200  game/ai/combat/CombatMathUtilities.cpp:2089
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098d260  game/ai/combat/CombatMathUtilities.cpp:2089
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Cone {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Cone(const Sphere* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(arShape2, arShape1->center);
    float radius = arShape1->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_Sphere_Cone

// @f4 0x14098eba0  game/ai/combat/CombatMathUtilities.cpp:2087
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(static_cast<unsigned char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType)), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);


template<>
// src: PC_PDB_2019 0x14098eba0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsules[2] = {
        Capsule(arShape2.baseShape, arShape2.sweep),
        Capsule(arShape1.baseShape, arShape1.sweep)
    };
    const Capsule& second = capsules[0];
    const Capsule& first = capsules[1];
    float secondRadius = second.radius;
    float firstRadius = first.radius;
    float distanceSquared = CalculateDistanceSquared(first.axis, second.axis);
    float radius = firstRadius + secondRadius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_2

// @f4 0x14098f760  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3 {
extern "C" {
extern char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* ray, const float* target);
}

// A capsule query: start point, radius, and end point.
struct CapsuleQuery {
    uint64_t header;
    float startX;
    float startY;
    float startZ;
    float radius;
    float endX;
    float endY;
    float endZ;
};

struct Capsule {
    float header;
    float values[7];
    float radius;
};

struct QueryData {
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    float origin[3];
    float direction[3];
    float directionLengthSquared;
    float radius;
};

// Swept capsule against a shape: returns the penetration depth past the
// combined radii, or zero when the shapes do not reach each other.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3(const CapsuleQuery* arShape1, const Capsule* arShape2)
{
    QueryData query;
    query.flags = 0;
    query.mode = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    query.reserved = 0;

    float x = arShape1->startX;
    float y = arShape1->startY;
    float z = arShape1->startZ;

    float dx = (x + arShape1->endX) - x;
    float dy = (y + arShape1->endY) - y;
    float dz = (z + arShape1->endZ) - z;
    float radius = arShape1->radius;

    query.origin[0] = x;
    query.origin[1] = y;
    query.origin[2] = z;
    query.direction[0] = dx;
    query.direction[1] = dy;
    query.direction[2] = dz;
    query.directionLengthSquared = dy * dy + dx * dx + dz * dz;
    query.radius = radius;

    float distance = CombatMathUtilities_CalculateDistanceSquared_LineSegment(query.origin, arShape2->values);
    float combined = radius + arShape2->radius;
    if (distance <= combined * combined)
        return 0.0f;
    return sqrtf(distance) - combined;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Capsule_3

// @f4 0x14098f9b0  game/ai/combat/CombatMathUtilities.cpp:2085
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_3 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098f9b0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, Point >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Point& arShape2)
{
    Capsule capsule(arShape1.baseShape, arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CalculateDistanceSquared(capsule.axis, arShape2.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_SweptShape_Sphere_Point_3

// @f4 0x14098fa90  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_AABB(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098fc80  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098fcb0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098fec0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14098fef0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14098ff30  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x140990060  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const NiPoint3* a_point, const SegmentShape* a_segment);

// The capsule given as input: start at +8, radius at +0x14, the vector to the end at +0x18.
struct CapsuleInput
{
	void* m_unk00;
	NiPoint3 m_start;
	float m_radius;
	NiPoint3 m_toEnd;
};

// A sphere: centre at +4, radius at +0x20.
struct Capsule
{
	int m_unk00;
	NiPoint3 m_centre;
	float m_unk10;
	float m_unk14;
	float m_unk18;
	float m_unk1C;
	float m_radius;

	float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape(const CapsuleInput* a_capsule);
};

// The distance between the surfaces of this sphere and a capsule; 0 when they touch or overlap.
float Capsule::CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape(const CapsuleInput* arShape2)
{
	float capsuleRadius = arShape2->m_radius;
	NiPoint3 start = arShape2->m_start;
	CapsuleShape capsule(start, start + arShape2->m_toEnd, capsuleRadius);
	float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment(&m_centre, &capsule.m_segment);
	float radius = capsuleRadius + m_radius;
	if (distanceSquared <= radius * radius)
		return 0.0f;
	return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_SweptShape

// @f4 0x140990190  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_Point(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x1409901d0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Capsule_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x140990400  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Cone_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x140990430  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x1409907b0  game/ai/combat/CombatMathUtilities.cpp:2086
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_SweptShape {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x1409907b0
float CalculateDistanceDispatcher3<Point, SweptShape<Sphere> >::CalculateDistance(
    const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape2.baseShape, arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule.axis, arShape1.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_SweptShape

// @f4 0x140990890  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x1409908c0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x1409908f0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x140990930  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Point_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x140990a50  game/ai/combat/CombatMathUtilities.cpp:2084
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_AABB {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_AABB(const Sphere* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(arShape2, arShape1->center);
    float radius = arShape1->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_AABB

// @f4 0x140990a90  game/ai/combat/CombatMathUtilities.cpp:2084
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Box {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Box(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Box(const Sphere* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(arShape2, arShape1->center);
    float radius = arShape1->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Box

// @f4 0x140990ad0  game/ai/combat/CombatMathUtilities.cpp:2084
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x140990b30  game/ai/combat/CombatMathUtilities.cpp:2084
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Cone {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Cone(const Sphere* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(arShape2, arShape1->center);
    float radius = arShape1->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_Sphere_Cone

// @f4 0x14099ce70  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_AABB(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099cfc0  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099cff0  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099d160  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099d190  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099d1d0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule {
struct Vec3 {
    float x, y, z;
};

struct Sphere {
    uint32_t kind;      // 0x00
    Vec3 center;        // 0x04
    uint64_t unk10;     // 0x10
    uint64_t unk18;     // 0x18
    float radius;       // 0x20
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const Vec3* a, const Vec3* b);

// src: reasoned name - gap between two bounding spheres (distance minus sum of radii), clamped to zero.
float ComputeSphereGap(const Sphere* arShape1, const Sphere* arShape2) {
    float distSq = CombatMathUtilities_CalculateDistanceSquared_LineSegment(&arShape1->center, &arShape2->center);
    float sum = arShape1->radius + arShape2->radius;
    float sumSq = sum * sum;
    if (distSq <= sumSq)
        return 0.0f;
    return sqrtf(distSq) - sum;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule

// @f4 0x14099d350  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Point(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099d390  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Capsule_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099d520  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099d550  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099d700  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Sphere {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<HalfSpace, Sphere>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(arShape1);
    const Sphere& sphere = static_cast<const Sphere&>(arShape2);
    const float distance = halfSpace.normal.x * sphere.center.x + halfSpace.normal.y * sphere.center.y +
                           halfSpace.normal.z * sphere.center.z - halfSpace.distance;
    if (distance <= sphere.radius)
        return 0.0f;
    return distance - sphere.radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_HalfSpace_Sphere

// @f4 0x14099d840  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099d870  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099d8a0  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099d8e0  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099d950  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_Sphere {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Point, Sphere>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const Point& point = static_cast<const Point&>(arShape1);
    const Sphere& sphere = static_cast<const Sphere&>(arShape2);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Point_Sphere

// @f4 0x14099d9a0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Sphere>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const Sphere& sphere = static_cast<const Sphere&>(arShape1);
    const Sphere& otherSphere = static_cast<const Sphere&>(arShape2);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere

// @f4 0x14099dae0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_AABB {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_AABB(const SphereBound* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(arShape2, arShape1->center);
    float radius = arShape1->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_AABB

// @f4 0x14099db20  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Box {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Box(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Box(const SphereBound* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(arShape2, arShape1->center);
    float radius = arShape1->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Box

// @f4 0x14099db60  game/ai/combat/CombatMathUtilities.cpp:2093
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099dbc0  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Cone {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Cone(const SphereBound* arShape1, const void* arShape2)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(arShape2, arShape1->center);
    float radius = arShape1->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Cone

// @f4 0x14099dc00  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_HalfSpace {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, HalfSpace>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(arShape2);
    const Sphere& sphere = static_cast<const Sphere&>(arShape1);
    const float distance = halfSpace.normal.Dot(sphere.center) - halfSpace.distance;
    const float radius = sphere.radius;
    if (distance <= radius)
        return 0.0f;
    return distance - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_HalfSpace

// @f4 0x14099dc50  game/ai/combat/CombatMathUtilities.cpp:2093
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Point {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Point>::CalculateDistance(const Shape& arShape1, const Shape& arShape2)
{
    const Sphere& sphere = static_cast<const Sphere&>(arShape1);
    const Point& point = static_cast<const Point&>(arShape2);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_Sphere_Point

// @f4 0x14099dcd0  game/ai/combat/CombatMathUtilities.h:453
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_Point_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099dd00  game/ai/combat/CombatMathUtilities.h:455
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_Point_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099dd30  game/ai/combat/CombatMathUtilities.h:448
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistance_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099dd70  game/ai/combat/CombatMathUtilities.h:451
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_Point_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}

// @f4 0x14099de50  game/ai/combat/CombatMathUtilities.h:454
namespace ns_CombatMathUtilities_CalculateDistance_Sphere_AABB {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_Sphere_AABB(const Sphere* arSphere, const void* arAABB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(arAABB, arSphere->center);
    float radius = arSphere->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_Sphere_AABB

// @f4 0x14099de90  game/ai/combat/CombatMathUtilities.h:456
namespace ns_CombatMathUtilities_CalculateDistance_Sphere_Box {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Box(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_Sphere_Box(const Sphere* arSphere, const void* arBox)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(arBox, arSphere->center);
    float radius = arSphere->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_Sphere_Box

// @f4 0x14099ded0  game/ai/combat/CombatMathUtilities.h:449
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}

// @f4 0x14099df30  game/ai/combat/CombatMathUtilities.h:452
namespace ns_CombatMathUtilities_CalculateDistance_Sphere_Cone {
struct Sphere {
    uint32_t type;
    float center[3];
    float fRadius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_Sphere_Cone(const Sphere* arSphere, const void* arCone)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(arCone, arSphere->center);
    float radius = arSphere->fRadius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_Sphere_Cone

// @f4 0x1409b17b0  game/ai/combat/CombatMathUtilities.cpp:2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Point {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<AABB, Point>::CheckIntersection(const Shape& arShape1, const Shape& arShape2)
{
    const AABB& box = static_cast<const AABB&>(arShape1);
    const Point& point = static_cast<const Point&>(arShape2);
    return point.position.x >= box.minimum.x && point.position.x <= box.maximum.x &&
           point.position.y >= box.minimum.y && point.position.y <= box.maximum.y &&
           point.position.z >= box.minimum.z && point.position.z <= box.maximum.z;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Point

// @f4 0x1409b1e00  game/ai/combat/CombatMathUtilities.cpp:2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Point {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<HalfSpace, Point>::CheckIntersection(const Shape& arShape1, const Shape& arShape2)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(arShape1);
    const Point& point = static_cast<const Point&>(arShape2);
    return halfSpace.normal.Dot(point.position) <= halfSpace.distance;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Point

// @f4 0x1409b1e30  game/ai/combat/CombatMathUtilities.cpp:2080
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
};


bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Sphere(Object* apArg1, Object2* apArg2)
{
    return (((((apArg1->m8 * apArg2->m8) + (apArg1->m4 * apArg2->m4)) + (apArg1->mc * apArg2->mc)) - apArg1->m10) <= apArg2->m10);
}

// @f4 0x1409b1f60  game/ai/combat/CombatMathUtilities.cpp:2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_AABB {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, AABB>::CheckIntersection(const Shape& arShape1, const Shape& arShape2)
{
    const Point& point = static_cast<const Point&>(arShape1);
    const AABB& box = static_cast<const AABB&>(arShape2);
    return point.position.x >= box.minimum.x && point.position.x <= box.maximum.x &&
           point.position.y >= box.minimum.y && point.position.y <= box.maximum.y &&
           point.position.z >= box.minimum.z && point.position.z <= box.maximum.z;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_AABB

// @f4 0x1409b2000  game/ai/combat/CombatMathUtilities.cpp:2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_HalfSpace {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, HalfSpace>::CheckIntersection(const Shape& arShape1, const Shape& arShape2)
{
    const Point& point = static_cast<const Point&>(arShape1);
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(arShape2);
    return halfSpace.normal.Dot(point.position) <= halfSpace.distance;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_HalfSpace

// @f4 0x1409b2290  game/ai/combat/CombatMathUtilities.cpp:2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_HalfSpace {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    float GetDistance(const NiPoint3& point) const { return normal.Dot(point) - distance; }
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, HalfSpace>::CheckIntersection(const Shape& arShape1, const Shape& arShape2)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(arShape2);
    const Sphere& sphere = static_cast<const Sphere&>(arShape1);
    return halfSpace.GetDistance(sphere.center) <= sphere.radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_HalfSpace
