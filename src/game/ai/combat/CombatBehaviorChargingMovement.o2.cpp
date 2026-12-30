// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include "TESForm.h"
#include <stddef.h>
#include <string.h>
#include "BSPathingLocation.h"
#include "shared/ArrayCount.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CountedRefHolder.h"
#include "shared/CountedRefObject.h"
#include "shared/DeletableObject.h"
#include "shared/EventObjectHandle.h"
#include "shared/OwnedObject.h"
#include "shared/OwnedRef.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCountedBlock.h"
#include "shared/ThreadStateOwner.h"
#include "shared/CombatObjectBase.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/AStarSearchBase.h"
#include "shared/Point3.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathingGoalPolicyWithdraw.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/AStarNode.h"
#include "TESObjectREFR.h"
#include "shared/CombatPathBuilder.h"
#include "NiPointer.h"
#include "fields/CombatBehaviorThread.h"
#include "types/BSPathingSolution.h"
#include "types/BSNavmesh.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorThread.h"
#include "enums/BSCRC32.h"

// @f4 0x140860af0  game/ai/combat/combatdelegate.h:31
namespace ns_CombatDelegateBase_ctor_CombatBehaviorThread {
class CombatBehaviorThread;
void CombatPtr_ctor_CombatBehaviorThread(void* apThis, void* apA, void* apB);

void** CombatDelegateBase_ctor_CombatBehaviorThread(void** apThis, CombatBehaviorThread* apThread, void* apObject, void* apFunction)
{
	CombatPtr_ctor_CombatBehaviorThread(apThis, apThread, apObject);
	apThis[2] = apFunction;
	return apThis;
}
}   // namespace ns_CombatDelegateBase_ctor_CombatBehaviorThread

// @f4 0x1408610d0
namespace ns_CombatPathingSearchPolicyCharge_ctor {
struct Ref {
    char pad[8];
    long refCount;
};

struct DstWrap {
    void* table;
};

struct SrcTable {
    void ScatterTable_CopyTo(DstWrap* dst);
    uint32_t pad0;
    uint32_t count;
    uint32_t free;
};


struct CombatPathingSearchPolicyCharge {
    uint64_t a, b, c;
    Ref* spTargetLocationSearch;
    Ref* spSearchData;
    uint64_t table;
    SrcTable src;
};

void BSTScatterTableBase_ctor_BSTTuple_uchar(void* sub, uint32_t n);

CombatPathingSearchPolicyCharge* CombatPathingSearchPolicyCharge_ctor(CombatPathingSearchPolicyCharge* self, const CombatPathingSearchPolicyCharge& other) {
    self->a = other.a;
    self->b = other.b;
    self->c = other.c;
    self->spTargetLocationSearch = other.spTargetLocationSearch;
    Ref* p = other.spTargetLocationSearch;
    if (p)
        _InterlockedIncrement(&p->refCount);
    self->spTargetLocationSearch = p;
    self->spSearchData = other.spSearchData;
    Ref* q = other.spSearchData;
    if (q)
        _InterlockedIncrement(&q->refCount);
    SrcTable* src = (SrcTable*)&other.src;
    uint64_t* dst = &self->table;
    self->spSearchData = q;
    BSTScatterTableBase_ctor_BSTTuple_uchar(dst + 1, src->count - src->free);
    DstWrap wrap;
    wrap.table = dst;
    src->ScatterTable_CopyTo(&wrap);
    return self;
}
}   // namespace ns_CombatPathingSearchPolicyCharge_ctor

