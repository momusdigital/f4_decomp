// Functions of shared/pathfinding/searches/NavMeshSearchMaxCost in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>
#include "shared/DispatchObject.h"
#include "shared/AStarNode.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

// @f4 0x14078c1b0  shared/pathfinding/searches/NavMeshSearchMaxCost.cpp:104
namespace ns_NavMeshSearchMaxCost_ctor {
struct NavMeshSearchMaxCost;

struct NavMeshSearchMaxCost
{
	void** pVtable;
	char pad08[0x1b0];
	unsigned __int64 rCurrentRequest;
	unsigned __int64 rBadNodes;
	unsigned __int64 rHighLevelSolution;
	unsigned int fMaxDist;
	unsigned char bHasGoalNode;
};

extern void* NavMeshSearchMaxCost_vftable[];
void BSNavmeshSearch_ctor();

NavMeshSearchMaxCost* NavMeshSearchMaxCost_ctor(NavMeshSearchMaxCost* apThis, unsigned __int64 arRequest, unsigned __int64 arHighLevelSolution, unsigned __int64 arBadNodeArray)
{
	BSNavmeshSearch_ctor();
	apThis->rCurrentRequest = arRequest;
	apThis->rBadNodes = arBadNodeArray;
	apThis->pVtable = NavMeshSearchMaxCost_vftable;
	apThis->rHighLevelSolution = arHighLevelSolution;
	apThis->fMaxDist = 0;
	apThis->bHasGoalNode = 0;
	return apThis;
}
}   // namespace ns_NavMeshSearchMaxCost_ctor

// @f4 0x14078c230  shared/pathfinding/searches/NavMeshSearchMaxCost.cpp:110
extern const char NavMeshSearchMaxCost_vftable[];
void BSNavmeshSearch_dtor(DispatchObject* self);

void NavMeshSearchMaxCost_dtor(DispatchObject* self)
{
    self->dispatch = NavMeshSearchMaxCost_vftable;
    BSNavmeshSearch_dtor(self);
}

// @f4 0x14078ca10  shared/pathfinding/searches/NavMeshSearchMaxCost.cpp:214
// Reasoned: the check runs only when enabled (0x1d4).
struct NavMeshSearchMaxCost_IsGoalNode_Object
{
    bool BSNavmeshSearch_IsGoalNode();
    bool NavMeshSearchMaxCost_IsGoalNode();

    uint8_t unk000[0x1d4];
    bool    enabled; // 0x1d4
};

bool NavMeshSearchMaxCost_IsGoalNode_Object::NavMeshSearchMaxCost_IsGoalNode()
{
    if (!enabled)
        return false;
    return BSNavmeshSearch_IsGoalNode();
}

// @f4 0x14078ca30  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_ctor_NavMeshSearchMaxCost(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x14078ca50  shared/pathfinding/searches/NavMeshSearchMaxCost.cpp:69
extern const void *BSNavmeshSearchMaxCostFilters_vftable[];
struct BSNavmeshSearchMaxCostFilters {
  const void *vtable;
  uint8_t baseState[0x1B8];
  float maximumCost;
};
extern void *BSNavmeshSearchFilters_ctor(void *storage, const void *settings,
                          void *context, void *policy);
// src: RTTI BSNavmeshSearchMaxCostFilters; reasoned maximum-cost initialization.
BSNavmeshSearchMaxCostFilters *InitializeNavmeshMaximumCost(
    BSNavmeshSearchMaxCostFilters *filters, const void *settings,
    void *context, void *policy, float maximumCost) {
  float* tail = &filters->maximumCost;
  BSNavmeshSearchFilters_ctor(filters, settings, context, policy);
  filters->vtable = BSNavmeshSearchMaxCostFilters_vftable;
  *tail = maximumCost;
  return filters;
}

// @f4 0x14078ca90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshEdgeHandleArray::BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_dtor

