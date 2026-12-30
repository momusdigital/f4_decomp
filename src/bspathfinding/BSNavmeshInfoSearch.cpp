// Functions of bspathfinding/BSNavmeshInfoSearch in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <string.h>
#include <stdint.h>
#include <atomic>
#include <cstdint>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/DispatchObject.h"
#include "shared/AStarNode.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingDoor.h"
#include "types/ScrapHeap.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x1424fba90  bspathfinding/BSNavmeshInfoSearch.cpp:52
namespace ns_BSNavmeshInfoSearch_ctor {
extern "C" void AStarSearch_ctor(void* self);

// The navmesh search's own virtual table.  src: RTTI (class key)
extern "C" uint8_t BSNavmeshInfoSearch_vftable[];

// The navmesh search object: vtable first, then the zero-initialized tail members.  src: reasoned name
struct NavmeshInfoSearch {
    void* vtable;        // 0x00
    char pad08[0x208];
    void* field210;      // 0x210
    char pad218[0x10];
    void* field228;      // 0x228
    void* field230;      // 0x230
    char pad238[4];
    uint16_t field23c;   // 0x23c
    uint8_t field23e;    // 0x23e
};

// Initializes the base class, installs the vtable and clears the tail members.  src: reasoned name
NavmeshInfoSearch* NavmeshInfoSearch_Init(NavmeshInfoSearch* self)
{
    AStarSearch_ctor(self);
    self->vtable = BSNavmeshInfoSearch_vftable;
    self->field210 = NULL;
    self->field228 = NULL;
    self->field230 = NULL;
    self->field23c = 0;
    self->field23e = 0;
    return self;
}
}   // namespace ns_BSNavmeshInfoSearch_ctor

// @f4 0x1424fbae0  bspathfinding/BSNavmeshInfoSearch.cpp:57
extern const char BSNavmeshInfoSearch_vftable[];
void AStarSearch_dtor(DispatchObject* self);

void BSNavmeshInfoSearch_dtor(DispatchObject* self)
{
    self->dispatch = BSNavmeshInfoSearch_vftable;
    AStarSearch_dtor(self);
}

// @f4 0x1424fc460  bspathfinding/BSNavmeshInfoSearch.cpp:264
class BSNavmeshInfoSearch;

// src: RTTI (slot 2 of BSNavmeshInfoSearch's vtable); the function's name is not known. Answers whether the entry's
// pointer at +0x8 is the navmesh info the search holds at +0x228.
bool BSNavmeshInfoSearch_IsGoalNode(BSNavmeshInfoSearch* object, void** entry)
{
    return entry[1] == *reinterpret_cast<void**>(reinterpret_cast<char*>(object) + 0x228);
}

// @f4 0x1424fc640  bspathfinding/BSNavmeshInfoSearch.cpp:376
namespace ns_BSPrecomputedNavmeshInfoSearch_ctor {
// BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch  // src: PDB 1.10.155

extern void* BSPrecomputedNavmeshInfoSearch_vftable[];   // BSPrecomputedNavmeshInfoSearch vftable  // src: PDB 1.10.155
void* AStarSearch_ctor(void* self); // AStarSearch<BSNavmeshInfo const *,BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,22>::AStarSearch  // src: PDB 1.10.155

struct BSNavmeshInfo;
struct BSPathingLockData;

namespace BSPathing
{
enum DOOR_LOCK_DISPOSITION // src: PDB 1.10.155
{
    DOOR_LOCK_DISPOSITION_NORMAL = 0,
    DOOR_LOCK_DISPOSITION_IGNORELOCKS = 1,
    DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE = 2,
    DOOR_LOCK_DISPOSITION_RADIO = 3,
};
}

// BSPrecomputedNavmeshInfoSearch : BSNavmeshInfoSearch (no added members)  // src: PDB 1.10.155
struct BSPrecomputedNavmeshInfoSearch
{
    void** vftable;                                        // +0x00
    char pad_08[0x1fc];                                     // +0x08 AStarSearchBase / AStarSearch members
    NiPoint3 StartLocation;                                // +0x204
    const BSNavmeshInfo* pStartMesh;                       // +0x210
    NiPoint3 GoalLocation;                                 // +0x218
    const BSNavmeshInfo* pGoalMesh;                        // +0x228
    BSPathingLockData* pActorLockData;                     // +0x230
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;  // +0x238
    bool bSameSpace;                                       // +0x23c
    bool bReverseDoorLockCheck;                            // +0x23d
    bool bRestrictToLoadedArea;                            // +0x23e
};

BSPrecomputedNavmeshInfoSearch* BSPrecomputedNavmeshInfoSearch_ctor(BSPrecomputedNavmeshInfoSearch* self) // BSPrecomputedNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch  // src: PDB 1.10.155
{
    AStarSearch_ctor(self);
    self->pStartMesh = nullptr;
    self->pGoalMesh = nullptr;
    self->pActorLockData = nullptr;
    self->bSameSpace = false;
    self->bReverseDoorLockCheck = false;
    self->bRestrictToLoadedArea = false;
    self->vftable = BSPrecomputedNavmeshInfoSearch_vftable;
    return self;
}
}   // namespace ns_BSPrecomputedNavmeshInfoSearch_ctor

// @f4 0x1424fc690  bspathfinding/BSNavmeshInfoSearch.cpp:382
extern const char BSNavmeshInfoSearch_vftable[];
void AStarSearch_dtor(DispatchObject* self);

void BSPrecomputedNavmeshInfoSearch_dtor(DispatchObject* self)
{
    self->dispatch = BSNavmeshInfoSearch_vftable;
    AStarSearch_dtor(self);
}

// @f4 0x1424fc6b0  bspathfinding/BSNavmeshInfoSearch.cpp:390
class BSPrecomputedNavmeshInfoSearch;

// src: RTTI (slot 2 of BSPrecomputedNavmeshInfoSearch's vtable); the function's name is not known. Accepts an entry
// whose navmesh info (+0x8) is the one the search holds at +0x228, or whose info has flag 0x40 set in its byte at +0x5A.
bool BSPrecomputedNavmeshInfoSearch_IsGoalNode(BSPrecomputedNavmeshInfoSearch* object, void** entry)
{
    char* info = static_cast<char*>(entry[1]);
    if (info == *reinterpret_cast<char**>(reinterpret_cast<char*>(object) + 0x228) || (info[0x5A] & 0x40)) {
        return true;
    }
    return false;
}

// @f4 0x1424fc6d0  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_AStarNode_BSNavmeshInfo_BSTSmartPointer_BSNavmeshInfoSearch {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    void* Reserve() throw();
};

typedef AStarNode<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > Node;

