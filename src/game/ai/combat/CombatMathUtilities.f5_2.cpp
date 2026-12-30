// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140968cd0  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_6 {
// CombatMathUtilities::CheckIntersection<SweptShape<Point>, AABB>: GJK test of a swept point against a box.
// src: PC_PDB_2019 0x140968cd0 (names, parameters, locals and the shape layouts from the pack's pdb types)
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The engine's small-buffer allocator (bscore/bstsmallarray.h): up to SIZE bytes live in the array object itself.
class BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    void Deallocate();
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.uiAllocSize = 0; ExtendedBuffer.bLocal = 1; }
    void* QBuffer() { return ExtendedBuffer.bLocal ? ExtendedBuffer.Local : ExtendedBuffer.pHeap; }
    uint32_t QAllocSize() const { return ExtendedBuffer.uiAllocSize; }

    // the PDB's one field: an unnamed type holding the size, the in-place flag and the buffer
    struct {
        uint32_t uiAllocSize : 31;
        uint32_t bLocal : 1;
        union {
            void* pHeap;
            char Local[SIZE];
        };
    } ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(T));
    }
    uint32_t Add(T&& item) {
        uint32_t index = AddUninitialized();
        new (static_cast<T*>(QBuffer()) + index) T(item);
        return index;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

inline float DotProduct(const NiPoint3& kA, const NiPoint3& kB) {
    return kA.x * kB.x + kA.y * kB.y + kA.z * kB.z;
}

extern const NiPoint3 NiPoint3_UNIT_X;   // (1, 0, 0): the first search direction

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    uint32_t uiShapeType;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

template <class SHAPE>
class SweptShape : public ShapeT<SweptShape<SHAPE> > {
public:
    SHAPE mShape;
    NiPoint3 Translation;
};

bool UpdateSimplex(BSTSmallArray<NiPoint3, 4>& simplex, NiPoint3& dir);

inline NiPoint3 CalculateSupport(const Point& arPoint, const NiPoint3& arDir) {
    return arPoint.Position;
}

inline NiPoint3 CalculateSupport(const AABB& arBox, const NiPoint3& arDir) {
    return NiPoint3(arDir.x > 0.0f ? arBox.Max.x : arBox.Min.x,
                    arDir.y > 0.0f ? arBox.Max.y : arBox.Min.y,
                    arDir.z > 0.0f ? arBox.Max.z : arBox.Min.z);
}

template <class SHAPE>
inline NiPoint3 CalculateSupport(const SweptShape<SHAPE>& arSwept, const NiPoint3& arDir) {
    const NiPoint3& translation = arSwept.Translation;
    NiPoint3 support = CalculateSupport(arSwept.mShape, arDir);
    if (DotProduct(translation, arDir) > 0.0f)
        support += translation;
    return support;
}

template <class SHAPE1, class SHAPE2>
NiPoint3 CalculateSupport(const SHAPE1& arShape1, const SHAPE2& arShape2, const NiPoint3& arDir) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDir);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDir);
    return support1 - support2;
}

