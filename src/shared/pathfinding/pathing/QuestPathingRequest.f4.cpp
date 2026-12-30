// Functions of shared/pathfinding/pathing/QuestPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "shared/MovementMessage.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"

// @f4 0x140288d40  bscore/BSTArray.inl:629
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class Unknown_NavmeshArray;

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& aRHS);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_NavmeshArray* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a virtual path.  src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation& aLocation);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

// The allocator of a BSTSmallArray with room for 112 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: PC_PDB_2019 BSTSmallArrayHeapAllocator<112>
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[14];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >.
template <class T>
class Unknown_Array {
public:
    T* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<T*>(items);
    }

    template <class A>
    void Construct(uint32_t index, A aArg)
    {
        new (Data() + index) T(aArg);
    }

    // Appends a node built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140288d40 (BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation>)
    template <class A>
    uint32_t BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(A aP0)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Construct(index, aP0);
        }
        return index;
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

static_assert(sizeof(BSPathingLocation) == 48, "BSPathingLocation");
static_assert(sizeof(BSVirtualPathingNode) == 56, "BSVirtualPathingNode");
static_assert(sizeof(Unknown_Allocator) == 120, "allocator");

template uint32_t Unknown_Array<BSVirtualPathingNode>::BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation<BSPathingLocation>(BSPathingLocation aP0);
