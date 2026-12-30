// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/AStarSearchBase.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x140785810  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:32
namespace ns_NavMeshSearchFitSphere_ctor {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator { BSTArrayHeapAllocator_ctor_() throw(); };
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };

class BSPathingAvoidNodeArray;

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
struct NavmeshPtrArray : BSTArrayHeapAllocator_ctor_, BSTArrayBase_ctor_
{
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    char pad08[0x168 - 8];
};

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3>
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();

    NiPoint3 SearchCenter;                      // 0x168
    float fSearchRadius;                        // 0x174
    float fSphereRadius;                        // 0x178
    NavmeshPtrArray keepMeshesAround;           // 0x180
    BSPathingAvoidNodeArray* pAvoidNodeArray;   // 0x198
    bool bAllowWaterTriangles;                  // 0x1a0
    unsigned char ucActorTraversalFlags;        // 0x1a1
};

// src: PC_PDB_2019 0x140785810
NavMeshSearchFitSphere::NavMeshSearchFitSphere()
    : SearchCenter(NiPoint3_ZERO), fSearchRadius(0.0f), fSphereRadius(0.0f), pAvoidNodeArray(0), bAllowWaterTriangles(true), ucActorTraversalFlags(3)
{
}
}   // namespace ns_NavMeshSearchFitSphere_ctor

// @f4 0x1407858b0  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:37
namespace ns_NavMeshSearchFitSphere_dtor {
struct Member180
{
	char data[0x8];
};

struct NavMeshSearchFitSphere
{
	void** pVtable;
	char pad08[0x178];
	Member180 keepMeshesAround;
};
extern void* NavMeshSearchFitSphere_vftable[];
void BSTArray_dtor_BSTSmartPointer_BSNavmesh(void* apThis);
void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(NavMeshSearchFitSphere* apThis);

void NavMeshSearchFitSphere_dtor(NavMeshSearchFitSphere* apThis)
{
	apThis->pVtable = NavMeshSearchFitSphere_vftable;
	BSTArray_dtor_BSTSmartPointer_BSNavmesh(&apThis->keepMeshesAround);
	AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(apThis);
}
}   // namespace ns_NavMeshSearchFitSphere_dtor

// @f4 0x1407861e0  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:47
namespace ns_MakeUniqueID {
// Reasoned: a 32-bit key: virtual 0x08 in the high half, the given 16 bits in the low half.
class BSNavmesh
{
public:
    virtual void     Unk00();
    virtual uint32_t GetHigh(); // 0x08

    uint32_t MakeUniqueID(uint16_t low);
};

uint32_t BSNavmesh::MakeUniqueID(uint16_t ausTriangle)
{
    return (GetHigh() << 16) | ausTriangle;
}
}   // namespace ns_MakeUniqueID

// @f4 0x140786200  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere {
// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : id(other.id), kind(other.kind) {}

    uint64_t id;
    uint16_t kind;
};

// What a new entry is made from.
struct BSFastNavmeshTriLocation {
    EntryKey key;
    NiPoint3 position;
};

// One entry of the pool.
struct Entry {
    Entry(const BSFastNavmeshTriLocation& data) : next(0), key(data.key), position(data.position)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    Entry* next;
    EntryKey key;
    NiPoint3 position;
    uint32_t unknown24;
    uint64_t unknown28;
    void* links[4];
};

struct EntryPool {
    Entry* BSTObjectArena_Allocate_NavMeshSearchFitSphere(const BSFastNavmeshTriLocation& data);
};

Entry* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
Entry* EntryPool::BSTObjectArena_Allocate_NavMeshSearchFitSphere(const BSFastNavmeshTriLocation& arU0)
{
    Entry* entry = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(this);
    return entry ? new (entry) Entry(arU0) : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere

// @f4 0x140786270  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_void_BSTArrayHeapAllocator {
struct Void;  // void
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(VoidPtrArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, sizeof(Void*));
    }
}
}   // namespace ns_AllocateSufficient_void_BSTArrayHeapAllocator

// @f4 0x1407862b0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshTriLocation_BSTArrayHeapAllocator {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void AllocateSufficient_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(uint64_t arArray, uint64_t auiNumToAdd)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arArray + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arArray + 0x8);
    if ((value1 + static_cast<uint32_t>(auiNumToAdd)) <= value2) {
        return;
    }
    localState1.value2 = arArray;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    BSTArrayBase_SetAllocSize((arArray + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(auiNumToAdd)), 0x20);
    return;
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshTriLocation_BSTArrayHeapAllocator

// @f4 0x140786330  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

struct Cls {
    void* data;
};

extern "C" void ArrayReverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(Cls* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd) {
        return;
    }
    uint8_t tmp[0x20];
    uint32_t i = auiStart;
    uint32_t j = auiEnd;
    do {
        uint8_t* base = static_cast<uint8_t*>(arArray->data);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(j) << 5), tmp, 0x20);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace ns_ArrayReverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator

// @f4 0x140786390  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_3 {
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