// src: PC_PDB_2019 0x1424fc6d0
template <>
template <>
Node* BSTObjectArena<Node, BSTObjectArenaHeapAlloc, 512>::Allocate<const BSNavmeshInfo*>(const BSNavmeshInfo* const& arU0) throw()
{
    void* memory = Reserve();
    return memory ? new (memory) Node(arU0) : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_AStarNode_BSNavmeshInfo_BSTSmartPointer_BSNavmeshInfoSearch

// @f4 0x1424fc760  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSNavmeshInfo_BSScrapArrayAllocator {
struct Owner
{
    char pad0[8];
    void **items;    // +8
};

// src: reasoned (reverses the elements between two indices in place)
void ArrayReverse_BSNavmeshInfo_BSScrapArrayAllocator(Owner *arArray, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t i = auiStart;
    uint32_t j = auiEnd;

    while (i < j)
    {
        void **items = arArray->items;
        void **lo = &items[i];
        void **hi = &items[j];
        void *tmp = *lo;
        *lo = *hi;
        *hi = tmp;
        i++;
        j--;
    }
}
}   // namespace ns_ArrayReverse_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x1424fc7a0  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse {
struct Owner
{
    char pad0[8];
    void **items;    // +8
};

// src: reasoned (reverses the elements between two indices in place)
void ArrayReverse_BSNavmeshInfo_BSScrapArrayAllocator(Owner *arArray, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t i = auiStart;
    uint32_t j = auiEnd;

    while (i < j)
    {
        void **items = arArray->items;
        void **lo = &items[i];
        void **hi = &items[j];
        void *tmp = *lo;
        *lo = *hi;
        *hi = tmp;
        i++;
        j--;
    }
}
}   // namespace ns_ArrayReverse

// @f4 0x1424fc920  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2 {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

enum CREATE_ASTARNODE_RESULT
{
    ASTARNODE_CREATED,
    ASTARNODE_UPDATED,
    ASTARNODE_EXISTING_CHEAPER
};

template <class Data, class Edge>
class AStarNode
{
public:
    AStarNode() : fCost(0.0f), fEstimate(0.0f), pParent(0), iKey(0), ppPrevNext(0), pNext(0) {}

    // Takes the node out of the open list it is linked into.
    void Unlink()
    {
        if (ppPrevNext)
            *ppPrevNext = pNext;
        if (pNext)
            pNext->ppPrevNext = ppPrevNext;
        ppPrevNext = 0;
        pNext = 0;
    }

    float fCost;
    float fEstimate;
    Data pData;
    AStarNode* pParent;
    unsigned __int64 iKey;
    Edge spEdge;
    AStarNode** ppPrevNext;
    AStarNode* pNext;
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    T* New() { return new (Reserve()) T(); }

private:
    void* Reserve();
};

template <class Data, class Edge>
struct DefaultConstructNodeHelper
{
    AStarNode<Data, Edge>* CreateNode() const { return pArena->New(); }

    BSTObjectArena<AStarNode<Data, Edge>, BSTObjectArenaHeapAlloc, 512>* pArena;
};

template <class Key, class Value, class Entry, class Alloc, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
    bool GetAtImpl(const Key& arKey, Value& arValue) const;
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

template <class Data, class Edge, unsigned int N>
class AStarSearch
{
public:
    typedef AStarNode<Data, Edge> Node;

    struct MapEntry
    {
        unsigned __int64 key;
        Node* pNode;
    };

private:
    template <class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const Helper& arHelper, Node*& arpRetNode);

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
    BSTBTreePolicy<unsigned __int64, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> kNodeMap;
};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> BSPathingDoorPtr;

// src: PC_PDB_2019 0x1424fc920
template <>
template <>
CREATE_ASTARNODE_RESULT AStarSearch<const BSNavmeshInfo*, BSPathingDoorPtr, 22>::GetOrCreateAStarNode<DefaultConstructNodeHelper<const BSNavmeshInfo*, BSPathingDoorPtr> >(unsigned __int64 aiKey, float afCost, const DefaultConstructNodeHelper<const BSNavmeshInfo*, BSPathingDoorPtr>& arHelper, Node*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT eResult;
    if (kNodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = ASTARNODE_EXISTING_CHEAPER;
        }
        else
        {
            arpRetNode->Unlink();
            arpRetNode->fCost = afCost;
            eResult = ASTARNODE_UPDATED;
        }
    }
    else
    {
        arpRetNode = arHelper.CreateNode();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        kNodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = ASTARNODE_CREATED;
    }
    return eResult;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2

// @f4 0x1424fca10  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_BSNavmeshInfo {
struct BSIntrusiveRefCounted {
  long uiRefCount;
};
class BSPathingDoor : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingDoor();
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *p;
  BSTSmartPointer(const BSTSmartPointer &other) : p(other.p) {
    if (other.p)
      other.p->IncRef();
  }
  ~BSTSmartPointer() {
    T *object = p;
    if (object && !_InterlockedDecrement(&object->uiRefCount))
      delete object;
  }
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *,
                          const BSTArrayBase::IAllocatorFunctor &, unsigned,
                          unsigned, unsigned);
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  struct Functor {
    const void **table;
    Allocator *allocator;
  };

public:
  T *data() { return static_cast<T *>(this->pBuffer); }
  static __forceinline void destroy(T *items, unsigned n) {
    if (n) {
      size_t left = n;
      do {
        items->~T();
        ++items;
      } while (--left);
    }
  }
  __forceinline void clear() {
    if (data()) {
      destroy(data(), size);
      size = 0;
    }
  }
  void reserveExtra(unsigned n) {
    unsigned capacity = this->uiAllocSize, requested = this->size + n;
    if (requested > capacity) {
      Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
      BSTArrayBase_SetAllocSize(this, reinterpret_cast<IAllocatorFunctor &>(f), capacity,
                    requested, sizeof(T));
    }
  }
  void append(const T &item) {
    unsigned capacity = this->uiAllocSize;
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                  capacity, sizeof(T));
    f.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u) {
      T *slot = data() + i;
      if (slot)
        new (slot) T(item);
    }
  }
  void reverse() {
    if (size > 1) {
      for (unsigned i = 0, j = size - 1; i < j; ++i, --j) {
        T &a = data()[i];
        T &b = data()[j];
        swap(a, b);
      }
    }
  }

private:
  static void swap(const BSNavmeshInfo *&a, const BSNavmeshInfo *&b) {
    const BSNavmeshInfo *tmp = a;
    a = b;
    b = tmp;
  }
  template <class U, class Policy>
  static void swap(BSTSmartPointer<U, Policy> &a,
                   BSTSmartPointer<U, Policy> &b) {
    U *tmp = a.p;
    a.p = b.p;
    b.p = tmp;
  }
};
template <class T, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  T NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  const AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
template <class T, class Link, int bits> class AStarSearch {
public:
  template <class Allocator>
  void GetPathToNode(const AStarNode<T, Link> *apFinalNode,
                     BSTArray<T, Allocator> &arReturnArray,
                     BSTArray<Link, Allocator> &arReturnLinkArray);
};
typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
    DoorLink;
