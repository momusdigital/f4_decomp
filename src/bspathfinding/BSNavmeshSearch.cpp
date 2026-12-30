// Functions of bspathfinding/BSNavmeshSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "shared/DispatchObject.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "types/BSNavmesh.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x14251a590  bspathfinding/BSNavmeshSearch.cpp:58
namespace ns_BSNavmeshSearch_ctor {
struct BSNavmeshSearch;

struct BSNavmeshSearch
{
	void** pVtable;
	char pad08[0x1a0];
	unsigned __int64 pFilters;
	float fPreferredTriangleMultiplier;
};

extern float fPreferredTriangleMultiplierSC_uValue_str;
extern void* BSNavmeshSearch_vftable[];
void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor();

BSNavmeshSearch* BSNavmeshSearch_ctor(BSNavmeshSearch* apThis)
{
	AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor();
	apThis->pVtable = BSNavmeshSearch_vftable;
	apThis->pFilters = 0;
	float v0 = fPreferredTriangleMultiplierSC_uValue_str;
	apThis->fPreferredTriangleMultiplier = v0;
	return apThis;
}
}   // namespace ns_BSNavmeshSearch_ctor

// @f4 0x14251a5e0  bspathfinding/BSNavmeshSearch.cpp:64
extern const char BSNavmeshSearch_vftable[];
void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(DispatchObject* self);

void BSNavmeshSearch_dtor(DispatchObject* self)
{
    self->dispatch = BSNavmeshSearch_vftable;
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
}

// @f4 0x14251adb0  bspathfinding/BSNavmeshSearch.cpp:231
class BSNavmeshSearch;

// src: RTTI (slot 2 of BSNavmeshSearch's vtable); the function's name is not known. Accepts an entry whose navmesh
// (+0x8) and 16-bit triangle (+0x10) are the ones the search holds at +0x188 and +0x190.
bool BSNavmeshSearch_IsGoalNode(BSNavmeshSearch* object, const char* entry)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    if (*reinterpret_cast<void* const*>(entry + 8) == *reinterpret_cast<void* const*>(bytes + 0x188) &&
        *reinterpret_cast<const uint16_t*>(entry + 0x10) == *reinterpret_cast<const uint16_t*>(bytes + 0x190)) {
        return true;
    }
    return false;
}

// @f4 0x14251ade0  bspathfinding/BSNavmeshSearch.cpp:244
namespace ns_BSNavmeshSearch_GetSearchedTriangles {
class BSNavmesh;
class ScrapHeap;
// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(unsigned requested) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(this, allocator, capacity, requested, sizeof(T));
    }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct SearchedTriangleVisitor {
    BSScrapArray<BSFastNavmeshTriHandle>& triangles;
};
struct NavmeshSearchTreeNode;
extern "C" int BSTBTreePolicy_IterateNode_AStarNode(const NavmeshSearchTreeNode*, SearchedTriangleVisitor&);
struct NavmeshSearchTree {
    unsigned count, nodeCapacity;
    NavmeshSearchTreeNode* root;
    void ForEach(SearchedTriangleVisitor& visitor) const {
        if (root)
            BSTBTreePolicy_IterateNode_AStarNode(root, visitor);
    }
};
class BSNavmeshSearch {
    const NavmeshSearchTree& GetNodeMap() const {
        // The B-tree policy inside the A* search base.
        return *reinterpret_cast<const NavmeshSearchTree*>(reinterpret_cast<const char*>(this) + 0x50);
    }
public:
    bool GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle>& triangles);
};

// src: PC_PDB_2019 0x14251ade0
bool BSNavmeshSearch::GetSearchedTriangles(BSScrapArray<BSFastNavmeshTriHandle>& arRetTriangles) {
    const unsigned extra = GetNodeMap().count;
    const unsigned previous = arRetTriangles.size;
    if (previous + extra > arRetTriangles.capacity) arRetTriangles.SetAllocSize(previous + extra);
    SearchedTriangleVisitor visitor = { arRetTriangles };
    GetNodeMap().ForEach(visitor);
    return true;
}
}   // namespace ns_BSNavmeshSearch_GetSearchedTriangles

