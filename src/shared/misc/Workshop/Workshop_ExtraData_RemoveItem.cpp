#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "Workshop_ExtraData.h"
#include "BSScrapArray.h"
#include "PowerUtils_GridConnection.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    T *value;
    Iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const Iterator &other) const { return value != other.value; }
    Iterator &operator++() {
      ++value;
      return *this;
    }
  };
  bool empty() const { return !size; }
  T *entries() const { return static_cast<T *>(data); }
  Iterator begin() const {
    T *p = entries();
    if (empty())
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p;
    if (empty())
      p = 0;
    else
      p = entries() + size;
    return p;
  }
};
typedef BSScrapArray<PowerUtils::GridConnection> ConnectionArray;
typedef BSTArray<unsigned, BSTArrayHeapAllocator> FormArray;

struct RefSet;
namespace PowerUtils {
struct ConnectionSet {
  void *header;
  struct Table {
    unsigned flags, capacity, freeCount, freeIndex;
    void *sentinel, *allocator, *entries;
  } table;
};
struct GridAdjacencyMapNode {
  unsigned formID;
  ConnectionSet *node;
};
struct Slot : GridAdjacencyMapNode {
  Slot *next;
};
struct GridTable {
  unsigned flags, capacity, freeCount, freeIndex;
  Slot *sentinel;
  void *allocator;
  Slot *slots;
};
class PowerGrid {
public:
  void *header;
  GridTable AdjacencyMap;
  FormArray LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;
  bool ContainsNode(TESObjectREFR *);
};
} // namespace PowerUtils
using PowerUtils::PowerGrid;
typedef BSTArray<PowerGrid *, BSTArrayHeapAllocator> PowerGrids;
struct GridIteratorBase {
  ~GridIteratorBase() {}
};

struct GridIterator : GridIteratorBase {
  PowerGrid **value;
  GridIterator(PowerGrid **p) : value(p) {}
  PowerGrid *operator*() const { return *value; }
  bool operator!=(const GridIterator &other) const { return value != other.value; }
  GridIterator &operator++() {
    ++value;
    return *this;
  }
};
static inline bool Empty(const PowerGrids &grids) { return grids.size == 0; }
static inline GridIterator begin(const PowerGrids &grids) {
  return Empty(grids) ? 0 : static_cast<PowerGrid **>(grids.data);
}
static inline GridIterator end(const PowerGrids &grids) {
  return Empty(grids) ? 0 : static_cast<PowerGrid **>(grids.data) + grids.size;
}
struct FormIterator : GridIteratorBase {
  unsigned *value;
  FormIterator(unsigned *p) : value(p) {}
  unsigned operator*() const { return *value; }
  bool operator!=(const FormIterator &other) const { return value != other.value; }
  FormIterator &operator++() {
    ++value;
    return *this;
  }
};
static inline bool Empty(const FormArray &grids) { return grids.size == 0; }
static inline FormIterator begin(const FormArray &grids) {
  return Empty(grids) ? 0 : static_cast<unsigned *>(grids.data);
}
static inline FormIterator end(const FormArray &grids) {
  return Empty(grids) ? 0 : static_cast<unsigned *>(grids.data) + grids.size;
}
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned int auiSize);
extern class TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
// Both key and value refer to the same reference in the set.
extern bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(RefSet *self, class TESObjectREFR *const &arKey,
                          class TESObjectREFR *const &arValue);
struct Node {
  TESObjectREFR *keys[6];
  Node *children[7];
  unsigned size;
};