struct TraversalVisitor;

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(TraversalState* state, TraversalNode** root, TraversalVisitor* visitor, bool releaseNodes);
void BSTObjectArenaHeapAlloc_Deallocate(TraversalState* state, TraversalNode* node);

void BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_3(TraversalState* state, TraversalVisitor* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(state, &state->root, arFunctor, abFreeMemory);
    if (abFreeMemory)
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
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_3

// @f4 0x1407863f0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3 {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(TreePool* pool, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
	TreeNode* node = *appNode;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, child, arFunctor, abFreeMemory);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, child, arFunctor, abFreeMemory);
		}
		if (abFreeMemory)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3

// @f4 0x140786550  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFastNavmeshTriLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140786550
void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructItems<const BSFastNavmeshTriLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshTriLocation& aP0)
{
    BSFastNavmeshTriLocation* next = static_cast<BSFastNavmeshTriLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshTriLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSFastNavmeshTriLocation

// @f4 0x140786690  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper {
struct TimedNode {
    float time;
    char pad[0x2c];
    uint64_t key;
    char pad2[8];
    TimedNode** slot;
    TimedNode* link;
};

struct TimedMap {
    char pad[0x50];
    char table[1];
};

struct Pool;

bool BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3(void* table, uint64_t* key, TimedNode** out);
TimedNode* CopyConstructNodeHelper_BSFastNavmeshTriLocation_void_Create(Pool* pool);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(void* table, uint64_t* key, TimedNode** out);

// Records a timestamp for a key; returns 0 if new, 1 if updated, 2 if not newer.
int AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper(TimedMap* self, uint64_t aiKey, float afCost, Pool* arHelper, TimedNode** arpRetNode)
{
    void* table = self->table;
    int result;
    if (BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3(table, &aiKey, arpRetNode)) {
        TimedNode* node = *arpRetNode;
        if (afCost >= node->time) {
            result = 2;
        } else {
            if (node->slot) {
                *node->slot = node->link;
            }
            if (node->link) {
                node->link->slot = node->slot;
            }
            node->slot = 0;
            node->link = 0;
            (*arpRetNode)->time = afCost;
            result = 1;
        }
    } else {
        *arpRetNode = CopyConstructNodeHelper_BSFastNavmeshTriLocation_void_Create(arHelper);
        (*arpRetNode)->key = aiKey;
        (*arpRetNode)->time = afCost;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(table, &aiKey, arpRetNode);
        result = 0;
    }
    return result;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper

// @f4 0x140786760  bspathfinding/astarsearch.h:610
#pragma push_macro("LocalAStarNode")
#pragma push_macro("LocalAStarSearch")
#pragma push_macro("LocalBSFastNavmeshTriLocation")
#pragma push_macro("LocalBSTBTreePolicy")
#pragma push_macro("LocalBSTObjectArenaHeapAlloc")
#pragma push_macro("LocalBSTObjectArena")
namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper {
// addr: 0x140786760
// src: Fallout AStarSearch::GetOrCreateAStarNode (PC_PDB_2019 0x140786760)
// AStarSearch<BSFastNavmeshTriLocation,void*,3>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSFastNavmeshTriLocation,void*> >
// Shared/Pathfinding/Searches/NavMeshSearchFitSphere.cpp
// Looks up the node for a key; lowers the cost of an existing node and unlinks it
// from its open list, or creates a fresh node and inserts it into the map.

#define LocalBSFastNavmeshTriLocation BSFastNavmeshTriLocation
struct LocalBSFastNavmeshTriLocation
{
    char pad00[0x28];
};

#define LocalAStarNode AStarNode
template <class T, class Edge>
class LocalAStarNode
{
public:
    float fCost;                             // +0x00
    float fHeuristic;                        // +0x04
    T NodeData;                              // +0x08
    unsigned __int64 iKey;                   // +0x30
    LocalAStarNode* pParentAStarNode;   // +0x38
    LocalAStarNode** ppPrevNode;        // +0x40
    LocalAStarNode* pNextNode;          // +0x48

    LocalAStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) // unlinked
    { }

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

typedef LocalAStarNode<LocalBSFastNavmeshTriLocation, void*> NavNode;

#define LocalBSTObjectArenaHeapAlloc BSTObjectArenaHeapAlloc
struct LocalBSTObjectArenaHeapAlloc
{
};

enum CREATE_ASTARNODE_RESULT
{
    CAR_NEW = 0,
    CAR_UPDATED = 1,
    CAR_EXISTING = 2
};

#define LocalAStarSearch AStarSearch
template <class T, class Data, int N>
class LocalAStarSearch;

struct LocalDefaultConstructNodeHelper;

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int Size>
class LocalBSTObjectArena
{
    friend CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(LocalAStarSearch<LocalBSFastNavmeshTriLocation, void*, 3>* apThis, unsigned __int64 aiKey, float afCost,
        const LocalDefaultConstructNodeHelper& arHelper, NavNode*& arpRetNode);

private:
    void* Reserve();
};

struct LocalDefaultConstructNodeHelper
{
    LocalBSTObjectArena<NavNode, LocalBSTObjectArenaHeapAlloc, 512>& rHeap;  // +0x00

};

#define LocalBSTBTreePolicy BSTBTreePolicy
template <class K, class V, class Entry, class Alloc, int Order, int Flags>
class LocalBSTBTreePolicy
{
public:
    bool GetAtImpl(const K& arKey, V& arValue) const;
    bool SetAtImpl(const K& arKey, const V& arValue);
};

#define LocalAStarSearch AStarSearch
template <class T, class Data, int N>
class LocalAStarSearch
{
public:
    struct MapEntry;
    char pad00[0x50];
    LocalBSTBTreePolicy<unsigned __int64, NavNode*, MapEntry, LocalBSTObjectArenaHeapAlloc, 2048, 0> NodeMap;  // +0x50
};

typedef LocalAStarSearch<LocalBSFastNavmeshTriLocation, void*, 3> NavSearch;


CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(NavSearch* apThis, unsigned __int64 aiKey, float afCost,
    const LocalDefaultConstructNodeHelper& arHelper, NavNode*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT eResult;
    if (apThis->NodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = CAR_EXISTING;
        }
        else
        {
            NavNode* pNode = arpRetNode;
            if (pNode->ppPrevNode)
                *pNode->ppPrevNode = pNode->pNextNode;
            if (pNode->pNextNode)
                pNode->pNextNode->ppPrevNode = pNode->ppPrevNode;
            pNode->ppPrevNode = nullptr;
            pNode->pNextNode = nullptr;
            arpRetNode->fCost = afCost;
            eResult = CAR_UPDATED;
        }
    }
    else
    {
        arpRetNode = new (arHelper.rHeap.Reserve()) NavNode();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        apThis->NodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = CAR_NEW;
    }
    return eResult;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper
#pragma pop_macro("LocalAStarNode")
#pragma pop_macro("LocalAStarSearch")
#pragma pop_macro("LocalBSFastNavmeshTriLocation")
#pragma pop_macro("LocalBSTBTreePolicy")
#pragma pop_macro("LocalBSTObjectArenaHeapAlloc")
#pragma pop_macro("LocalBSTObjectArena")

// @f4 0x140786a30  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const Key &arKey, const Value &arValue,
                   InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (arKey <= apNode->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && apNode->records[last].key == arKey) {
      arPreviousValue.added = 0;
      if (!abRequireUnique) {
        apNode->records[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  Promotion accum;
  if (apNode->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(apNode, last, count);
    apNode->putEntry(last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(apNode, last, 41);
      apNode->putEntry(last, accum);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), apNode->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               apNode->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(right, 0, apNode, 43, distance - 1);
        right->putEntry(distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(right, index, apNode, 42 + index, 42 - index);
    }
    apNode->count = 42;
    right->count = 42;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere

// @f4 0x140786d60  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(Pool* pool, Block** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    Block* base = *arpNode;
    Result accum;
    accum.third = 0;
    int count = 0;
    Item pvhid;
    pvhid.value = arPreviousValue;
    pvhid.count = 1;
    bool found = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(pool, base, &count, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = accum.first;
        block->word8 = accum.second;
        block->word548 = accum.third;
        *arpNode = block;
    }
    pool->total += pvhid.count;
    return found;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2

// @f4 0x140786e50  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3 {
// BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2. The pool and its pages
// are private stand-ins in own words (the page layout as BSTBTreePolicy_MoveToNode_ParentSpaceNode copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(this, &current, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3

// @f4 0x140786f50  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* dst, void* src, void* tmp, uint32_t size);

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" void Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(Cls* arArray)
{
    uint32_t count = arArray->count;
    if (count <= 1) {
        return;
    }
    uint32_t i = 0;
    uint32_t n = count - 1;
    if (n == 0) {
        return;
    }
    uint8_t tmp[0x20];
    do {
        uint8_t* base = static_cast<uint8_t*>(arArray->data);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(n) << 5), tmp, 0x20);
        ++i;
        --n;
    } while (i < n);
}
}   // namespace ns_Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator

// @f4 0x140786fb0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSFastNavmeshTriLocation_3 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode
{
    BTreeEntry Entries[84];
    BTreeNode* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x140786fb0
bool BTreeNode::Search(const unsigned __int64& arKey, unsigned __int64** arFunctor)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **arFunctor = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSFastNavmeshTriLocation_3

// @f4 0x140787050  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_Search_BSTArrayHeapAllocator {
bool BSPathManagerUtils_QIsTaskletThread();
int64_t BSPrecisionTimer_GetTimer();

struct Unk
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    void* unk110;
    int64_t unk118;
    int64_t unk120;
    int64_t unk128;
    int64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool unk160;
};

void AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(Unk* self);
bool AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(Unk* self);
void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_3(Unk* self, void* item, void* arg1, void* arg2);

bool AStarSearch_BSFastNavmeshTriLocation_void_3_Search_BSTArrayHeapAllocator(Unk* self, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    self->unk160 = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(self);
    bool result;
    void* item;
    do {
        if (!self->unk118 || (self->unk130 && BSPrecisionTimer_GetTimer() - self->unk128 > self->unk130))
            goto timeout;
    } while (!AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(self));
    item = self->unk110;
    if (item) {
        result = true;
        goto process;
    }
timeout:
    if (abReturnBestPathIfFailed) {
        item = self->unk110;
        result = false;
    } else {
        return false;
    }
process:
    if (item && !self->unk118)
        AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_3(self, item, aReturnArray, aReturnLinkArray);
    return result;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_Search_BSTArrayHeapAllocator

// @f4 0x140787130  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere

// @f4 0x1407871d0  bspathfinding/astarqueue.h:77
extern "C" {
    void memset_2(void* dest, void* src, size_t count);
}

void* AStarQueue_BSFastNavmeshTriLocation_void_ctor(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;

    memset_2((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}

// @f4 0x140787200  bspathfinding/astarsearch.h:281
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_ctor {
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };


// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[0x1c];
    BSTArrayBase_ctor_ arr;
    uint32_t pad15c;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* timer0;                           // 0x128
    void* timer1;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x160
};

// src: PC_PDB_2019 0x140787200
template <>
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_ctor

// @f4 0x1407872e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AStarNode_BSFastNavmeshTriLocation {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_AStarNode_BSFastNavmeshTriLocation(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787310  bscore/BSTArray.inl:43
namespace ns_BSTArray_void_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_void_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_ctor

// @f4 0x140787330  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_NavMeshSearchFitSphere {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_NavMeshSearchFitSphere(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_NavMeshSearchFitSphere

// @f4 0x140787350  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NavMeshSearchFitSphere {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTSmartPointer_BSNavmesh(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_NavMeshSearchFitSphere

// @f4 0x140787370  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSFastNavmeshTriLocation_3 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTBTree_ctor_BSFastNavmeshTriLocation_3(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_BSFastNavmeshTriLocation_3

// @f4 0x1407873d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_3 {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* BSTObjectArenaHeapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_3(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_3

// @f4 0x140787420  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFastNavmeshTriLocation_3 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTHashMapBase_ctor_BSFastNavmeshTriLocation_3(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFastNavmeshTriLocation_3

// @f4 0x1407874a0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}

// @f4 0x1407875d0  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3(void* self);
extern "C" void BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation(void* self);
extern "C" void* AStarSearch_BSFastNavmeshTriLocation_void_3_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x08];
    uint8_t unk10[0x128];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0x10];
    uint32_t unk158;
};

extern "C" void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(Cls* self)
{
    self->vtable = &AStarSearch_BSFastNavmeshTriLocation_void_3_vftable;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x20) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x20);
    BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3(reinterpret_cast<uint8_t*>(self) + 0x50);
    BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_dtor

// @f4 0x140787640  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation {
// BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787680  bscore/BSTArray.inl:155
namespace ns_BSTArray_void_BSTArrayHeapAllocator_dtor {
struct Void;  // void
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_void_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VoidPtrArray::BSTArray_void_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_dtor

// @f4 0x1407876c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshTriLocationArray::BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor

// @f4 0x140787700  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_BSNavmesh {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct BSNavmesh {
    virtual ~BSNavmesh();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BSTSmartPointer_BSNavmesh(RefCountedItemArray* array)
{
    BSNavmesh** items = static_cast<BSNavmesh**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                BSNavmesh* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_BSNavmesh

// @f4 0x140787790  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3 {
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

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(Pool* pool, Block** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(Pool* pool, Block* block);

void BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3(Pool* pool)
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
                BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, link, &out, true);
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
}   // namespace ns_BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3

// @f4 0x140787850  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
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
    void BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation() {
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
}   // namespace ns_BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787950
namespace ns_BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor {
// BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor

// @f4 0x140787a40
namespace ns_AStarNode_BSFastNavmeshTriLocation_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_BSFastNavmeshTriLocation_void_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_AStarNode_BSFastNavmeshTriLocation_void_scalar_deleting_dtor

// @f4 0x140787a90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarSearch_BSFastNavmeshTriLocation_void_3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(apArg1, apArg2);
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

// @f4 0x140787af0
namespace ns_NavMeshSearchFitSphere_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NavMeshSearchFitSphere_vftable[];
void BSTArray_dtor_BSTSmartPointer_BSNavmesh(void* ptr);
void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NavMeshSearchFitSphere_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NavMeshSearchFitSphere_vftable;
    BSTArray_dtor_BSTSmartPointer_BSNavmesh(reinterpret_cast<uint8_t*>(self) + 384);
    AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NavMeshSearchFitSphere_scalar_deleting_dtor

// @f4 0x140787b70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AStarNode_BSFastNavmeshTriLocation_24 {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct SmallArray {
    uint32_t m_o0;
    uint32_t m_pad;
    uint64_t* m_o8;
    uint8_t m_pad2[0x10];
    uint8_t m_o20;
};

uint32_t BSTArray_Add_BSFastNavmeshTriLocation_24(SmallArray* pThis, uint64_t* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.allocator = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o20, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    if (idx != 0xFFFFFFFF) {
        uint64_t* pData = (pThis->m_o0 & 0x80000000) ? (uint64_t*)&pThis->m_o8 : pThis->m_o8;
        uint64_t* pElem = pData + idx;
        if (pElem) {
            *pElem = *aValue;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_AStarNode_BSFastNavmeshTriLocation_24

// @f4 0x140787bf0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_void_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x140787c50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add {
struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : a(other.a), b(other.b), c(other.c), d(other.d), e(other.e) {}

    uint64_t a;     // 0
    uint16_t b;     // 8
    uint16_t padA; uint32_t padB;
    uint32_t c;     // 0x10
    uint32_t d;     // 0x14
    uint32_t e;     // 0x18
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add(Array* array, const BSFastNavmeshTriLocation* aValue)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(BSFastNavmeshTriLocation));
    if (index != 0xffffffff)
        new ((BSFastNavmeshTriLocation*)array->data + index) BSFastNavmeshTriLocation(*aValue);
    return index;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add

// @f4 0x140787cd0  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_BSFastNavmeshTriLocation_void_AddNode {
// AStarQueue_BSFastNavmeshTriLocation_void_AddNode: inserts a node into a 20-bucket time list. The node's end time (start plus
// duration) picks the bucket (the last one when it is past the list's span), and the node goes in
// before the first node of that bucket that ends no earlier.

struct TimedNode
{
    float start;
    float duration;
    unsigned char pad08[0x38];
    TimedNode** prevLink;
    TimedNode* next;
};

struct TimedBuckets
{
    void AStarQueue_BSFastNavmeshTriLocation_void_AddNode(TimedNode* a_node);

    float span;
    unsigned int pad04;
    TimedNode* buckets[20];
};

void TimedBuckets::AStarQueue_BSFastNavmeshTriLocation_void_AddNode(TimedNode* apNode)
{
    float end = apNode->start + apNode->duration;
    unsigned int bucket;
    if (end >= span) {
        bucket = 19;
    } else {
        bucket = static_cast<unsigned int>(static_cast<__int64>(end * 19.0f / span));
    }
    TimedNode** link = &buckets[bucket];
    if (*link) {
        do {
            TimedNode* node = *link;
            if (node->start + node->duration >= end) {
                break;
            }
            link = &node->next;
        } while (*link);
        if (*link) {
            (*link)->prevLink = &apNode->next;
        }
    }
    TimedNode* next = *link;
    apNode->prevLink = link;
    apNode->next = next;
    *link = apNode;
}
}   // namespace ns_AStarQueue_BSFastNavmeshTriLocation_void_AddNode

// @f4 0x140787d50  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode {
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        Location = other.Location;
    }
};

template<class Data, class Link>
class AStarNode
{
public:
    float fCost, fHeuristic;
    Data NodeData;
    Link ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    explicit AStarNode(const Data& data)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(data), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}

};

template<class Item, class Alloc, int Capacity>
class BSTObjectArena : public Alloc
{
    template<class, class, int> friend class AStarNodeHeap;
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
};

template<class Data, class Link, int Capacity>
class AStarNodeHeap
{
    typedef AStarNode<Data, Link> Node;
    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, Capacity> Arena;
public:
    Node* AllocateNode(const Data& data)
    {
        return new (Arena.Reserve()) Node(data);
    }
};

template<class Data, class Link>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<Data, Link, 512>& rHeap;
    const Data& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<Data, Link, 512>& arHeap, const Data& arNodeData)
        : rHeap(arHeap), rNodeData(arNodeData) {}

    AStarNode<Data, Link>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

enum CREATE_ASTARNODE_RESULT
{
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class Key, class Value, class Entry, class Alloc, int PageSize, int Flags>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor
    {
        Value& rValueStore;
        void operator()(const Value& value) { rValueStore = value; }
    };

    template<class Functor>
    static bool Search(const Node* branch, const Key& key, Functor& extract)
    {
        do
        {
            unsigned count = branch->uiUsedEntries;
            unsigned low = 0, high = count;
            while (low < high)
            {
                unsigned middle = (low + high) / 2;
                if (key <= branch->Entries[middle].key)
                    high = middle;
                else
                    low = middle + 1;
            }

            if (high < count && branch->Entries[high].key == key)
            {
                extract(branch->Entries[high].value);
                return true;
            }
            branch = branch->pNodes[high];
        } while (branch);
        return false;
    }
    template<class Functor>
    bool SearchAtRoot(const Key& key, Functor& extract) const
    {
        return pRoot && Search(pRoot, key, extract);
    }
    bool GetAtImpl(const Key& key, Value& out) const
    {
        ExtractValueFunctor extract = { out };
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const Key&, const Value&);
};

template<class Key, class Value, class Policy>
struct BSTHashMapTraits {};

template<class Traits, class Policy>
class BSTHashMapBase : public Traits, public Policy {};

