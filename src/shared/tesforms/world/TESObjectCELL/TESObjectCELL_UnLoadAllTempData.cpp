#define BSTARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "MemoryManager.h"
#include "f4_common.h"
#include <new>
#include <utility>
#include "shared/TESDataHandler.h"
#include "types/BGSLocation.h"
#include "types/BGSSaveLoadGame.h"
#include "types/BaseExtraList.h"
#include "types/TESObjectLAND.h"
#include "types/INTERIOR_DATA.h"

class NavMeshArray;
class TESObjectCELL;
extern class BGSLocation *TESObjectCELL_GetLocation(TESObjectCELL *self);
extern void BGSLocation_UnloadLocation(BGSLocation *self);
extern void TESObjectCELL_RemoveObstaclesAndDoors(TESObjectCELL *self);
extern class BSExtraData *BaseExtraList_GetExtraData(BaseExtraList const *self,
                                        unsigned char acType);
extern void BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy(class TESObjectREFR *const &key,
                          class TESObjectREFR *const &value);
extern void TESObjectCELL_CellRefLockEnter(TESObjectCELL *self);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *self);
extern class TESFile *TESForm_GetFile(TESForm const *self, int aiIndex);
extern bool TESFile_GetMaster(TESFile const *self);
extern bool Actor_MovetoLow(Actor *self, bool bTempChangeListadd);
struct ReferenceArray;
struct ReferenceArena;
extern void *BSTObjectArena_Reserve_TESObjectREFR_64(ReferenceArena *self);
extern void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(ReferenceArray *self, unsigned int aiIndex,
                          unsigned int aiHowMany);
extern bool BSTArray_CopyTo_NiPointer_TESObjectREFR(const ReferenceArray *self,
                          ReferenceArray &arDestArray);

extern void RefUnloadHelper(class TESObjectREFR *apRef,
                          class TESObjectCELL *apCell);

extern class TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *self);
extern void BGSSaveLoadGame_UnloadForm(BGSSaveLoadGame *self, class TESForm *apForm,
                          bool abUnloadWhileLoadingSaveGame);
extern void NavMeshArray_RemoveNavMeshByIndex(NavMeshArray *self, unsigned int aiNavMeshIndex);
class BSTObjectArenaScrapAlloc;
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAlloc *);
struct RefPromoteAutoLock;
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(RefPromoteAutoLock *);
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(RefPromoteAutoLock *);
struct RefPromoteAutoLock {
  RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(this); }
  ~RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(this); }
};
extern __declspec(thread) unsigned etMemContextS, BGSSaveLoadGame_iThreadSpecificFlags;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
struct UnloadFlag {
  unsigned *flags;
  bool wasClear;
  UnloadFlag() : flags(&BGSSaveLoadGame_iThreadSpecificFlags), wasClear(!(*flags & 1)) { *flags |= 1; }
  ~UnloadFlag() {
    if (!wasClear)
      *flags |= 1;
    else
      *flags &= ~1u;
  }
};
inline bool hasBit(unsigned flags, unsigned bit) {
  return ((flags >> bit) & 1) != 0;
}
struct CellReference {
  TESObjectREFR *ptr;
  CellReference(const CellReference &other) : ptr(other.ptr) {
    TESObjectREFR *ref = other.ptr;
    if (ref)
      ref->BSHandleRefObject::IncRefCount();
    ptr = ref;
  }
  ~CellReference() {
    TESObjectREFR *ref = ptr;
    if (ref)
      ref->BSHandleRefObject::DecRefCount();
  }
};
class BSTObjectArenaScrapAlloc {
public:
  ScrapHeap *scrapHeap;
  BSTObjectArenaScrapAlloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

extern void BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_dtor(ReferenceArena *self);

struct ReferenceArena : BSTObjectArenaScrapAlloc {
  struct Page {
    CellReference elements[64];
    Page *next;
  };
  struct Iterator {
    CellReference *item;
    Page *page;
    Iterator(CellReference *value, Page *owner) : item(value), page(owner) {}
    bool operator!=(const Iterator &other) const { return item != other.item; }
    CellReference &operator*() const { return *item; }
    void operator++() {
      ++item;
      if (item >= page->elements + 64) {
        page = page->next;
        if (page)
          item = page->elements;
      }
    }
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  CellReference *endSlot;
  CellReference *beginSlot;
  unsigned int size;

  ReferenceArena()
      : head(0), next(&head), tail(0), freePages(0), endSlot(0), beginSlot(0),
        size(0) {}
  ~ReferenceArena() { BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_dtor(this); }