// @f4 0x140861280
namespace ns_CombatProblematicTargets_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct CombatProblematicTargets { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
CombatProblematicTargets* CombatProblematicTargets_ctor(CombatProblematicTargets* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CombatProblematicTargets_ctor

// @f4 0x1408613a0  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor {
struct EdgeHandle {
    uint64_t value;
};

struct EdgeStorage {
    uint32_t capacityAndFlags;
    union {
        EdgeHandle* allocatedEdges;
        EdgeHandle inlineEdges[3];
    };

    EdgeHandle* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEdges : allocatedEdges;
    }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(EdgeStorage*);
void BSTArrayBase_dtor(uint32_t*);

struct EdgeArray {
    EdgeStorage storage;
    uint32_t count;

    void Destroy()
    {
        if (storage.Data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

struct OpenSet {
    uint64_t queueState[8];
};

struct SearchNodes {
    uint64_t nodeState[29];
};

struct NavmeshSearch {
    const void* dispatch;
    uint64_t searchState;
    OpenSet open;
    SearchNodes nodes;
    EdgeArray edges;

    void AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor();
};

extern const void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_vftable[];
void BSTBTreePolicy_dtor_CombatNavmeshSearchNode(SearchNodes*);
void BSTObjectArena_dtor_CombatNavmeshSearchNode(OpenSet*);

void NavmeshSearch::AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor()
{
    dispatch = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_vftable;
    edges.Destroy();
    BSTBTreePolicy_dtor_CombatNavmeshSearchNode(&nodes);
    return BSTObjectArena_dtor_CombatNavmeshSearchNode(&open);
}
}   // namespace ns_AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor

// @f4 0x1408616e0
namespace ns_BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_dtor {
struct BSTTupleFloatBSTTupleUintBool;  // BSTTuple<float,BSTTuple<uint,bool>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,BSTTuple<uint,bool>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSTTupleUintBoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBSTTupleUintBoolArrayScrap::BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BSTTuple_unsigned_int_bool_dtor

// @f4 0x140861710
namespace ns_BSScrapArray_dtor_CombatNavmeshSearchNode {
struct BSTTupleCombatNavmeshSearchNodeBSFastNavmeshEdgeHandle;  // BSTTuple<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>, BSScrapArrayAllocator>
struct BSTTupleCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_CombatNavmeshSearchNode();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleArrayScrap::BSScrapArray_dtor_CombatNavmeshSearchNode()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_dtor_CombatNavmeshSearchNode

// @f4 0x140861740  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18  bytes inline (count after the inline space).
struct SmallArray18  : public BSTSmallArrayHeapAllocator<0x18 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_dtor_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(SmallArray18 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x140861780  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_dtor {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatBehaviorTreeNodePtrArray::BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_dtor

// @f4 0x1408617c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_dtor {
struct CombatStaticBlackboardMemberBase;  // CombatStaticBlackboardMemberBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>
struct CombatStaticBlackboardMemberBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatStaticBlackboardMemberBasePtrArray::BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_dtor

// @f4 0x140861800  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bool {
extern void BSScrapArrayAllocator_Deallocate(void* allocator);
extern void BSTArrayBase_dtor(BSTArrayBase* base);
// src: reasoned name; releases an array's allocator and destroys its count base.
void DestroyIndirectArrayStorage(void* array)
{
    char* state = static_cast<char*>(array);

    if (*reinterpret_cast<void**>(state + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(state + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<BSTArrayBase*>(state + 0x18));
}
}   // namespace ns_BSTArray_dtor_bool

// @f4 0x140861830  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x140861860  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_dtor {
void BSPathingNode_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BSPathingNode_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BSPathingNode_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_dtor

// @f4 0x1408618d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_dtor(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_dtor

// @f4 0x140861910  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_dtor {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>
struct CombatNavmeshSearchNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatNavmeshSearchNodeArray::BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_dtor

// @f4 0x140861950  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_dtor {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatProblematicTargets_TargetArray::BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_dtor

// @f4 0x140861a00  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_CombatNavmeshSearchNode {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block
{
    Item items[84];
    Block* links[85];
    uint32_t count;
};

struct Pool
{
    uint32_t used;
    uint32_t capacity;
    Block* current;
    Block* freeBlocks;
};

void BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(Pool* pool, Block** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(Pool* pool, Block* block);

void BSTBTreePolicy_dtor_CombatNavmeshSearchNode(Pool* pool)
{
    Block* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block** link = block->links;
            uint32_t i = count;
            do
            {
                BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(pool, link, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block** head = &pool->freeBlocks;
    Block* next = *head;
    while (next)
    {
        Block* doomed = next;
        next = next->links[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_CombatNavmeshSearchNode

// @f4 0x140861bd0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_CombatNavmeshSearchNode {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12;
};

struct Block {
    Slot slots[512];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_dtor_CombatNavmeshSearchNode();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_CombatNavmeshSearchNode() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_CombatNavmeshSearchNode

// @f4 0x140861cf0  bscore/BSTScatterTable.h:1024
struct BehaviorKey;
struct BehaviorValue;

struct BehaviorEntry {
    BehaviorKey* key;
    BehaviorValue* value;
    BehaviorEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_CombatObjectBase_512(BehaviorKey** key, BehaviorValue** value);

struct BehaviorTable {
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BehaviorEntry* chainEnd;
    BehaviorEntry inlineEntries[512];
    BehaviorEntry* entries;

    void BSTScatterTableBase_dtor_CombatObjectBase_512();
};

void BehaviorTable::BSTScatterTableBase_dtor_CombatObjectBase_512()
{
    BehaviorEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_CombatObjectBase_512(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}

// @f4 0x140861d80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTTuple_uchar {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct Key {
    uint32_t value;
};

struct Entry {
    uint32_t field_00;
    Key key;
    void* item;
};

struct CountPair {
    uint32_t used;
    uint32_t field_08;
};

struct EntryTable {
    uint32_t field_00;
    CountPair counts;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTTuple_uchar(Entry* entry, Key* key);

// Releases every entry's item, frees the entry block and resets the counters.
void BSTScatterTableBase_dtor_BSTTuple_uchar(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->counts.used;
        if (count != 0) {
            do {
                --count;
                if (entry->item) {
                    BSTScatterTableKernel_NoOpFunctor_BSTTuple_uchar(entry, &entry->key);
                    entry->item = 0;
                }
                ++entry;
            } while (count != 0);
        }
        void* memory = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTTuple_uchar

// @f4 0x140861ec0
namespace ns_BSTSmallArray_dtor_CombatNavmeshSearchNode {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18  bytes inline (count after the inline space).
struct SmallArray18  : public BSTSmallArrayHeapAllocator<0x18 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_dtor_CombatNavmeshSearchNode(SmallArray18 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_dtor_CombatNavmeshSearchNode

// @f4 0x140861f00
namespace ns_BSTSmallArray_CombatDelegateBase_2_dtor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30  bytes inline (count after the inline space).
struct SmallArray30  : public BSTSmallArrayHeapAllocator<0x30 >, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);      // frees the heap block of a small array
void BSTArrayBase_dtor(BSTArrayBase* base);  // BSTArrayBase's destructor

// src: reasoned name (BSTSmallArray<T>::~BSTSmallArray, one instance of the template, written out as a free
// function; the items need no destructor). Frees the heap block when there is one, then runs the base destructor.
void BSTSmallArray_CombatDelegateBase_2_dtor(SmallArray30 * array)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace ns_BSTSmallArray_CombatDelegateBase_2_dtor

// @f4 0x140861fb0  game/ai/combat/CombatBehaviorFlowControl.inl:198
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the owned block; its destructor is CombatBehaviorThread_dtor.
class CombatBehaviorThread
{
public:
	~CombatBehaviorThread() throw();

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	char data[16];
};

class Owner
{
public:
	void* pad00;
	CombatBehaviorThread* block;    // 0x08

	void CombatBehaviorDynamicSelector_ConditionalChildSelector_dtor();
};

void Owner::CombatBehaviorDynamicSelector_ConditionalChildSelector_dtor()
{
	delete block;
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_dtor

// @f4 0x140862000  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorChargePast {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorChargePast(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNonSupportContactEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorChargePast

// @f4 0x140862060  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorContextChargingMovement_CombatActorHitEvent {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x10 bytes).
struct EventObjectFront10 {
    char unk[0x10];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject10 : public EventObjectFront10, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatActorHitEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorContextChargingMovement_CombatActorHitEvent(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject10* object = static_cast<EventObject10*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatActorHitEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorContextChargingMovement_CombatActorHitEvent

// @f4 0x1408620c0  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatMeleeAttackEvent {
struct WorkQueue;

struct WorkGroup {
    uint8_t groupState[0x68];
    WorkQueue* queue;
};

struct WorkContext {
    uint32_t firstIndex;
    uint8_t schedulerState[0x154];
    WorkGroup* group;
};

struct WorkRange {
    WorkContext* context;
    uint32_t index;
};

extern __declspec(thread) WorkContext* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;
extern WorkRange* CombatPtr_ctor_CombatBehaviorThread(WorkRange* range, WorkContext* context, uintptr_t index);
extern void CombatEventSource_Unregister(WorkQueue* queue, uint32_t category, const WorkRange* range);

void CombatBehaviorEventSink_dtor_CombatMeleeAttackEvent(uintptr_t handle) {
    WorkContext* context = CombatBehaviorController_pCurrentThread;
    const uintptr_t index = handle ? handle - 0x11 : 0;
    WorkQueue* queue = context->group->queue;
    WorkRange range;
    const WorkRange* packed = CombatPtr_ctor_CombatBehaviorThread(&range, context, index);
    CombatEventSource_Unregister(queue, CombatEventT_CombatMeleeAttackEvent_uiEventID, packed);
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatMeleeAttackEvent

// @f4 0x140862120  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorFlipDynamicObject {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorFlipDynamicObject(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNonSupportContactEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorFlipDynamicObject

// @f4 0x140862180  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorSideswipe {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorSideswipe(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNonSupportContactEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorSideswipe

// @f4 0x1408621e0  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorSprintAway {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorSprintAway(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNonSupportContactEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorSprintAway

// @f4 0x140862240  game/ai/combat/CombatBehaviorFlowControl.inl:349
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorWithdraw {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatNonSupportContactEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorEventSink_dtor_CombatBehaviorWithdraw(EventObjectBack* part)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatNonSupportContactEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorWithdraw

// @f4 0x140862680
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void BSTScatterTableBase_dtor_BSTTuple_uchar(MemberAt30* a_member);

// The base part, torn down by CombatNavmeshSearch_dtor, which hands back a pointer.
struct CountedOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void* CombatNavmeshSearch_dtor();
};

// Tears down the member at +0x238 through BSTScatterTableBase_dtor_BSTTuple_uchar, releases the pointers at +0x228, +0x220, +0x200, +0x1f8, then tears the base part down and returns what that teardown returns.
struct QuadReleaseOwnerA : CountedOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	NiPointer<NiRefObject> m_object200;  // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	void*                  m_unk218;     // 218
	NiPointer<NiRefObject> m_object220;  // 220
	NiPointer<NiRefObject> m_object228;  // 228
	void*                  m_unk230;     // 230
	MemberAt30             m_member;       // 238

	void* CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel();
};

void* QuadReleaseOwnerA::CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel()
{
	BSTScatterTableBase_dtor_BSTTuple_uchar(&m_member);
	m_object228.Release();
	m_object220.Release();
	m_object200.Release();
	m_object1F8.Release();
	return CountedOwnerBase::CombatNavmeshSearch_dtor();
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x140862710
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void BSTScatterTableBase_dtor_BSTTuple_uchar(MemberAt30* a_member);

// The base part, torn down by CombatNavmeshSearch_dtor, which hands back a pointer.
struct CountedOwnerBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188
	void* m_unk190;  // 190
	void* m_unk198;  // 198
	void* m_unk1A0;  // 1A0
	void* m_unk1A8;  // 1A8
	void* m_unk1B0;  // 1B0
	void* m_unk1B8;  // 1B8
	void* m_unk1C0;  // 1C0
	void* m_unk1C8;  // 1C8
	void* m_unk1D0;  // 1D0
	void* m_unk1D8;  // 1D8
	void* m_unk1E0;  // 1E0
	void* m_unk1E8;  // 1E8
	void* m_unk1F0;  // 1F0

	void* CombatNavmeshSearch_dtor();
};

// Tears down the member at +0x238 through BSTScatterTableBase_dtor_BSTTuple_uchar, releases the pointers at +0x228, +0x220, +0x200, +0x1f8, then tears the base part down and returns what that teardown returns.
struct QuadReleaseOwnerB : CountedOwnerBase
{
	NiPointer<NiRefObject> m_object1F8;  // 1F8
	NiPointer<NiRefObject> m_object200;  // 200
	void*                  m_unk208;     // 208
	void*                  m_unk210;     // 210
	void*                  m_unk218;     // 218
	NiPointer<NiRefObject> m_object220;  // 220
	NiPointer<NiRefObject> m_object228;  // 228
	void*                  m_unk230;     // 230
	MemberAt30             m_member;       // 238

	void* CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge();
};

void* QuadReleaseOwnerB::CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge()
{
	BSTScatterTableBase_dtor_BSTTuple_uchar(&m_member);
	m_object228.Release();
	m_object220.Release();
	m_object200.Release();
	m_object1F8.Release();
	return CountedOwnerBase::CombatNavmeshSearch_dtor();
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x1408627f0
// src: reasoned name. A part embedded at +0x80 that is cleared first.
class EmbeddedPart {
public:
    void CombatRayCastPath_dtor();
};

// src: reasoned name. An object that clears its embedded part and then its base state.
class PartedObject {
public:
    void CombatPathBuilder_dtor();  // clears the base state
    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyWithdraw();

    char unk00[0x80];
    EmbeddedPart part;  // 80
};

// Clears the part at +0x80, then the base state.
void PartedObject::CombatPathBuilderT_dtor_CombatPathingGoalPolicyWithdraw()
{
    part.CombatRayCastPath_dtor();
    CombatPathBuilder_dtor();
}

// @f4 0x140862810
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyCharge {
struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
    uint8_t unknown081[0x3f];
    uint8_t unknown0c0[0x110];
};

void CombatRayCastPath_dtor(uint8_t* element);
void BSPathingLocation_dtor(uint8_t* field);
void CombatPathBuilder_dtor(Object* object);

void CombatPathBuilderT_dtor_CombatPathingGoalPolicyCharge(Object* object)
{
    uint8_t* element = &object->unknown0c0[0x110];
    for (int i = 1; i >= 0; --i)
    {
        element -= 0x88;
        CombatRayCastPath_dtor(element);
    }
    BSPathingLocation_dtor(&object->unknown080);
    CombatPathBuilder_dtor(object);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyCharge

// @f4 0x1408628b0
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

struct MemberAt30
{
	void* m_data;  // 00
};

void BSTScatterTableBase_dtor_BSTTuple_uchar(MemberAt30* a_member);

// Tears down the member at +0x70 through BSTScatterTableBase_dtor_BSTTuple_uchar, then releases the pointers at +0x60, +0x58, +0x38, +0x30
// and +0 (the last one to an object deleted through its virtual destructor).
struct FivePointersWithMember
{
	NiPointer<CombatPathingRequest> m_first;   // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_second;  // 30
	NiPointer<NiRefObject> m_third;   // 38
	void*                  unk40;     // 40
	void*                  unk48;     // 48
	void*                  unk50;     // 50
	NiPointer<NiRefObject> m_fourth;  // 58
	NiPointer<NiRefObject> m_fifth;   // 60
	void*                  unk68;     // 68
	MemberAt30             m_member;  // 70

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge();
};

void FivePointersWithMember::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge()
{
	BSTScatterTableBase_dtor_BSTTuple_uchar(&m_member);
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge

// @f4 0x140862960  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_7[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_8[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_Destructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path)
{
    path->vtable = CombatPathT_vftable_7;
    path->destinationVtable = CombatPathT_vftable_8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatSharedPathT_CombatCoveredPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408629b0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// CombatPathT destructor for the covered withdraw path (src: RTTI vtable name).

void CombatPath_Fail(void* path) throw();
void CombatSharedPathT_CombatCoveredPath_dtor(void* path) throw();


class CombatCoveredPath {
public:
    uint32_t refCount;
    uint32_t flags;
    uint32_t requestId;
    int32_t state;
    BSTArrayHeapAllocator pointData;
    BSTArrayBase pointCount;
    BSTArrayHeapAllocator coverData;
    BSTArrayBase coverCount;
    BSTArrayHeapAllocator edgeData;
    BSTArrayBase edgeCount;
    BSTArrayHeapAllocator portalData;
    BSTArrayBase portalCount;
    BSTArrayHeapAllocator nodeData;
    BSTArrayBase nodeCount;
    BSTArrayHeapAllocator smoothData;
    BSTArrayBase smoothCount;
    BSTArrayHeapAllocator segmentData;
    BSTArrayBase segmentCount;
    void* owner;
    void* navmeshInfo;
};

template <class Path>
class CombatSharedPathT : public Path {
};


template <class Path, class Request, class Destination>
class CombatPathT : public Path {
public:
    virtual ~CombatPathT() throw();

    CombatPathRefObject* request;
};

template <class Path, class Request, class Destination>
CombatPathT<Path, Request, Destination>::~CombatPathT() throw()
{
    if ((unsigned int)(this->state - 1) <= 3) {
        CombatPath_Fail(this);
    }
    CombatPathRefObject* obj = request;
    if (obj && _InterlockedDecrement(&obj->refCount) == 0) {
        delete obj;
    }
    // base destructor (CombatSharedPathT<CombatCoveredPath>), called by placeholder
    CombatSharedPathT_CombatCoveredPath_dtor(this);
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                           CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>,
                           CombatPathDestinationLocation>;
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140862a00  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_5[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_6[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_Destructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path)
{
    path->vtable = CombatPathT_vftable_5;
    path->destinationVtable = CombatPathT_vftable_6;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140862a50  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
uint64_t CombatSharedPathT_CombatPath_dtor_CombatPath(uint64_t);
class CombatPathingRequest {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t CombatPath_Fail();

extern unsigned char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];

uint64_t CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(self + 0x14);
    if (!((value191 - 1) > 3)) {
        CombatPath_Fail();
    }
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    if (!(value341 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value341 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value341);
            reinterpret_cast<CombatPathingRequest*>(value341)->Invoke(1);
        }
    }
    return CombatSharedPathT_CombatPath_dtor_CombatPath(self);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140862aa0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct ActorDestination;

struct ActorChargePath
{
    const void* dispatch;
    uint32_t referenceCount;
    uint32_t pathFlags;
    uint32_t requestId;
    uint32_t state;
    uint8_t coveredPathState[0x60];
    const void* requestDispatch;
    uint8_t requestState[0x38];
    ActorDestination* destination;

    void CombatPathT_dtor_CombatPathingGoalPolicyCharge();
};

extern const void* CombatPathT_vftable_3[];
extern const void* CombatPathT_vftable_4[];

void CombatPath_Fail(ActorChargePath* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(ActorDestination** destination);
void CombatCoveredPath_dtor(ActorChargePath* path);

void ActorChargePath::CombatPathT_dtor_CombatPathingGoalPolicyCharge()
{
    dispatch = CombatPathT_vftable_3;
    requestDispatch = CombatPathT_vftable_4;
    if (state - 1u <= 3u)
        CombatPath_Fail(this);

    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(&destination);
    CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140862af0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);  // scalar deleting destructor
    volatile long refCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t state;              // 14
    char pad18[0x60];
    CombatPathingRequest* request;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    if (state >= 1 && state <= 4)
    {
        CombatPath_Fail(this);
    }
    CombatPathingRequest* object = request;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
    {
        object->DeleteThis(1);
    }
    CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140862b40  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_2[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (destructor of the CombatPathT above; the Path base destructor runs last)
void CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_Destructor(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path)
{
    path->vtable = CombatPathT_vftable;
    path->destinationVtable = CombatPathT_vftable_2;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatPath_dtor(path);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140862b90  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct ObjectWithShared {
    void* vtable;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    CombatPathingRequest* shared;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath(ObjectWithShared* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;

    if (object->state >= 1 && object->state <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->shared;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140862be0
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyCharge {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void BSTScatterTableBase_dtor_BSTTuple_uchar(MemberAt30* a_member);

// The base part, torn down by CombatPathingRequest_dtor, which hands back a pointer.
struct HolderBase
{
	void* m_unk000;  // 000
	void* m_unk008;  // 008
	void* m_unk010;  // 010
	void* m_unk018;  // 018
	void* m_unk020;  // 020
	void* m_unk028;  // 028
	void* m_unk030;  // 030
	void* m_unk038;  // 038
	void* m_unk040;  // 040
	void* m_unk048;  // 048
	void* m_unk050;  // 050
	void* m_unk058;  // 058
	void* m_unk060;  // 060
	void* m_unk068;  // 068
	void* m_unk070;  // 070
	void* m_unk078;  // 078
	void* m_unk080;  // 080
	void* m_unk088;  // 088
	void* m_unk090;  // 090
	void* m_unk098;  // 098
	void* m_unk0A0;  // 0A0
	void* m_unk0A8;  // 0A8
	void* m_unk0B0;  // 0B0
	void* m_unk0B8;  // 0B8
	void* m_unk0C0;  // 0C0
	void* m_unk0C8;  // 0C8
	void* m_unk0D0;  // 0D0
	void* m_unk0D8;  // 0D8
	void* m_unk0E0;  // 0E0
	void* m_unk0E8;  // 0E8
	void* m_unk0F0;  // 0F0
	void* m_unk0F8;  // 0F8
	void* m_unk100;  // 100
	void* m_unk108;  // 108
	void* m_unk110;  // 110
	void* m_unk118;  // 118
	void* m_unk120;  // 120
	void* m_unk128;  // 128
	void* m_unk130;  // 130
	void* m_unk138;  // 138
	void* m_unk140;  // 140
	void* m_unk148;  // 148
	void* m_unk150;  // 150
	void* m_unk158;  // 158
	void* m_unk160;  // 160
	void* m_unk168;  // 168
	void* m_unk170;  // 170
	void* m_unk178;  // 178
	void* m_unk180;  // 180
	void* m_unk188;  // 188

	void* CombatPathingRequest_dtor();
};

// Tears down the member at +0x1d0 through BSTScatterTableBase_dtor_BSTTuple_uchar, releases the pointers at +0x1c0, +0x1b8, +0x198, +0x190, then tears the base part down and returns what that teardown returns.
struct QuadReleaseHolderC : HolderBase
{
	NiPointer<NiRefObject> m_object190;  // 190
	NiPointer<NiRefObject> m_object198;  // 198
	void*                  m_unk1A0;     // 1A0
	void*                  m_unk1A8;     // 1A8
	void*                  m_unk1B0;     // 1B0
	NiPointer<NiRefObject> m_object1B8;  // 1B8
	NiPointer<NiRefObject> m_object1C0;  // 1C0
	void*                  m_unk1C8;     // 1C8
	MemberAt30             m_member;       // 1D0

	void* CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyCharge();
};

void* QuadReleaseHolderC::CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyCharge()
{
	BSTScatterTableBase_dtor_BSTTuple_uchar(&m_member);
	m_object1C0.Release();
	m_object1B8.Release();
	m_object198.Release();
	m_object190.Release();
	return HolderBase::CombatPathingRequest_dtor();
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyCharge

// @f4 0x140862c80
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void BSTScatterTableBase_dtor_BSTTuple_uchar(MemberAt30* a_member);

// Tears down the member at +0x30 through BSTScatterTableBase_dtor_BSTTuple_uchar, then releases the pointers at +0x20 and +0x18.
struct MemberAndPointers
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_dtor();
};

void MemberAndPointers::CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_dtor()
{
	BSTScatterTableBase_dtor_BSTTuple_uchar(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyCharge_dtor

// @f4 0x140862e70  game/ai/combat/CombatSharedPath.inl:68
namespace ns_CombatSharedPathT_CombatPath_dtor {
// src: PC_PDB_2019 0x140862e70
// CombatSharedPathT<CombatPath>::~CombatSharedPathT<CombatPath>

template<class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    ~NiPointer() throw() {}
};

struct Handle { unsigned int bits; };

struct Vtbl {
    virtual void s0();
    virtual void s1();
};

extern "C" unsigned char CombatSharedPathT_CombatPath_vftable[];
extern "C" int CombatBlackboardDisableMovementRequestFlag_uiFlag;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const Handle*, void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSPathingSolution_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
extern "C" void CombatPath_dtor(void*);

void CombatSharedPathT_CombatPath_dtor(void* self)
{
    void* pObject;
    {
        *(void**)self = CombatSharedPathT_CombatPath_vftable;
        Handle h;
        h.bits = *(int*)((char*)self + 0x10);
        NiPointer<void> spactor;
        spactor.m_pObject = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&h, &spactor);
        pObject = spactor.m_pObject;
        if (pObject != 0) {
            void* v1023 = *(void**)((char*)pObject + 0x328);
            if (v1023 != 0) {
                int v1024 = CombatBlackboardDisableMovementRequestFlag_uiFlag;
                void* v1025 = *(void**)((char*)v1023 + 0x58);
                *(int*)((char*)v1025 + 0x48) &= ~v1024;
            }
        }
    }
    void* v1027 = *(void**)((char*)self + 0x60);
    if (v1027 != 0) {
        int v1028 = *(int*)((char*)v1027 + 0x10);
        int v1030 = (*(int*)((char*)self + 0x14) == 6);
        *(int*)((char*)v1027 + 0x10) = (v1028 & 0x1fffffff) | ((v1030 + 2) << 29);
    }
    if (pObject != 0) {
        void* v1036 = (char*)pObject + 0x20;
        long interlockedDecrement = _InterlockedDecrement((long*)((char*)v1036 + 8));
        if ((interlockedDecrement & 0x3ff) == 0) {
            ((Vtbl*)v1036)->s1();
        }
    }
    if (*(void**)((char*)self + 0x68) != 0) {
        BSTArrayHeapAllocator_Deallocate((char*)self + 0x68);
        *(int*)((char*)self + 0x78) = 0;
    }
    BSTArrayBase_dtor((char*)self + 0x78);
    BSTArrayHeapAllocator_dtor((char*)self + 0x68);
    NiRefObject* v1096 = *(NiRefObject**)((char*)self + 0x60);
    if (v1096 != 0)
        v1096->DecRefCount();
    NiRefObject* v1111 = *(NiRefObject**)((char*)self + 0x58);
    if (v1111 != 0)
        v1111->DecRefCount();
    NiRefObject* v1126 = *(NiRefObject**)((char*)self + 0x50);
    if (v1126 != 0)
        v1126->DecRefCount();
    NiRefObject* v1141 = *(NiRefObject**)((char*)self + 0x48);
    if (v1141 != 0)
        v1141->DecRefCount();
    void* v1156 = *(void**)((char*)self + 0x40);
    if (v1156 != 0) {
        if (_InterlockedDecrement((long*)v1156) == 0) {
            BSPathingSolution_dtor(v1156);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, v1156, 0);
        }
    }
    CombatPath_dtor(self);
}
}   // namespace ns_CombatSharedPathT_CombatPath_dtor

// @f4 0x140863000
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCloseMovement {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCloseMovement(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextCloseMovement

// @f4 0x1408631e0
namespace ns_AcquirePartnerLock_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}


class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[5];
    BSHandleRefObject handleRef;
};

struct AcquirePartnerLock {
    void AcquirePartnerLock_dtor();

    BSSpinLock* pSpinLock1;
    BSSpinLock* pSpinLock2;
    TESObjectREFR* first;
    uint64_t spActor_pObject;
    TESObjectREFR* second;
};

// Drops both references and releases the held locks.
void AcquirePartnerLock::AcquirePartnerLock_dtor() {
    if (second) {
        second->handleRef.DecRefHandle();
    }
    if (first) {
        first->handleRef.DecRefHandle();
    }
    if (pSpinLock1 && pSpinLock2) {
        UnlockSpinLock(pSpinLock2);
        BSSpinLock_Lock(pSpinLock1, 0);
        pSpinLock1 = 0;
        pSpinLock2 = 0;
    }
}
}   // namespace ns_AcquirePartnerLock_dtor

// @f4 0x140863320  game/ai/combat/CombatEvent.h:115
// A pair of spin locks to swap.  src: PC_PDB_2019
class CombatAutoSwapSpinlocks
{
public:
    BSSpinLock* pSpinLock1;   // 0x00
    BSSpinLock* pSpinLock2;   // 0x08

    ~CombatAutoSwapSpinlocks();
    void Unlock()
    {
        if (pSpinLock1 != NULL && pSpinLock2 != NULL)
        {
            pSpinLock2->Unlock();
            pSpinLock1->Lock();
            pSpinLock1 = NULL;
            pSpinLock2 = NULL;
        }
    }
};

// src: PC_PDB_2019 0x140863320
CombatAutoSwapSpinlocks::~CombatAutoSwapSpinlocks()
{
    Unlock();
}

// @f4 0x140863380
namespace ns_CombatBehaviorAOEAttack_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorAOEAttack_dtor releases them last to first.
struct CombatBehaviorAOEAttack
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorAOEAttack_dtor();
};

void CombatBehaviorAOEAttack::CombatBehaviorAOEAttack_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAOEAttack_dtor

// @f4 0x1408633d0
namespace ns_CombatBehaviorAdvance_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Four reference-counted pointers; CombatBehaviorAdvance_dtor releases them last to first.
struct CombatBehaviorAdvance
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;   // 10
	NiPointer<NiRefObject> m_fourth;  // 18

	void CombatBehaviorAdvance_dtor();
};

void CombatBehaviorAdvance::CombatBehaviorAdvance_dtor()
{
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAdvance_dtor

// @f4 0x140863440
namespace ns_CombatBehaviorAnimate_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; CombatBehaviorAnimate_dtor releases them last to first.
struct CombatBehaviorAnimate
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void CombatBehaviorAnimate_dtor();
};

void CombatBehaviorAnimate::CombatBehaviorAnimate_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatBehaviorAnimate_dtor

// @f4 0x1408634b0
namespace ns_CombatBehaviorChargePast_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x28 and +0x20, then posts event CombatEventT_CombatNonSupportContactEvent_uiEventID with a handle to itself to the thread's
// queue and returns what the queue returns.
struct CombatBehaviorChargePast : EmptyTag, EventTag
{
	void*                  m_unk08;   // 08
	void*                  m_unk10;   // 10
	void*                  m_unk18;   // 18
	NiPointer<NiRefObject> m_first;   // 20
	NiPointer<NiRefObject> m_second;  // 28

	void* CombatBehaviorChargePast_dtor();
};

void* CombatBehaviorChargePast::CombatBehaviorChargePast_dtor()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	CombatBehaviorChargePast* source = static_cast<CombatBehaviorChargePast*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_CombatNonSupportContactEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, source));
}
}   // namespace ns_CombatBehaviorChargePast_dtor

// @f4 0x140863590
namespace ns_CombatBehaviorFlipDynamicObject_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +0x08, then posts event CombatEventT_CombatNonSupportContactEvent_uiEventID with a handle to itself to the thread's
// queue and returns what the queue returns.
struct CombatBehaviorFlipDynamicObject : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* CombatBehaviorFlipDynamicObject_dtor();
};

void* CombatBehaviorFlipDynamicObject::CombatBehaviorFlipDynamicObject_dtor()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	CombatBehaviorFlipDynamicObject* source = static_cast<CombatBehaviorFlipDynamicObject*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_CombatNonSupportContactEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, source));
}
}   // namespace ns_CombatBehaviorFlipDynamicObject_dtor

// @f4 0x140863640
namespace ns_CombatBehaviorSideswipe_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x28, +0x20, +0x18, +0x10 and +0x08, then posts event CombatEventT_CombatNonSupportContactEvent_uiEventID with a handle to
// itself to the thread's queue and returns what the queue returns.
struct CombatBehaviorSideswipe : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10
	NiPointer<NiRefObject> m_third;   // 18
	NiPointer<NiRefObject> m_fourth;  // 20
	NiPointer<NiRefObject> m_fifth;   // 28

	void* CombatBehaviorSideswipe_dtor();
};

void* CombatBehaviorSideswipe::CombatBehaviorSideswipe_dtor()
{
	m_fifth.Release();
	m_fourth.Release();
	m_third.Release();
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	CombatBehaviorSideswipe* source = static_cast<CombatBehaviorSideswipe*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_CombatNonSupportContactEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, source));
}
}   // namespace ns_CombatBehaviorSideswipe_dtor

// @f4 0x140863720
namespace ns_CombatBehaviorSprintAway_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x10 and +0x08, then posts event CombatEventT_CombatNonSupportContactEvent_uiEventID with a handle to itself to the thread's
// queue and returns what the queue returns.
struct CombatBehaviorSprintAway : EmptyTag, EventTag
{
	NiPointer<NiRefObject> m_first;   // 08
	NiPointer<NiRefObject> m_second;  // 10

	void* CombatBehaviorSprintAway_dtor();
};

void* CombatBehaviorSprintAway::CombatBehaviorSprintAway_dtor()
{
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	CombatBehaviorSprintAway* source = static_cast<CombatBehaviorSprintAway*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_CombatNonSupportContactEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, source));
}
}   // namespace ns_CombatBehaviorSprintAway_dtor

// @f4 0x140863820
namespace ns_CombatBehaviorWithdraw_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A heap whose first dword is the base that handles are counted from.
struct OffsetHeap
{
	int m_base;  // 00
};

// A handle to an object as its offset from the heap's base; CombatPtr_ctor_CombatBehaviorThread builds it.
struct OffsetHandle
{
	OffsetHandle* CombatPtr_ctor_CombatBehaviorThread(OffsetHeap* a_heap, const void* a_object);

	OffsetHeap* m_heap;    // 00
	int         m_offset;  // 08
};

struct EventQueue
{
	void* CombatEventSource_Unregister(int a_event, const OffsetHandle& a_handle);
};

struct EventHub
{
	void*       m_unk00;  // 00
	void*       m_unk08;  // 08
	void*       m_unk10;  // 10
	void*       m_unk18;  // 18
	void*       m_unk20;  // 20
	void*       m_unk28;  // 28
	void*       m_unk30;  // 30
	void*       m_unk38;  // 38
	void*       m_unk40;  // 40
	void*       m_unk48;  // 48
	void*       m_unk50;  // 50
	void*       m_unk58;  // 58
	void*       m_unk60;  // 60
	EventQueue* m_queue;  // 68
};

// The thread's heap, with the event hub at +0x158.
struct ThreadHeap : OffsetHeap
{
	void*     m_unk008;  // 008
	void*     m_unk010;  // 010
	void*     m_unk018;  // 018
	void*     m_unk020;  // 020
	void*     m_unk028;  // 028
	void*     m_unk030;  // 030
	void*     m_unk038;  // 038
	void*     m_unk040;  // 040
	void*     m_unk048;  // 048
	void*     m_unk050;  // 050
	void*     m_unk058;  // 058
	void*     m_unk060;  // 060
	void*     m_unk068;  // 068
	void*     m_unk070;  // 070
	void*     m_unk078;  // 078
	void*     m_unk080;  // 080
	void*     m_unk088;  // 088
	void*     m_unk090;  // 090
	void*     m_unk098;  // 098
	void*     m_unk0A0;  // 0A0
	void*     m_unk0A8;  // 0A8
	void*     m_unk0B0;  // 0B0
	void*     m_unk0B8;  // 0B8
	void*     m_unk0C0;  // 0C0
	void*     m_unk0C8;  // 0C8
	void*     m_unk0D0;  // 0D0
	void*     m_unk0D8;  // 0D8
	void*     m_unk0E0;  // 0E0
	void*     m_unk0E8;  // 0E8
	void*     m_unk0F0;  // 0F0
	void*     m_unk0F8;  // 0F8
	void*     m_unk100;  // 100
	void*     m_unk108;  // 108
	void*     m_unk110;  // 110
	void*     m_unk118;  // 118
	void*     m_unk120;  // 120
	void*     m_unk128;  // 128
	void*     m_unk130;  // 130
	void*     m_unk138;  // 138
	void*     m_unk140;  // 140
	void*     m_unk148;  // 148
	void*     m_unk150;  // 150
	EventHub* m_hub;     // 158
};

extern __declspec(thread) ThreadHeap* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatNonSupportContactEvent_uiEventID;

// Two empty bases: the first at +0, the second at +1; the handle is made from the object reached back from the second.
struct EmptyTag {};
struct EventTag {};

// Releases the pointers at +0x20, +0x18 and +0x10, then posts event CombatEventT_CombatNonSupportContactEvent_uiEventID with a handle to itself to the
// thread's queue and returns what the queue returns.
struct CombatBehaviorWithdraw : EmptyTag, EventTag
{
	void*                  m_unk08;   // 08
	NiPointer<NiRefObject> m_first;   // 10
	NiPointer<NiRefObject> m_second;  // 18
	NiPointer<NiRefObject> m_third;   // 20

	void* CombatBehaviorWithdraw_dtor();
};

void* CombatBehaviorWithdraw::CombatBehaviorWithdraw_dtor()
{
	m_third.Release();
	m_second.Release();
	m_first.Release();
	ThreadHeap* heap = CombatBehaviorController_pCurrentThread;
	EventTag* tag = this;
	CombatBehaviorWithdraw* source = static_cast<CombatBehaviorWithdraw*>(tag);
	EventQueue* queue = heap->m_hub->m_queue;
	OffsetHandle handle;
	return queue->CombatEventSource_Unregister(CombatEventT_CombatNonSupportContactEvent_uiEventID, *handle.CombatPtr_ctor_CombatBehaviorThread(heap, source));
}
}   // namespace ns_CombatBehaviorWithdraw_dtor

// @f4 0x1408638f0
namespace ns_CombatNavmeshSearch_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct CombatPathingRequest {
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct CombatNavmeshSearch {
    uint8_t unk00[0x170];
    CombatPathingRequest* spRequest;
    ItemArray NodeArray;
    ItemArray LinkArray;
    ItemArray WaypointArray;
};

void AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor(CombatNavmeshSearch* object);

void CombatNavmeshSearch_dtor(CombatNavmeshSearch* object)
{
    object->WaypointArray.Destroy();
    object->LinkArray.Destroy();
    object->NodeArray.Destroy();

    CombatPathingRequest* member = object->spRequest;
    if (member != 0 && _InterlockedDecrement(&member->uiRefCount) == 0)
        member->unk00(1);

    return AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor(object);
}
}   // namespace ns_CombatNavmeshSearch_dtor

// @f4 0x1408639f0
namespace ns_CombatPathBuilderOpen_dtor {
void CombatRayCastPath_dtor(void*);
void CombatPathBuilder_dtor(void*);

void CombatPathBuilderOpen_dtor(void* apArg1)
{
    CombatRayCastPath_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x80));
    CombatPathBuilder_dtor(apArg1);
}
}   // namespace ns_CombatPathBuilderOpen_dtor

// @f4 0x140863a10
extern "C" {
void CombatRayCastPath_dtor(void* obj);
void BSPathingLocation_dtor(void* obj);
void CombatPathBuilder_dtor(void* self);
}

// CombatPathBuilderStandard_dtor: destroy two sub-objects and the member, then the base.
void CombatPathBuilderStandard_dtor(void* self)
{
    char* p = (char*)self + 0x1d0;
    for (int i = 1; i >= 0; --i) {
        p -= 0x88;
        CombatRayCastPath_dtor(p);
    }
    BSPathingLocation_dtor((char*)self + 0x80);
    CombatPathBuilder_dtor(self);
}

// @f4 0x140863a70
namespace ns_CombatPathingGoalPolicyCharge_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +0x28 and +0x30; CombatPathingGoalPolicyCharge_dtor releases them last to first.
class CombatNavmeshSearch;
class BSNavmesh;
struct CombatPathingGoalPolicyCharge
{
	CombatNavmeshSearch*                  pSearch;     // 00
	BSNavmesh*                  Goal_pNavMesh;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	NiPointer<NiRefObject> m_first;   // 28
	NiPointer<NiRefObject> m_second;  // 30

	void CombatPathingGoalPolicyCharge_dtor();
};

void CombatPathingGoalPolicyCharge::CombatPathingGoalPolicyCharge_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatPathingGoalPolicyCharge_dtor

// @f4 0x140863ae0
namespace ns_CombatPathingSearchPolicyCharge_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct MemberAt30
{
	void* m_data;  // 00
};

void BSTScatterTableBase_dtor_BSTTuple_uchar(MemberAt30* a_member);

// Tears down the member at +0x30 through BSTScatterTableBase_dtor_BSTTuple_uchar, then releases the pointers at +0x20 and +0x18.
class CombatNavmeshSearch;
class CombatPathingRequest;
struct CombatPathingSearchPolicyCharge
{
	CombatNavmeshSearch*                  pSearch;     // 00
	CombatPathingRequest*                  pRequest;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20
	void*                  unk28;     // 28
	MemberAt30             m_member;  // 30

	void CombatPathingSearchPolicyCharge_dtor();
};

void CombatPathingSearchPolicyCharge::CombatPathingSearchPolicyCharge_dtor()
{
	BSTScatterTableBase_dtor_BSTTuple_uchar(&m_member);
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_CombatPathingSearchPolicyCharge_dtor

// @f4 0x140863b30
namespace ns_CombatPathingSolution_dtor {
struct OwnedObject;
struct Request;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSPathingSolution_dtor(Request*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void CombatPathingSolution_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSPathingSolution_dtor((Request*)object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (OwnedObject*)object, false);
}
}   // namespace ns_CombatPathingSolution_dtor

// @f4 0x140863b90
namespace ns_CombatProblematicTargets_dtor {
struct CombatProblematicTargets : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(CombatProblematicTargets* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatProblematicTargets_dtor(CombatProblematicTargets* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatProblematicTargets_dtor

// @f4 0x140863bd0
namespace ns_CombatRayCastPath_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

void BSPathingNode_dtor(void* element) throw();
void BSPathingLocation_dtor(void* member) throw();

struct Element
{
    ~Element() throw() { BSPathingNode_dtor(this); }

    char pad[0x48];
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        T* items = (T*)data;
        if (items)
        {
            uint32_t count = size;
            if (count)
            {
                uint64_t n = count;
                do
                {
                    items->~T();
                    ++items;
                    --n;
                } while (n != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest() throw();
    int uiRefCount;
};

struct RefPtr
{
    ~RefPtr() throw()
    {
        CombatPathingRequest* p = ptr;
        if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
            delete p;
    }

    CombatPathingRequest* ptr;
};

struct Member
{
    ~Member() throw() { BSPathingLocation_dtor(this); }

    char pad[0x30];
};

class Owner_CombatRayCastPath_dtor
{
public:
    ~Owner_CombatRayCastPath_dtor() throw();

    RefPtr ref;                    // 0x00
    Member first;                  // 0x08
    Member second;                 // 0x38
    char pad68[8];
    LocalBSTArray<Element> items;   // 0x70
};

Owner_CombatRayCastPath_dtor::~Owner_CombatRayCastPath_dtor() throw()
{
}
}   // namespace ns_CombatRayCastPath_dtor

// @f4 0x140863cb0
namespace ns_CombatBehaviorTree_TreeBuilder_dtor {
struct TreeBuilder : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(TreeBuilder* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatBehaviorTree_TreeBuilder_dtor(TreeBuilder* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatBehaviorTree_TreeBuilder_dtor

// @f4 0x140863d30  bssystem/BSTSmartPointer.h:175
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_CombatBehaviorChargingMovement(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}

// @f4 0x140863d90  game/ai/combat/CombatDefs.h:163
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. A held reference: the counted pointer and the plain copy of it.
struct HeldReferencePair {
    HandleTargetReference* counted;  // 00
    HandleTargetReference* plain;    // 08
};

// src: reasoned name (one instance of a setter template). Stores the reference both plainly and as a counted pointer
// (taking a reference to the new one and dropping the old one's); returns it.
HandleTargetReference* CombatHandlePtr_Actor_operator_assign_CombatBehaviorChargingMovement(HeldReferencePair* pair, HandleTargetReference* object)
{
    pair->plain = object;
    HandleTargetReference* old = pair->counted;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        pair->counted = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
        return pair->plain;
    }
    return object;
}

// @f4 0x140863df0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement

// @f4 0x140863e30  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatChargingSearchData_operator_assign_CombatBehaviorChargingMovement(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140863e70  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatChargingSearchData_operator_assign_CombatBehaviorChargingMovement_2 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatChargingSearchData_operator_assign_CombatBehaviorChargingMovement_2(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatChargingSearchData_operator_assign_CombatBehaviorChargingMovement_2

// @f4 0x140863eb0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatDisableActionController_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatDisableActionController_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatDisableActionController_operator_assign

// @f4 0x140863ef0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatDisableAimController_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatDisableAimController_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatDisableAimController_operator_assign

// @f4 0x140863f30  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatMovementRequest_operator_assign_CombatBehaviorChargingMovement {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatMovementRequest_operator_assign_CombatBehaviorChargingMovement(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatMovementRequest_operator_assign_CombatBehaviorChargingMovement

// @f4 0x140863f70  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140863fb0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2

// @f4 0x140863ff0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatTargetLocation_operator_assign_CombatBehaviorChargingMovement {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatTargetLocation_operator_assign_CombatBehaviorChargingMovement(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatTargetLocation_operator_assign_CombatBehaviorChargingMovement

// @f4 0x140864030  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatTargetLocationSearch_operator_assign_CombatBehaviorChargingMovement(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140864070  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatTargetLocationSearch_operator_assign_CombatBehaviorChargingMovement_2 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatTargetLocationSearch_operator_assign_CombatBehaviorChargingMovement_2(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatTargetLocationSearch_operator_assign_CombatBehaviorChargingMovement_2

// @f4 0x1408640b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatTargetLocationSearchResult_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatTargetLocationSearchResult_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatTargetLocationSearchResult_operator_assign

// @f4 0x1408640f0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatTargetSelectorPreferred_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_CombatTargetSelectorPreferred_operator_assign(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_CombatTargetSelectorPreferred_operator_assign

// @f4 0x140864180
namespace ns_CombatPathingGoalPolicyCharge_operator_assign {


class CombatPathingGoalPolicyCharge;
struct CombatTargetLocationSearch;
struct CombatChargingSearchData;

class CombatPathingGoalPolicyCharge
{
public:
    // src: PC_PDB_2019 0x140864180
    CombatPathingGoalPolicyCharge& operator=(const CombatPathingGoalPolicyCharge&);

    uint64_t pSearch;
    uint64_t Goal_pNavMesh;
    uint16_t Goal_usTriangle;
    uint8_t unknown012[0x6];
    uint32_t Goal_Location_x;
    uint32_t Goal_Location_y;
    uint32_t Goal_Location_z;
    uint8_t unknown024[0x4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
    NiPointer<CombatChargingSearchData> spSearchData;
};

struct CombatTargetLocationSearch : NiRefObject
{
};

struct CombatChargingSearchData : NiRefObject
{
};

// src: PC_PDB_2019 0x140864180 (function name)
// src: PDB 1.10.155 (class names, member names, member types)
CombatPathingGoalPolicyCharge& CombatPathingGoalPolicyCharge::operator=(const CombatPathingGoalPolicyCharge& rhs)
{
    this->pSearch = rhs.pSearch;
    this->Goal_pNavMesh = rhs.Goal_pNavMesh;
    this->Goal_usTriangle = rhs.Goal_usTriangle;
    this->Goal_Location_x = rhs.Goal_Location_x;
    this->Goal_Location_y = rhs.Goal_Location_y;
    this->Goal_Location_z = rhs.Goal_Location_z;
    this->spTargetLocationSearch = rhs.spTargetLocationSearch;
    this->spSearchData = rhs.spSearchData;
    return *this;
}
}   // namespace ns_CombatPathingGoalPolicyCharge_operator_assign

// @f4 0x140864230
namespace ns_CombatPathingGoalPolicyFindTargetLocation_operator_assign {
// Reference-counted object held by a record. The count sits at offset 8, after the vtable pointer; the
// object destroys itself through its second virtual slot when the count reaches zero.
struct NiRefObject {
    virtual void Slot0();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

// Record of two 8-byte fields, a 2-byte field, three 4-byte fields and a reference-counted target.
struct Record {
    uint64_t first;
    uint64_t second;
    uint16_t small;
    uint16_t field_12;
    uint32_t field_14;
    uint32_t third;
    uint32_t fourth;
    uint32_t fifth;
    uint32_t field_24;
    NiRefObject* target;
};

// Copy-assigns a record: copies the value fields, then retains the new target before releasing the old one.
Record* CombatPathingGoalPolicyFindTargetLocation_operator_assign(Record* destination, const Record* source) {
    destination->first = source->first;
    destination->second = source->second;
    destination->small = source->small;
    destination->third = source->third;
    destination->fourth = source->fourth;
    destination->fifth = source->fifth;
    NiRefObject* previous = destination->target;
    NiRefObject* next = source->target;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(reinterpret_cast<long*>(&next->m_uiRefCount));
        }
        destination->target = next;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->m_uiRefCount)) == 0) {
            previous->Destroy();
        }
    }
    return destination;
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_operator_assign

// @f4 0x1408649b0  bscore/bsthashmap.h:435
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement_2(void*);

int BSTHashMapBase_CopyKV_operator_call_BSTTuple(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTTuple_CombatBehaviorChargingMovement_2(v1);
    return 1;
}

// @f4 0x140864ae0
namespace ns_AStarNode_scalar_deleting_dtor_CombatNavmeshSearchNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_scalar_deleting_dtor_CombatNavmeshSearchNode(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_AStarNode_scalar_deleting_dtor_CombatNavmeshSearchNode

// @f4 0x140864b30
namespace ns_AStarSearch_scalar_deleting_dtor_CombatNavmeshSearchNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarSearch_scalar_deleting_dtor_CombatNavmeshSearchNode(void* apArg1, int apArg2)
{
    AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_dtor(apArg1, apArg2);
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
}   // namespace ns_AStarSearch_scalar_deleting_dtor_CombatNavmeshSearchNode

// @f4 0x140864b90
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorCh {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorCh(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorCh

// @f4 0x140864be0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorCh_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorCh_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorCh_2

// @f4 0x140864c30
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingM {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingM(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingM

// @f4 0x140864c80
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingM_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingM_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingM_2

// @f4 0x140864cd0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorChargingMovement {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorChargingMovement(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorChargingMovement

// @f4 0x140864d20
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorChargingMovement_2 {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorChargingMovement_2(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatBehaviorChargingMovement_2

// @f4 0x140864d70
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorCh {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorCh(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorCh

// @f4 0x140864dc0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorCh_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorCh_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatBehaviorCh_2

// @f4 0x140864e10
namespace ns_AutoRegisterCombatObject_CombatChargingSearchData_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatObject_CombatChargingSearchData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatChargingSearchData_scalar_deleting_dtor

// @f4 0x140864e60
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
}

struct Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor(uint32_t flags);
};

void* Creators::ScalarDtor(uint32_t flags) {
    v5 = IBSTCreator_CombatObjectBase_vftable;
    v4 = IBSTCreator_CombatObjectBase_vftable;
    v3 = IBSTCreator_CombatObjectBase_vftable;
    v2 = IBSTCreator_CombatObjectBase_vftable;
    v1 = IPathBuilderFactoryBase_vftable;
    v0 = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x140864ee0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
extern "C" {
    extern void* IPathBuilderFactoryBase_vftable[];
    extern void* IBSTCreator_BSPathingRequest_vftable[];
    extern void* IBSTCreator_CombatObjectBase_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
}

struct Creators {
    void* v0;
    void* v1;
    void* v2;
    void* v3;
    void* v4;
    void* v5;
    // Restores factory base vtables and optionally frees object memory.
    // src: RTTI
    void* ScalarDtor(uint32_t flags);
};

void* Creators::ScalarDtor(uint32_t flags) {
    v5 = IBSTCreator_CombatObjectBase_vftable;
    v4 = IBSTCreator_CombatObjectBase_vftable;
    v3 = IBSTCreator_CombatObjectBase_vftable;
    v2 = IBSTCreator_CombatObjectBase_vftable;
    v1 = IPathBuilderFactoryBase_vftable;
    v0 = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x140864f60
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyCharge(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x140864fc0
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x140865020
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargin {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath(uint32_t deletionFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deletionFlags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<CombatObjectBase>;
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargin

// @f4 0x140865070
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargin_2 {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargin_2

// @f4 0x1408650c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMoveme {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (AutoRegisterCreator<CombatPathT<...charge path...>, BSTCreateFactoryManager<CombatObjectBase>> vtable slot 0, the scalar deleting destructor)
IBSTCreator<CombatObjectBase>* ChargePathCreator_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMoveme

// @f4 0x140865110
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMoveme_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMoveme_2

// @f4 0x140865160
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement

// @f4 0x1408651b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement_2

// @f4 0x140865200
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140865250
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* object, uint32_t flags)
{
    object->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408652a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_BSTSmartPointerPathingFactoryManager_BSPathingRequest_64_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408652f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140865340
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatChargingSearchData {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<CombatChargingSearchData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* AutoRegisterCreator_CombatChargingSearchData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatChargingSearchData

// @f4 0x140865390
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin

// @f4 0x1408653e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_2

// @f4 0x140865430
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_3 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_3

// @f4 0x140865480
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_4 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorChargin_4

// @f4 0x1408654d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargin {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargin(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargin

// @f4 0x140865520
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargin_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargin_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorChargin_2

// @f4 0x140865570
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMoveme {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMoveme(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMoveme

// @f4 0x1408655c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMoveme_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMoveme_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorChargingMoveme_2

// @f4 0x140865610
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140865660
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408656b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatChargingSearchData {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_CombatChargingSearchData(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatChargingSearchData

// @f4 0x140865700
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyCharge(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x140865750
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Exact game class name so the automatic vptr store relocates to ??_7IPathBuilderFactoryBase@@6B@.
struct IPathBuilderFactoryBase {
    IPathBuilderFactoryBase(int flags) throw() {
        __assume(this != 0);
        if (flags & 1) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }
    virtual void Undefined();
};

IPathBuilderFactoryBase* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw(IPathBuilderFactoryBase* self, int flags)
{
    __assume(self != 0);
    return new (self) IPathBuilderFactoryBase(flags);
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x1408657a0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyCharge(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x1408657f0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x140865840
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingM {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingM

// @f4 0x140865890
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingM_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingM_2

// @f4 0x1408658e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement

// @f4 0x140865930
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2

// @f4 0x140865980
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement

// @f4 0x1408659d0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement_2 {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatBehaviorChargingMovement_2

// @f4 0x140865a20
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_CombatPathDestinationActor_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140865a70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_CombatPathDestinationLocation_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140865ac0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140865b10
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140865b60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatChargingSearchData {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatChargingSearchData_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatChargingSearchData

// @f4 0x140865bb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatDelegateBase {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatDelegateBase(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatDelegateBase

// @f4 0x140865c00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_CombatObjectBase {
struct MemoryManager;
struct CombatNodeOwner;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct CombatNode {
    uint8_t nodeState[0x10];
    CombatNodeOwner* owner;

    CombatNode* BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_CombatObjectBase(uint32_t deletionFlags);
};

CombatNode* CombatNode::BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_CombatObjectBase(uint32_t deletionFlags) {
    owner = 0;
    if (deletionFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_CombatObjectBase

// @f4 0x140865c50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_uchar {
// The same machine code as BSTScatterTableEntry<uint,uint,BSTScatterTableDefaultKVStorage>::`scalar_deleting_destructor'(uint) (0x140035510); the declarations below are named after that copy's types.

// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, uint>: one slot of the hash table.
struct UintUintEntry {
    uint32_t key;
    uint32_t value;
    UintUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintUintEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_uchar(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintUintEntry* UintUintEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_uchar(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple_uchar

// @f4 0x140865ca0
namespace ns_BSTSmallArray_CombatDelegateBase_2_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140865ca0
// BSTSmallArray<CombatDelegateBase,2>::`scalar deleting destructor', 123 bytes:
// release the element buffer when it sits on the heap, chain to the base
// destructor, then free the object itself when the low flag bit is set.

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];        // cbuffer
    extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);   // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(char*, void*, bool);     // MemoryManager::Deallocate
    void BSTArrayBase_dtor(void*);                  // BSTArrayBase::~BSTArrayBase
    void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);                  // BSTSmallArrayHeapAllocatorCore::Deallocate
}

class CombatDelegateBase;

// The inline-buffer allocator of a small array: a capacity word whose top bit
// says the elements live in the object, then the storage itself.
typedef struct {
    unsigned int m_uiCapacity;
    union {
        void* m_pHeap;
        char  m_pInline[0x30];
    };

    __forceinline void* Data() const {
        return (m_uiCapacity & 0x80000000u) ? (void*)m_pInline : m_pHeap;
    }
} SmallAllocator;

// One BSTSmallArray instantiation: the allocator at offset 0, the element
// count at 0x38.
typedef struct : public SmallAllocator {
    unsigned int m_uiSize;
} SmallArrayOfCombatDelegateBase;

void* BSTSmallArray_CombatDelegateBase_2_scalar_deleting_dtor(SmallArrayOfCombatDelegateBase* pArray, unsigned int uiFlags)
{
    if (pArray->Data() != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->m_uiSize = 0;
    }
    BSTArrayBase_dtor(&pArray->m_uiSize);

    if (uiFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pArray, false);
    }
    return pArray;
}
}   // namespace ns_BSTSmallArray_CombatDelegateBase_2_scalar_deleting_dtor

// @f4 0x140865d20
namespace ns_CombatBehaviorDynamicSelector_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* CombatBehaviorThread_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* CombatBehaviorDynamicSelector_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        void* value = apArg1->m8;
        CombatBehaviorThread_dtor(apArg1->m8, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value5 = value;
    }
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
}   // namespace ns_CombatBehaviorDynamicSelector_scalar_deleting_dtor

// @f4 0x140865dc0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc

// @f4 0x140865e20
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_float_CombatBehaviorMemberFunc1(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1

// @f4 0x140865e80
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMo {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorChargingMovement(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMo

// @f4 0x140865ee0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMo_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorChargingMovement_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMo_2

// @f4 0x140865f40
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextChargingMovement {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextChargingMovement(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextChargingMovement

// @f4 0x140865fa0
namespace ns_CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_float(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_float

// @f4 0x140866000
namespace ns_CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_CombatBehaviorMemberFunc {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_CombatBehaviorMemberFunc(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_CombatBehaviorMemberFunc

// @f4 0x140866060
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorDynamicSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorDynamicSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorDynamicSelector

// @f4 0x1408660c0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorChargePast {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorChargePast(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorChargePast

// @f4 0x140866120
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorIdle_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorIdle_float(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorIdle_float

// @f4 0x140866180
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSetBlackboardFlag {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSetBlackboardFlag(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSetBlackboardFlag

// @f4 0x1408661e0
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorWithdraw(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorWithdraw

// @f4 0x140866240
namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAnimate {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAnimate(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorAnimate

// @f4 0x1408662a0
namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorWithdraw(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject3_scalar_deleting_dtor_CombatBehaviorWithdraw

// @f4 0x140866300
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChildSelector

// @f4 0x140866360
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFallbackSelector_NextChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFallbackSelector_NextChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x1408663c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAOEAttack {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAOEAttack(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorAOEAttack

// @f4 0x140866420
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_scalar_deleting_dtor

// @f4 0x140866480
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_scalar_deleting_dtor {
struct MemoryManager;
class CombatBehaviorTreeNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_scalar_deleting_dtor(CombatBehaviorTreeNode* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_scalar_deleting_dtor

// @f4 0x1408664e0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChargePast {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChargePast(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorChargePast

// @f4 0x140866540
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorCircle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_scalar_deleting_dtor

// @f4 0x1408665a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorFallback_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_scalar_deleting_dtor

// @f4 0x140866600
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFlipDynamicObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFlipDynamicObject(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFlipDynamicObject

// @f4 0x140866660
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorForceFail {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorForceFail(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorForceFail

// @f4 0x1408666c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_scalar_deleting_dtor

// @f4 0x140866720
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorReposition {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorReposition(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorReposition

// @f4 0x140866780
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorSequence_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_scalar_deleting_dtor

// @f4 0x1408667e0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSideswipe {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSideswipe(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSideswipe

// @f4 0x140866840
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSprintAway {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSprintAway(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSprintAway

// @f4 0x1408668a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorSurround_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_scalar_deleting_dtor

// @f4 0x140866900
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorWithdraw_scalar_deleting_dtor

// @f4 0x140866960
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x1408669c0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDynamicSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDynamicSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDynamicSelector

// @f4 0x140866a20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallbackSelector_NextChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallbackSelector_NextChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x140866a80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAOEAttack {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAOEAttack(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAOEAttack

// @f4 0x140866ae0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAdvance {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAdvance(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAdvance

// @f4 0x140866b40
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAnimate {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAnimate(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorAnimate

// @f4 0x140866ba0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBackoff {
struct MemoryManager;

struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBackoff(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBackoff(uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBackoff

// @f4 0x140866c00
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChargePast {
struct SceneObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void CombatBehaviorTreeNode_dtor(SceneObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

SceneObject* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChargePast(SceneObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorChargePast

// @f4 0x140866c60
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCircle {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCircle(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorCircle

// @f4 0x140866cc0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallback {
class CombatBehaviorTreeNode;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallback(CombatBehaviorTreeNode* node, uint32_t deletionFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFallback

// @f4 0x140866d20
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFlipDynamicObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFlipDynamicObject(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFlipDynamicObject

// @f4 0x140866d80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorForceFail {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorForceFail(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorForceFail

// @f4 0x140866de0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_scalar_deleting_dtor

// @f4 0x140866e40
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRepeat {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRepeat(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRepeat

// @f4 0x140866ea0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorReposition {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorReposition(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorReposition

// @f4 0x140866f00
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSequence {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSequence(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSequence

// @f4 0x140866f60
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSetBlackboardFlag {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSetBlackboardFlag(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSetBlackboardFlag

// @f4 0x140866fc0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSideswipe {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSideswipe(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSideswipe

// @f4 0x140867020
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSprintAway {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSprintAway(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSprintAway

// @f4 0x140867080
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSurround {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSurround(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSurround

// @f4 0x1408670e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWithdraw(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorWithdraw

// @f4 0x140867140
namespace ns_CombatBehaviorTreeValueNode_unsigned_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNode_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNode_unsigned_int_scalar_deleting_dtor

// @f4 0x1408671a0
namespace ns_CombatBehaviorTreeValueNode_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNode_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNode_float_scalar_deleting_dtor

// @f4 0x140867200
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_unsigned_int_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_int_scalar_deleting_dtor

// @f4 0x140867260
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorMemberFunc1 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorMemberFunc1(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorMemberFunc1

// @f4 0x1408672c0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextChargingMovement_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorChargingMovement(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextChargingMovement_bool

// @f4 0x140867320
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorMemberFunc {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorChargingMovement_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorExpression_CombatBehaviorMemberFunc

// @f4 0x140867380
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_float_CombatBehaviorFunc1 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_float_CombatBehaviorFunc1(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_float_CombatBehaviorFunc1

// @f4 0x1408673e0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(void* apArg1, int apArg2)
{
    CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x140867440
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(void* apArg1, int apArg2)
{
    CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x1408674a0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x140867500
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(void* apArg1, int apArg2)
{
    CombatNavmeshSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140867560
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyCharge(void* apArg1, int apArg2)
{
    CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(apArg1, apArg2);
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
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x1408675c0
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
void CombatNavmeshSearch_dtor(void* object);
void MemoryManager_UpdateInitState(void* pool, int32_t* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int32_t alignment);

extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// Scalar deleting destructor: runs the destructor, then returns the memory to the heap when asked.  src: reasoned name
void* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw(void* object, uint32_t flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x140867620
namespace ns_CombatObjectT_scalar_deleting_dtor_CombatObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatObjectT_scalar_deleting_dtor_CombatObject(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatObjectT_scalar_deleting_dtor_CombatObject

// @f4 0x140867680
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatRayCastPath
{
	char data[0x8];
};

struct Object
{
	char pad00[0x80];
	CombatRayCastPath k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(Object* apThis);

Object* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw(Object* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x1408676f0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
extern "C" void CombatRayCastPath_dtor(void* self);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void CombatPathBuilder_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x150];
};

extern "C" Cls* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge(Cls* self, uint32_t flags)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x1D0;
    int edi = 1;
    do {
        rbx -= 0x88;
        CombatRayCastPath_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 0x80);
    CombatPathBuilder_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x1408677a0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorChargingMovement {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    const void* const* destinationVtable;
    char unknownd8[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_7[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0xd0)
extern const void* const CombatPathT_vftable_8[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_7;
    path->destinationVtable = CombatPathT_vftable_8;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorChargingMovement

// @f4 0x140867830
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorChargingMovement_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0xb8];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyWithdraw@@VCombatPathingSearchPolicyWithdraw@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];
void CombatPath_Fail(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorChargingMovement_2

// @f4 0x1408678c0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    const void* const* destinationVtable;
    char unknowna0[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_5[];
// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x98)
extern const void* const CombatPathT_vftable_6[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_5;
    path->destinationVtable = CombatPathT_vftable_6;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140867950
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x80];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyWithdraw@@VCombatPathingSearchPolicyWithdraw@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];
void CombatPath_Fail(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation_ScalarDeletingDestructor(CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408679e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    const void* const* destinationVtable;
    char unknown80[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable_3[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x78)
extern const void* const CombatPathT_vftable_4[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_3;
    path->destinationVtable = CombatPathT_vftable_4;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140867a70
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x60];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyWithdraw@@VCombatPathingSearchPolicyWithdraw@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];
void CombatPath_Fail(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);
void CombatCoveredPath_dtor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation_ScalarDeletingDestructor(CombatPathT_CoveredPath_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140867b00
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>, CombatPathDestinationActor>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    const void* const* destinationVtable;
    char unknown48[0x38];
    char request[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6B@
extern const void* const CombatPathT_vftable[];
// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyCharge@@VCombatPathingSearchPolicyCharge@@@@VCombatPathDestinationActor@@@@6BCombatPathDestinationActor@@@ (offset 0x40)
extern const void* const CombatPathT_vftable_2[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);
void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void* request);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyCharge_SearchPolicyCharge_DestinationActor* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable;
    path->destinationVtable = CombatPathT_vftable_2;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyCharge(path->request);
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140867b90
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>, CombatPathDestinationLocation>.  src: RTTI
struct CombatPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t state;
    char unknown18[0x28];
    CombatPathRefObject* sharedData;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyWithdraw@@VCombatPathingSearchPolicyWithdraw@@@@VCombatPathDestinationLocation@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw[];
void CombatPath_Fail(CombatPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);
void CombatPath_dtor(CombatPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* CombatPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation_ScalarDeletingDestructor(CombatPathT_Path_RequestGeneric_GoalPolicyWithdraw_SearchPolicyWithdraw_DestinationLocation* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
    if (path->state - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->sharedData;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140867c20
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyCharge(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyCharge(void* apArg1, int apArg2)
{
    CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyCharge(apArg1, apArg2);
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
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyCharge

// @f4 0x140867c80
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw(void* apArg1, int apArg2)
{
    CombatPathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyWithdraw

// @f4 0x140867ce0
namespace ns_CombatSharedPathT_CombatCoveredPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatSharedPathT_CombatCoveredPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatSharedPathT_CombatCoveredPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatSharedPathT_CombatCoveredPath_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_scalar_deleting_dtor

// @f4 0x140867d40
namespace ns_CombatSharedPathT_CombatPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatSharedPathT_CombatPath_dtor_CombatPath(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatSharedPathT_CombatPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatSharedPathT_CombatPath_dtor_CombatPath(apArg1, apArg2);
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
}   // namespace ns_CombatSharedPathT_CombatPath_scalar_deleting_dtor

// @f4 0x140867da0
namespace ns_IBSTCreator_CombatObjectBase_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<CombatObjectBase> vtable slot 0, the scalar deleting destructor)
IBSTCreator<CombatObjectBase>* IBSTCreator_CombatObjectBase_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_CombatObjectBase_scalar_deleting_dtor

// @f4 0x140867df0
namespace ns_CombatBehaviorAOEAttack_scalar_deleting_dtor {
struct CombatBehaviorAOEAttack;
struct CombatPath;
struct CombatDisableAimController;

struct CombatBehaviorAOEAttack
{
    CombatDisableAimController* spAimController_m_pObject; // +0x0
    CombatPath* spPath_m_pObject; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatDisableAimController
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAOEAttack_scalar_deleting_dtor(CombatBehaviorAOEAttack* apArg1, int apArg2)
{
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value = apArg1->spPath_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatDisableAimController* value2 = apArg1->spAimController_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorAOEAttack_scalar_deleting_dtor

// @f4 0x140867e80
namespace ns_CombatBehaviorAdvance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorAdvance_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAdvance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorAdvance_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorAdvance_scalar_deleting_dtor

// @f4 0x140867ee0
namespace ns_CombatBehaviorAnimate_scalar_deleting_dtor {
struct CombatBehaviorAnimate;
struct CombatDisableActionController;
struct CombatPath;

struct CombatBehaviorAnimate
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatDisableActionController* spDisableActionController_m_pObject; // +0x8
};

struct CombatDisableActionController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorAnimate_scalar_deleting_dtor(CombatBehaviorAnimate* apArg1, int apArg2)
{
    if (apArg1->spDisableActionController_m_pObject != 0)
    {
        CombatDisableActionController* value = apArg1->spDisableActionController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spDisableActionController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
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
}   // namespace ns_CombatBehaviorAnimate_scalar_deleting_dtor

// @f4 0x140867f70
namespace ns_CombatBehaviorBackoff_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorBackoff_scalar_deleting_dtor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorBackoff_scalar_deleting_dtor

// @f4 0x140867fe0
namespace ns_CombatBehaviorChargePast_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorChargePast_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorChargePast_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorChargePast_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorChargePast_scalar_deleting_dtor

// @f4 0x140868040
namespace ns_CombatBehaviorCircle_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorCircle_scalar_deleting_dtor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorCircle_scalar_deleting_dtor

// @f4 0x1408680b0
namespace ns_CombatBehaviorContextChargingMovement_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextChargingMovement_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextChargingMovement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextChargingMovement_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextChargingMovement_scalar_deleting_dtor

// @f4 0x140868110
namespace ns_CombatBehaviorFallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorFallback_scalar_deleting_dtor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorFallback_scalar_deleting_dtor

// @f4 0x140868180
namespace ns_CombatBehaviorFlipDynamicObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFlipDynamicObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFlipDynamicObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFlipDynamicObject_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorFlipDynamicObject_scalar_deleting_dtor

// @f4 0x1408681e0
namespace ns_CombatBehaviorReposition_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorAdvance_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorReposition_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorAdvance_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorReposition_scalar_deleting_dtor

// @f4 0x140868240
namespace ns_CombatBehaviorSideswipe_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorSideswipe_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorSideswipe_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorSideswipe_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorSideswipe_scalar_deleting_dtor

// @f4 0x1408682a0
namespace ns_CombatBehaviorSprintAway_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorSprintAway_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorSprintAway_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorSprintAway_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorSprintAway_scalar_deleting_dtor

// @f4 0x140868300
namespace ns_CombatBehaviorSurround_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
CountedRefHolder* CombatBehaviorSurround_scalar_deleting_dtor(CountedRefHolder* holder, uint32_t flags)
{
    CountedRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorSurround_scalar_deleting_dtor

// @f4 0x140868370
namespace ns_CombatBehaviorThread_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorThread_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorThread_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorThread_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorThread_scalar_deleting_dtor

// @f4 0x1408683d0
namespace ns_CombatBehaviorTreeCreateContextNodeBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNodeBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNodeBase_scalar_deleting_dtor

// @f4 0x140868430
namespace ns_CombatBehaviorTreeWrapperNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeWrapperNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeWrapperNode_scalar_deleting_dtor

// @f4 0x140868490
namespace ns_CombatBehaviorWithdraw_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorWithdraw_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorWithdraw_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorWithdraw_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorWithdraw_scalar_deleting_dtor

// @f4 0x1408684f0
namespace ns_CombatChargingSearchData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatChargingSearchData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatChargingSearchData_scalar_deleting_dtor

// @f4 0x140868550
namespace ns_CombatObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatObjectBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatObjectBase_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatObject_scalar_deleting_dtor

// @f4 0x1408685b0
namespace ns_CombatObjectBase_scalar_deleting_dtor {
struct CombatObjectBase;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);
void CombatObjectBase_dtor(CombatObjectBase* object);

struct CombatObjectBase
{
    CombatObjectBase* CombatObjectBase_scalar_deleting_dtor(uint32_t deleteFlags);
};

CombatObjectBase* CombatObjectBase::CombatObjectBase_scalar_deleting_dtor(uint32_t deleteFlags)
{
    CombatObjectBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatObjectBase_scalar_deleting_dtor

// @f4 0x140868610
namespace ns_CombatPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatPath_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatPath_scalar_deleting_dtor

// @f4 0x140868670  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_Abort {
class CombatBehaviorContextCloseMovement;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x140868670
template <> void CombatBehaviorContext<CombatBehaviorContextCloseMovement>::Abort() {
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_Abort

// @f4 0x1408686e0  game/ai/combat/CombatBehaviorFlowControl.inl:263
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Abort {
struct Ctx {
    char pad[0x150];
    uint32_t flags;
};


struct Obj {
    char pad[8];
    CombatBehaviorThread* inner;
};

extern __declspec(thread) Ctx* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(Ctx* ctx);
void CombatBehaviorThread_Abort(CombatBehaviorThread* inner);

void CombatBehaviorDynamicSelector_ConditionalChildSelector_Abort(Obj* self)
{
    CombatBehaviorThread* inner = self->inner;
    if (inner->pCurrentNode == 0) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
        return;
    }
    CombatBehaviorThread_Abort(inner);
    CombatBehaviorController_pCurrentThread->flags |= 1;
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Abort

// @f4 0x140868750  game/ai/combat/CombatBehaviorTreeNode.inl:287
struct LookupSource
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    uint32_t unk120;
};

void CombatBehaviorContext_CombatBehaviorContextCloseMovement_Abort(void* element);

void CombatBehaviorTreeCreateContextNode_Abort_CombatBehaviorContextChargingMovement(void* unused, LookupSource* source)
{
    CombatBehaviorContext_CombatBehaviorContextCloseMovement_Abort(static_cast<char*>(source->unk000) + source->unk120);
}

// @f4 0x140868760  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorChildSelector_RandomChanceChildSelector {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_RandomChanceChildSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140868790  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicSelector {
void CombatBehaviorDynamicSelector_ConditionalChildSelector_Abort(unsigned char* apData);

void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicSelector(void* apUnused, unsigned char** apThread)
{
	CombatBehaviorDynamicSelector_ConditionalChildSelector_Abort(*apThread + ((fields::CombatBehaviorThread *)apThread)->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicSelector

// @f4 0x1408687a0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFallbackSelector_NextChildSelector {
struct CombatController;
extern __declspec(thread) CombatController* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatController* controller);

struct CombatFallbackSelector
{
    void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFallbackSelector();
};

void CombatFallbackSelector::CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFallbackSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x1408687d0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_Abort

// @f4 0x140868800  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Abort

// @f4 0x140868830  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Abort

// @f4 0x140868860  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Abort

// @f4 0x140868890  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Abort

// @f4 0x1408688c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Abort

// @f4 0x1408688f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Abort

// @f4 0x140868920  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Abort

// @f4 0x140868950  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Abort

// @f4 0x140868980  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Abort

// @f4 0x1408689b0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Abort

// @f4 0x1408689e0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Abort

// @f4 0x140868a10  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Abort

// @f4 0x140868a40  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Abort

// @f4 0x140868a70  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Abort

// @f4 0x140868aa0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Abort

// @f4 0x140868ad0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Abort

// @f4 0x140868b00  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Abort

// @f4 0x140868b30  game/ai/combat/CombatBehavior.h:71
namespace ns_CombatBehavior_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehavior_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehavior_Abort

// @f4 0x140868b60  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyCharge {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyCharge(Obj* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->m_refs); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyCharge

// @f4 0x140868b70  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyWithdraw {
extern "C" long _InterlockedIncrement(long volatile*);
struct Obj {
    char m_pad_0x0[0x8];
    long m_refs;
};

Obj* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyWithdraw(Obj* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->m_refs); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyWithdraw

// @f4 0x140868b80  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_CombatPathingRequest_Acquire {
extern "C" long _InterlockedIncrement(long volatile*);
struct CombatPathingRequest {
    char m_pad_0x0[0x8];
    long uiRefCount;
};

CombatPathingRequest* BSTSmartPointerIntrusiveRefCount_CombatPathingRequest_Acquire(CombatPathingRequest* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CombatPathingRequest_Acquire

// @f4 0x140868b90  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatAimController_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatAimController_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatAimController_Acquire

// @f4 0x140868ba0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatChargingSearchData_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatChargingSearchData_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatChargingSearchData_Acquire

// @f4 0x140868bb0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatDisableActionController_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatDisableActionController_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatDisableActionController_Acquire

// @f4 0x140868bc0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatDisableAimController_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatDisableAimController_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatDisableAimController_Acquire

// @f4 0x140868bd0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatMovementRequest_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatMovementRequest_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatMovementRequest_Acquire

// @f4 0x140868be0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatPath_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatPath_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatPath_Acquire

// @f4 0x140868bf0  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatTargetLocation_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatTargetLocation_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatTargetLocation_Acquire

// @f4 0x140868c00  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatTargetLocationSearch_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatTargetLocationSearch_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatTargetLocationSearch_Acquire

// @f4 0x140868c10  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatTargetLocationSearchResult_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatTargetLocationSearchResult_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatTargetLocationSearchResult_Acquire

// @f4 0x140868c20  gamebryo/corelibs/nimain/nismartpointer.h:72
namespace ns_NiPointer_CombatTargetSelectorPreferred_Acquire {
// src: modding community (NiRefObject: reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

// src: reasoned name (one instance of a smart-pointer helper template). Takes a reference to the object, if any,
// and returns it; the first argument is unused.
NiRefObject* NiPointer_CombatTargetSelectorPreferred_Acquire(void* unused, NiRefObject* apObject)
{
    if (apObject) {
        _InterlockedIncrement(&apObject->refCount);
    }
    return apObject;
}
}   // namespace ns_NiPointer_CombatTargetSelectorPreferred_Acquire

// @f4 0x140868c30  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AStarNode_CombatNavmeshSearchNode {
struct ArrayObject;

// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndStorage;

    union {
        ArrayObject* inlineEntries[InlineBytes / sizeof(ArrayObject*)];
        ArrayObject** heapEntries;
    };

    ArrayObject** Data()
    {
        return capacityAndStorage & 0x80000000u ? inlineEntries : heapEntries;
    }
};

// An array of element pointers whose small storage lives in the object itself.
struct InlineObjectArray {
    BSTSmallArrayHeapAllocator<24> storage;
    BSTArrayBase base;
};

// Appends a copy of the value, returning the index it landed at.
uint32_t BSTArray_Add_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_24(InlineObjectArray* self, ArrayObject* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&self->storage);
    uint32_t index = self->base.AddUninitialized(allocator, self->storage.capacityAndStorage & 0x7fffffffu,
                                                 sizeof(aValue));
    if (index != UINT32_MAX)
        new (self->storage.Data() + index) ArrayObject*(aValue);
    return index;
}
}   // namespace ns_BSTArray_Add_AStarNode_CombatNavmeshSearchNode

// @f4 0x140868cb0  bscore/BSTArray.inl:584
extern uint8_t BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

uint32_t BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Add(uint8_t *self,uint8_t *aValue)
{
    uint32_t addUninitialized;
    uint8_t *v2;
    struct { uint8_t **f0; uint8_t *f1; } m_s18;

    m_s18.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable);
    m_s18.f1 = self;
    addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x38),(uint8_t *)&m_s18.f0, *(uint32_t *)self & 0x7fffffff,0x18);
    if (addUninitialized != 0xffffffff) {
        if ((*(uint32_t *)self & 0x80000000) != 0) {
            v2 = self + 8;
        }
        else {
            v2 = *(uint8_t **)(self + 8);
        }
        v2 = v2 + (uint64_t)addUninitialized * 0x18;
        if (v2 != (uint8_t *)0x0) {
            *(uint64_t *)v2 = *(uint64_t *)aValue;
            *(uint64_t *)(v2 + 8) = *(uint64_t *)(aValue + 8);
            *(uint64_t *)(v2 + 0x10) = *(uint64_t *)(aValue + 0x10);
        }
    }
    return addUninitialized;
}

// @f4 0x140868d40  bscore/BSTArray.inl:584
// A BSTArray seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x28-byte item of the array.
struct ArrayItem28 {
    char unk[0x28];
};

void BSTArray_ConstructItems_CombatNavmeshSearchNode(HeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem28& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x28-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(HeapArrayParts* array, const ArrayItem28& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x28);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_CombatNavmeshSearchNode(array, index, 1, value);
    }
    return index;
}

// @f4 0x140868db0  bspathfinding/astarsearch.h:372
uint64_t BSTObjectArena_Allocate_CombatBehaviorChargingMovement(uint64_t);
uint64_t AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(uint64_t, uint64_t);

uint64_t AStarSearch_AddGoalNode(uint64_t self, uint64_t aNodeData, float afCost, float afHeuristic)
{
    const uint64_t callResult1 = BSTObjectArena_Allocate_CombatBehaviorChargingMovement((self + 16));
    *reinterpret_cast<float*>(callResult1) = afCost;
    *reinterpret_cast<float*>(callResult1 + 0x4) = afHeuristic;
    AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(self + 0x68, callResult1);
    return callResult1;
}

// @f4 0x140869810  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode {
struct CombatNavmeshSearchNode
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

struct BSFastNavmeshEdgeHandle
{
    uint64_t unk00, unk08, unk10;
};

template <class TNode, class TEdge>
struct AStarNode
{
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
struct AStarQueue
{
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    void AddNode(AStarNode<TNode, TEdge>* apNode);
};


// src: PC_PDB_2019 0x140869810
void AStarQueue<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>::AddNode(AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* apNode)
{
    typedef AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> Node;

    float fitness = apNode->fHeuristic + apNode->fCost;
    uint32_t index;

    if (fitness >= fMaxFitness)
        index = 19;
    else
        index = (uint32_t)(19.0f * fitness / fMaxFitness);

    Node** slot = &Buckets[index];

    if (*slot)
    {
        do
        {
            Node* current = *slot;
            float currentFitness = current->fHeuristic + current->fCost;
            if (currentFitness >= fitness)
                break;
            slot = &current->pNextNode;
        } while (*slot);

        if (*slot)
            (*slot)->ppPrevNode = &apNode->pNextNode;
    }

    Node* nextNode = *slot;
    apNode->ppPrevNode = slot;
    apNode->pNextNode = nextNode;
    *slot = apNode;
}
}   // namespace ns_AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode

// @f4 0x140869890  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode {
struct BSNavmeshTriangleHandle {
    void *pNavmesh;
    unsigned short usTriangle;
};

class CombatNavmeshSearchNode {
public:
    BSNavmeshTriangleHandle triangle;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth, flags;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmeshTriangleHandle triangle;
    unsigned edge;
};

template <class Location, class Edge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    Location NodeData;
    Edge EdgeData;
    unsigned __int64 uiKey;
    AStarNode *pParent;
    AStarNode **ppPrev;
    AStarNode *pNext;

    void Unlink() {
        if (ppPrev)
            *ppPrev = pNext;
        if (pNext)
            pNext->ppPrev = ppPrev;
        ppPrev = 0;
        pNext = 0;
    }
};


template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    template <class U> T *Allocate(const U &arU);

    char arenaData[0x38];
};

template <class Location, class Edge, int N>
class AStarNodeHeap : public BSTObjectArena<AStarNode<Location, Edge>, BSTObjectArenaHeapAlloc, N> {
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Flags>
class BSTBTreePolicy {
public:
    struct Node {
        Entry Entries[84];
        Node *pChildren[85];
        unsigned int uiCount;
    };

    bool GetAtImpl(const Key &akKey, Value &arValue) const {
        Node *pNode = pRoot;
        while (pNode) {
            unsigned int uiCount = pNode->uiCount;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiCount;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (akKey <= pNode->Entries[uiMid].key)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Entries[uiHigh].key == akKey) {
                arValue = pNode->Entries[uiHigh].value;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
    bool SetAtImpl(const Key &akKey, const Value &arValue);

    void *pAllocator;
    Node *pRoot;
    unsigned int uiSize;
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Flags>
class BSTBTree {
public:
    bool Find(const Key &akKey, Value &arValue) const { return Policy.GetAtImpl(akKey, arValue); }

    void *pArena;
    BSTBTreePolicy<Key, Value, Entry, Alloc, NodeSize, Flags> Policy;
};

template <class Location, class Edge>
class AStarQueue {
public:
    void AddNode(AStarNode<Location, Edge> *apNode);

    char queueData[0xa8];
};


template <class Location, class Edge, int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 key;
        AStarNode<Location, Edge> *value;
    };

    virtual ~AStarSearch();
    AStarNode<Location, Edge> *AddNode(unsigned __int64 aiKey, const Location &aNodeData, float afCost, float afHeuristic);

    enum NodeResult { Added, Improved, Rejected };

    AStarNodeHeap<Location, Edge, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<Location, Edge> *, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<Location, Edge> SearchQueue;
};

template <>
// src: PC_PDB_2019 0x140869890
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *
AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(unsigned __int64 aiKey, const CombatNavmeshSearchNode &aNodeData, float afCost, float afHeuristic)
{
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *pastarNode = 0;
    auto &queue = SearchQueue;
    auto &policy = AStarNodeMap.Policy;
    unsigned __int64 key = aiKey;
    NodeResult result;
    if (AStarNodeMap.Find(key, pastarNode)) {
        if (afCost >= pastarNode->fCost) {
            result = Rejected;
        } else {
            pastarNode->Unlink();
            pastarNode->fCost = afCost;
            result = Improved;
        }
    } else {
        pastarNode = NodeHeap.Allocate(aNodeData);
        pastarNode->uiKey = key;
        pastarNode->fCost = afCost;
        policy.SetAtImpl(key, pastarNode);
        result = Added;
    }
    switch (result) {
    case Added:
        pastarNode->fHeuristic = afHeuristic;
        queue.AddNode(pastarNode);
        break;
    case Improved:
        break;
    default:
        pastarNode = 0;
    }
    return pastarNode;
}
}   // namespace ns_AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode

// @f4 0x140869fa0  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_AddStartNode_CombatNavmeshSearchNode {
// src: reasoned name. An object that remembers the first result it built, at +0x120.
struct FirstResultKeeper {
    char unk000[0x120];
    void* firstResult;  // 120
};

void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(FirstResultKeeper* keeper, void* a, void* b, void* c, float d);  // builds a result

// src: reasoned name (a forwarder). Builds a result and keeps it when it is the first.
void AStarSearch_AddStartNode_CombatNavmeshSearchNode(FirstResultKeeper* keeper, void* aiKey, void* aNodeData, void* afCost, float afHeuristic)
{
    void* result = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(keeper, aiKey, aNodeData, afCost, afHeuristic);
    if (!keeper->firstResult) {
        keeper->firstResult = result;
    }
}
}   // namespace ns_AStarSearch_AddStartNode_CombatNavmeshSearchNode

// @f4 0x14086a280  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
struct BSNavmesh;

struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct __declspec(align(8)) BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

template<typename T> struct CombatFlagsT
{
    T Flags;
};

struct AStarNode;

struct CombatNavmeshSearchNode : BSFastNavmeshTriLocation
{
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

class CombatPathingSearchArea;
struct CombatPathingRequest
{
    uint8_t pad00[0xC0];
    float fRadius;
    uint8_t padC4[0x94];
    CombatPathingSearchArea* pSearchArea;
};

struct CombatNavmeshSearch
{
    uint8_t pad00[0x120];
    AStarNode* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* pRequest;
};

struct BSNavmeshVtbl
{
    void* slot0;
    unsigned int (*QNavmeshID)(void* self);
};

struct BSNavmesh
{
    BSNavmeshVtbl* vtbl;
};

extern "C" bool CombatPathingSearchArea_CheckPreferredLocation(const void* area, const NiPoint3& location, float radius);
extern "C" AStarNode* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(void* self, unsigned __int64 key, const CombatNavmeshSearchNode& node,
    float cost, float heuristic);

// src: PC_PDB_2019 0x14086a280
AStarNode* CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyWithdraw(CombatNavmeshSearch* self, const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatPathingRequest* pPtr = self->pRequest;
    void* pArea = (&pPtr->pSearchArea)[0];
    int bPreferred = (pArea != nullptr && CombatPathingSearchArea_CheckPreferredLocation(pArea, arStartNode.Location, pPtr->fRadius)) ? 1 : 0;

    BSNavmesh* __restrict pNavMesh = arStartNode.pNavMesh;
    unsigned short usTriangle = arStartNode.usTriangle;
    float x = arStartNode.Location.x;

    CombatNavmeshSearchNode node;
    node.pNavMesh = pNavMesh;
    node.usTriangle = usTriangle;
    node.Location.x = x;
    node.Location.y = arStartNode.Location.y;
    node.fDistance = 0.0f;
    node.usUserData = 0;
    node.Location.z = arStartNode.Location.z;
    (&node.Flags.Flags)[0] = (unsigned char)bPreferred ? 4 : 0;

    BSNavmeshVtbl* vtbl = pNavMesh->vtbl;
    node.ucGoalIndex = 0;
    unsigned int id = vtbl->QNavmeshID(pNavMesh);
    unsigned int key = usTriangle | (id << 16);
    AStarNode* result = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(self, key, node, afCost, 0.0f);
    if (self->pStartAStarNode == nullptr)
        self->pStartAStarNode = result;
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x14086a480  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
// Hands each 32-byte element of the given list's array to this object's handler (vtable slot 3) with a weight
// of zero.


struct Element
{
    unsigned char unknown000[0x20];
};

// A BSTArray of elements; a private stand-in until include/ has the BSTArray template.
struct ElementArray
{
    bool empty() const { return items.size == 0; }
    Element* begin() const { return empty() ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return empty() ? 0 : static_cast<Element*>(allocator.data) + items.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

struct ElementList
{
    unsigned char unknown000[8];
    ElementArray elements;
};

class ElementHandler
{
public:
    // Slots 0-2 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual void Handle(const Element& element, float weight);

    void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(const ElementList& list);
};

void ElementHandler::CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(const ElementList& arStartNodeArray)
{
    for (const Element& element : arStartNodeArray.elements)
        Handle(element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x14086a4e0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
struct Elem { char data[0x20]; };

struct ElemList {
    void* unknown00;
    Elem* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }
};

struct Search {
    virtual void v0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void Visit(Elem* e, float f);
};

void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(Search* self, ElemList* arStartNodeArray) {
    Elem* it = arStartNodeArray->begin();
    Elem* last = arStartNodeArray->end();
    for (; it != last; ++it)
        self->Visit(it, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x14086a540  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->process(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x14086a5a0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
// A 32-byte item.
struct Item
{
    uint64_t unk00[4];
};

struct List
{
    Item* begin() { return size == 0 ? NULL : items; }
    Item* end() { return size == 0 ? NULL : items + size; }

    uint64_t        unk00;
    Item* items; // 0x08
    uint64_t        unk10;
    uint32_t        size;  // 0x18
};

struct Builder
{
    virtual void unk00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void Add(const Item& item, float weight); // slot 3

    void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(List& list);
};

// Adds every item of the list with weight 0.
void Builder::CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(List& arStartNodeArray)
{
    for (Item& item : arStartNodeArray)
    {
        Add(item, 0.0f);
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x14086a600  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18 bytes inline (count after the inline space).
struct SmallArray18 : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(SmallArray18* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace ns_BSTArray_AddUninitialized_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x14086a640  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
// A BSTArray of 0x40-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray40 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x40-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(ScrapArray40* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x40);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x14086a680  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatDelegateBase_48 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatDelegateBase_48(SmallArray30* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatDelegateBase_48

// @f4 0x14086a6c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_AddUninitialized(HeapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14086a700  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatProblematicTargets {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_CombatProblematicTargets(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_CombatProblematicTargets

// @f4 0x14086a740  game/ai/combat/CombatState.h:172
namespace ns_CombatState_AddUnreachableTarget_CombatBehaviorChargingMovement {
void CombatState_ModifyUnreachableTargetDistance(unsigned __int64, unsigned int, unsigned __int64, float, unsigned char);

void CombatState_AddUnreachableTarget_CombatBehaviorChargingMovement(unsigned __int64 auiArg0, unsigned __int64 arTargetWorldLoc, float afDistance)
{
	CombatState_ModifyUnreachableTargetDistance(auiArg0, 0, arTargetWorldLoc, afDistance, 1);
}
}   // namespace ns_CombatState_AddUnreachableTarget_CombatBehaviorChargingMovement

// @f4 0x14086a760  game/ai/combat/CombatState.h:173
namespace ns_CombatState_AddUnreachableTarget_Actor {
class Actor;
class CombatState;
void CombatState_ModifyUnreachableTargetDistance(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void CombatState_AddUnreachableTarget_Actor(CombatState* first, Actor* apTarget, void* arTargetWorldLoc, void* afDistance)
{
    CombatState_ModifyUnreachableTargetDistance(first, apTarget, arTargetWorldLoc, afDistance, 1);
}
}   // namespace ns_CombatState_AddUnreachableTarget_Actor

// @f4 0x14086a780  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CombatNavmeshSearchNode {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CombatNavmeshSearchNode(Dest* object, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->unknown000[auiIndex], 16);
    object->unknown010 = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CombatNavmeshSearchNode

// @f4 0x14086a7e0  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_CombatBehaviorChargingMovement_2 {
// src: reasoned name. A freshly made record: the fields its constructor clears.
struct ClearedRecord {
    void* unk00;          // 00
    char unk08[0x20];     // 08
    void* unk28;          // 28
    char unk30[0x18];     // 30
    void* unk48;          // 48
    void* unk50;          // 50
    void* unk58;          // 58
    void* unk60;          // 60
};

ClearedRecord* BSTObjectArena_Reserve_CombatNavmeshSearchNode();  // allocates a record

// src: reasoned name (one instance of a factory). Allocates a record and clears its fields, or returns null.
ClearedRecord* BSTObjectArena_Allocate_CombatBehaviorChargingMovement_2()
{
    ClearedRecord* record = BSTObjectArena_Reserve_CombatNavmeshSearchNode();
    ClearedRecord* result = 0;
    if (record) {
        record->unk00 = 0;
        record->unk28 = 0;
        record->unk48 = 0;
        record->unk50 = 0;
        record->unk58 = 0;
        record->unk60 = 0;
        result = record;
    }
    return result;
}
}   // namespace ns_BSTObjectArena_Allocate_CombatBehaviorChargingMovement_2

// @f4 0x14086a820  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatDelegateBase {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatDelegateBase(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatDelegateBase

// @f4 0x14086a870  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple_uchar {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTTuple_uchar(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple_uchar

// @f4 0x14086a8e0  bspathfinding/astarnodeheap.h:93
namespace ns_AStarNodeHeap_AllocateNode_CombatNavmeshSearchNode {
// src: reasoned name. A freshly made record: the fields its constructor clears.
struct ClearedRecord {
    void* unk00;          // 00
    char unk08[0x20];     // 08
    void* unk28;          // 28
    char unk30[0x18];     // 30
    void* unk48;          // 48
    void* unk50;          // 50
    void* unk58;          // 58
    void* unk60;          // 60
};

ClearedRecord* BSTObjectArena_Reserve_CombatNavmeshSearchNode();  // allocates a record

// src: reasoned name (one instance of a factory). Allocates a record and clears its fields, or returns null.
ClearedRecord* AStarNodeHeap_AllocateNode_CombatNavmeshSearchNode()
{
    ClearedRecord* record = BSTObjectArena_Reserve_CombatNavmeshSearchNode();
    ClearedRecord* result = 0;
    if (record) {
        record->unk00 = 0;
        record->unk28 = 0;
        record->unk48 = 0;
        record->unk50 = 0;
        record->unk58 = 0;
        record->unk60 = 0;
        result = record;
    }
    return result;
}
}   // namespace ns_AStarNodeHeap_AllocateNode_CombatNavmeshSearchNode

// @f4 0x14086a920  game/ai/combat/CombatBehaviorStack.inl:48
namespace ns_CombatBehaviorStack_AllocateObject {
struct CombatBehaviorStack;

// Where an object lives: its stack and the byte offset on it.
struct StackLocation
{
    CombatBehaviorStack* stack;
    uint32_t offset;
};

// Byte stack the behavior tree builds its contexts on.
struct CombatBehaviorStack
{
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t top;       // 0x0c

    StackLocation AllocateObject(uint32_t size);
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

// Reserves size bytes (rounded up to four) on top of the stack and returns where they start.
StackLocation CombatBehaviorStack::AllocateObject(uint32_t auiSize)
{
    uint32_t newTop = top + ((auiSize + 3) & ~3);
    CombatBehaviorStack_CheckBuffer(this, newTop);
    StackLocation location;
    location.stack = this;
    location.offset = top;
    top = newTop;
    return location;
}
}   // namespace ns_CombatBehaviorStack_AllocateObject

// @f4 0x14086a9b0  game/ai/combat/CombatSharedPath.inl:161
namespace ns_CombatSharedPathT_CombatCoveredPath_BeginPath {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class CombatBlackboard {
public:
  char sharedData[0x48];
  unsigned flags;
};
class CombatController {
public:
  char controllerState[0x58];
  CombatBlackboard *pCombatBlackboard;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char actorData[0x328 - 0x30];
  CombatController *pCombatController;
};
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &, Actor *&) throw();
struct ActorRef {
  Actor *held;
  Actor *actor;
  inline void clear() throw() {
    actor = 0;
    if (held) {
      Actor *old = held;
      held = 0;
      old->Release();
    }
  }
  inline ActorRef(ActorHandle h) : held(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(h.value, held);
    actor = held;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  ActorRef spActor, spPartner;
  bool Lock() throw();
  inline AcquirePartnerLock(ActorHandle attacker, ActorHandle partner) throw()
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  void Restore() throw() {
    partnerLock->Unlock();
    actorLock->Lock();
    actorLock = 0;
    partnerLock = 0;
  }
  void Release() throw();
};

extern void AcquirePartnerLock_dtor(AcquirePartnerLock *) throw();
inline void AcquirePartnerLock::Release() throw() { AcquirePartnerLock_dtor(this); }

class CombatPath : public NiRefObject {
public:
  ActorHandle hActor;
  enum STATE { RUNNING = 2, FAILED = 6, STOPPING = 7, STOPPED = 8 };
  STATE eState;
  char requestData[0x40 - 0x18];

protected:
  void SetState(STATE) throw();
};
class CombatCoveredPath : public CombatPath {
protected:
  char coveredPathState[0x78 - 0x40];
  void Repath() throw();
};
class CombatMovementRequest {
public:
  char header[16];
  int flags;
};
extern bool CombatSharedPath_SendMovementRequest(Actor &, CombatMovementRequest *) throw();
extern unsigned CombatBlackboardDisableMovementRequestFlag_uiFlag;
template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size ? static_cast<ActorHandle *>(PartnerArray.data)[0]
                             : BSUntypedPointerHandle_21_5_hNull;
  }

protected:
  bool StartQueuedPath() throw();
  void ClearCurrentPartner() throw();
  void BeginPath();
};
template <>
// src: PC_PDB_2019 0x14086a9b0
void CombatSharedPathT<CombatCoveredPath>::BeginPath() {
  if (!spMovementRequest && eInternalState != RUNNING && testFlag(2)) {
    SetState(FAILED);
    eInternalState = FAILED;
    return;
  }
  if (eState == STOPPING) {
    SetState(STOPPED);
    eInternalState = STOPPED;
    return;
  }
  if (spMovementRequest && eInternalState != RUNNING) {
    SetState(RUNNING);
    eInternalState = STOPPED;
    AcquirePartnerLock partnerLock(hActor, partner());
    bool valid = partnerLock.spActor.actor && partnerLock.spPartner.actor &&
                 partnerLock.spActor.actor->pCombatController &&
                 partnerLock.spPartner.actor->pCombatController;
    if (valid) {
      partnerLock.Lock();
      Actor *actor = partnerLock.spActor.actor;
      if (actor && partnerLock.spPartner.actor &&
          CombatSharedPath_SendMovementRequest(*partnerLock.spPartner.actor, spMovementRequest)) {
        if (partnerLock.actorLock && partnerLock.partnerLock) {
          partnerLock.Restore();
          actor = partnerLock.spActor.actor;
        }
        actor->pCombatController->pCombatBlackboard->flags |= CombatBlackboardDisableMovementRequestFlag_uiFlag;
        CombatPath *old = spPartnerFollowPath;
        if (old) {
          spPartnerFollowPath = 0;
          old->DecRefCount();
        }
        if (((spMovementRequest->flags >> 29) & 7) == 4 && !StartQueuedPath())
          ClearCurrentPartner();
      } else
        ClearCurrentPartner();
    } else {
      partnerLock.spPartner.clear();
      partnerLock.spActor.clear();
      ClearCurrentPartner();
    }
    partnerLock.Release();
  } else if (!StartQueuedPath() && eState != FAILED)
    Repath();
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_BeginPath

// @f4 0x14086aef0  bscore/BSRandom.h:55
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t BSRandom_UnsignedInt();  // the position
    bool BSRandom_Bool_CombatBehaviorChargingMovement();
};

// Whether the position is valid.
bool PositionedValue::BSRandom_Bool_CombatBehaviorChargingMovement()
{
    return BSRandom_UnsignedInt() < 0x7fffffff;
}

// @f4 0x14086b1f0  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BuildNodePath_CombatNavmeshSearchNode {
// Request that is polled until it completes or its time budget runs out.
struct PolledRequest
{
    char pad000[0x110];
    void* result;        // 0x110
    void* pending;       // 0x118
    char pad120[0x8];
    int64_t startTime;   // 0x128
    int64_t timeLimit;   // 0x130

    void* AStarSearch_BuildNodePath_CombatNavmeshSearchNode();
};

void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(PolledRequest* request);
bool AStarSearch_BuildPathStep_CombatNavmeshSearchNode(PolledRequest* request);
int64_t BSPrecisionTimer_GetTimer();

// Starts the request and polls it; returns its result, or null if it was dropped or ran out of time.
void* PolledRequest::AStarSearch_BuildNodePath_CombatNavmeshSearchNode()
{
    AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    do
    {
        if (!pending)
            return 0;
        if (timeLimit && BSPrecisionTimer_GetTimer() - startTime > timeLimit)
            return 0;
    } while (!AStarSearch_BuildPathStep_CombatNavmeshSearchNode(this));
    return result;
}
}   // namespace ns_AStarSearch_BuildNodePath_CombatNavmeshSearchNode

// @f4 0x14086ba70  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyCharge(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyCharge(rcx + 272, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086ba80  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

void CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(uint8_t* field, Object* object);

void CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* object)
{
    CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(&object->unknown0d0, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086ba90  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyCharge(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyCharge(rcx + 216, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086baa0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(void* first, void* second);

struct Object
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

void CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* object)
{
    CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(&object->unknown098, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086bab0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyCharge(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyCharge(rcx + 184, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086bac0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct ObjectData {
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

void CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(void* field, void* object);

void CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(ObjectData* object)
{
    CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(&object->unknown078, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086bad0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathRequest_Build_CombatPathingGoalPolicyCharge(void* apA, void* apB);

void CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(char* apThis)
{
	CombatPathRequest_Build_CombatPathingGoalPolicyCharge(apThis + 0x80, apThis);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086bae0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object040
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(uint8_t* field, Object040* object);

void CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object040* object)
{
    CombatPathRequest_Build_CombatPathingGoalPolicyWithdraw(&object->unknown040, object);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086baf0  bspathfinding/astarsearch.h:502
namespace ns_AStarSearch_BuildPathStart_CombatNavmeshSearchNode {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x58];
    void* prev;
    AStarNode* next;
};

struct LocalAStarSearch {
    char pad00[0x70];
    AStarNode* buckets[20];
    AStarNode* current;
    AStarNode* start;
};

void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(LocalAStarSearch* self) {
    if (self->start) return;
    AStarNode* e = 0;
    AStarNode** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace ns_AStarSearch_BuildPathStart_CombatNavmeshSearchNode

// @f4 0x14086bf00  bscore/BSCRC32.h:66
namespace ns_BSCRC32_CRC_char {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a template). Looks the name up and returns the id it gives.
uint32_t BSCRC32_CRC_char(const char* apString)
{
    uint32_t id;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&id, apString, 0, 0);
    return id;
}
}   // namespace ns_BSCRC32_CRC_char

// @f4 0x14086bf20  bscore/BSCRC32.h:59
namespace ns_BSCRC32_CRC_char_uint {
uint64_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t BSCRC32_CRC_char_uint(uint64_t apString, uint64_t aInitialValue)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_char_ForceCaseMode(reinterpret_cast<uintptr_t>(&uiCRC), apString, BSCRC32::FORCE_CASE_NONE, static_cast<uint32_t>(aInitialValue));
    const uint32_t value2 = uiCRC;
    return value2;
}
}   // namespace ns_BSCRC32_CRC_char_uint

// @f4 0x14086c050  game/ai/combat/CombatBehaviorStack.inl:26
namespace ns_CombatBehaviorStack_CheckBuffer {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

inline HeapManager* GetHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

inline void* Allocate(size_t size)
{
    return MemoryManager_Allocate(GetHeap(), size, 0, false);
}

inline void Free(void* memory)
{
    MemoryManager_Deallocate(GetHeap(), memory, false);
}

// Growable byte buffer: heap block, its capacity and the bytes in use.
struct CombatBehaviorStack
{
    void* pBuffer;         // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;      // 0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

// Grows the block to at least twice the requested size (minimum 16 bytes), keeping its contents.
void CombatBehaviorStack::CombatBehaviorStack_CheckBuffer(uint32_t auiSize)
{
    if (auiSize > uiBufferSize)
    {
        auiSize *= 2;
        uiBufferSize = auiSize > 16 ? auiSize : 16;
        void* old = pBuffer;
        pBuffer = Allocate(uiBufferSize);
        if (old)
        {
            memcpy_s(pBuffer, uiBufferSize, old, uiSize);
            Free(old);
        }
    }
}
}   // namespace ns_CombatBehaviorStack_CheckBuffer

// @f4 0x14086c110  game/ai/combat/CombatPathingRequest.h:139
namespace ns_CombatPathingRequest_CheckGoalLocation {
class CombatPathingSearchArea
{
public:
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest
{
public:
    char pad[0xc0];
    float fRadius;
    char pad2[0x7c];
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    bool CheckGoalLocation(const NiPoint3& arLocation, float afGoalRadius) const;
    bool CheckLocationBlocked(const NiPoint3& arLocation, float afRadius) const;

    unsigned int hActor;
    unsigned int Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    char pad3[4];
    CombatPathingSearchArea* spSearchArea;
    BSPathingSolution* spUpdatingPath;
};

// src: PC_PDB_2019 0x14086c110
bool CombatPathingRequest::CheckGoalLocation(const NiPoint3& arLocation, float afGoalRadius) const
{
    if (!spSearchArea || spSearchArea->CheckLocation(arLocation, fRadius))
    {
        if (!CheckLocationBlocked(arLocation, afGoalRadius))
            return true;
    }
    return false;
}
}   // namespace ns_CombatPathingRequest_CheckGoalLocation

// @f4 0x14086c1c0  game/ai/combat/CombatPathingRequest.h:137
namespace ns_CombatPathingRequest_CheckLocation {
class RangeChild;

// src: reasoned name. An object with a child at +0x158 and a radius at +0xc0.
struct CombatPathingRequest {
    char unk000[0xc0];
    float ActorAttributes_fRadius;        // C0
    char unk0C4[0x94];
    RangeChild* spSearchArea;   // 158
    bool CheckLocation(float value);
};

bool CombatPathingSearchArea_CheckLocation_float(RangeChild* child, float value, float radius);  // the child's test

// src: reasoned name (one instance of a template). The child's test with the owner's radius; true without a child.
bool CombatPathingRequest::CheckLocation(float arLocation)
{
    if (spSearchArea && !CombatPathingSearchArea_CheckLocation_float(spSearchArea, arLocation, ActorAttributes_fRadius)) {
        return false;
    }
    return true;
}
}   // namespace ns_CombatPathingRequest_CheckLocation

// @f4 0x14086c1f0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatPathingSearchArea_CheckLocation_float {

struct Query
{
    uint16_t flags;             // 0x00
    uint8_t layer;              // 0x02
    uint8_t mode;               // 0x03
    Point3 center;    // 0x04
    float radius;               // 0x10
};

struct QueryRef
{
    Query* query;
};

struct CombatPathingSearchArea
{
    char pad00[0x10];
    char list[0x8];             // 0x10
    bool CheckLocation(const Point3* point, float radius);
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

int BSTArray_ForEach_lambda_d7f30910(void* list, QueryRef* visitor);

// True when BSTArray_ForEach_lambda_d7f30910 reports 1 for the sphere query at the point.
bool CombatPathingSearchArea::CheckLocation(const Point3* arLocation, float afRadius)
{
    Query sphere;
    sphere.flags = 0;
    sphere.layer = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
    sphere.mode = 0;
    sphere.center = *arLocation;
    sphere.radius = afRadius;
    QueryRef ref = { &sphere };
    return BSTArray_ForEach_lambda_d7f30910(list, &ref) == 1;
}
}   // namespace ns_CombatPathingSearchArea_CheckLocation_float

// @f4 0x14086c260  game/ai/combat/CombatPathUtilities.h:86
namespace ns_CombatPathUtilities_CheckLocationNearPath_CombatBehaviorChargingMovement {
// A two-float result written back by the check.
struct Vec2 {
    float x;
    float y;
};

// A second result the callee writes alongside it.
struct Out2 {
    unsigned char pad00[0x10];
};

// A scoped helper the call constructs and destroys around the check.
struct Temp {
    unsigned char pad00[0x30];  // +0x00
};

void BSPathingLocation_ctor_2(Temp* temp);
void BSPathingLocation_dtor(Temp* temp);
bool CombatPathUtilities_CheckLocationNearPath_NiPoint3(void* a1, Temp* temp, float pos, Out2* out2);

// Builds the scoped helper, runs the position check through it, and reports whether the
// check succeeded, tearing the helper down either way.
bool CombatPathUtilities_CheckLocationNearPath_CombatBehaviorChargingMovement(void* arPath, void* arLocation, float afDistance) {
    Temp location;
    BSPathingLocation_ctor_2(&location);
    Out2 closestLocation;
    bool result = CombatPathUtilities_CheckLocationNearPath_NiPoint3(arPath, &location, afDistance, &closestLocation);
    BSPathingLocation_dtor(&location);
    return result;
}
}   // namespace ns_CombatPathUtilities_CheckLocationNearPath_CombatBehaviorChargingMovement

// @f4 0x14086c2b0  game/ai/combat/CombatPathUtilities.h:87
namespace ns_CombatPathUtilities_CheckLocationNearPath_NiPoint3_CombatBehaviorChargingMovement {
struct Query {
    char data[0x30];
    void BSPathingLocation_ctor_2(void* src) throw();
    void BSPathingLocation_dtor() throw();
};
bool CombatPathUtilities_CheckLocationNearPath_NiPoint3(void*, Query*, float, void*) throw();
bool CombatPathUtilities_CheckLocationNearPath_NiPoint3_CombatBehaviorChargingMovement(void* arPath, void* arLocation, float afDistance, void* arClosestLocation) {
    Query location;
    location.BSPathingLocation_ctor_2(arLocation);
    bool r = CombatPathUtilities_CheckLocationNearPath_NiPoint3(arPath, &location, afDistance, arClosestLocation);
    location.BSPathingLocation_dtor();
    return r;
}
}   // namespace ns_CombatPathUtilities_CheckLocationNearPath_NiPoint3_CombatBehaviorChargingMovement

// @f4 0x14086c310  game/ai/combat/CombatPathingRequest.h:140
namespace ns_CombatPathingRequest_CheckLocationPreferred {
class RangeChild;

// src: reasoned name. An object with a child at +0x158 and a radius at +0xc0.
struct CombatPathingRequest {
    char unk000[0xc0];
    float ActorAttributes_fRadius;        // C0
    char unk0C4[0x94];
    RangeChild* spSearchArea;   // 158
    bool CheckLocationPreferred(float value);
};

bool CombatPathingSearchArea_CheckPreferredLocation(RangeChild* child, float value, float radius);  // the child's test

// src: reasoned name (one instance of a template). The child's test with the owner's radius; false without a child.
bool CombatPathingRequest::CheckLocationPreferred(float arLocation)
{
    if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, arLocation, ActorAttributes_fRadius)) {
        return true;
    }
    return false;
}
}   // namespace ns_CombatPathingRequest_CheckLocationPreferred

// @f4 0x14086c350  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatPathingSearchArea_CheckPreferredLocation {
// src: PC_PDB_2019 0x14086c350

extern "C" const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern "C" int BSTArray_ForEach_lambda_d6403082(void const*, void const*);

namespace CombatMathUtilities {
    typedef struct {
        uint16_t unk00;
        uint8_t type;
        uint8_t flags;
        NiPoint3 center;
        float radius;
    } Sphere;
}

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(NiPoint3 const& arLocation, float afRadius) const;
    char pad00[16];
    char shapes[336];
};

bool CombatPathingSearchArea::CheckPreferredLocation(NiPoint3 const& arLocation, float afRadius) const
{
    CombatMathUtilities::Sphere sphere;
    sphere.unk00 = 0;
    sphere.type = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
    sphere.flags = 0;
    sphere.center = arLocation;
    sphere.radius = afRadius;

    struct {
        CombatMathUtilities::Sphere const* sphere;
    } f = { &sphere };

    return !BSTArray_ForEach_lambda_d6403082(shapes, &f);
}
}   // namespace ns_CombatPathingSearchArea_CheckPreferredLocation

// @f4 0x14086c3c0  bspathfinding/astarsearch.h:237
namespace ns_AStarSearch_CheckSearchTimer_CombatNavmeshSearchNode {
// src: reasoned name. A timer: when it started (+0x128) and how long it runs (+0x130, zero when unset).
struct ElapsedTimer {
    char unk000[0x128];
    int64_t start;     // 128
    int64_t duration;  // 130
};

int64_t BSPrecisionTimer_GetTimer();  // the current time

// src: reasoned name. Whether a duration is set and more than it has passed since the start.
bool AStarSearch_CheckSearchTimer_CombatNavmeshSearchNode(ElapsedTimer* timer)
{
    if (timer->duration && BSPrecisionTimer_GetTimer() - timer->start > timer->duration) {
        return true;
    }
    return false;
}
}   // namespace ns_AStarSearch_CheckSearchTimer_CombatNavmeshSearchNode

// @f4 0x14086c420  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x18 bytes inline (count after the inline space).
struct SmallArrayClr18 : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(SmallArrayClr18* array, bool abFreeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x14086c460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_Clear {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatBehaviorTreeNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_Clear

// @f4 0x14086c490  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_Clear {
struct CombatStaticBlackboardMemberBase;  // CombatStaticBlackboardMemberBase

// BSTArray<CombatStaticBlackboardMemberBase*, BSTArrayHeapAllocator>
struct CombatStaticBlackboardMemberBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatStaticBlackboardMemberBasePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatStaticBlackboardMemberBase_BSTArrayHeapAllocator_Clear

// @f4 0x14086c4c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_float_uint {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_float_uint(bool enable);
};

void NiCamera::BSTArray_Clear_float_uint(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_float_uint

// @f4 0x14086c4f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(bool enable);
};

void NiCamera::BSTArray_Clear_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle

// @f4 0x14086c520  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Clear {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArrayClr30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Clear(SmallArrayClr30* array, bool abFreeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Clear

// @f4 0x14086c560  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Clear {
struct CombatNavmeshSearchNode;  // CombatNavmeshSearchNode

// BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>
struct CombatNavmeshSearchNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatNavmeshSearchNodeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Clear

// @f4 0x14086c590  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_Clear {
struct CombatProblematicTargets_Target;  // CombatProblematicTargets::Target

// BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>
struct CombatProblematicTargets_TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatProblematicTargets_TargetArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_Clear

// @f4 0x14086c5e0  bscore/bsthashmap.h:283
namespace ns_BSTHashMapBase_Clear_CombatNavmeshSearchNode {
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

void BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(BlockPool* pool, PoolRoot* root, uint32_t* scratch, bool release);
void BSTObjectArenaHeapAlloc_Deallocate(BlockPool* pool, PoolBlock* block);

void BSTHashMapBase_Clear_CombatNavmeshSearchNode(Outer* object, bool release)
{
    BlockPool* pool = &object->pool;
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(pool, &pool->root, &scratch, release);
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
}   // namespace ns_BSTHashMapBase_Clear_CombatNavmeshSearchNode

// @f4 0x14086c640  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CombatNavmeshSearchNode {
struct Item {
    uint8_t data[0x68];
};

struct Page {
    Item items[512];
    Page* next;
};


struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* tailEnd;
    uint32_t count;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(ChunkQueue* q, Page* page);

// Drains remaining items and releases or recycles queued pages.
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        ++tailEnd;
        if (tailEnd >= head->items + 512) {
            Page* nxt = head->next;
            if (head == tail) {
                headPtr = NULL;
                tailEnd = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                tailEnd = (Item*)nxt;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(this, head);
            } else {
                head->next = freeList;
                freeList = head;
            }
            head = nxt;
        }
        --count;
    }
    while (head) {
        Page* nxt = head->next;
        if (head == tail) {
            headPtr = NULL;
            tailEnd = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            tailEnd = (Item*)nxt;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nxt;
    }
    tail = NULL;
    headPtr = NULL;
    tailEnd = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList) {
            Page* nxt = freeList->next;
            BSTObjectArenaHeapAlloc_Deallocate(this, freeList);
            freeList = nxt;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_CombatNavmeshSearchNode

// @f4 0x14086c770  game/ai/combat/CombatSharedPath.inl:40
namespace ns_AcquirePartnerLock_Clear {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    __forceinline void IncRefHandle() {
        _InterlockedIncrement(&refCount);
    }
    __forceinline void DecRefHandle() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

struct TESObjectREFR {
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef;
};

struct RefPointer {
    __forceinline void Reset() {
        TESObjectREFR* old = object;
        if (old) {
            object = 0;
            old->handleRef.DecRefHandle();
        }
    }
    __forceinline RefPointer& operator=(TESObjectREFR* other) {
        TESObjectREFR* old = object;
        if (old != other) {
            if (other) {
                other->handleRef.IncRefHandle();
            }
            object = other;
            if (old) {
                old->handleRef.DecRefHandle();
            }
        }
        return *this;
    }

    TESObjectREFR* object;
};

struct AcquirePartnerLock {
    void AcquirePartnerLock_Clear();

    uint8_t unk00[0x10];
    RefPointer spActor;
    TESObjectREFR* spActor_pObject;
    RefPointer pending;
    TESObjectREFR* spPartner_pObject;
};

// Clears the pending target and makes next current.
void AcquirePartnerLock::AcquirePartnerLock_Clear() {
    spPartner_pObject = 0;
    pending.Reset();
    spActor_pObject = spPartner_pObject;
    spActor = spPartner_pObject;
}
}   // namespace ns_AcquirePartnerLock_Clear

// @f4 0x14086c820  game/ai/combat/CombatSharedPath.inl:435
namespace ns_CombatSharedPathT_CombatCoveredPath_ClearCurrentPartner {
struct Object;
struct CombatPath;
struct NiRefObject;
struct Object4;
struct CombatMovementRequest;

struct Object
{
    uint8_t pad0[0x80];
    CombatPath* m80; // +0x80
    NiRefObject* m88; // +0x88
    Object4* m90; // +0x90
    CombatMovementRequest* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x8];
    int mb0; // +0xb0
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatMovementRequest
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);

void CombatSharedPathT_CombatCoveredPath_ClearCurrentPartner(Object* apArg1)
{
    if (apArg1->m80 != 0)
    {
        CombatPath* value = apArg1->m80;
        apArg1->m80 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->m88 != 0)
    {
        NiRefObject* value2 = apArg1->m88;
        apArg1->m88 = 0;
        if (_InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apArg1->m90 != 0)
    {
        Object4* value3 = apArg1->m90;
        apArg1->m90 = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->m98 != 0)
    {
        CombatMovementRequest* value4 = apArg1->m98;
        apArg1->m98 = 0;
        if (_InterlockedDecrement((long*)&value4->m_uiRefCount) == 0)
        {
            value4->DeleteThis();
        }
    }
    if (apArg1->mb0 == 1)
    {
        if (apArg1->ma0 == 0)
        {
            return;
        }
        apArg1->mb0 = 0;
        return;
    }
    BSTArrayBase_MoveItems(&apArg1->mb0, apArg1->ma0, 0, 1, apArg1->mb0 - 1, 4);
    --apArg1->mb0;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_ClearCurrentPartner

// @f4 0x14086c920  game/ai/combat/CombatSharedPath.inl:435
namespace ns_CombatSharedPathT_CombatPath_ClearCurrentPartner {
struct Object;
struct CombatPath;
struct NiRefObject;
struct Object4;
struct CombatMovementRequest;

struct Object
{
    uint8_t pad0[0x48];
    CombatPath* m48; // +0x48
    NiRefObject* m50; // +0x50
    Object4* m58; // +0x58
    CombatMovementRequest* m60; // +0x60
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatMovementRequest
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);

void CombatSharedPathT_CombatPath_ClearCurrentPartner(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        CombatPath* value = apArg1->m48;
        apArg1->m48 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->m50 != 0)
    {
        NiRefObject* value2 = apArg1->m50;
        apArg1->m50 = 0;
        if (_InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object4* value3 = apArg1->m58;
        apArg1->m58 = 0;
        if (_InterlockedDecrement((long*)&value3->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->m60 != 0)
    {
        CombatMovementRequest* value4 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value4->m_uiRefCount) == 0)
        {
            value4->DeleteThis();
        }
    }
    if (apArg1->m78 == 1)
    {
        if (apArg1->m68 == 0)
        {
            return;
        }
        apArg1->m78 = 0;
        return;
    }
    BSTArrayBase_MoveItems(&apArg1->m78, apArg1->m68, 0, 1, apArg1->m78 - 1, 4);
    --apArg1->m78;
}
}   // namespace ns_CombatSharedPathT_CombatPath_ClearCurrentPartner

// @f4 0x14086ca10  bscore/BSTObjectArena.h:346
// src: reasoned name. A stack of 0x68-byte entries kept in 0xd000-byte blocks: the block, the top and the count.
struct BlockEntryStack {
    char* block;      // 00
    char unk08[0x20];
    char* top;        // 28
    uint32_t count;   // 30
};

void BSTObjectArena_RemoveHeadPage_CombatNavmeshSearchNode(BlockEntryStack* stack);  // moves to the next block

// src: reasoned name (one instance of a template). Steps the top past one entry, moving to the next block at the end
// of this one, and counts one entry less.
void BSTObjectArena_ClearFront_CombatNavmeshSearchNode(BlockEntryStack* stack)
{
    stack->top += 0x68;
    if (stack->top >= stack->block + 0xd000) {
        BSTObjectArena_RemoveHeadPage_CombatNavmeshSearchNode(stack);
    }
    --stack->count;
}

// @f4 0x14086ca60  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_CombatNavmeshSearchNode {
struct TraversalNode
{
    uint8_t nodeData[0x540];
    TraversalNode* next;
};

struct TraversalState
{
    uint32_t status;
    TraversalNode* root;
    TraversalNode* allocatedNodes;
};

struct ClearVisitor {};

void BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(TraversalState* state, TraversalNode** root, ClearVisitor* visitor, bool releaseNodes);
void BSTObjectArenaHeapAlloc_Deallocate(TraversalState* state, TraversalNode* node);

void BSTBTreePolicy_ClearImpl_CombatNavmeshSearchNode(TraversalState* state, bool releaseNodes)
{
    ClearVisitor visitor;
    BSTBTreePolicy_ClearNode_CombatNavmeshSearchNode(state, &state->root, &visitor, releaseNodes);
    if (releaseNodes)
    {
        TraversalNode* pending = state->allocatedNodes;
        while (pending)
        {
            TraversalNode* node = pending;
            pending = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(state, node);
        }
    }
    state->status = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_CombatNavmeshSearchNode

// @f4 0x14086cae0  bspathfinding/astarsearch.h:208
namespace ns_AStarSearch_ClearSearchNodes {
// src: PC_PDB_2019 (class keys and template arguments); only what this function needs
class CombatNavmeshSearchNode;
struct BSFastNavmeshEdgeHandle;
// The heap behind an object arena: hands back blocks.
struct BSTObjectArenaHeapAlloc
{
    void Deallocate(void* apBlock) const;
};


// The open list of an A* search.  src: PC_PDB_2019 (name, 0xa8 bytes)
template <class T, class E>
class AStarQueue {
public:
    void Clear() { memset(apBuckets, 0, sizeof(apBuckets)); }

    void* pUnknown00;                     // 0x00
    AStarNode<T, E>* apBuckets[20];       // 0x08
};

// The policy of a B-tree with K keys per node.  src: PC_PDB_2019 (name and template arguments)
template <class K, class V, class E, class A, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public A {
public:
    struct Node {
        E aEntries[84];                   // 0x000
        Node* apChildren[85];             // 0x540 (children[0] links free nodes)
        unsigned int uiNumKeys;           // 0x7e8
    };
    struct NoOpFunctor {
        void operator()(E&) const {}
    };

    // Empties the tree; its nodes stay on the free list for the next search.
    __forceinline void Clear()
    {
        NoOpFunctor kFunctor;
        ClearNode(&pRoot, kFunctor, false);
        uiCount = 0;
        pRoot = 0;
    }

private:
    // Empties the subtree under *appNode: frees its nodes (abDeallocate) or keeps them on the free list, and nulls
    // the link.
    template <class F>
    void ClearNode(Node** appNode, F& arFunctor, bool abDeallocate)
    {
        Node* pNode = *appNode;
        if (pNode)
        {
            unsigned int uiKeys = pNode->uiNumKeys;
            if (uiKeys)
            {
                Node** ppChild = pNode->apChildren;
                E* pEntry = pNode->aEntries;
                unsigned int uiLeft = uiKeys;
                do
                {
                    ClearNode(ppChild, arFunctor, abDeallocate);
                    arFunctor(*pEntry);
                    ++ppChild;
                    ++pEntry;
                } while (--uiLeft);
                ClearNode(ppChild, arFunctor, abDeallocate);
            }
            if (abDeallocate)
            {
                this->Deallocate(pNode);
                uiFreeEntries -= 84;
            }
            else
            {
                pNode->apChildren[0] = pFreeNodes;
                pNode->uiNumKeys = 0;
                pFreeNodes = pNode;
            }
            *appNode = 0;
        }
    }

    unsigned int uiCount;                 // 0x00
    unsigned int uiFreeEntries;           // 0x04 (name reasoned: drops by a node's entry count when a node is freed)
    Node* pRoot;                          // 0x08
    Node* pFreeNodes;                     // 0x10
};

// The arena the tree's nodes come from (0x08 bytes here; reasoned).
class BSTBTreeArena {
public:
    void* pArena;                         // 0x00
};

template <class K, class V, class E, class A, unsigned int SIZE, unsigned int FLAGS>
class BSTBTree : public BSTBTreeArena, public BSTBTreePolicy<K, V, E, A, SIZE, FLAGS> {
};


// src: PC_PDB_2019 (layout)
template <class T, class E, unsigned int N>
class AStarSearch : public AStarSearchBase {
public:
    struct MapEntry {
        unsigned __int64 uiKey;
        AStarNode<T, E>* pNode;
    };

    virtual ~AStarSearch();
    void ClearSearchNodes();

    char acNodeHeap[0x48 - 0x10];                                                                    // 0x10 NodeHeap
    BSTBTree<unsigned __int64, AStarNode<T, E>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;   // 0x48
    AStarQueue<T, E> SearchQueue;                                                                    // 0x68
};

// Forgets every node of the last search.  src: PC_PDB_2019 0x14086cae0
template <class T, class E, unsigned int N>
void AStarSearch<T, E, N>::ClearSearchNodes()
{
    SearchQueue.Clear();
    AStarNodeMap.Clear();
}

template void AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::ClearSearchNodes();
}   // namespace ns_AStarSearch_ClearSearchNodes

// @f4 0x14086cbb0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_2(void* mem);
}

struct CombatPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    virtual void GetType();
    virtual void Attach(CombatPathingRequest* other);
    long uiRefCount;
};

struct Ptr {
    CombatPathingRequest* ptr;
    CombatPathingRequest* Assign(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = ptr;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            ptr = rhs;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return ptr;
    }
};

// Allocates a child object of size 0x1f8, attaches it, and updates the pointer.
// src: reasoned name
CombatPathingRequest* AttachNewChild(Ptr* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
    CombatPathingRequest* obj = mem ? (CombatPathingRequest*)CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_2(mem) : 0;
    self->ptr->Attach(obj);
    return self->Assign(obj);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge

// @f4 0x14086cc70  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Stand-in for CombatPathingRequest (src: RTTI); its constructor is CombatPathingRequest_ctor.
class CombatPathingRequest
{
public:
    CombatPathingRequest() throw();
    virtual ~CombatPathingRequest();
    virtual void GetType();
    virtual void CopyTo(CombatPathingRequest* other);

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;              // 0x08
    char pad010[0x168 - 0x10];
};

// src: RTTI (class names)
class CombatNavmeshSearch;
class CombatPathingGoalPolicyWithdraw
{
public:
    CombatPathingGoalPolicyWithdraw() : a(0) {}

    CombatNavmeshSearch* a;                        // 0x168
    char pad170[0x190 - 0x170];
};

class CombatPathingRequest;
class CombatPathingSearchPolicyWithdraw
{
public:
    CombatPathingSearchPolicyWithdraw() : a(0), b(0), flags(0x10000), flag(0), c(0) {}

    CombatNavmeshSearch* a;                        // 0x190
    CombatPathingRequest* b;                        // 0x198
    uint32_t flags;                 // 0x1a0
    uint8_t flag;                   // 0x1a4
    uint32_t c;                     // 0x1a8
};

// src: RTTI (vtable ??_7?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@6B@)
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric() {}
    virtual ~CombatPathingRequestGeneric();

    static void* operator new(size_t size) { return Allocate(size); }

    GoalPolicy goalPolicy;          // 0x168
    SearchPolicy searchPolicy;      // 0x190
};

template <class T>
class SmartPointer
{
public:
    SmartPointer& operator=(T* const& object)
    {
        T* old = pointer;
        if (object != old)
        {
            if (object)
                object->IncRef();
            pointer = object;
            if (old)
                old->DecRef();
        }
        return *this;
    }

    T* pointer;
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw> WithdrawRequest;

// src: PC_PDB_2019 0x14086cc70
template <class Request>
class CombatPathRequest
{
public:
    Request* CloneRequest();

    SmartPointer<CombatPathingRequest> spRequest;
};

template <class Request>
Request* CombatPathRequest<Request>::CloneRequest()
{
    Request* clone = new Request();
    spRequest.pointer->CopyTo(clone);
    spRequest = clone;
    return (Request*)spRequest.pointer;
}

template WithdrawRequest* CombatPathRequest<WithdrawRequest>::CloneRequest();
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw

// @f4 0x14086cd80  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086cd90  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086cda0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086cdb0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086cdc0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086cdd0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086cde0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyCharge(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086cdf0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyWithdraw(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086ce00  bspathfinding/BSPathingSolution.h:175
namespace ns_BSPathingSolution_ComputeApproxLocationForDistance_CombatBehaviorChargingMovement {
class BSPathingSolution;
// src: reasoned name. An empty tag; its address is handed on.
struct EmptyTag {
};

void BSPathingSolution_ComputeApproxLocationForDistance(void* target, float from, float to, EmptyTag* tag, void* extra);  // the general form

// src: reasoned name (one instance of a template; with an empty tag). Runs the general form from
// zero to the value.
void BSPathingSolution_ComputeApproxLocationForDistance_CombatBehaviorChargingMovement(void* target, float afDistanceTraveled, void* arRetPoint)
{
    EmptyTag fignore;
    BSPathingSolution_ComputeApproxLocationForDistance(target, 0.0f, afDistanceTraveled, &fignore, arRetPoint);
}
}   // namespace ns_BSPathingSolution_ComputeApproxLocationForDistance_CombatBehaviorChargingMovement

// @f4 0x14086ce20  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatProblematicTargets {
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template<class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern float fCombatChargingProblematicTargetIgnoreSeconds_uValue_str;

class CombatProblematicTargets {
public:
    class Target {
        ObjectRefHandle target;
        float time;
    public:
        Target(ObjectRefHandle handle = BSUntypedPointerHandle_21_5_hNull) : target(handle), time(fCombatChargingProblematicTargetIgnoreSeconds_uValue_str) {}
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14086ce20
void BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    CombatProblematicTargets::Target* next = static_cast<CombatProblematicTargets::Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatProblematicTargets::Target;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatProblematicTargets

// @f4 0x14086cf10  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmallArray {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void BSTScatterTableKernel_ConstructEntry_BSTSmallArray(PlacedRecord* apEntry, void* apNext, const uint32_t* aKey, void* const* aValue)
{
    if (apEntry) {
        apEntry->value = *aKey;
        apEntry->pointer = *aValue;
        apEntry->owner = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmallArray

// @f4 0x14086cf30  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_CombatObjectBase {
// src: reasoned name. A small record built in place from a value, a pointer and an owner.
struct PlacedRecord {
    uint32_t value;  // 00
    uint32_t pad04;  // 04
    void* pointer;   // 08
    void* owner;     // 10
};

// src: reasoned name (one instance of a construct-in-place helper). Fills the record at place, if any.
void BSTScatterTableKernel_ConstructEntry_CombatObjectBase(PlacedRecord* apEntry, void* apNext, const uint32_t* aKey, void* const* aValue)
{
    if (apEntry) {
        apEntry->value = *aKey;
        apEntry->pointer = *aValue;
        apEntry->owner = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_CombatObjectBase

// @f4 0x14086cf50  bscore/BSTScatterTable.h:209
// name: placement copy

// src: reasoned name (null-checked copy of a small value struct into a destination)
void ConstructIdFlagsRecord(void* dest, void* value, const uint32_t* id, const uint8_t* flags)
{
    if (dest) {
        *static_cast<uint32_t*>(dest) = *id;
        static_cast<uint8_t*>(dest)[4] = flags[0];
        static_cast<uint8_t*>(dest)[5] = flags[1];
        *reinterpret_cast<void**>(static_cast<uint8_t*>(dest) + 8) = value;
    }
}

// @f4 0x14086cf70  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyCharge {
struct Object;
struct Arg1;

struct CombatPathingGoalPolicyCharge
{
	char data[0x38];
};

struct CombatPathingSearchPolicyCharge
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicyCharge k168;
	CombatPathingSearchPolicyCharge k1a0;
};

struct Member168_Arg1
{
	char data[0x38];
};

struct Member1a0_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x168];
	Member168_Arg1 k168;
	Member1a0_Arg1 k1a0;
};

void CombatPathingRequest_CopyTo();
void CombatPathingGoalPolicyCharge_operator_assign(void*, void*);
void CombatPathingSearchPolicyCharge_operator_assign(void*, void*);

void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyCharge(Object* apThis, Arg1* apRequest)
{
	CombatPathingRequest_CopyTo();
	CombatPathingGoalPolicyCharge_operator_assign(&apRequest->k168, &apThis->k168);
	CombatPathingSearchPolicyCharge_operator_assign(&apRequest->k1a0, &apThis->k1a0);
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyCharge

// @f4 0x14086cfc0  game/ai/combat/combatpathingrequestgeneric.inl:14
namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyWithdraw {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned int u1a8;
};

struct Arg1
{
	char pad00[0x168];
	unsigned __int64 u168;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned int u17c;
	unsigned int u180;
	unsigned int u184;
	unsigned int u188;
	char pad18c[0x4];
	unsigned __int64 u190;
	unsigned __int64 u198;
	unsigned __int64 u1a0;
	unsigned int u1a8;
};

void CombatPathingRequest_CopyTo();

void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyWithdraw(Object* apThis, Arg1* apRequest)
{
	CombatPathingRequest_CopyTo();
	apRequest->u168 = apThis->u168;
	apRequest->u170 = apThis->u170;
	apRequest->u174 = apThis->u174;
	apRequest->u178 = apThis->u178;
	apRequest->u17c = apThis->u17c;
	apRequest->u180 = apThis->u180;
	apRequest->u184 = apThis->u184;
	apRequest->u188 = apThis->u188;
	apRequest->u190 = apThis->u190;
	apRequest->u198 = apThis->u198;
	apRequest->u1a0 = apThis->u1a0;
	unsigned int u1a82 = apThis->u1a8;
	apRequest->u1a8 = u1a82;
}
}   // namespace ns_CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyWithdraw

// @f4 0x14086d080  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void CombatPathT_ctor_CombatBehaviorChargingMovement_2(void* object);

void BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* object = MemoryManager_Instance_cbuffer.Allocate(0x1a8, 0, false);
    if (object != NULL)
        CombatPathT_ctor_CombatBehaviorChargingMovement_2(object);
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement

// @f4 0x14086d0d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* CombatPathT_ctor_CombatBehaviorChargingMovement_4(void* memory);

void* BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x140, 0, false);
    if (memory != NULL)
        return CombatPathT_ctor_CombatBehaviorChargingMovement_4(memory);
    return NULL;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2

// @f4 0x14086d120  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern "C" {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
}

void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void CombatPathT_ctor_CombatBehaviorChargingMovement_6(void* object);

void BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* object = MemoryManager_Instance_cbuffer.Allocate(0x170, 0, false);
    if (object != NULL)
        CombatPathT_ctor_CombatBehaviorChargingMovement_6(object);
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086d170  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatPathT_ctor_CombatBehaviorChargingMovement_8(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 264, 0, 0);
    if (result != 0) {
        CombatPathT_ctor_CombatBehaviorChargingMovement_8(result);
    }
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement

// @f4 0x14086d1c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void* CombatPathT_ctor_CombatBehaviorChargingMovement_10(void* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x150, 0, false);
    if (memory != NULL)
        return CombatPathT_ctor_CombatBehaviorChargingMovement_10(memory);
    return NULL;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086d210  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* CombatPathT_ctor_CombatBehaviorChargingMovement_12(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0xe8 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0xe8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorChargingMovement_12(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086d260  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* CombatPathT_ctor_CombatBehaviorChargingMovement_14(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0x118 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorChargingMovement_14(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086d2b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* CombatPathT_ctor_CombatBehaviorChargingMovement_16(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0xb0 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorChargingMovement_16(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086d300  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_2(void* object);  // constructs the object in place and returns it

// src: reasoned name (one instance of a heap factory template). Allocates 0x1f8 bytes from the engine heap and
// constructs the object there; null when the heap is out of memory.
void* BSTDerivedCreator_Create_CombatPathingRequestGeneric()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x1f8, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086d350  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void CombatPathingRequest_ctor(void* request);
extern const void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyWithdraw[];


class CombatPathingRequest
{
public:
    const void* const* vtable;  // 000
    uint8_t baseData[0x160];    // 008
};

template <class Goal, class Search>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric* Init()
    {
        CombatPathingRequest_ctor(this);
        vtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyWithdraw;
        unk168 = 0;
        unk190 = 0;
        unk198 = 0;
        unk1A4 = 0;
        unk1A8 = 0;
        unk1A0.Init();
        return this;
    }

    void* unk168;           // 168
    uint8_t unk170[0x20];   // 170
    void* unk190;           // 190
    void* unk198;           // 198
    struct Counts
    {
        uint16_t first;
        uint16_t second;
        void Init()
        {
            first = 0;
            second = 1;
        }
    };
    Counts unk1A0;          // 1A0
    bool unk1A4;            // 1A4
    uint32_t unk1A8;        // 1A8
};

template <class T, class Base>
struct BSTDerivedCreator
{
    virtual ~BSTDerivedCreator();
    virtual T* Create();
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw> WithdrawRequest;

// Allocates a withdraw pathing request from the default heap and constructs it in place.
// src: RTTI (BSTDerivedCreator vtable, slot 1)
template <>
WithdrawRequest* BSTDerivedCreator<WithdrawRequest, BSPathingRequest>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(WithdrawRequest), 0, false);
    return memory ? static_cast<WithdrawRequest*>(memory)->Init() : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086d3e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Create {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;


extern long NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    virtual ~CombatObjectBase() throw();
};

// src: RTTI (vtable ??_7CombatChargingSearchData@@6B@)
class CombatChargingSearchData : public CombatObjectBase
{
public:
    CombatChargingSearchData() {}
    virtual ~CombatChargingSearchData() throw();

    char pad[0x50];
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatChargingSearchData, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x60, 0, false);
    return memory ? new (memory) CombatChargingSearchData() : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Create

// @f4 0x14086d460  bspathfinding/astarsearch.h:666
namespace ns_DefaultConstructNodeHelper_Create_CombatNavmeshSearchNode {
struct AStarNode
{
    void* m0;
    uint8_t pad8[0x20];
    void* m28;
    uint8_t pad30[0x18];
    void* m48;
    void* m50;
    void* m58;
    void* m60;
};

extern "C" AStarNode* BSTObjectArena_Reserve_CombatNavmeshSearchNode(void*);

struct DefaultConstructNodeHelper
{
    void* rHeap;
    AStarNode* Create() const;
};

AStarNode* DefaultConstructNodeHelper::Create() const
{
    AStarNode* pNode = BSTObjectArena_Reserve_CombatNavmeshSearchNode(rHeap);
    AStarNode* pResult = 0;
    if (pNode != 0)
    {
        pNode->m0 = pResult;
        pNode->m28 = pResult;
        pNode->m48 = pResult;
        pNode->m50 = pResult;
        pNode->m58 = pResult;
        pNode->m60 = pResult;
        pResult = pNode;
    }
    return pResult;
}
}   // namespace ns_DefaultConstructNodeHelper_Create_CombatNavmeshSearchNode

// @f4 0x14086d4a0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyCharge {
class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyCharge(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyCharge(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyCharge(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyCharge

// @f4 0x14086d4b0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyWithdraw {
class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyWithdraw(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyWithdraw(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyWithdraw(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyWithdraw

// @f4 0x14086d4c0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyWithdraw;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x220, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyWithdraw;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyWithdraw

// @f4 0x14086d5d0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCharge;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge
{
    void* vtbl;
    CombatPathingRequest* owner;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(void* memory, PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge(PathBuilder_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge* self)
{
    switch ((self->owner->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x260, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x268, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(search, self, &self->owner);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyCharge;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyCharge

// @f4 0x14086e570  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct CombatPathingRequest {
    virtual void* ScalarDtor(uint32_t flags) = 0;
    int32_t uiRefCount;
};

extern "C" CombatPathingRequest* __fastcall CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement(void* mem, void* a, void* b);

struct Ptr {
    CombatPathingRequest* p;
    void operator=(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = p;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->uiRefCount);
            }
            p = rhs;
            if (old && _InterlockedDecrement((long*)&old->uiRefCount) == 0) {
                old->ScalarDtor(1);
            }
        }
    }
};

struct Obj {
    Ptr ptr;
    uint8_t pad8[0x38];
    uint8_t end40[8];

    // src: reasoned name
    CombatPathingRequest* __fastcall InitPtr();
};

CombatPathingRequest* __fastcall Obj::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
    CombatPathingRequest* res = mem ? CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement(mem, pad8, end40) : 0;
    ptr = res;
    return ptr.p;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge

// @f4 0x14086e600  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct CombatPathingRequest
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Holder
{
    CombatPathingRequest* object;      // 0x00
    char pad08[0x28];
    char pad30[8];
};

CombatPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_3(void* memory, void* a, void* b) throw();

CombatPathingRequest* CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(Holder* self)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x1b0, 0, false);
    CombatPathingRequest* created = memory ? CombatPathingRequestGeneric_ctor_CombatBehaviorChargingMovement_3(memory, &self->pad08, &self->pad30) : 0;
    CombatPathingRequest* old = self->object;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement(&created->refCount);
        self->object = created;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }
    return self->object;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw

// @f4 0x14086e690  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(&apArg1->m110);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086e6a0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086e6b0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(&apArg1->md8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086e6c0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086e6d0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(&apArg1->mb8);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086e6e0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086e6f0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyCharge(&apArg1->m80);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086e700  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyWithdraw(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086e710  game/ai/combat/CombatPathBuilder.inl:190
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearch_CreateSearchNode_BSFastNavmeshTriLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS


class CombatPathingSearchArea // src: PC_PDB_2019
{
public:
    // src: PC_PDB_2019 0x14086c350
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest // src: PC_PDB_2019, partial layout
{
    // The fields preceding the location radius are unresolved.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    float fPreferredLocationRadius; // src: reasoned from CheckPreferredLocation
private:
    // The fields between the radius and the search area are unresolved.
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64;
public:
    const CombatPathingSearchArea* pSearchArea; // src: reasoned from CheckPreferredLocation
};

template<>
class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> // src: PC_PDB_2019
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }

    CombatPathingRequest* pPtr; // src: shared smart pointer layout
};

struct BSFastNavmeshTriHandle // src: PC_PDB_2019, base of BSFastNavmeshTriLocation
{
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle)
        : pNavMesh(arHandle.pNavMesh), usTriangle(arHandle.usTriangle)
    {
    }

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
};

struct BSFastNavmeshTriLocation // src: PC_PDB_2019
    : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // 0x10
};

template<class T>
class CombatFlagsT // src: PC_PDB_2019
{
public:
    CombatFlagsT() : Flags(0) {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

    T Flags;    // 0x00
};

class CombatNavmeshSearchNode // src: PC_PDB_2019, field names and layout
    : public BSFastNavmeshTriLocation
{
public:
    enum Flag
    {
        kPreferredLocation = 4 // src: reasoned from CheckPreferredLocation
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, float afDistance, unsigned short ausUserData,
                            unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex),
          Flags(aFlags)
    {
    }

    float fDistance;            // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    CombatFlagsT<char> Flags;   // 0x27
};

class CombatNavmeshSearch // src: PC_PDB_2019, partial layout
{
    // Storage of the AStarSearch base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;

public:
    CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                             unsigned short ausUserData, unsigned char aucGoalIndex,
                                             CombatFlagsT<char> aFlags);

    bool IsPreferredLocation(const BSFastNavmeshTriLocation& arLocation) const
    {
        const CombatPathingSearchArea* area = spRequest->pSearchArea;
        return area && area->CheckPreferredLocation(arLocation.Location, spRequest->fPreferredLocationRadius);
    }
};

// src: PC_PDB_2019 0x14086e710
CombatNavmeshSearchNode CombatNavmeshSearch::CreateSearchNode(const BSFastNavmeshTriLocation& arSearchNode, float afDistance,
                                                              unsigned short ausUserData, unsigned char aucGoalIndex,
                                                              CombatFlagsT<char> aFlags)
{
    char flags = aFlags.Flags;
    flags = static_cast<char>(flags | (IsPreferredLocation(arSearchNode) ? CombatNavmeshSearchNode::kPreferredLocation : 0));
    return CombatNavmeshSearchNode(arSearchNode, afDistance, ausUserData, aucGoalIndex, flags);
}
}   // namespace ns_CombatNavmeshSearch_CreateSearchNode_BSFastNavmeshTriLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14086e7c0  game/ai/combat/CombatPathBuilder.h:314
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearch_CreateSearchNode_BSPathingLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS


BSNavmesh* BSPathingLocation_GetNavMesh(const BSPathingLocation* location);

extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

namespace CombatMathUtilities
{
    class Sphere // src: PC_PDB_2019 name; layout reasoned from 0x14086c350
    {
    public:
        Sphere(const NiPoint3& arCenter, float afRadius)
            : usType(0), ucGroup(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), ucFlags(0), Center(arCenter), fRadius(afRadius)
        {
        }

        unsigned short usType;  // 0x00
        unsigned char ucGroup;  // 0x02
        unsigned char ucFlags;  // 0x03
        NiPoint3 Center;        // 0x04
        float fRadius;          // 0x10
    };

    struct ShapeOverlapFunctor // src: reasoned from 0x14086c350
    {
        ShapeOverlapFunctor(const Sphere& arShape) : pShape(&arShape) {}

        const Sphere* pShape;   // 0x00
    };
}

int BSTArray_ForEach_lambda_d6403082(const void* apShapes, CombatMathUtilities::ShapeOverlapFunctor* apFunctor);

class CombatPathingSearchArea // src: PC_PDB_2019
{
public:
    // src: PC_PDB_2019 0x14086c350
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint64_t : 64; uint64_t : 64;
    char PreferredShapes[8];    // 0x10, storage of the preferred shape collection
};

// src: PC_PDB_2019 0x14086c350. Body reasoned from that function; it is defined here, not only declared, because the
// caller below is compiled differently when it can see that the location passed in is only read.
bool CombatPathingSearchArea::CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const
{
    CombatMathUtilities::Sphere sphere(arLocation, afRadius);
    CombatMathUtilities::ShapeOverlapFunctor functor(sphere);
    return BSTArray_ForEach_lambda_d6403082(PreferredShapes, &functor) == 0;
}

class CombatPathingRequest // src: PC_PDB_2019, partial layout
{
    // The fields preceding the location radius are unresolved.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    float fPreferredLocationRadius; // src: reasoned from CheckPreferredLocation
private:
    // The fields between the radius and the search area are unresolved.
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64;
public:
    const CombatPathingSearchArea* pSearchArea; // src: reasoned from CheckPreferredLocation
};

template<>
class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> // src: PC_PDB_2019
{
public:
    CombatPathingRequest* operator->() const { return pPtr; }

    CombatPathingRequest* pPtr; // src: shared smart pointer layout
};

struct BSFastNavmeshTriLocation // src: PC_PDB_2019, base of CombatNavmeshSearchNode
{
    BSFastNavmeshTriLocation(BSNavmesh* apNavMesh, unsigned short ausTriangle, const NiPoint3& arLocation)
        : pNavMesh(apNavMesh), usTriangle(ausTriangle), Location(arLocation)
    {
    }

    BSNavmesh* pNavMesh;        // 0x00
    unsigned short usTriangle;  // 0x08
    __declspec(align(16)) NiPoint3 Location;   // 0x10 (a 16-byte aligned point in the engine)
};

class CombatNavmeshSearchNode // src: PC_PDB_2019, field names and layout
    : public BSFastNavmeshTriLocation
{
public:
    enum Flag
    {
        kPreferredLocation = 4 // src: reasoned from CheckPreferredLocation
    };

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          Flags(abPreferred ? kPreferredLocation : 0)
    {
    }

    float fDistance;            // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    char Flags;                 // 0x27
};

class CombatNavmeshSearch // src: PC_PDB_2019, partial layout
{
    // Storage of the AStarSearch base.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;

public:
    CombatNavmeshSearchNode CreateSearchNode(const BSPathingLocation& arLocation);

    bool IsPreferredLocation(const BSFastNavmeshTriLocation& arLocation) const
    {
        const CombatPathingSearchArea* area = spRequest->pSearchArea;
        return area && area->CheckPreferredLocation(arLocation.Location, spRequest->fPreferredLocationRadius);
    }
};

// src: PC_PDB_2019 0x14086e7c0
CombatNavmeshSearchNode CombatNavmeshSearch::CreateSearchNode(const BSPathingLocation& arLocation)
{
    BSFastNavmeshTriLocation triLocation(BSPathingLocation_GetNavMesh(&arLocation), arLocation.usTriangle, arLocation.Location);
    return CombatNavmeshSearchNode(triLocation, IsPreferredLocation(triLocation));
}
}   // namespace ns_CombatNavmeshSearch_CreateSearchNode_BSPathingLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14086e8c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatDelegateBase {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatDelegateBase(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatDelegateBase

// @f4 0x14086e900  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTTuple_uchar {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTTuple_uchar(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTTuple_uchar

// @f4 0x14086e960  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_CombatNavmeshSearchNode {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_CombatNavmeshSearchNode(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apNode + 0x7e8)) = 0;
        *((void**)((uintptr_t)apNode + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_CombatNavmeshSearchNode

// @f4 0x14086e9d0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement

// @f4 0x14086e9f0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2 {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorChargingMovement_2

// @f4 0x14086ea10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement

// @f4 0x14086ea30  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2 {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorChargingMovement_2

// @f4 0x14086ea50  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086ea70  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086ea90  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086eab0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw
