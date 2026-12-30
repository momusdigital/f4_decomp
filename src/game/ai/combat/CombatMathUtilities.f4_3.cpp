// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x14095a0f0  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (allocator class names), reasoned from inline storage use
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw(); // src: PC_PDB_2019 0x141b11be0

protected:
    enum StorageMode : unsigned { HeapStorage, InlineStorage };

    struct AllocationDetails {
        unsigned capacity : 31;
        StorageMode storageMode : 1;
    };

    BSTSmallArrayHeapAllocatorCore() { allocation.capacity = 0; }

    AllocationDetails allocation;
};

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
protected:
    BSTSmallArrayHeapAllocator()
    {
        allocation.storageMode = InlineStorage;
    }

    void* QBuffer()
    {
        return allocation.storageMode == InlineStorage ? inlineBuffer : heapBuffer;
    }

private:
    union {
        unsigned char inlineBuffer[InlineBytes];
        void* heapBuffer;
    };
};

// src: PC_PDB_2019 (class names), reasoned from simplex operations
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T* AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned index = BSTArrayBase::AddUninitialized(functor, this->allocation.capacity, sizeof(T));
        return static_cast<T*>(this->QBuffer()) + index;
    }

public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    void Push(T&& item)
    {
        new (AddUninitialized()) T(static_cast<T&&>(item));
    }

    T& Back()
    {
        return static_cast<T*>(this->QBuffer())[size - 1];
    }
};

template <class T, unsigned InlineCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * InlineCount> > {};

extern const NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {

// src: PC_PDB_2019 (shape names and layout), reasoned names for the bounds
template <class Shape>
class ShapeT {
    unsigned shapeType;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 m_Point;
};

template <class Shape>
class SweptShape : public ShapeT<SweptShape<Shape> > {
public:
    Shape mShape;
    NiPoint3 Translation;
};

// src: PC_PDB_2019 0x1409382c0
template <class Shape>
NiPoint3 CalculateSupport(const SweptShape<Shape>& shape, const NiPoint3& direction) throw();

// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4>& simplex, NiPoint3& dir) throw();

// src: reasoned name for support relative to the point
inline NiPoint3 SubtractPoint(const NiPoint3& support, const Point& point)
{
    NiPoint3 result;
    result.x = support.x - point.m_Point.x;
    result.y = support.y - point.m_Point.y;
    result.z = support.z - point.m_Point.z;
    return result;
}

// src: reasoned names for vector negation, dot product and swept box support
inline NiPoint3 Opposite(const NiPoint3& point)
{
    // Q14: Negate components in the order used by the support calculation.
    NiPoint3 opposite;
    opposite.z = -point.z;
    opposite.y = -point.y;
    opposite.x = -point.x;
    return opposite;
}

inline float Dot(const NiPoint3& left, const NiPoint3& right)
{
    return left.x * right.x + left.y * right.y + left.z * right.z;
}

inline NiPoint3 SweptBoxSupport(const SweptShape<AABB>& shape, const NiPoint3& dir)
{
    NiPoint3 support;
    support.z = dir.z > 0.0f ? shape.mShape.maximum.z : shape.mShape.minimum.z;
    support.y = dir.y > 0.0f ? shape.mShape.maximum.y : shape.mShape.minimum.y;
    support.x = dir.x > 0.0f ? shape.mShape.maximum.x : shape.mShape.minimum.x;

    // Q14: Keep the component evaluation order of the swept support calculation.
    NiPoint3 translation;
    translation.y = shape.Translation.y;
    translation.x = shape.Translation.x;
    translation.z = shape.Translation.z;
    const float projection = dir.y * translation.y + dir.x * translation.x + dir.z * translation.z;
    if (projection > 0.0f) {
        support.x += translation.x;
        support.y += translation.y;
        support.z += translation.z;
    }
    return support;
}

template <class Shape1, class Shape2>
bool CheckIntersection(const Shape1& arShape1, const Shape2& arShape2);

template <>
// src: PC_PDB_2019 0x14095a0f0
bool CheckIntersection<SweptShape<AABB>, Point>(const SweptShape<AABB>& arShape1,
                                              const Point& arShape2)
{
    NiPoint3 dir;
    BSTSmallArray<NiPoint3, 4> simplex;
    NiPoint3 support;
    {
        // Q14: Finish using the initial support before appending it to the simplex.
        const NiPoint3 initial = CalculateSupport(arShape1, NiPoint3_UNIT_X);
        support = SubtractPoint(initial, arShape2);
    }
    simplex.Push(static_cast<NiPoint3&&>(support));
    dir = Opposite(simplex.Back());

    // src: reasoned names for the simplex search states
    enum Result : unsigned char { Separated, Intersecting, Searching = 0xff };
    Result result = Searching;
    unsigned iteration = 0;
    do {
        if (iteration >= 20)
            break;

        simplex.Push(SubtractPoint(SweptBoxSupport(arShape1, dir), arShape2));
        if (!(Dot(simplex.Back(), dir) >= 0.0f))
            result = Separated;
        else if (UpdateSimplex(simplex, dir))
            result = Intersecting;

        ++iteration;
    } while (result == Searching);
    return result == Intersecting;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409b33d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_CombatMathUtilities {
// src: PC_PDB_2019 0x1409b33d0

// Private stand-ins until include/ has the types.

namespace CombatMathUtilities
{
// src: PDB 1.10.155 (the size, 0xA0)
class GenericShape
{
public:
    uint8_t unknown000[0xA0];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex, Remove and RemoveAt with
// their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<CombatMathUtilities::GenericShape> BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::RemoveAt(
    BSTArrayIterator<CombatMathUtilities::GenericShape> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return end();
    return BSTArrayIterator<CombatMathUtilities::GenericShape>(static_cast<CombatMathUtilities::GenericShape*>(QBuffer()) + uiIndex);
}
}   // namespace ns_BSTArray_RemoveAt_CombatMathUtilities
