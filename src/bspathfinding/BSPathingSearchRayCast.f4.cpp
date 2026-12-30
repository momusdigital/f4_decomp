// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/MovementMessage.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingNode.h"

// @f4 0x142556ee0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSPathingNode_576 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};


// The zero point (NiPoint3::ZERO).
extern const NiPoint3 NiPoint3_ZERO;

// A place on the navmeshes.  src: PC_PDB_2019 BSPathingLocation (layout), f4decomp_symbols.json (constructor, destructor)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a path.  src: PC_PDB_2019 BSPathingNode (layout), f4decomp_symbols.json (constructor)
class BSPathingNode {
public:
    BSPathingNode(const BSPathingLocation& location, const NiPoint3& tangent);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

// A BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >.
class Unknown_Array {
public:
    BSPathingNode* GetData()
    {
        BSPathingNode* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<BSPathingNode*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    void ConstructItem(uint32_t index, BSPathingLocation a0) { new (&GetData()[index]) BSPathingNode(a0, NiPoint3_ZERO); }

    // BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::Add<BSPathingLocation>  src: PC_PDB_2019 0x142556ee0
    uint32_t BSTArray_Add_BSPathingNode_576(BSPathingLocation aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        BSPathingNode* heap;
        uint8_t local[576];
    };
    BSTArrayBase base;
};

// Adds a node at aP0.
uint32_t Unknown_Array::BSTArray_Add_BSPathingNode_576(BSPathingLocation aP0)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_576_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSPathingNode));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        ConstructItem(index, aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPathingNode_576

// @f4 0x142556fb0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_576_MovementMessage {
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    ~BSPathingLocation();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell_pPtr;
    uint64_t unk28;
};

struct BSTSmartPointerIntrusiveRefCount {};

class MovementMessage {
public:
    virtual ~MovementMessage();
    uint32_t refCount;
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->refCount));
        }
    }

    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            delete ptr;
        }
    }
};


template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[Size];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int index, unsigned int count, P0 aP0, P1 aP1);
};

// src: PC_PDB_2019 0x142556fb0
template <class T, class Allocator>
template <class P0, class P1>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1) {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFFu) {
        ConstructItems(index, 1, aP0, aP1);
    }
    return index;
}

template unsigned int BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::Add<BSPathingLocation, BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> >(BSPathingLocation, BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>);
}   // namespace ns_BSTArray_Add_576_MovementMessage