typedef const BSNavmeshInfo *NavLocation;
// src: PC_PDB_2019 0x1424fca10
template <>
template <>
void AStarSearch<NavLocation, DoorLink, 22>::GetPathToNode<
    BSScrapArrayAllocator>(
    const AStarNode<NavLocation, DoorLink> *apFinalNode,
    BSTArray<NavLocation, BSScrapArrayAllocator> &arReturnArray,
    BSTArray<DoorLink, BSScrapArrayAllocator> &arReturnLinkArray) {
  if (!apFinalNode)
    return;
  arReturnArray.clear();
  arReturnLinkArray.clear();
  arReturnArray.reserveExtra(32);
  arReturnLinkArray.reserveExtra(32);
  while (apFinalNode->pParentAStarNode) {
    arReturnArray.append(apFinalNode->NodeData);
    arReturnLinkArray.append(apFinalNode->ParentLink);
    apFinalNode = apFinalNode->pParentAStarNode;
  }
  arReturnArray.append(apFinalNode->NodeData);
  arReturnArray.reverse();
  arReturnLinkArray.reverse();
}
}   // namespace ns_AStarSearch_GetPathToNode_BSNavmeshInfo

// @f4 0x1424fcca0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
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
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmeshInfo(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSNavmeshInfo(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_BSNavmeshInfo(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_BSNavmeshInfo(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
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
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 84) {
    BSTBTreePolicy_ShiftRight_BSNavmeshInfo(apNode, last, count);
    putEntry(apNode, last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_BSNavmeshInfo(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmeshInfo(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_BSNavmeshInfo(apNode, last, 41);
      putEntry(apNode, last, accum);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), apNode->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               apNode->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmeshInfo(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_BSNavmeshInfo(right, 0, apNode, 43, distance - 1);
        putEntry(right, distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_BSNavmeshInfo(right, index, apNode, 42 + index, 42 - index);
    }
    apNode->count = 42;
    right->count = 42;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch

// @f4 0x1424fcfd0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2 {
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

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2(Pool* pool, Block** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    Block* base = *arpNode;
    Result accum;
    accum.third = 0;
    int count = 0;
    Item pvhid;
    pvhid.value = arPreviousValue;
    pvhid.count = 1;
    bool found = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(pool, base, &count, &accum, arKey, arValue, &pvhid, abRequireUnique);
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
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2

// @f4 0x1424fd0c0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo {
// BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2. The pool and its pages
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
    void BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* BSTObjectArenaHeapAlloc_Allocate(Pool* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo(void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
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
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2(this, &current, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo

// @f4 0x1424fd210  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSNavmeshInfo {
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

// src: PC_PDB_2019 0x1424fd210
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
}   // namespace ns_BSTBTreePolicy_Search_BSNavmeshInfo

// @f4 0x1424fd2b0  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_Search_BSNavmeshInfo {
// AStarSearch_Search_BSNavmeshInfo: 195 bytes.
// Stand-in for the object waited on; field names record the offsets used here.
struct WaitContext
{
    __int64 field000;               // +0x000
    __int64 field008;               // +0x008
    __int64 field010;               // +0x010
    __int64 field018;               // +0x018
    __int64 field020;               // +0x020
    __int64 field028;               // +0x028
    __int64 field030;               // +0x030
    __int64 field038;               // +0x038
    __int64 field040;               // +0x040
    __int64 field048;               // +0x048
    __int64 field050;               // +0x050
    __int64 field058;               // +0x058
    __int64 field060;               // +0x060
    __int64 field068;               // +0x068
    __int64 field070;               // +0x070
    __int64 field078;               // +0x078
    __int64 field080;               // +0x080
    __int64 field088;               // +0x088
    __int64 field090;               // +0x090
    __int64 field098;               // +0x098
    __int64 field0a0;               // +0x0a0
    __int64 field0a8;               // +0x0a8
    __int64 field0b0;               // +0x0b0
    __int64 field0b8;               // +0x0b8
    __int64 field0c0;               // +0x0c0
    __int64 field0c8;               // +0x0c8
    __int64 field0d0;               // +0x0d0
    __int64 field0d8;               // +0x0d8
    __int64 field0e0;               // +0x0e0
    __int64 field0e8;               // +0x0e8
    __int64 field0f0;               // +0x0f0
    __int64 field0f8;               // +0x0f8
    __int64 field100;               // +0x100
    __int64 field108;               // +0x108
    void*   pending;                // +0x110
    __int64 active;                 // +0x118
    __int64 field120;               // +0x120
    __int64 startTime;              // +0x128
    __int64 timeout;                // +0x130
    __int64 field138;               // +0x138
    __int64 field140;               // +0x140
    __int64 field148;               // +0x148
    __int64 field150;               // +0x150
    __int64 field158;               // +0x158
    __int64 field160;               // +0x160
    __int64 field168;               // +0x168
    __int64 field170;               // +0x170
    __int64 field178;               // +0x178
    __int64 field180;               // +0x180
    __int64 field188;               // +0x188
    __int64 field190;               // +0x190
    __int64 field198;               // +0x198
    __int64 field1a0;               // +0x1a0
    __int64 field1a8;               // +0x1a8
    __int64 field1b0;               // +0x1b0
    __int64 field1b8;               // +0x1b8
    __int64 field1c0;               // +0x1c0
    __int64 field1c8;               // +0x1c8
    __int64 field1d0;               // +0x1d0
    __int64 field1d8;               // +0x1d8
    __int64 field1e0;               // +0x1e0
    __int64 field1e8;               // +0x1e8
    __int64 field1f0;               // +0x1f0
    unsigned char state;            // +0x1f8
};

unsigned char BSPathManagerUtils_QIsTaskletThread(WaitContext* self);
void AStarSearch_BuildPathStart_BSNavmeshInfo(WaitContext* self);
__int64 BSPrecisionTimer_GetTimer();
bool AStarSearch_BuildPathStep_BSNavmeshInfo(WaitContext* self);
void AStarSearch_GetPathToNode_BSNavmeshInfo(WaitContext* self, void* item, void* a2, void* a3);

bool AStarSearch_Search_BSNavmeshInfo(WaitContext* self, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    bool flag = abReturnBestPathIfFailed;
    void* item = nullptr;
    self->state = BSPathManagerUtils_QIsTaskletThread(self);
    AStarSearch_BuildPathStart_BSNavmeshInfo(self);
    for (;;)
    {
        if (self->active == NVAPI_INACTIVE)
            break;
        if (self->timeout != 0 && BSPrecisionTimer_GetTimer() - self->startTime > self->timeout)
            break;
        if (!AStarSearch_BuildPathStep_BSNavmeshInfo(self))
            continue;
        item = self->pending;
        if (!item)
            break;
        flag = true;
        goto common;
    }
    if (flag)
    {
        item = self->pending;
        flag = false;
common:
        if (item != nullptr && self->active == NVAPI_INACTIVE)
            AStarSearch_GetPathToNode_BSNavmeshInfo(self, item, aReturnArray, aReturnLinkArray);
        return flag;
    }
    return false;
}
}   // namespace ns_AStarSearch_Search_BSNavmeshInfo

// @f4 0x1424fd390  bscore/bstbtree.h:251
struct RequestQueue;
struct RequestKey;
struct RequestData;
struct CompletionContext;

bool BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo(RequestQueue* queue, const RequestKey* key, const RequestData* data,
                   CompletionContext* completion, bool allowRetry);

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(RequestQueue* queue, const RequestKey* key, const RequestData* data,
                   CompletionContext* completion)
{
    return BSTBTreePolicy_InsertEntryAtRoot_BSNavmeshInfo(queue, key, data, completion, false);
}

// @f4 0x1424fd420  bspathfinding/astarqueue.h:77
extern "C" {
    void memset_2(void* dest, void* src, size_t count);
}

void* AStarQueue_ctor(void* self) {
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

// @f4 0x1424fd450  bspathfinding/astarsearch.h:281
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AStarSearch_ctor {
// The shared header's own switch: it declares the array base's constructor, which the game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424fd450 (function name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (members, Initialize with the body of the game's own copy 0x14000e110); the buffer union is not
// used here
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    uint64_t unknown008[0x1];
};

// src: PDB 1.10.155 (the buffer union, the constructor with the body of the game's own copy 0x14000d360); the union's
// byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, the constructor with the body of the game's own copy 0x14000d3e0)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base)
class AStarSearchBase : public BSIntrusiveRefCounted
{
};

// src: PDB 1.10.155 (Allocate and its parameter)
struct BSTObjectArenaHeapAlloc
{
    void* Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155 (base, members, the page type, the constructor with the body of the game's own copy 0x1424d3880)
template <class T, class PageAllocator, unsigned int PageItems>
class BSTObjectArena : protected PageAllocator
{
public:
    struct Page;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};


// src: PDB 1.10.155 (member, the constructor, as the game's own copy 0x1424d2fe0 builds it)
template <class SearchNode, class SearchLink, unsigned int ArenaItems>
class AStarNodeHeap
{
public:
    AStarNodeHeap() {}

private:
    BSTObjectArena<AStarNode<SearchNode, SearchLink>, BSTObjectArenaHeapAlloc, ArenaItems> Arena;
};

// src: PDB 1.10.155 (base, members, the node type and its members, the constructor with the body of the game's own copy
// 0x1424d37d0: the root node is allocated at once); the node holds as many entries as fit in a page, with one more child
// pointer than entries (the count's name is ours)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    static const unsigned int ENTRY_COUNT =
        (PageBytes - sizeof(void*) - sizeof(unsigned int)) / (sizeof(EntryType) + sizeof(void*));

    struct Node
    {
        EntryType Entries[ENTRY_COUNT];
        Node* pNodes[ENTRY_COUNT + 1];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(ENTRY_COUNT), pRoot(0), pAvailNodes(0)
    {
        Node* root = static_cast<Node*>(this->Allocate(PageBytes));
        root->uiUsedEntries = 0;
        root->pNodes[0] = 0;
        pRoot = root;
    }

private:    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (the traits of a map)
template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

// src: PDB 1.10.155 (bases, the default constructor, as the game's own copy 0x1424d3820 builds it)
template <class Traits, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    BSTHashMapBase() {}
};

// src: PDB 1.10.155 (base, the default constructor, as the game's own copy 0x1424d3770 builds it)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTree
    : public BSTHashMapBase<
          BSTHashMapTraits<KeyType, StoredType,
                           BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >,
          BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >
{
public:
    BSTBTree() {}
};

// src: PDB 1.10.155 (members, the constructor with the body of the game's own copy 0x1424d3000, Clear with the body of
// its copies (0x14078cc20))
template <class SearchNode, class SearchLink>
class AStarQueue
{
public:
    AStarQueue() : fMaxFitness(-1.0f) { Clear(); }

    void Clear() { memset(Buckets, 0, sizeof(Buckets)); }

private:
    float fMaxFitness;
    AStarNode<SearchNode, SearchLink>* Buckets[20];
};

// src: PDB 1.10.155 (members, the default constructor with the body of the game's own copy 0x1400e9b00)
class BSPrecisionTimer
{
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

private:
    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (base, members, the map entry type, the constructor, the virtual destructor and the two pure
// virtual functions in their slots); a private stand-in until include/ has it
template <class SearchNode, class SearchLink, unsigned int ConnectionCount>
class AStarSearch : public AStarSearchBase
{
public:
    struct MapEntry : protected BSTTuple<unsigned __int64, AStarNode<SearchNode, SearchLink>*>
    {
    };

    AStarSearch();
    virtual ~AStarSearch();

    virtual bool GetNodeConnections(const AStarNode<SearchNode, SearchLink>*,
                                    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount>&) = 0;
    virtual bool IsGoalNode(const AStarNode<SearchNode, SearchLink>*) = 0;

private:
    AStarNodeHeap<SearchNode, SearchLink, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<SearchNode, SearchLink>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<SearchNode, SearchLink> SearchQueue;
    AStarNode<SearchNode, SearchLink>* pBestNodeSoFar;
    AStarNode<SearchNode, SearchLink>* pLastSearchedNode;
    AStarNode<SearchNode, SearchLink>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount> ConnectedNodes;
    bool bIsRunningInTasklet;
};

class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer;

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for these node and link types. A new search: no nodes, an empty
// node map with its root node, an empty queue, no timer and no connections yet, not running in a tasklet.
template <>
AStarSearch<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 22>::AStarSearch()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), bIsRunningInTasklet(false)
{
}
}   // namespace ns_AStarSearch_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424fd530  bscore/BSTArray.inl:43
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTArray_ctor_BSNavmeshInfo_176(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0xb8);
    return self;
}

// @f4 0x1424fd560  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSNavmeshInfo {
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

PoolOwner* BSTBTree_ctor_BSNavmeshInfo(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_BSNavmeshInfo

// @f4 0x1424fd5c0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSNavmeshInfo {
// The allocation helper reserves a block of the given byte size for an owner.
void* BSTObjectArenaHeapAlloc_Allocate(void* owner, uint32_t size);

// Layout of the object being constructed.
struct ConstructedObject {
    int status;
    int kind;
    void* block;
    void* extension;
};

// The block returned by the allocation helper.
struct AllocatedBlock {
    uint8_t reservedBeforeLink[0x540];
    void* link;
    uint8_t reservedBeforeCount[0x7e8 - 0x540 - sizeof(void*)];
    int count;
};

// BSTBTreePolicy_ctor_BSNavmeshInfo: constructs an object and allocates its 0x800-byte block.
ConstructedObject* BSTBTreePolicy_ctor_BSNavmeshInfo(ConstructedObject* self)  // src: FUN_ placeholder (unknown real name)
{
    self->status = 0;
    self->block = nullptr;
    self->extension = nullptr;
    self->kind = 0x54;

    AllocatedBlock* block = static_cast<AllocatedBlock*>(BSTObjectArenaHeapAlloc_Allocate(self, 0x800));
    block->count = 0;
    block->link = nullptr;

    self->block = block;
    return self;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSNavmeshInfo

// @f4 0x1424fd610  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSNavmeshInfo {
struct BlockAllocator
{
    uint32_t flags;
    uint32_t heapTag;
};

struct WorkBlock
{
    uint8_t primaryStorage[0x540];
    void* pendingWork;
    uint8_t secondaryStorage[0x2a0];
    uint32_t pendingCount;
    uint8_t trailingStorage[0x14];

    WorkBlock() throw()
    {
        pendingCount = 0;
        pendingWork = 0;
    }
};

void* BSTObjectArenaHeapAlloc_Allocate(BlockAllocator* allocator, uint32_t size);

struct WorkBuffer
{
    void* owner;
    struct Storage
    {
        BlockAllocator allocator;
        WorkBlock* block;
        void* overflow;

        Storage()
        {
            allocator.heapTag = 0x54;
            allocator.flags = 0;
            block = 0;
            overflow = 0;
            WorkBlock* memory = static_cast<WorkBlock*>(BSTObjectArenaHeapAlloc_Allocate(&allocator, sizeof(WorkBlock)));
            memory->WorkBlock::WorkBlock();
            block = memory;
        }
    } storage;

    WorkBuffer* BSTHashMapBase_ctor_BSNavmeshInfo();
};

WorkBuffer* WorkBuffer::BSTHashMapBase_ctor_BSNavmeshInfo()
{
    storage.Storage::Storage();
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSNavmeshInfo

// @f4 0x1424fd690  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSNavmeshInfo {
void BSTArrayBase_ctor(BSTArrayBase* base); // constructor

struct Object
{
    Object* BSTSmallArray_ctor_BSNavmeshInfo();

    uint32_t     flags; // 0x00
    uint8_t      unk04[0xB4];
    BSTArrayBase base;  // 0xB8
};

// Constructor: sets the top flag bit and builds the array base.
Object* Object::BSTSmallArray_ctor_BSNavmeshInfo()
{
    flags = 0x80000000;
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTSmallArray_ctor_BSNavmeshInfo

// @f4 0x1424fd7d0  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTBTreePolicy_dtor_BSNavmeshInfo(void* self);
extern "C" void BSTObjectArena_dtor_BSNavmeshInfo(void* self);
extern "C" void* AStarSearch_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x130];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0xb0];
    uint32_t unk1f8;
};

extern "C" void AStarSearch_dtor(Cls* self)
{
    self->vtable = &AStarSearch_vftable;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0xb8) = 0;
    }
    BSTArrayBase_dtor(rbx + 0xb8);
    BSTBTreePolicy_dtor_BSNavmeshInfo(reinterpret_cast<uint8_t*>(self) + 0x50);
    BSTObjectArena_dtor_BSNavmeshInfo(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace ns_AStarSearch_dtor

// @f4 0x1424fd840  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPathingDoor_176 {
// BSTArray_dtor_BSPathingDoor_176: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_dtor_BSPathingDoor_176();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray::BSTArray_dtor_BSPathingDoor_176()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BSPathingDoor_176

// @f4 0x1424fd890  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSNavmeshInfo {
struct Tag
{
};

struct Pool;

struct Block
{
    char pad[0x540];
    void* items[0x54];      // 0x540
    char pad2[0x7e8 - 0x540 - 0x54 * 8];
    uint32_t count;         // 0x7e8
};

struct Item;

struct Pool
{
    uint32_t state;         // 0x00
    int32_t total;          // 0x04
    Block* current;   // 0x08
    Block* freeList;  // 0x10

    void BSTBTreePolicy_ClearNode_BSNavmeshInfo(void** item, Tag* tag, bool flag);
    void BSTObjectArenaHeapAlloc_Deallocate(Block* block);
    void BSTBTreePolicy_dtor_BSNavmeshInfo();
};


void Pool::BSTBTreePolicy_dtor_BSNavmeshInfo()
{
    Block*& cur = current;
    Block* block = cur;
    if (block)
    {
        Tag tag;
        uint32_t n = block->count;
        if (n != 0)
        {
            void** item = block->items;
            do
            {
                BSTBTreePolicy_ClearNode_BSNavmeshInfo(item, &tag, true);
                ++item;
                --n;
            } while (n != 0);
            BSTBTreePolicy_ClearNode_BSNavmeshInfo(item, &tag, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(block);
        total -= 0x54;
    }
    cur = 0;
    Block* node = freeList;
    while (node)
    {
        Block* b = node;
        node = *(Block**)&node->items[0];
        BSTObjectArenaHeapAlloc_Deallocate(b);
    }
    state = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSNavmeshInfo

// @f4 0x1424fd950  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSNavmeshInfo {
struct BSPathingDoor {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem {
    uint64_t leadData[2];
    BSPathingDoor* ptr;
    uint64_t tailData[4];
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[512];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSNavmeshInfo

// @f4 0x1424fda70
namespace ns_BSTSmallArray_dtor_BSNavmeshInfo {
// BSTSmallArray_dtor_BSNavmeshInfo: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_dtor_BSNavmeshInfo();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray::BSTSmallArray_dtor_BSNavmeshInfo()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_dtor_BSNavmeshInfo

// @f4 0x1424fdb50
namespace ns_AStarNode_scalar_deleting_dtor_BSNavmeshInfo {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSPathingDoor {
    void** vtable;
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x10];
    BSPathingDoor* ref;
};

extern "C" Cls* AStarNode_scalar_deleting_dtor_BSNavmeshInfo(Cls* self, uint32_t flags)
{
    BSPathingDoor* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(BSPathingDoor*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_AStarNode_scalar_deleting_dtor_BSNavmeshInfo

// @f4 0x1424fdbc0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void AStarSearch_dtor(void*, int);

void* AStarSearch_scalar_deleting_dtor_BSNavmeshInfo(void* apArg1, int apArg2)
{
    AStarSearch_dtor(apArg1, apArg2);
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

// @f4 0x1424fdc20
namespace ns_BSNavmeshInfoSearch_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void AStarSearch_dtor(void* object);

// src: RTTI (BSNavmeshInfoSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshInfoSearch
{
public:
	virtual ~BSNavmeshInfoSearch() { AStarSearch_dtor(this); }

	void* BSNavmeshInfoSearch_scalar_deleting_dtor(unsigned int flags);
};

void* BSNavmeshInfoSearch::BSNavmeshInfoSearch_scalar_deleting_dtor(unsigned int flags)
{
	this->BSNavmeshInfoSearch::~BSNavmeshInfoSearch();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSNavmeshInfoSearch_scalar_deleting_dtor

// @f4 0x1424fdc80
namespace ns_BSPrecomputedNavmeshInfoSearch_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void AStarSearch_dtor(void* object);

// src: RTTI (BSNavmeshInfoSearch, vtable slot 0 is its scalar deleting destructor)
class BSNavmeshInfoSearch
{
public:
	virtual ~BSNavmeshInfoSearch() { AStarSearch_dtor(this); }

	void* BSPrecomputedNavmeshInfoSearch_scalar_deleting_dtor(unsigned int flags);
};

void* BSNavmeshInfoSearch::BSPrecomputedNavmeshInfoSearch_scalar_deleting_dtor(unsigned int flags)
{
	this->BSNavmeshInfoSearch::~BSNavmeshInfoSearch();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPrecomputedNavmeshInfoSearch_scalar_deleting_dtor

// @f4 0x1424fdd60  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_AddNode {
struct SortedNode
{
	float        start;     // 00
	float        length;    // 04
	uint8_t      unk08[0x20];
	SortedNode** prevSlot;  // 28
	SortedNode*  next;      // 30
};

class BucketedList
{
public:
	void AStarQueue_AddNode(SortedNode* a_node);

	float       maxKey;       // 00
	uint32_t    pad04;        // 04
	SortedNode* buckets[20];  // 08
};

void BucketedList::AStarQueue_AddNode(SortedNode* apNode)
{
	float key = apNode->length + apNode->start;
	uint32_t index;
	if (key >= maxKey) {
		index = 19;
	} else {
		index = static_cast<uint32_t>(key * 19.0f / maxKey);
	}
	SortedNode** slot = &buckets[index];
	while (*slot && !((*slot)->length + (*slot)->start >= key))
		slot = &(*slot)->next;
	if (*slot)
		(*slot)->prevSlot = &apNode->next;
	SortedNode* first = *slot;
	apNode->prevSlot = slot;
	apNode->next = first;
	*slot = apNode;
}
}   // namespace ns_AStarQueue_AddNode

// @f4 0x1424fdde0  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_AddNode {
template <class T, class P> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

enum CREATE_ASTARNODE_RESULT
{
    CREATE_ASTARNODE_CREATED = 0,
    CREATE_ASTARNODE_EXISTING = 1,
    CREATE_ASTARNODE_FAILED = 2
};

template <class L, class E>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
};

template <class L, class E>
struct CopyConstructNodeHelper
{
    void* pHeap;
    const L* pData;
};

template <class L, class E>
class AStarQueue
{
public:
    void AddNode(AStarNode<L, E>* apNode);
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarNode<L, E>* AddNode(unsigned __int64 aiKey, const L& aNodeData, float afCost, float afHeuristic);

    char pad[0x10];
    char NodeHeap[0x40];
    char AStarNodeMap[0x18];
    AStarQueue<L, E> SearchQueue;

private:
    template <class H>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64 aiKey, float afCost, const H& aHelper, AStarNode<L, E>*& aNode);

};

typedef BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> DoorPtr;

// src: PC_PDB_2019 0x1424fdde0
template <>
AStarNode<const BSNavmeshInfo*, DoorPtr>* AStarSearch<const BSNavmeshInfo*, DoorPtr, 22>::AddNode(
    unsigned __int64 aiKey, const BSNavmeshInfo* const& aNodeData, float afCost, float afHeuristic)
{
    AStarNode<const BSNavmeshInfo*, DoorPtr>* pastarNode = 0;
    CopyConstructNodeHelper<const BSNavmeshInfo*, DoorPtr> helper = { NodeHeap, &aNodeData };
    switch (GetOrCreateAStarNode(aiKey, afCost, helper, pastarNode))
    {
    case CREATE_ASTARNODE_CREATED:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case CREATE_ASTARNODE_EXISTING:
        break;
    case CREATE_ASTARNODE_FAILED:
        return 0;
    default:
        return 0;
    }
    return pastarNode;
}
}   // namespace ns_AStarSearch_AddNode

// @f4 0x1424fde60  bspathfinding/astarsearch.h:312
void AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2(void* object, void* first, void* second, float start, float value);

// Calls AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2 with a start of 0 and the value it is given, the other arguments unchanged.
void AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch(void* object, void* first, void* second, float value)
{
    AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2(object, first, second, 0.0f, value);
}

// @f4 0x1424fde80  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2 {
// addr: 0x14077ee30
// src: PC_PDB_2019 0x14077ee30
// src: reasoned layout
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddStartNode

struct AStarNode {
    float fCost;
    float fHeuristic;
};

struct CopyConstructNodeHelper {
    void* pHeap;
    const void* pNodeData;
};

struct LocalAStarSearch {
    char pad0[0x10];
    char kNodeHeap[0x58];
    char kQueue[0xb8];
    AStarNode* pStartNode;
};

enum CREATE_ASTARNODE_RESULT { CAR_CREATED = 0, CAR_EXISTING = 1, CAR_FAILED = 2 };

extern "C" CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch(LocalAStarSearch*, unsigned long long, float, const CopyConstructNodeHelper&, AStarNode*&);
extern "C" void AStarQueue_AddNode(void*, AStarNode*);

AStarNode* AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2(LocalAStarSearch* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode* pNode = 0;
    CopyConstructNodeHelper kHelper;
    kHelper.pHeap = self->kNodeHeap;
    kHelper.pNodeData = aNodeData;
    AStarNode* pResult;
    switch (AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch(self, aiKey, afCost, kHelper, pNode)) {
    case CAR_CREATED:
        pNode->fHeuristic = afHeuristic;
        AStarQueue_AddNode(self->kQueue, pNode);
        pResult = pNode;
        break;
    case CAR_EXISTING:
        pResult = pNode;
        break;
    case CAR_FAILED:
        pResult = 0;
        break;
    default:
        pResult = 0;
        break;
    }
    if (!self->pStartNode) {
        self->pStartNode = pResult;
    }
    return pResult;
}
}   // namespace ns_AStarSearch_AddStartNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2

// @f4 0x1424fdf50  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmeshInfo {
struct EntryExtension;

struct EntryAttributes
{
    uint32_t words[4];
};

struct EntryTable
{
    EntryAttributes attributes[84];
    EntryExtension* extensions[85];
};

struct EntryView
{
    EntryAttributes attributes;
    EntryExtension* extension;
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmeshInfo(EntryView* output, const EntryTable* apNode, uint32_t auiIndex)
{
    memcpy_s(&output->attributes, sizeof(EntryAttributes), &apNode->attributes[auiIndex], sizeof(EntryAttributes));
    output->extension = apNode->extensions[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmeshInfo

// @f4 0x1424fdfa0  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_AStarNode_BSNavmeshInfo_BSTSmartPointer_BSNavmeshInfoSearch_2 {
void* BSTObjectArena_Reserve_BSNavmeshInfo(void* pool);

struct Block {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return BSTObjectArena_Reserve_BSNavmeshInfo(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Takes a block from the pool (BSTObjectArena_Reserve_BSNavmeshInfo) and clears its fields (all but the one at +0x8); returns the block or null.
Block* BSTObjectArena_Allocate_BSNavmeshInfo(void* pool)
{
    return new (pool) Block;
}
}   // namespace ns_BSTObjectArena_Allocate_AStarNode_BSNavmeshInfo_BSTSmartPointer_BSNavmeshInfoSearch_2

// @f4 0x1424fdfe0  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_AllocateNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch {
class BSNavmeshInfo;
class BSPathingDoor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pObject(0) {}
    T* pObject;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    template <class N2, class E2, int S2> friend class AStarNodeHeap;
    void* Reserve() throw();
};

typedef AStarNode<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> > LocalNode;

template <class N, class E, int S>
class AStarNodeHeap
{
public:
    typedef AStarNode<N, E> Node;
    Node* AllocateNode(const N& arNodeData) throw();

    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, S> arena;
};

// src: PC_PDB_2019 0x1424fdfe0
template <>
LocalNode* AStarNodeHeap<const BSNavmeshInfo*, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, 512>::AllocateNode(const BSNavmeshInfo* const& arNodeData) throw()
{
    void* memory = arena.Reserve();
    return memory ? new (memory) LocalNode(arNodeData) : 0;
}
}   // namespace ns_AStarNodeHeap_AllocateNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch

// @f4 0x1424fe030  bspathfinding/astarnodeheap.h:93
namespace ns_AStarNodeHeap_AllocateNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2 {
void* BSTObjectArena_Reserve_BSNavmeshInfo(void* pool);

struct Block {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return BSTObjectArena_Reserve_BSNavmeshInfo(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Gets a block from the pool with BSTObjectArena_Reserve_BSNavmeshInfo and resets its fields, leaving +0x8 alone; returns the block or null.
Block* AStarNodeHeap_AllocateNode_BSNavmeshInfo(void* pool)
{
    return new (pool) Block;
}
}   // namespace ns_AStarNodeHeap_AllocateNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2

// @f4 0x1424fe070  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BuildNodePath_BSNavmeshInfo {
struct Result;

// Polls a pending operation until it completes or times out.
struct PendingRequest
{
    uint8_t unk000[0x110];
    Result* result;       // 0x110
    void* connection;     // 0x118
    uint8_t unk120[0x8];
    int64_t startTime;    // 0x128
    int64_t timeout;      // 0x130, zero waits forever

    Result* AStarSearch_BuildNodePath_BSNavmeshInfo();
};

int64_t BSPrecisionTimer_GetTimer();
void AStarSearch_BuildPathStart_BSNavmeshInfo(PendingRequest* request);
bool AStarSearch_BuildPathStep_BSNavmeshInfo(PendingRequest* request);

// Starts the request and polls it; returns the result, or null when the connection drops or the timeout passes.
Result* PendingRequest::AStarSearch_BuildNodePath_BSNavmeshInfo()
{
    AStarSearch_BuildPathStart_BSNavmeshInfo(this);
    do
    {
        if (!connection)
            return 0;
        if (timeout && BSPrecisionTimer_GetTimer() - startTime > timeout)
            return 0;
    } while (!AStarSearch_BuildPathStep_BSNavmeshInfo(this));
    return result;
}
}   // namespace ns_AStarSearch_BuildNodePath_BSNavmeshInfo

// @f4 0x1424fe0d0  bspathfinding/astarsearch.h:502
namespace ns_AStarSearch_BuildPathStart_BSNavmeshInfo {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x28];
    void* prev;
    AStarNode* next;
};

struct LocalAStarSearch {
    char pad00[0x70];
    AStarNode* buckets[20];
    AStarNode* current;
    AStarNode* start;
};

void AStarSearch_BuildPathStart_BSNavmeshInfo(LocalAStarSearch* self) {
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
}   // namespace ns_AStarSearch_BuildPathStart_BSNavmeshInfo

// @f4 0x1424fe310  bspathfinding/astarsearch.h:237
namespace ns_AStarSearch_CheckSearchTimer_BSNavmeshInfo {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool AStarSearch_CheckSearchTimer_BSNavmeshInfo(AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AStarSearch_CheckSearchTimer_BSNavmeshInfo

// @f4 0x1424fe350  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPathingDoor_176 {
// BSTArray_Clear_BSNavmeshInfo_176: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
};

struct SmallArray {
    void BSTArray_Clear_BSNavmeshInfo_176(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // B8
};

void SmallArray::BSTArray_Clear_BSNavmeshInfo_176(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPathingDoor_176

// @f4 0x1424fe390  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSNavmeshInfo {
struct BSPathingDoor {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem {
    uint64_t leadData[2];
    BSPathingDoor* ptr;
    uint64_t tailData[4];
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[512];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSNavmeshInfo

// @f4 0x1424fe4e0  bscore/BSTObjectArena.h:346
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct StackEntry {
    uint8_t unk00[0x10];
    NiRefObject* object;
    uint8_t unk18[0x20];
};

struct EntryStack {
    void BSTObjectArena_RemoveHeadPage_BSNavmeshInfo(bool flag);
    void BSTObjectArena_ClearFront_BSNavmeshInfo(bool flag);

    StackEntry* base;
    uint8_t unk08[0x20];
    StackEntry* top;
    int32_t depth;
};

// Pops the top entry.
void EntryStack::BSTObjectArena_ClearFront_BSNavmeshInfo(bool flag) {
    NiRefObject* object = top->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
    ++top;
    if (top >= base + 0x200) {
        BSTObjectArena_RemoveHeadPage_BSNavmeshInfo(flag);
    }
    --depth;
}

// @f4 0x1424fe590  bspathfinding/astarsearch.h:666
namespace ns_DefaultConstructNodeHelper_Create_BSNavmeshInfo {
void* BSTObjectArena_Reserve_BSNavmeshInfo(void* pool);

struct Block {
    void* first;
    void* unused8;
    void* second;
    void* third;
    void* fourth;
    void* fifth;
    void* sixth;

    Block() : first(0), second(0), third(0), fourth(0), fifth(0), sixth(0)
    {
    }
    static void* operator new(size_t, void* pool) throw()
    {
        return BSTObjectArena_Reserve_BSNavmeshInfo(pool);
    }
    static void operator delete(void*, void*)
    {
    }
};

// Takes a block from the owner's pool (its first field) and clears its fields except +0x8; returns the block or null.
Block* DefaultConstructNodeHelper_Create_BSNavmeshInfo(void** owner)
{
    return new (*owner) Block;
}
}   // namespace ns_DefaultConstructNodeHelper_Create_BSNavmeshInfo

// @f4 0x1424fe5f0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSNavmeshInfo {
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
bool BSTBTreePolicy_GetAtImpl_BSNavmeshInfo(const BTreeMap* map, const uint64_t& arKey, uint64_t& arValue)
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
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSNavmeshInfo

// @f4 0x1424fe6f0  bspathfinding/astarsearch.h:719
void AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2(void* object, void* first, void* second, void** member, void* third);

// Calls AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2 with the address of a local holding the object's member at +0x10.
void AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_3(char* object, void* first, void* second, void* third)
{
    void* member = object + 0x10;
    AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_2(object, first, second, &member, third);
}

// @f4 0x1424fe720  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_4 {
// Identifies the path agent being handed to the tracking helper.
struct AgentContext {
    void* node;
    void* agent;
};

// Helper in another unit of the movement module.
extern "C" int AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch(void* owner, void* path, float radius, const AgentContext& context, void* request);

// src: reasoned name from the neighbouring MovementPathManagerArbiter::RemoveAgent (modding community)
class IMovementState;
struct MovementPathManagerArbiter {
    void* field0;
    void* field8;
    IMovementState* pMovementState;

    int TrackAgent(void* path, float radius, void* agent, void* request);
};

int MovementPathManagerArbiter::TrackAgent(void* aiKey, float afCost, void* arNodeData, void* arpRetNode) {
    AgentContext constructNodeHelper;
    constructNodeHelper.node = &this->pMovementState;
    constructNodeHelper.agent = arNodeData;
    return AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch(this, aiKey, afCost, constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSNavmeshInfo_BSTSmartPointer_BSPathingDoor_BSNavmeshInfoSearch_4

// @f4 0x1424fe760  bspathfinding/BSNavmeshInfo.h:109
namespace ns_BSNavmeshInfo_IsAttached {
// Answers a yes/no question.  src: reasoned name
struct BSPathingCell {
    virtual void Unknown00();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x50.  src: reasoned name
struct BSNavmeshInfo {
    char unknown000[0x50];
    BSPathingCell* part;

    bool BSNavmeshInfo_IsAttached() const;
};

// True when there is a part and it says yes.
bool BSNavmeshInfo::BSNavmeshInfo_IsAttached() const
{
    return part && part->Check();
}
}   // namespace ns_BSNavmeshInfo_IsAttached

// @f4 0x1424fe790  bspathfinding/BSPathingLocation.h:138
namespace ns_BSPathingLocation_IsAttached {
// Answers a yes/no question.  src: reasoned name
struct BSPathingCell {
    virtual void Unknown00();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual bool Check() = 0;  // vtable +0x48
};

// An object with an optional part at +0x20.  src: reasoned name
struct BSPathingLocation {
    char unknown000[0x20];
    BSPathingCell* part;

    bool BSPathingLocation_IsAttached() const;
};

// True when there is a part and it says yes.
bool BSPathingLocation::BSPathingLocation_IsAttached() const
{
    return part && part->Check();
}
}   // namespace ns_BSPathingLocation_IsAttached

// @f4 0x1424fe7d0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSNavmeshInfo {
// BSTBTreePolicy_MoveToNode_BSNavmeshInfo: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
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

void BSTBTreePolicy_MoveToNode_BSNavmeshInfo(Store* apDestNode, uint32_t auiDestIndex, const Store* apSourceNode, uint32_t auiSourceIndex,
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
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSNavmeshInfo

// @f4 0x1424fe870  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSNavmeshInfo {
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

Object* BSTBTreePolicy_NewNode_BSNavmeshInfo(Container* container)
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
}   // namespace ns_BSTBTreePolicy_NewNode_BSNavmeshInfo

// @f4 0x1424fe9d0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmeshInfo {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x7000];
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
void BSTObjectArena_RemoveHeadPage_BSNavmeshInfo(Queue* q, bool abFreeMemory) {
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmeshInfo

// @f4 0x1424fea80  bscore/BSTObjectArena.h:72
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_Reserve_BSNavmeshInfo(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 28672) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 28672);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 28680);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 28672) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 28672;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 56;
    return res;
}

// @f4 0x1424feb40  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2 {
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

struct Tree;
void* BSTObjectArenaHeapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const TreeKey& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2(Tree* tree, const TreeKey& arKey, const uint64_t& arValue) {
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
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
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
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSNavmeshInfo_BSNavmeshInfoSearch_2

// @f4 0x1424fed40  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSNavmeshInfo {
// One 16-byte entry.
struct SlotEntry
{
    uint64_t data[2];
};

// Two parallel tables: 16-byte entries and a word per entry.
struct ParallelTables
{
    SlotEntry entries[84];  // 0x000
    uint64_t header;        // 0x540
    uint64_t words[84];     // 0x548

    void BSTBTreePolicy_ShiftRight_BSNavmeshInfo(uint32_t first, uint32_t last);
};

// Moves the entries in [first, last) up one place in both tables, freeing slot first.
void ParallelTables::BSTBTreePolicy_ShiftRight_BSNavmeshInfo(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count)
    {
        memmove_s(entries + auiStart + 1, count * sizeof(SlotEntry), entries + auiStart, count * sizeof(SlotEntry));
        memmove_s(words + auiStart + 1, count * sizeof(uint64_t), words + auiStart, count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSNavmeshInfo

// @f4 0x142b3a6b0  bscore/bscoremath.h:47
extern float DEG_1_BSNavmeshInfoSearch;
extern float real_41700000;
extern float DEG_15_BSNavmeshInfoSearch;

void init_DEG_15_BSNavmeshInfoSearch()
{
	DEG_15_BSNavmeshInfoSearch = real_41700000 * DEG_1_BSNavmeshInfoSearch;
}

// @f4 0x142b3a6d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSNavmeshInfoSearch;
extern float DEG_1_BSNavmeshInfoSearch;

void init_DEG_1_BSNavmeshInfoSearch()
{
    DEG_1_BSNavmeshInfoSearch = DEG_TO_RAD_BSNavmeshInfoSearch;
}

// @f4 0x142b3a750  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSNavmeshInfoSearch;
extern float fMaxAngleToConsiderForwardC_BSNavmeshInfoSearch;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSNavmeshInfoSearch()
{
    fMaxAngleToConsiderForwardC_BSNavmeshInfoSearch = DEG_15_BSNavmeshInfoSearch;
}

// @f4 0x142b3a7e0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSNavmeshInfoSearch;
extern float fSmallAngleS_BSNavmeshInfoSearch;

void init_Movement_Constants_fSmallAngleS_BSNavmeshInfoSearch()
{
    fSmallAngleS_BSNavmeshInfoSearch = DEG_1_BSNavmeshInfoSearch;
}

// @f4 0x142b3a800  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSNavmeshInfoSearch;
extern float fSmallAngleSpeedS_BSNavmeshInfoSearch;

void init_Movement_Constants_fSmallAngleSpeedS_BSNavmeshInfoSearch()
{
    fSmallAngleSpeedS_BSNavmeshInfoSearch = DEG_1_BSNavmeshInfoSearch;
}