template <class SHAPE1, class SHAPE2>
bool CheckIntersection(const SHAPE1& arShape1, const SHAPE2& arShape2) {
    BSTSmallArray<NiPoint3, 4> simplex;
    simplex.Add(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
    NiPoint3 dir = -simplex[simplex.size - 1];
    int8_t iResult = -1;
    uint32_t uiIteration = 0;
    // GJK: grow the simplex towards the origin until it encloses it (1) or a support point falls short (0)
    while (iResult == -1 && uiIteration < 20) {
        NiPoint3 support1 = CalculateSupport(arShape1, dir);
        NiPoint3 support2 = CalculateSupport(arShape2, -dir);
        simplex.Add(support1 - support2);
        const NiPoint3& last = simplex[simplex.size - 1];
        if (DotProduct(last, dir) < 0.0f)
            iResult = 0;
        else if (UpdateSimplex(simplex, dir))
            iResult = 1;
        ++uiIteration;
    }
    return iResult == 1;
}

template bool CheckIntersection<SweptShape<Point>, AABB>(const SweptShape<Point>& arShape1, const AABB& arShape2);

}   // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_6
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140969470  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6 {
// CombatMathUtilities::CheckIntersection<SweptShape<Point>, Capsule>: GJK test of a swept point against a capsule.
// src: PC_PDB_2019 0x140969470 (names, parameters, locals and the shape layouts from the pack's pdb types)
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The engine's small-buffer allocator (bscore/bstsmallarray.h): up to SIZE bytes live in the array object itself.
class BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    void Deallocate();
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.uiAllocSize = 0; ExtendedBuffer.bLocal = 1; }
    void* QBuffer() { return ExtendedBuffer.bLocal ? ExtendedBuffer.Local : ExtendedBuffer.pHeap; }
    uint32_t QAllocSize() const { return ExtendedBuffer.uiAllocSize; }

    // the PDB's one field: an unnamed type holding the size, the in-place flag and the buffer
    struct {
        uint32_t uiAllocSize : 31;
        uint32_t bLocal : 1;
        union {
            void* pHeap;
            char Local[SIZE];
        };
    } ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(T));
    }
    uint32_t Add(T&& item) {
        uint32_t index = AddUninitialized();
        new (static_cast<T*>(QBuffer()) + index) T(item);
        return index;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

inline float DotProduct(const NiPoint3& kA, const NiPoint3& kB) {
    return kA.x * kB.x + kA.y * kB.y + kA.z * kB.z;
}

extern const NiPoint3 NiPoint3_UNIT_X;   // (1, 0, 0): the first search direction

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    uint32_t uiShapeType;
};

class LineSegment {
public:
    NiPoint3 GetEnd() const { return Start + Direction; }

    NiPoint3 Start;
    NiPoint3 Direction;
    float fLength;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

template <class SHAPE>
class SweptShape : public ShapeT<SweptShape<SHAPE> > {
public:
    SHAPE mShape;
    NiPoint3 Translation;
};

bool UpdateSimplex(BSTSmallArray<NiPoint3, 4>& simplex, NiPoint3& dir);

inline NiPoint3 CalculateSupport(const Point& arPoint, const NiPoint3& arDir) {
    return arPoint.Position;
}

template <class SHAPE>
inline NiPoint3 CalculateSupport(const SweptShape<SHAPE>& arSwept, const NiPoint3& arDir) {
    NiPoint3 support = CalculateSupport(arSwept.mShape, arDir);
    if (DotProduct(arDir, arSwept.Translation) > 0.0f)
        support = support + arSwept.Translation;
    return support;
}

inline NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDir) {
    NiPoint3 normal = arDir;
    normal.Unitize();
    // the segment end lying further along the direction, pushed out by the radius
    return ((DotProduct(normal, arCapsule.Segment.Direction) > 0.0f)
                ? arCapsule.Segment.GetEnd()
                : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z))
        + normal * arCapsule.fRadius;
}

template <class SHAPE1, class SHAPE2>
NiPoint3 CalculateSupport(const SHAPE1& arShape1, const SHAPE2& arShape2, const NiPoint3& arDir) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDir);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDir);
    return support1 - support2;
}

