// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <float.h>
#include "types/ScrapHeap.h"
#include "types/BSNavmesh.h"

// @f4 0x142564d50  bscore/BSTArray.inl:219
namespace ns_BSTArray_AppendTo_BSFastNavmeshVertHandle {
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int capacity,
                   unsigned int newCapacity, unsigned int itemSize);

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at BSTArrayBase_IAllocatorFunctor_vftable) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};


// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
    unsigned int GetSize() const { return size; }

    const T* begin() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data);
        }
        return pResult;
    }

    const T* end() const
    {
        const T* pResult = 0;
        if (size) {
            pResult = static_cast<const T*>(data) + size;
        }
        return pResult;
    }

    // Makes sure there is room for the given number of elements.
    bool Reserve(unsigned int uiCount)
    {
        if (capacity < uiCount) {
            BSTArrayAllocatorFunctorScope<Allocator> scope(this);
            return BSTArrayBase_SetAllocSize(this, scope.functor, capacity, uiCount, sizeof(T));
        }
        return true;
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }

    unsigned int Add(const T& arValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF) {
            new (GetData() + uiIndex) T(arValue);
        }
        return uiIndex;
    }

    template <class T2, class Allocator2>
    bool AppendTo(BSTArray<T2, Allocator2>& arDestArray) const;
};


// A vertex of a navmesh, named by the mesh and the vertex's index in it.
struct BSFastNavmeshVertHandle {
    BSFastNavmeshVertHandle(const BSFastNavmeshVertHandle& arOther) : pNavmesh(arOther.pNavmesh), usVertex(arOther.usVertex) {}

    BSNavmesh* pNavmesh;
    unsigned short usVertex;
};

// src: PC_PDB_2019 0x142564d50
template <class T, class Allocator>
template <class T2, class Allocator2>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<T2, Allocator2>& arDestArray) const
{
    bool bResult = true;
    if (arDestArray.Reserve(arDestArray.GetSize() + GetSize())) {
        const T* pIter = begin();
        const T* pEnd = end();
        for (; pIter != pEnd; ++pIter) {
            arDestArray.Add(*pIter);
        }
    } else {
        bResult = false;
    }
    return bResult;
}

template bool BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshVertHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshVertHandle, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSFastNavmeshVertHandle

// @f4 0x142567120  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

template <class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[Count * sizeof(T)];
    };
    BSTArrayBase elements;
public:
    BSTSmallArray() : capacity(0x80000000u) { BSTArrayBase_ctor(&elements); }
};

namespace VelocityObstacle {
    struct Polygon {
        NiPoint3 BoundsMin, BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
        Polygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
                    BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    };
    struct ObstaclePolygon {
        Polygon PolygonData;
        enum VO_TYPE { DefaultType = 1 } eType;
        ObstaclePolygon() : eType(DefaultType) {}
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x142567120
void BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef VelocityObstacle::ObstaclePolygon Item;
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_VelocityObstacle_ObstaclePolygon_BSScrapArrayAllocator

// @f4 0x1425671c0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_VelocityObstacle {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

template <class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[Count * sizeof(T)];
    };
    BSTArrayBase elements;
public:
    BSTSmallArray() : capacity(0x80000000u) { BSTArrayBase_ctor(&elements); }
};

namespace VelocityObstacle {
    struct Polygon {
        NiPoint3 BoundsMin, BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
        Polygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
                    BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    };
    struct ObstaclePolygon {
        Polygon PolygonData;
        enum VO_TYPE { DefaultType = 1 } eType;
        ObstaclePolygon() : eType(DefaultType) {}
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1425671c0
void BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef VelocityObstacle::ObstaclePolygon Item;
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_VelocityObstacle
