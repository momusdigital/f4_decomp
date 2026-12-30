#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "Workshop_ExtraData.h"
#include "BSScrapArray.h"
#include "PowerUtils_GridConnection.h"
#include "ActorValue.h"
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

namespace PowerUtils {
class PowerGrid {
  unsigned char AdjacencyMap[0x30];
  FormArray LoadGameDataA;
  unsigned LoadElement;
  FormArray CurrentlyPoweredA;

public:
  bool ContainsNode(TESObjectREFR *);
  bool GatherDirectlyConnected(unsigned, ConnectionArray &) const;
  bool UpdateDetectionForWirelessPower(TESObjectREFR &, TESObjectREFR **);
  bool hasWireless(unsigned id) const {
    bool powered = false;
    if (CurrentlyPoweredA.size) {
      powered = find(CurrentlyPoweredA, id) < ~0u;
    }
    return powered;
  }
  static unsigned find(const FormArray &a, const unsigned &id) {
    unsigned found = ~0u;
    for (unsigned i = 0; i < a.size && found == ~0u; ++i)
      if (static_cast<const unsigned *>(a.data)[i] == id)
        found = i;
    return found;
  }
};
void UpdateReferencePower(TESObjectREFR &, bool);
} // namespace PowerUtils
typedef PowerUtils::PowerGrid PowerGrid;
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
static __forceinline PowerGrid *FindGrid(const Workshop::ExtraData &extra, TESObjectREFR *ref) {
  PowerGrid *result = 0;
  for (PowerGrid *grid : extra.PowerGridA) {
    if (grid && grid->ContainsNode(ref)) {
      result = grid;
      break;
    }
  }
  return result;
}
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned int auiSize);
struct RefSet;
// The set arguments point to the tree header, including its arena allocator.
extern void PowerUtils_GatherPotentialConnectionsAroundRadiator(TESObjectREFR &arRadiator, RefSet &arPotentialPoweredSet);
extern class TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern bool TESObjectREFR_IsSpline(TESObjectREFR const *self);
extern bool PowerUtils_ItemIsPowerReceiver(class TESObjectREFR const &arRefr);
extern bool PowerUtils_IsWithinRadiatorRange(class TESObjectREFR &arRadiator, class TESObjectREFR &arCheck);
extern bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(RefSet *self, class TESObjectREFR *const &arKey,
                          class TESObjectREFR *const &arValue);
extern void PowerUtils_ConnectToRadiator(class TESObjectREFR &arPowerRadiator, class TESObjectREFR &arReceiver,
                          Workshop::ExtraData &arExtra);
struct Node {
  TESObjectREFR *keys[6];
  Node *children[7];
  unsigned size;
};

// The three trees call the same policy destructor on their headers.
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
  bool contains(TESObjectREFR *key) const {
    for (Node *node = root; node;) {
      unsigned begin = 0, end = node->size;
      if (end) {
        do {
          unsigned mid = (end + begin) / 2;
          if (key <= node->keys[mid])
            end = mid;
          else
            begin = mid + 1;
        } while (begin < end);
        if (end < node->size && node->keys[end] == key)
          return true;
      }
      node = node->children[end];
    }
    return false;
  }
};
struct CollectAdditions {
  ConnectionArray *connections;
  RefSet *additions;
};
struct RemoveConnection {
  Workshop::ExtraData *extra;
  TESObjectREFR *item;
};
struct AddConnection {
  TESObjectREFR *item;
  Workshop::ExtraData *extra;
};
extern int BSTBTreePolicy_IterateNode_lambda_9fa51917(Node *, CollectAdditions *const &);
extern int BSTBTreePolicy_IterateNode_lambda_06d9d0e3(Node *, RemoveConnection *const &);
extern int BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(Node *, AddConnection *const &);
static __forceinline void VisitAdditions(Node *node, AddConnection *const &visitor) {
  if (node && node->size) {
    unsigned count = node->size;
    Node **child = node->children;
    TESObjectREFR **key = node->keys;
    do {
      if (*child && BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(*child, visitor) != 1)
        return;
      PowerUtils_ConnectToRadiator(*visitor->item, **key, *visitor->extra);
      ++key;
      ++child;
    } while (--count);
    if (*child)
      BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(*child, visitor);
  }
}
namespace PowerUtils {
// src: PC_PDB_2019 0x140201b10
void UpdateMovingWirelessItem(TESObjectREFR &arItem, Workshop::ExtraData &arExtra) {
  ActorValueInfo *powerRadiation = ActorValue::QInstance().pPOWER_RADIATION;
  if (arItem.GetBaseActorValue(*powerRadiation) > 0.0f) {
    PowerGrid *grid = FindGrid(arExtra, &arItem);
    if (grid) {
      ConnectionArray myGridConnectionsA;
      grid->GatherDirectlyConnected(arItem.GetFormID(), myGridConnectionsA);
      RefSet couldBePoweredSet;
      PowerUtils_GatherPotentialConnectionsAroundRadiator(arItem, couldBePoweredSet);
      RefSet deferredRemovalSet;
      for (const GridConnection &connection : myGridConnectionsA) {
        TESObjectREFR *padjRefr =
            static_cast<TESObjectREFR *>(TESForm_GetFormByNumericID(connection.uiConnection));
        if (padjRefr && !TESForm_GetFormByNumericID(connection.uiConnector) &&
            !couldBePoweredSet.contains(padjRefr) && !TESObjectREFR_IsSpline(padjRefr) &&
            PowerUtils_ItemIsPowerReceiver(*padjRefr) && !PowerUtils_IsWithinRadiatorRange(arItem, *padjRefr))
          BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(&deferredRemovalSet, padjRefr, padjRefr);
      }
      RefSet deferredAdditionSet;
      {
        CollectAdditions collect = {&myGridConnectionsA, &deferredAdditionSet};
        CollectAdditions *visitor = &collect;
        if (couldBePoweredSet.root)
          BSTBTreePolicy_IterateNode_lambda_9fa51917(couldBePoweredSet.root, visitor);
      }
      {
        RemoveConnection remove = {&arExtra, &arItem};
        RemoveConnection *visitor = &remove;
        if (deferredRemovalSet.root)
          BSTBTreePolicy_IterateNode_lambda_06d9d0e3(deferredRemovalSet.root, visitor);
      }
      {
        AddConnection add = {&arItem, &arExtra};
        AddConnection *visitor = &add;
        VisitAdditions(deferredAdditionSet.root, visitor);
      }
    }
  }
  if (PowerUtils_ItemIsPowerReceiver(arItem)) {
    PowerGrid *grid = arExtra.GetPowerGrid(arItem);
    if (grid) {
      {
        TESObjectREFR *ppowerRadiator = 0;
        if (grid->UpdateDetectionForWirelessPower(arItem, &ppowerRadiator) &&
            grid->hasWireless(arItem.GetFormID()))
          return;
        if (ppowerRadiator) {
          arExtra.RemoveConnection(arItem, *ppowerRadiator, 0, false);
          if (arExtra.UpdateWirelessConnection(arItem))
            return;
        }
      }
      UpdateReferencePower(arItem, true);
    } else
      arExtra.UpdateWirelessConnection(arItem);
  }
}
} // namespace PowerUtils