template <class SHAPE1, class SHAPE2>
bool CheckIntersection(const SHAPE1& arShape1, const SHAPE2& arShape2) {
    BSTSmallArray<NiPoint3, 4> simplex;
    simplex.Add(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
    NiPoint3 dir = -simplex[simplex.size - 1];
    int8_t iResult = -1;
    uint32_t uiIteration = 0;
    // GJK: grow the simplex towards the origin until it encloses it (1) or a support point falls short (0)
    while (iResult == -1 && uiIteration < 20) {
        NiPoint3 support1 = CalculateSupport(arShape1, dir);
        NiPoint3 support2 = CalculateSupport(arShape2, -dir);
        simplex.Add(support1 - support2);
        const NiPoint3& last = simplex[simplex.size - 1];
        if (DotProduct(last, dir) < 0.0f)
            iResult = 0;
        else if (UpdateSimplex(simplex, dir))
            iResult = 1;
        ++uiIteration;
    }
    return iResult == 1;
}

template bool CheckIntersection<SweptShape<Point>, Capsule>(const SweptShape<Point>& arShape1, const Capsule& arShape2);

}   // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409748a0  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Sphere_2 {
// CombatMathUtilities::CheckIntersection<Capsule, Sphere>: GJK test of a capsule against a sphere.
// src: PC_PDB_2019 0x1409748a0 (names, parameters, locals and the shape layouts from the pack's pdb types)
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The engine's small-buffer allocator (bscore/bstsmallarray.h): up to SIZE bytes live in the array object itself.
class BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    void Deallocate();
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.uiAllocSize = 0; ExtendedBuffer.bLocal = 1; }
    void* QBuffer() { return ExtendedBuffer.bLocal ? ExtendedBuffer.Local : ExtendedBuffer.pHeap; }
    uint32_t QAllocSize() const { return ExtendedBuffer.uiAllocSize; }

    // the PDB's one field: an unnamed type holding the size, the in-place flag and the buffer
    struct {
        uint32_t uiAllocSize : 31;
        uint32_t bLocal : 1;
        union {
            void* pHeap;
            char Local[SIZE];
        };
    } ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(QBuffer())[index]; }
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, QAllocSize(), sizeof(T));
    }
    uint32_t Add(T&& item) {
        uint32_t index = AddUninitialized();
        new (static_cast<T*>(QBuffer()) + index) T(item);
        return index;
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

inline float DotProduct(const NiPoint3& kA, const NiPoint3& kB) {
    return kA.x * kB.x + kA.y * kB.y + kA.z * kB.z;
}

extern const NiPoint3 NiPoint3_UNIT_X;   // (1, 0, 0): the first search direction

namespace CombatMathUtilities {

template <class T>
class ShapeT {
public:
    uint32_t uiShapeType;
};

class LineSegment {
public:
    NiPoint3 GetEnd() const { return Start + Direction; }

    NiPoint3 Start;
    NiPoint3 Direction;
    float fLength;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

bool UpdateSimplex(BSTSmallArray<NiPoint3, 4>& simplex, NiPoint3& dir);

inline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDir) {
    NiPoint3 normal = arDir;
    normal.Unitize();
    return normal * arSphere.fRadius + arSphere.Center;
}

inline NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDir) {
    NiPoint3 normal = arDir;
    normal.Unitize();
    // the segment end lying further along the direction, pushed out by the radius
    return ((DotProduct(normal, arCapsule.Segment.Direction) > 0.0f)
                ? arCapsule.Segment.GetEnd()
                : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z))
        + normal * arCapsule.fRadius;
}

template <class SHAPE1, class SHAPE2>
NiPoint3 CalculateSupport(const SHAPE1& arShape1, const SHAPE2& arShape2, const NiPoint3& arDir) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDir);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDir);
    return support1 - support2;
}

template <class SHAPE1, class SHAPE2>
bool CheckIntersection(const SHAPE1& arShape1, const SHAPE2& arShape2) {
    BSTSmallArray<NiPoint3, 4> simplex;
    simplex.Add(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
    NiPoint3 dir = -simplex[simplex.size - 1];
    int8_t iResult = -1;
    uint32_t uiIteration = 0;
    // GJK: grow the simplex towards the origin until it encloses it (1) or a support point falls short (0)
    while (iResult == -1 && uiIteration < 20) {
        NiPoint3 support1 = CalculateSupport(arShape1, dir);
        NiPoint3 support2 = CalculateSupport(arShape2, -dir);
        simplex.Add(support1 - support2);
        const NiPoint3& last = simplex[simplex.size - 1];
        if (DotProduct(last, dir) < 0.0f)
            iResult = 0;
        else if (UpdateSimplex(simplex, dir))
            iResult = 1;
        ++uiIteration;
    }
    return iResult == 1;
}

template bool CheckIntersection<Capsule, Sphere>(const Capsule& arShape1, const Sphere& arShape2);

}   // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Sphere_2
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