// @f4 0x14251ae80  bspathfinding/BSNavmeshSearch.cpp:247
namespace ns_BSNavmeshSearch_lambda_e835a7fe_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned short m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object4
{
    void* m0;
    unsigned short m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

uint32_t BSNavmeshSearch_lambda_e835a7fe_operator_call(Object* apArg1, void* apArg2, Object2* apNode)
{
    StackObj20 tmp;
    Object3* value = apArg1->m0;
    void* value2 = apNode->m8;
    unsigned short value3 = apNode->m10;
    uint32_t value4 = value->m10;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = value;
    uint32_t result = BSTArrayBase_AddUninitialized((uint8_t*)value + 0x18, &tmp, value4, 0x10);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result) << 4;
        void* dst = (uint8_t*)value->m8 + offset;
        if (dst != 0)
        {
            Object4* sub = (Object4*)dst;
            sub->m0 = value2;
            sub->m8 = value3;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSNavmeshSearch_lambda_e835a7fe_operator_call

// @f4 0x14251af00  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSFastNavmeshTriHandle {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object2
{
    void* m0;
    unsigned short m8;
};

struct Object3
{
    void* m0;
    unsigned short m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_BSFastNavmeshTriHandle(Object* apArg1, Object2* aP0)
{
    StackObj20 tmp;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = apArg1;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, apArg1->m10, 0x10);
    if (result != -1)
    {
        void* __restrict value = aP0->m0;
        unsigned short value2 = aP0->m8;
        Object3* dst = (Object3*)((uint8_t*)apArg1->m8 + (((uint64_t)result) << 4));
        if (dst != 0)
        {
            dst->m0 = value;
            dst->m8 = value2;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_BSFastNavmeshTriHandle

// @f4 0x14251af70  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshTriHandle_BSScrapArrayAllocator {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 16-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_BSFastNavmeshTriHandle_BSScrapArrayAllocator(Array* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arArray);
        BSTArrayBase_SetAllocSize(arArray, functor, capacity, needed, 0x10);
    }
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshTriHandle_BSScrapArrayAllocator

// @f4 0x14251b010  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_AStarNode {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A triangle of a navmesh.  src: PC_PDB_2019 (BSFastNavmeshTriHandle layout)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 (BSFastNavmeshTriLocation layout)
struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle TriHandle;
    NiPoint3 Location;
};

// A node of an A* search; only the fields used here.  src: PC_PDB_2019 (AStarNode layout)
struct Unknown_SearchNode {
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
};

// A key and its search node.  src: PC_PDB_2019 (AStarSearch<...>::MapEntry, a BSTTuple)
struct Unknown_MapEntry {
    uint64_t first;
    Unknown_SearchNode* second;
};

// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (BSScrapArrayAllocator layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

class Unknown_Array;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Array* allocator;
};

// A BSTArray<BSFastNavmeshTriHandle, BSScrapArrayAllocator>.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BSFastNavmeshTriHandle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(BSFastNavmeshTriHandle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSFastNavmeshTriHandle*>(pBuffer) + index) BSFastNavmeshTriHandle(item);
        }
    }
};

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
enum Unknown_Result {
    kUnknown_Stop = 0,
    kUnknown_Continue = 1
};

// The lambda visited on every entry: collects the triangle of each search node.
struct Unknown_Lambda {
    Unknown_Result operator()(const Unknown_MapEntry& entry) const
    {
        BSFastNavmeshTriHandle handle = entry.second->NodeData.TriHandle;
        triangles->Add(handle);
        return kUnknown_Continue;
    }

    Unknown_Array* triangles;
};

// A B-tree node of order 2048 bytes: 84 entries, 85 children and the entry count.
// src: PC_PDB_2019 (BSTBTreePolicy<...>::Node)
struct Unknown_Node {
    Unknown_MapEntry entries[84];
    Unknown_Node* children[85];
    uint32_t count;
};