  Iterator end() const {
    CellReference *slot = endSlot;
    if (tail && slot >= tail->elements + 64 && tail->next)
      slot = tail->next->elements;
    return Iterator(slot, 0);
  }
  Iterator begin() const {
    return beginSlot == endSlot ? end() : Iterator(head ? beginSlot : 0, head);
  }
};

extern bool bUseCombinedObjects_uValue_str;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame *pSaveLoadGame;
struct ReferenceSet {
  struct Entry {
    TESObjectREFR *key;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void clear() {
    if (Entry *entry = entries) {
      for (unsigned left = capacity; left--; ++entry) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_TESObjectREFR_BSTSetKeyValuePolicy(entry->key, entry->key);
          entry->next = 0;
        }
      }
      Entry *block = entries;
      MemoryManager::Instance().Deallocate(block, false);
      entries = 0;
      capacity = 0;
    } else {
      capacity = 0;
    }
    freeCount = 0;
    freeIndex = 0;
  }
};
class ExtraCombinedRefs : public BSExtraData {
public:
  enum { kType = 0xc5 };
  char CombinedRefIDMap[0x30];
  struct KeyArray : BSTArrayHeapAllocator, BSTArrayBase {
  } KeyA;
  struct {
    void *allocatorBase;
    ReferenceSet table;
  } CombinedRefSet;
};
struct ReadLock {
  BSReadWriteLock *lock;
  ReadLock(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
  ~ReadLock() {
    if (lock)
      lock->UnlockRead();
  }
};
class ExtraDataList {
public:
  void *referenceData;
  BaseExtraList list;
  BSReadWriteLock lock;
  BSExtraData *get(unsigned char type) {
    ReadLock guard(&lock);
    return BaseExtraList_GetExtraData(&list, type);
  }
};
struct ArenaVisitor {
  ReferenceArena &arena;
};
struct SetVisitor {
  ArenaVisitor &visitor;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_b592087f(ReferenceSet *, SetVisitor &);
struct ArrayIteratorBase {
  ~ArrayIteratorBase() {}
};
enum VisitAction { Stop, Continue };
struct RefIterator : ArrayIteratorBase {
  CellReference *p;
  RefIterator(CellReference *data, unsigned size, unsigned index) {
    if (!size)
      p = 0;
    else
      p = data + index;
  }
  RefIterator(CellReference *v) : p(v) {}
  bool operator!=(const RefIterator &other) const { return p != other.p; }
  void operator++() { ++p; }
};
struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
  ReferenceArray(unsigned initial) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, initial, sizeof(CellReference));
  }
  CellReference *items() const { return static_cast<CellReference *>(data); }
  RefIterator begin() const {
    CellReference *first;
    if (!size)
      first = 0;
    else
      first = items();
    return RefIterator(first);
  }
  RefIterator end() const { return RefIterator(!size ? 0 : items() + size); }
  RefIterator eraseFast(const RefIterator &it) {
    unsigned index = static_cast<unsigned>(it.p - items());
    BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(this, index, 1);
    return RefIterator(items(), size, index);
  }
  template <class Visitor>
  __forceinline void ConditionalRemove(const Visitor &visit) {
    VisitAction action = Continue;
    RefIterator it = begin();
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it.p, remove);
      if (remove)
        it = eraseFast(it);
      else
        ++it;
    }
  }
  void add(const CellReference &ref) {
    unsigned index;
    {
      unsigned allocSize = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, allocSize, sizeof(ref));
    }
    if (index != ~0u)
      new (items() + index) CellReference(ref);
  }
  void swap(ReferenceArray &other) {
    std::swap(other.size, size);
    std::swap(other.capacity, capacity);
    std::swap(other.data, data);
  }
  ~ReferenceArray() {
    if (CellReference *p = items()) {
      for (unsigned i = 0, n = size; i < n; ++i)
        p[i].~CellReference();
      Deallocate();
      size = 0;
    }
  }
};
class NavMesh : public TESForm {
public:
  char navData[0x30 - sizeof(TESForm)];
  volatile long count;
};
struct NavMeshPtr {
  NavMesh *p;
  NavMeshPtr(NavMesh *v) : p(v) {
    if (p)
      _InterlockedIncrement(&p->count);
  }
  NavMeshPtr(const NavMeshPtr &v) : p(v.p) {
    NavMesh *mesh = v.p;
    if (mesh)
      _InterlockedIncrement(&mesh->count);
  }
  ~NavMeshPtr() {
    if (p && !_InterlockedDecrement(&p->count))
      delete p;
  }
};
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;
class NavMeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  NavMeshPtr get(unsigned i) {
    ReadLock guard(&NavMeshArray_ArrayAccessLock);
    if (i >= size)
      return NavMeshPtr(0);
    return static_cast<NavMeshPtr *>(data)[i];
  }
};
// Recheck persistence before unloading references removed from the cell array.
struct DelayUnload {
  ReferenceArena &arena;
  __forceinline VisitAction operator()(CellReference &ref, bool &unload) const {
    if (ref.ptr && !TESObjectREFR_GetRefPersists(ref.ptr) &&
        (!TESForm_GetFile(ref.ptr, -1) ||
         TESFile_GetMaster(TESForm_GetFile(ref.ptr, -1)))) {
      Actor *actor = 0;
      if (ref.ptr->cFormType == 65)
        actor = static_cast<Actor *>(ref.ptr);
      unload = true;
      if (actor && actor->pCurrentProcess &&
          !hasBit(pSaveLoadGame->iGlobalFlags, 1) &&
          !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData) {
        Actor_MovetoLow(actor, true);
        unload = !TESObjectREFR_GetRefPersists(actor);
      }
      if (unload)
        new (BSTObjectArena_Reserve_TESObjectREFR_64(&arena)) CellReference(ref);
    }
    return Continue;
  }
};
class TESObjectCELL : public TESForm {
public:
  char cellHeader[0x40 - sizeof(TESForm)];
  unsigned short sCellFlags;
  unsigned short sCellGameFlags;
  unsigned char cCellState;
  BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
  INTERIOR_DATA* pCellData;
  TESObjectLAND *pCellLand;
  float fWaterHeight;
  NavMeshArray *pNavMeshes;
  ReferenceArray ReferencesA;
  char waterData[0x38];
  BSSpinLock kSpinLock;
  void UnLoadAllTempData();
};
static_assert(sizeof(TESForm) == 0x20 && sizeof(ReferenceArray) == 0x18 &&
                  sizeof(ReferenceArena) == 0x40,
              "cell container layouts");