// @f4 0x14078cae0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSNavmeshSearchFilters_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSNavmeshSearchMaxCostFilters_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNavmeshSearchFilters_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14078cb40
namespace ns_NavMeshSearchMaxCost_scalar_deleting_dtor {
struct NavMeshSearchMaxCost
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const NavMeshSearchMaxCost_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSNavmeshSearch_dtor(NavMeshSearchMaxCost* search);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

NavMeshSearchMaxCost* NavMeshSearchMaxCost_scalar_deleting_dtor(NavMeshSearchMaxCost* search, uint32_t deleteFlags)
{
    search->vtable = NavMeshSearchMaxCost_vftable;
    BSNavmeshSearch_dtor(search);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, search, false);
    }
    return search;
}
}   // namespace ns_NavMeshSearchMaxCost_scalar_deleting_dtor

// @f4 0x14078cc40  bscore/bsthashmap.h:283
struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BlockPool
{
    uint32_t count;
    uint8_t unknown004[0x4];
    PoolRoot root;
    PoolBlock* blocks;
};

struct Outer
{
    uint8_t unknown000[0x8];
    BlockPool pool;
};

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void BSTObjectArenaHeapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

void BSTHashMapBase_Clear_BSFastNavmeshTriLocation(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(pool, &pool->root, &scratch, release);
    if (release)
    {
        PoolBlock* block = pool->blocks;
        if (block)
        {
            do
            {
                PoolBlock* freed = block;
                block = block->next;
                BSTObjectArenaHeapAlloc_Deallocate(pool, freed);
            } while (block);
        }
    }
    pool->count = 0;
}

// @f4 0x14078cca0  bspathfinding/astarsearch.h:297



template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
class BSTBTreePolicy : public A
{
public:
    enum { kMaxEntries = (PAGE_SIZE - 16) / (sizeof(E) + sizeof(void*)) };

    struct Node
    {
        E EntryA[kMaxEntries];
        Node* ChildA[kMaxEntries + 1];
        uint32_t uiCount;
    };

    struct NoOpFunctor
    {
    };

    void Clear(bool abFree = false)
    {
        NoOpFunctor functor;
        ClearNode(&pRoot, functor, abFree);
        uiSize = 0;
    }

private:
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abFree);

public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;
};

// The complete header body of BSTBTreePolicy::ClearNode (bound out of line at 0x140781c30; the target inlines one level).
template <class K, class V, class E, class A, int PAGE_SIZE, int FLAGS>
template <class F>
void BSTBTreePolicy<K, V, E, A, PAGE_SIZE, FLAGS>::ClearNode(Node** appNode, F& arFunctor, bool abFree)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiCount;
        if (uiCount)
        {
            Node** ppChild = pNode->ChildA;
            for (; uiCount; --uiCount)
            {
                ClearNode(ppChild, arFunctor, abFree);
                ++ppChild;
            }
            ClearNode(ppChild, arFunctor, abFree);
        }
        if (abFree)
        {
            this->Deallocate(pNode);
            uiCapacity -= kMaxEntries;
        }
        else
        {
            pNode->ChildA[0] = pFreeList;
            pNode->uiCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}

template <class L, class E, int N>
class AStarSearch
{
public:
    struct MapEntry
    {
        uint64_t uiKey;
        AStarNode<L, E>* pNode;
    };

    typedef BSTBTreePolicy<uint64_t, AStarNode<L, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> NodeMapPolicy;

    void ClearSearchData();

    virtual ~AStarSearch();

    uint32_t uiSearchState;                 // 0x08 (AStarSearchBase)
    char NodeHeap[0x38];                    // 0x10 AStarNodeHeap<L,E,512>
    void* pNodeMapUnknown;                  // 0x48 BSTBTree (8 bytes before its policy; not modelled)
    NodeMapPolicy AStarNodeMap;             // 0x50
    float fSearchQueueBest;                 // 0x68 AStarQueue<L,E>
    uint32_t uiSearchQueuePad;
    char SearchQueueData[0xa0];             // 0x70
    AStarNode<L, E>* pBestNodeSoFar;        // 0x110
    AStarNode<L, E>* pLastSearchedNode;     // 0x118
    AStarNode<L, E>* pStartAStarNode;       // 0x120
};

// src: PC_PDB_2019 0x14078cca0
template <>
void AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::ClearSearchData()
{
    AStarNodeMap.Clear();
    memset(SearchQueueData, 0, sizeof(SearchQueueData));
    pBestNodeSoFar = 0;
    pLastSearchedNode = 0;
    pStartAStarNode = 0;
}