// BSTBTreePolicy<unsigned __int64, AStarNode<...>*, AStarSearch<...>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>.
// src: PC_PDB_2019 0x14251b010
struct Unknown_Policy {
    // Visits the entries of apNode and its children in order; stops when the functor does not continue.
    static Unknown_Result BSTBTreePolicy_IterateNode_AStarNode(const Unknown_Node* apNode, const Unknown_Lambda& arFunctor);
};

Unknown_Result Unknown_Policy::BSTBTreePolicy_IterateNode_AStarNode(const Unknown_Node* apNode, const Unknown_Lambda& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0) {
        const Unknown_MapEntry* pEntry = apNode->entries;
        Unknown_Node* const* ppChild = apNode->children;
        do {
            if (*ppChild) {
                Unknown_Result result = BSTBTreePolicy_IterateNode_AStarNode(*ppChild, arFunctor);
                if (result != kUnknown_Continue) {
                    return result;
                }
            }
            Unknown_Result result = arFunctor(*pEntry);
            if (result != kUnknown_Continue) {
                return result;
            }
            ++pEntry;
            ++ppChild;
        } while (--count);
        Unknown_Result result;
        if (*ppChild) {
            result = BSTBTreePolicy_IterateNode_AStarNode(*ppChild, arFunctor);
        } else {
            result = kUnknown_Continue;
        }
        return result;
    }
    return kUnknown_Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_AStarNode

// @f4 0x14251b130
namespace ns_BSNavmeshSearch_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(void* object);

// src: RTTI (BSNavmeshSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshSearch
{
public:
	virtual ~BSNavmeshSearch() { AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(this); }

	void* BSNavmeshSearch_scalar_deleting_dtor(unsigned int flags);
};

void* BSNavmeshSearch::BSNavmeshSearch_scalar_deleting_dtor(unsigned int flags)
{
	this->BSNavmeshSearch::~BSNavmeshSearch();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSNavmeshSearch_scalar_deleting_dtor

// @f4 0x14251b190  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_AddUninitialized {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
};

uint32_t BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_AddUninitialized(ScrapArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, 16);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14251b210  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriHandle_BSScrapArrayAllocator_SetAllocSize

// @f4 0x142b3b7d0  bscore/bscoremath.h:47
extern float DEG_1_BSNavmeshSearch;
extern float real_41700000;
extern float DEG_15_BSNavmeshSearch;

void init_DEG_15_BSNavmeshSearch()
{
	DEG_15_BSNavmeshSearch = real_41700000 * DEG_1_BSNavmeshSearch;
}

// @f4 0x142b3b7f0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSNavmeshSearch;
extern float DEG_1_BSNavmeshSearch;

void init_DEG_1_BSNavmeshSearch()
{
    DEG_1_BSNavmeshSearch = DEG_TO_RAD_BSNavmeshSearch;
}

// @f4 0x142b3b810  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSNavmeshSearch;
extern float fMaxAngleToConsiderForwardC_BSNavmeshSearch;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSNavmeshSearch()
{
    fMaxAngleToConsiderForwardC_BSNavmeshSearch = DEG_15_BSNavmeshSearch;
}

// @f4 0x142b3b8a0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSNavmeshSearch;
extern float fSmallAngleS_BSNavmeshSearch;

void init_Movement_Constants_fSmallAngleS_BSNavmeshSearch()
{
    fSmallAngleS_BSNavmeshSearch = DEG_1_BSNavmeshSearch;
}

// @f4 0x142b3b8c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSNavmeshSearch;
extern float fSmallAngleSpeedS_BSNavmeshSearch;

void init_Movement_Constants_fSmallAngleSpeedS_BSNavmeshSearch()
{
    fSmallAngleSpeedS_BSNavmeshSearch = DEG_1_BSNavmeshSearch;
}