static_assert(sizeof(ExtraCombinedRefs) == 0x90, "combined references layout");
// src: PC_PDB_2019 0x1403bdd10
void TESObjectCELL::UnLoadAllTempData() {
  MemoryContext context(0x67);
  if ((sCellFlags & 16) && !hasBit(iFormFlags, 13) && BSTSingletonSDMBase_pinstanceS_TESDataHandler &&
      !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData && hasBit(iFormFlags, 3)) {
    if (BGSLocation *loc = TESObjectCELL_GetLocation(this))
      BGSLocation_UnloadLocation(loc);
  }
  {
    UnloadFlag flag;
    TESObjectCELL_RemoveObstaclesAndDoors(this);
    ReferenceArena DelayedUnloadA;
    RefPromoteAutoLock promoteautolock;
    if (bUseCombinedObjects_uValue_str) {
      if (ExtraCombinedRefs *extra = static_cast<ExtraCombinedRefs *>(
              spExtraList.pPtr->get(ExtraCombinedRefs::kType))) {
        ArenaVisitor capture = {DelayedUnloadA};
        SetVisitor visit = {capture};
        BSTScatterTableBase_ForEachImpl_lambda_b592087f(&extra->CombinedRefSet.table, visit);
        extra->CombinedRefSet.table.clear();
      }
    }
    TESObjectCELL_CellRefLockEnter(this);
    DelayUnload visit = {DelayedUnloadA};
    ReferencesA.ConditionalRemove(visit);
    ReferenceArray swapA(ReferencesA.size);
    BSTArray_CopyTo_NiPointer_TESObjectREFR(&ReferencesA, swapA);
    ReferencesA.swap(swapA);
    for (CellReference &ref : DelayedUnloadA) {
      if (TESObjectREFR_GetRefPersists(ref.ptr))
        ReferencesA.add(ref);
      else
        RefUnloadHelper(ref.ptr, this);
    }
    kSpinLock.Unlock();
  }
  if (TESObjectLAND *land = TESObjectCELL_GetLand(this)) {
    TESFile *file = TESForm_GetFile(land, -1);
    if ((!file || TESFile_GetMaster(file)) && !(sCellFlags & 1) && pCellLand) {
      MemoryContext landContext(0x69);
      delete pCellLand;
      pCellLand = 0;
    }
  }
  if (NavMeshArray *meshes = pNavMeshes) {
    MemoryContext meshContext(0x48);
    for (unsigned i = 0; i < meshes->size; ++i) {
      TESFile *file = TESForm_GetFile(meshes->get(i).p, -1);
      if (!file || TESFile_GetMaster(file)) {
        NavMeshPtr nav = meshes->get(i);
        BGSSaveLoadGame_UnloadForm(pSaveLoadGame, nav.p, false);
        NavMeshArray_RemoveNavMeshByIndex(meshes, i);
        --i;
      }
    }
  }
  sCellFlags &= ~16;
}