// The two trees call the same policy destructor on their headers.
extern void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(RefSet *);
struct RefSet : BSTObjectArenaScrapAlloc {
  unsigned uiActiveEntry, uiAllocatedSize;
  Node *root, *freeNodes;
  RefSet() {
    uiActiveEntry = 0;
    uiAllocatedSize = 6;
    root = 0;
    freeNodes = 0;
    Node *node = static_cast<Node *>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
    node->size = 0;
    node->children[0] = 0;
    root = node;
  }
  ~RefSet() { BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(this); }
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
extern void BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(PowerUtils::ConnectionSet::Table *, ConnectionArray **const &);
// The second argument points to the powered set header.
extern bool PowerUtils_PowerGrid_GatherPowered(PowerGrid *, RefSet &, TESObjectREFR const *, bool);
extern void BSTBTreePolicy_IterateNode_lambda_e509066e(Node *, PowerUtils::PowerGrid **const &);
struct Difference {
  RefSet *set;
  TESObjectREFR **changed;
};
extern void BSTBTreePolicy_IterateNode_lambda_da5f5823(Node *, Difference *const &);
extern void BSTBTreePolicy_IterateNode_lambda_7d192be0(Node *, Difference *const &);
extern void TerminalUtils_EstablishTerminalLinks(TESObjectREFR &);
#include <functional>
struct Callback;
struct CallbackTable {
  void *base[2];
  int (*invoke)(Callback *, PowerUtils::GridAdjacencyMapNode &);
  void *targetType;
  void (*destroy)(Callback *, bool);
};
// The adjacency visitor stores its callable in the local buffer.
extern CallbackTable std_Func_impl_vftable_lambda_e0e04721;
struct Callback {
  CallbackTable *table;
  void *storage[2];
  Callback *active;
};
static inline bool IsEmpty(PowerUtils::Slot *p, PowerUtils::Slot *end) {
  return p < end && !p->next;
}
static inline void Clear(FormArray &a) {
  if (a.data) {
    a.Deallocate();
    a.size = 0;
  }
}
static inline bool findNode(PowerUtils::PowerGrid *grid, unsigned id,
                            PowerUtils::ConnectionSet *&out) {
  using namespace PowerUtils;
  unsigned hash;
  BSCRC32_GenerateCRC_2(hash, id, 0);
  Slot *found = 0;
  if (grid->AdjacencyMap.slots) {
    Slot *slot = grid->AdjacencyMap.slots + (hash & (grid->AdjacencyMap.capacity - 1));
    if (slot && slot->next) {
      do {
        if (slot->formID == id) {
          found = slot;
          break;
        }
        slot = slot->next;
      } while (slot && slot != grid->AdjacencyMap.sentinel);
    }
  }
  bool hit = found != 0;
  if (hit)
    out = found->node;
  return hit;
}
// src: PC_PDB_2019 0x1401f69c0
void Workshop::ExtraData::RemoveItem(TESObjectREFR &arRefr) {
  using namespace PowerUtils;
  RefSet poweredSetBefore, poweredSetAfter;
  PowerGrid *containing = 0;
  for (PowerGrid *grid : PowerGridA) {
    if (!containing && grid && grid->ContainsNode(&arRefr))
      containing = grid;
    if (!grid)
      continue;
    for (unsigned id : grid->CurrentlyPoweredA) {
      TESObjectREFR *ref = static_cast<TESObjectREFR *>(TESForm_GetFormByNumericID(id));
      if (ref)
        BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(&poweredSetBefore, ref, ref);
    }
  }
  if (containing) {
    ConnectionArray adjacentAndConnectionA;
    ConnectionSet *found;
    if (findNode(containing, arRefr.GetFormID(), found) && found) {
      ConnectionArray *output = &adjacentAndConnectionA;
      ConnectionArray **visitor = &output;
      BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(&found->table, visitor);
    }
    for (const GridConnection &connection : adjacentAndConnectionA) {
      TESObjectREFR *wire = static_cast<TESObjectREFR *>(TESForm_GetFormByNumericID(connection.uiConnector));
      TESObjectREFR *other = static_cast<TESObjectREFR *>(TESForm_GetFormByNumericID(connection.uiConnection));
      if (other)
        RemoveConnection(arRefr, *other, wire, false);
    }
  }
  for (PowerGrid *grid : PowerGridA) {
    if (!grid)
      continue;
    {
      Callback callback;
      callback.table = &std_Func_impl_vftable_lambda_e0e04721;
      callback.active = &callback;
      Slot *first = 0, *limit = 0;
      if (grid->AdjacencyMap.slots) {
        first = grid->AdjacencyMap.slots;
        limit = first + grid->AdjacencyMap.capacity;
        while (IsEmpty(first, limit))
          ++first;
      }
      Slot *endSlot =
          grid->AdjacencyMap.slots ? grid->AdjacencyMap.slots + grid->AdjacencyMap.capacity : 0;
      int result = 1;
      while (first != endSlot && result == 1) {
        GridAdjacencyMapNode entry = {first->formID, first->node};
        if (!callback.active)
          std::_Xbad_function_call();
        result = callback.active->table->invoke(callback.active, entry);
        do {
          ++first;
        } while (first < limit && !first->next);
      }
      if (callback.active)
        callback.active->table->destroy(callback.active, callback.active != &callback);
    }
    PowerUtils_PowerGrid_GatherPowered(grid, poweredSetAfter, 0, false);
    Clear(grid->CurrentlyPoweredA);
    PowerGrid *visited = grid;
    PowerGrid **visitor = &visited;
    if (poweredSetAfter.root)
      BSTBTreePolicy_IterateNode_lambda_e509066e(poweredSetAfter.root, visitor);
  }
  {
    TESObjectREFR *changed = 0;
    {
      Difference compare = {&poweredSetAfter, &changed};
      Difference *visitor = &compare;
      if (poweredSetBefore.root)
        BSTBTreePolicy_IterateNode_lambda_da5f5823(poweredSetBefore.root, visitor);
    }
    {
      Difference compare = {&poweredSetBefore, &changed};
      Difference *visitor = &compare;
      if (poweredSetAfter.root)
        BSTBTreePolicy_IterateNode_lambda_7d192be0(poweredSetAfter.root, visitor);
    }
  }
  TerminalUtils_EstablishTerminalLinks(arRefr);
}
