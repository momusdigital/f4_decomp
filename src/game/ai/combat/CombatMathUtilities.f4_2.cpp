// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include <float.h>

// @f4 0x140943830  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_3 {
// CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<AABB>>,Point>: GJK intersection test of a twice-swept box
// and a point. Port of the matched CheckIntersection<SweptShape<Capsule>,Point> (0x1409603d0) and the
// SweptShape<AABB> loops of earlier contributors (0x140959300, 0x140959850): the inner swept support 0x1409382c0 is
// called out of line at the first push and inlined in the loop (Q14 twin). Outer translation: Dot and add written member
// by member at the first push; named y,x,z locals in the loop (rule A).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  ~BSTArray() {
    if (data()) {
      this->ExtendedBuffer.allocator.Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y, d.z > 0.0f ? a.Max.z : a.Min.z);
}

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) {
  NiPoint3 kResult(arPoint.m_Point.x, arPoint.m_Point.y, arPoint.m_Point.z);
  return kResult;
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection);

inline NiPoint3 CalculateSupport(const SweptShape<SweptShape<AABB> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (arDirection.x * arShape.Translation.x + arDirection.y * arShape.Translation.y + arDirection.z * arShape.Translation.z > 0.0f) {
    kSupport.x += arShape.Translation.x;
    kSupport.y += arShape.Translation.y;
    kSupport.z += arShape.Translation.z;
  }
  return kSupport;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}
// Q14: loop-site twin of the inner swept support 0x1409382c0 (called out of line at the first push, inlined in the
// loop), after the matched CheckIntersection<SweptShape<AABB>,Capsule> twin.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport = kSupport + CopyPoint(arShape.Translation);
  return kSupport;
}
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<AABB> > &arShape1, const Point &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupportLoop(arShape1.mShape, arDirection);
  const float ty = arShape1.Translation.y;
  const float tx = arShape1.Translation.x;
  const float tz = arShape1.Translation.z;
  if (arDirection.x * tx + arDirection.y * ty + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += ty;
    kSupport.z += tz;
  }
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return kSupport - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140943830
bool CheckIntersection(const SweptShape<SweptShape<AABB> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 kFirst = CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X);
  simplex.push_back(kFirst);
  NiPoint3 dir = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, dir));
    if (!(Dot(simplex.back(), dir) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, dir))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_3
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140958eb0  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_6 {
// CombatMathUtilities::CheckIntersection<SweptShape<AABB>,Box>: GJK intersection test (port of the Cone twin).
// Builds on the SweptShape<AABB>,Box near miss (byte-identical apart from the call) and earlier contributors' recipes.
// CalculateSupport<AABB>(SweptShape) is called out of line at the first push and inlined in the loop: the loop site uses
// a __forceinline twin (Q14). CalculateSupport(Box) declared noalias; UpdateSimplex not (the game reloads the direction).
// Loop twin: the box part through the plain CalculateSupport(AABB) call (fixes the y/z support registers), and the Dot
// with named Translation locals for x and z (used in the Dot and the add) and a named y product term.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  float fY = a.y * b.y;
  return a.x * b.x + fY + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  ~BSTArray() {
    if (data()) {
      this->ExtendedBuffer.allocator.Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Box;
__declspec(noalias) NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const float tx = arShape.Translation.x;
  float fy = arDirection.y * arShape.Translation.y;
  const float tz = arShape.Translation.z;
  if (arDirection.x * tx + fy + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += arShape.Translation.y;
    kSupport.z += tz;
  }
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140958eb0 (ported from the Cone twin 0x140959850)
bool CheckIntersection(const SweptShape<AABB> &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, dir));
    if (!(Dot(simplex.back(), dir) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, dir))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Box_6
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140959850  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_6 {
// CombatMathUtilities::CheckIntersection<SweptShape<AABB>,Cone>: GJK intersection test.
// Builds on the SweptShape<AABB>,Box near miss (byte-identical apart from the call) and earlier contributors' recipes.
// CalculateSupport<AABB>(SweptShape) is called out of line at the first push and inlined in the loop: the loop site uses
// a __forceinline twin (Q14). CalculateSupport(Cone) declared noalias; UpdateSimplex not (the game reloads the direction).
// Loop twin: the box part through the plain CalculateSupport(AABB) call (fixes the y/z support registers), and the Dot
// with named Translation locals for x and z (used in the Dot and the add) and a named y product term.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  float fY = a.y * b.y;
  return a.x * b.x + fY + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  ~BSTArray() {
    if (data()) {
      this->ExtendedBuffer.allocator.Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Cone;
// src: PC_PDB_2019 0x1408cb980
__declspec(noalias) NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const float tx = arShape.Translation.x;
  float fy = arDirection.y * arShape.Translation.y;
  const float tz = arShape.Translation.z;
  if (arDirection.x * tx + fy + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += arShape.Translation.y;
    kSupport.z += tz;
  }
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140959850
bool CheckIntersection(const SweptShape<AABB> &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, dir));
    if (!(Dot(simplex.back(), dir) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, dir))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Cone_6
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140959ca0  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_6 {
// CombatMathUtilities::CheckIntersection<SweptShape<AABB>,HalfSpace>: GJK intersection test.
// Builds on the SweptShape<AABB>,Box near miss (byte-identical apart from the call) and earlier contributors' recipes.
// CalculateSupport<AABB>(SweptShape) is called out of line at the first push and inlined in the loop: the loop site uses
// a __forceinline twin (Q14). CalculateSupport(HalfSpace) declared noalias; UpdateSimplex not (the game reloads the direction).
// Loop twin: the box part through the plain CalculateSupport(AABB) call (fixes the y/z support registers), and the Dot
// with named Translation locals for x and z (used in the Dot and the add) and a named y product term.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  float fY = a.y * b.y;
  return a.x * b.x + fY + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  ~BSTArray() {
    if (data()) {
      this->ExtendedBuffer.allocator.Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class HalfSpace;
// src: PC_PDB_2019 0x1408cbe90
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const float tx = arShape.Translation.x;
  float fy = arDirection.y * arShape.Translation.y;
  const float tz = arShape.Translation.z;
  if (arDirection.x * tx + fy + arDirection.z * tz > 0.0f) {
    kSupport.x += tx;
    kSupport.y += arShape.Translation.y;
    kSupport.z += tz;
  }
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
bool CheckIntersection(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140959ca0
bool CheckIntersection(const SweptShape<AABB> &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.back();
  char result = -1;
  unsigned iteration = 0;
  do {
    if (iteration >= 20)
      break;
    simplex.push_back(SupportLoop(arShape1, arShape2, dir));
    if (!(Dot(simplex.back(), dir) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, dir))
      result = 1;
    ++iteration;
  } while (result == -1);
  return result == 1;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_HalfSpace_6
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