template<class Data, class Link>
class AStarQueue
{
public:
    void RemoveNode(AStarNode<Data, Link>* node)
    {
        if (node->ppPrevNode)
            *node->ppPrevNode = node->pNextNode;
        if (node->pNextNode)
            node->pNextNode->ppPrevNode = node->ppPrevNode;
        node->ppPrevNode = nullptr;
        node->pNextNode = nullptr;
    }
    void AddNode(AStarNode<Data, Link>*);
};


template<class Data, class Link, int N>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    typedef AStarNode<Data, Link> Node;
    struct MapEntry
    {
        uint64_t key;
        Node* value;
    };
    typedef BSTBTreePolicy<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> Policy;
    AStarNodeHeap<Data, Link, 512> NodeHeap;
    BSTHashMapBase<BSTHashMapTraits<uint64_t, Node*, Policy>, Policy> AStarNodeMap;
    AStarQueue<Data, Link> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t aiKey, float afCost,
                                                 const Helper& arHelper, Node*& arpRetNode)
    {
        if (AStarNodeMap.GetAtImpl(aiKey, arpRetNode))
        {
            if (afCost >= arpRetNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(arpRetNode);
            arpRetNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }

        arpRetNode = arHelper.Create();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        AStarNodeMap.SetAtImpl(aiKey, arpRetNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    Node* AddNode(uint64_t, const Data&, float, float);
};

// src: PC_PDB_2019 0x140787d50
template<>
AStarNode<BSFastNavmeshTriLocation, void*>*
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddNode(
    uint64_t aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    Node* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost,
        CopyConstructNodeHelper<BSFastNavmeshTriLocation, void*>(NodeHeap, aNodeData), pastarNode))
    {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode

// @f4 0x140787f10  bspathfinding/astarsearch.h:312
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere {
// Creates the object from the position.  src: traced callee
extern "C" void* AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(void* self, float f1, float f2, float f3,
                               float f4);

// The object holding the created instance.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x120];
    void* m_pField120;   // +0x120
};

// Creates the instance when it is not present yet.  src: reasoned name
//
// The third incoming float is passed as the callee's fifth (stack) argument
// while 0.0f fills the callee's fourth (xmm3) slot; that is what produces the
// incoming `movss [rsp+0x20], xmm3` followed by `xorps xmm3, xmm3`.
void AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere(Self* self, float aiKey, float aNodeData, float afHeuristic)
{
    void* pObject = AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(self, aiKey, aNodeData, 0.0f, afHeuristic);
    if (self->m_pField120 == NULL)
        self->m_pField120 = pObject;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere

// @f4 0x140787f40  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere_2 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(Object* object, void* second, void* third, void* fourth, float value);

void AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere_2(Object* object, void* aiKey, void* aNodeData, void* afCost, float afHeuristic)
{
    void* result = AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(object, aiKey, aNodeData, afCost, afHeuristic);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere_2

// @f4 0x140787f80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787fc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_void_BSTArrayHeapAllocator_AddUninitialized {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VoidPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Void*));
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140788000  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_AddUninitialized {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshTriLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFastNavmeshTriLocation) */);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140788040  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3 {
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

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(Dest* object, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->unknown000[auiIndex], 16);
    object->unknown010 = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3

// @f4 0x140788090  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere_2 {
struct Node {
    void* head; char pad[0x28]; void* a; void* b; void* c; void* d;
    Node* Init() { head = 0; a = 0; b = 0; c = 0; d = 0; return this; }
};
Node* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(void*);
Node* BSTObjectArena_Allocate_NavMeshSearchFitSphere_2(void* owner) {
    Node* n = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(owner);
    return n ? n->Init() : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere_2

// @f4 0x1407880d0  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : id(other.id), kind(other.kind) {}

    uint64_t id;
    uint16_t kind;
};

// What a new entry is made from.
struct BSFastNavmeshTriLocation {
    EntryKey key;
    NiPoint3 position;
};

// One entry of the pool.
struct Entry {
    Entry(const BSFastNavmeshTriLocation& data) : next(0), key(data.key), position(data.position)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    Entry* next;
    EntryKey key;
    NiPoint3 position;
    uint32_t unknown24;
    uint64_t unknown28;
    void* links[4];
};

struct EntryPool {
    Entry* AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode(const BSFastNavmeshTriLocation& data);
};

Entry* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
// AStarNodeHeap<BSFastNavmeshTriLocation,void * __ptr64,512>::AllocateNode in the 2019 PC symbols; placeholder name kept (template: AStarNodeHeap<BSFastNavmeshTriLocation,void * __ptr64,512>::AllocateNode)
Entry* EntryPool::AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode(const BSFastNavmeshTriLocation& arNodeData)
{
    Entry* entry = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(this);
    return entry ? new (entry) Entry(arNodeData) : 0;
}
}   // namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere

// @f4 0x140788140  bspathfinding/astarnodeheap.h:93
namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere_2 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriVoidNode {
    TriVoidNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x28];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeHeap : public TriVoidNodeArena {
public:
    TriVoidNode* AllocateNode();
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriVoidNode* TriVoidNodeHeap::AllocateNode()
{
    void* memory = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
    return memory ? new (memory) TriVoidNode : 0;
}
}   // namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere_2

// @f4 0x140788180  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildNodePath {
extern "C" void AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(void* self);
extern "C" bool AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(void* self);
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath_Struct
{
    uint8_t unk000[0x110];
    void* unk110;
    void* unk118;
    uint8_t unk120[0x8];
    void* unk128;
    void* unk130;
};

extern "C" void* AStarSearch_BSFastNavmeshTriLocation_void_3_BuildNodePath(AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath_Struct* self)
{
    AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(self);
    for (;;)
    {
        if (self->unk118 == nullptr)
            break;
        if (self->unk130 != nullptr)
        {
            int64_t diff = BSPrecisionTimer_GetTimer() - (int64_t)self->unk128;
            if (diff > (int64_t)self->unk130)
                break;
        }
        if (!AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(self))
            continue;
        return self->unk110;
    }
    return nullptr;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildNodePath

// @f4 0x1407881e0  bspathfinding/astarsearch.h:502
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x40];
    void* prev;
    AStarNode* next;
};

struct LocalAStarSearch {
    char pad00[0x70];
    AStarNode* buckets[20];
    AStarNode* current;
    AStarNode* start;
};

void AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(LocalAStarSearch* self) {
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
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart

// @f4 0x140788420  bspathfinding/astarsearch.h:237
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_CheckSearchTimer {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool AStarSearch_BSFastNavmeshTriLocation_void_3_CheckSearchTimer(AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_CheckSearchTimer

// @f4 0x140788460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation {
// BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray {
    void BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation

// @f4 0x1407884a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_void_BSTArrayHeapAllocator_Clear {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VoidPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_Clear

// @f4 0x1407884d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Clear {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFastNavmeshTriLocationArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Clear

// @f4 0x140788500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_BSNavmesh {
struct BSNavmesh
{
    virtual ~BSNavmesh();
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }
};

struct ObjectEntries
{
    BSNavmesh** entries;
    uint64_t allocationSize;
    uint32_t count;

    void BSTArray_Clear_BSTSmartPointer_BSNavmesh(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(ObjectEntries* entries);

void ObjectEntries::BSTArray_Clear_BSTSmartPointer_BSNavmesh(bool abFreeMemory)
{
    BSNavmesh** entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                BSNavmesh* object = *entry;
                if (object)
                    object->Release();
                ++entry;
            } while (--remaining);
        }

        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_BSNavmesh

// @f4 0x140788580  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_AStarNode_BSFastNavmeshTriLocation {
// src: reasoned name from the fixed-size entry storage and linked pages.
struct PagedQueue80 {
    struct Page {
        enum { entrySize = 80, entryCount = 512 };
        uint64_t entryStorage[entryCount][entrySize / sizeof(uint64_t)];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    unsigned char* writeCursor;
    unsigned char* readCursor;
    uint32_t size;
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue80* queue, PagedQueue80::Page* page);

// src: reasoned name from draining the queue and optionally releasing its pages.
void ClearPagedQueue80(PagedQueue80* queue, bool abFreeMemory) {
    while (queue->size != 0) {
        PagedQueue80::Page* page = queue->head;
        queue->readCursor += PagedQueue80::Page::entrySize;
        PagedQueue80::Page** end = &page->next;
        if (queue->readCursor >= reinterpret_cast<unsigned char*>(end)) {
            PagedQueue80::Page* next = *end;
            if (page == queue->tail) {
                queue->writeCursor = nullptr;
                queue->readCursor = nullptr;
                queue->tailLink = &queue->head;
                queue->tail = nullptr;
            } else {
                queue->readCursor = reinterpret_cast<unsigned char*>(next);
            }

            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(queue, page);
            } else {
                *end = queue->freePages;
                queue->freePages = queue->head;
            }
            queue->head = next;
        }
        --queue->size;
    }

    while (queue->head != nullptr) {
        PagedQueue80::Page* next = queue->head->next;
        if (queue->head == queue->tail) {
            queue->writeCursor = nullptr;
            queue->readCursor = nullptr;
            queue->tailLink = &queue->head;
            queue->tail = nullptr;
        } else {
            queue->readCursor = reinterpret_cast<unsigned char*>(next);
        }

        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(queue, queue->head);
        } else {
            queue->head->next = queue->freePages;
            queue->freePages = queue->head;
        }
        queue->head = next;
    }

    queue->tail = nullptr;
    queue->writeCursor = nullptr;
    queue->readCursor = nullptr;
    queue->tailLink = &queue->head;

    if (abFreeMemory) {
        while (queue->freePages != nullptr) {
            PagedQueue80::Page* next = queue->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(queue, queue->freePages);
            queue->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_AStarNode_BSFastNavmeshTriLocation

// @f4 0x1407886b0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_AStarNode_BSFastNavmeshTriLocation {

// A stand-in for AStarNode<BSFastNavmeshTriLocation,void*> (80 bytes, the front pointer's step).  src: reasoned
struct AStarNodeBSFastNavmeshTriLocationVoidItem {
    uint8_t bytes[0x50];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    // BSTObjectArena::RemoveHeadPage  // src: modding community (Buffout 4 PDB)
    void BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation(bool freePage);

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page.
// src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSFastNavmeshTriLocationVoidItem, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool abFreeMemory)
{
    ++front;
    if (front >= head->items + 512) {
        BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation(abFreeMemory);
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_AStarNode_BSFastNavmeshTriLocation

// @f4 0x1407886f0  bscore/bstbtree.h:401
extern void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSFastNavmeshTriLocation_3(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(self, base + 0x8, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}

// @f4 0x1407887c0  bspathfinding/astarsearch.h:666
namespace ns_DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_Create {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TriVoidNode {
    TriVoidNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x28];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TriVoidNodeHelper {
public:
    TriVoidNode* Create();

    TriVoidNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TriVoidNode* TriVoidNodeHelper::Create()
{
    void* memory = arena->BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
    return memory ? new (memory) TriVoidNode : 0;
}
}   // namespace ns_DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_Create

// @f4 0x140788800  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_3 {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_3(void* apArg1, void* apNode, uint8_t abFreeMemory)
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
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_3

// @f4 0x140788870  bscore/BSTArray.inl:1452
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_NavMeshSearchFitSphere(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}

// @f4 0x1407888d0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3 {
struct BTreeEntry
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode
{
    BTreeEntry entries[84];   // 000
    BTreeNode* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap
{
    uint64_t unk00;   // 00
    BTreeNode* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3(const BTreeMap* map, const uint64_t& arKey, uint64_t& arValue)
{
    if (map->root)
    {
        BTreeNode* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == arKey)
            {
                arValue = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3

// @f4 0x1407889e0  bspathfinding/astarsearch.h:719
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere(Entry* object, void* aiKey, void* afCost, void* arpRetNode)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(object, aiKey, afCost, results, arpRetNode);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere

// @f4 0x140788a10  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere_2 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere_2(Entry* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    void* constructNodeHelper[2];
    constructNodeHelper[0] = &object->unknown010;
    constructNodeHelper[1] = arNodeData;
    AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper(object, aiKey, afCost, constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere_2

// @f4 0x140788a40  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3 {
// BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(Store* apDestNode, uint32_t auiDestIndex, const Store* apSourceNode, uint32_t auiSourceIndex,
                   uint32_t auiCount)
{
    if (auiCount)
    {
        memcpy_s(&apDestNode->slots[auiDestIndex], auiCount * sizeof(Slot), &apSourceNode->slots[auiSourceIndex],
                 auiCount * sizeof(Slot));
        memcpy_s(&apDestNode->values[auiDestIndex], auiCount * sizeof(uint64_t), &apSourceNode->values[auiSourceIndex],
                 auiCount * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3

// @f4 0x140788ae0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3 {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3

// @f4 0x140788cb0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xa000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140788d60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xa000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xa000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0xa008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x50;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140788e10  bscore/BSTArray.inl:451
namespace ns_BSTArray_void_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_void_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_void_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140788e50  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140788ea0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2 {
struct Tree;

struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct TreeNode {
    TreeKey keys[84];
    TreeNode* children[85];
    uint32_t keyCount;
};

struct TreeSplit {
    TreeKey key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct LocalTree;
void* BSTObjectArenaHeapAlloc_Allocate(Tree*,uint32_t);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(LocalTree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const TreeKey& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct LocalTree {
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaHeapAlloc_Allocate((Tree*)this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(LocalTree* tree, const TreeKey& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2

// @f4 0x140789080  bscore/bstbtree.h:883
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}

// @f4 0x140789120  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t size);

extern "C" void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Swap(void* self, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint8_t* dest = base + (static_cast<uint64_t>(aiIndex1) << 5);
    uint8_t* src = base + (static_cast<uint64_t>(aiIndex2) << 5);
    uint8_t out[0x20];
    BSTArrayInternal_SwapElements(dest, src, out, 0x20);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Swap

// @f4 0x140789170  bspathfinding/BSPathingActorAttributes.h:212
// src: reasoned name; flag predicate over two one-byte flag sets.
bool TraversalFlagsAreCompatible(uint8_t c, uint8_t d)
{
    bool notC4 = !((c >> 4) & 1);
    bool c3 = ((c >> 3) & 1) != 0;
    bool c1 = ((c >> 1) & 1) != 0;
    bool d0 = (d & 1) != 0;
    bool d2 = ((d >> 2) & 1) != 0;
    bool d4 = (d & 0x10) != 0;

    return (!d4 || c3) && (!d0 || notC4) && (!d2 || c1 || c3);
}
