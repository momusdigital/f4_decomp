#include "Actor.h"
#include "AIProcess.h"
#include "MemoryManager.h"
#include <new>
#include "shared/TESDataHandler.h"
#include "shared/ProcessLists.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/UnloadedRefData.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class TESFileArray {
public:
  TESFile **pElements;
  unsigned uiNumElements;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *value = 0) : m_pObject(value) {
    if (value)
      value->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESForm *TESForm_GetFormByNumericID(unsigned);

extern TESObjectCELL *pLastLoadedCell;
extern TESWorldSpace *pLastLoadedWorld;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern class TESFile *TESForm_GetFile(TESForm const *self, int aiIndex);
extern class TESFile *TESFile_GetThreadSafeFile(TESFile *self, unsigned int auiBufferSize);
extern bool TESWorldSpace_FindCellInFile(TESWorldSpace *self, class TESFile *apFile, int aiX, int aiY);
extern bool TESObjectCELL_FindReferenceInFile(class TESFile *apFile, unsigned int aiRefID);
extern unsigned int TESObjectCELL_GetTempDataOffset(TESObjectCELL *self, class TESFile *apFile);
extern bool TESFile_SetOffset(TESFile *self, unsigned int newoffset);
extern bool TESFile_FindForm(TESFile *self, class TESForm *apForm);
extern bool TESDataHandler_ConstructObject(TESDataHandler *self, class TESFile *pFile, bool abNoExistingForms,
                          class TESForm *apOldForm, bool abIgnoreMissingLastLoadedCell);
extern void TESForm_InitItem(TESForm *self);
extern int Actor_GetCurrentProcessType(Actor const *self);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// The getter writes into a caller-owned slot and returns its address for RemoveReference.
extern ActorHandle &Actor_GetActorHandle(Actor *self, ActorHandle &result);
extern void ProcessLists_RemoveReference(ProcessLists *self, const ActorHandle &ahActor, int aWhichList);
extern void AIProcess_dtor(AIProcess *self);
static inline Actor *asActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
static inline bool isInitiallyDisabled(const TESForm *form) {
  return ((form->iFormFlags >> 11) & 1) != 0;
}

// @f4-second-body 0x14018cbb0
void ConstructUnloadedRef(const UnloadedRefData &arData, NiPointer<TESObjectREFR> &arspOutRef) {
  arspOutRef = 0;
  pLastLoadedCell = 0;
  pLastLoadedWorld = 0;
  TESFile *found = 0;
  TESForm *parent = TESForm_GetFormByNumericID(arData.iParentSpaceID);
  if (parent) {
    int count = parent->SourceFiles.pArray ? parent->SourceFiles.pArray->uiNumElements : 0;
    for (int i = count - 1; i >= 0 && !found; --i) {
      TESFile *file = TESFile_GetThreadSafeFile(TESForm_GetFile(parent, i), 0x4000);
      int type = parent->cFormType;
      switch (type) {
      case 0x4a: {
        TESWorldSpace *world = static_cast<TESWorldSpace *>(parent);
        unsigned key = arData.uiCellKey;
        if (TESWorldSpace_FindCellInFile(world, file, short(key >> 16), short(key)) &&
            TESObjectCELL_FindReferenceInFile(file, arData.iRefID)) {
          pLastLoadedWorld = world;
          found = file;
        }
        break;
      }
      case 0x3f: {
        TESObjectCELL *cell = static_cast<TESObjectCELL *>(parent);
        unsigned offset = TESObjectCELL_GetTempDataOffset(cell, file);
        if ((offset ? TESFile_SetOffset(file, offset) : TESFile_FindForm(file, cell)) &&
            TESObjectCELL_FindReferenceInFile(file, arData.iRefID)) {
          pLastLoadedCell = cell;
          found = file;
        }
        break;
      }
      }
    }
  }
  BGSSaveLoadGame_iThreadSpecificFlags |= 1;
  TESDataHandler_bSaveLoad = true;
  if (found && TESDataHandler_ConstructObject(BSTSingletonSDMBase_pinstanceS_TESDataHandler, found, false, 0, true)) {
    TESForm *form = TESForm_GetFormByNumericID(arData.iRefID);
    arspOutRef = form ? form->IsReference() : 0;
  }
  if (arspOutRef.m_pObject) {
    TESForm_InitItem(arspOutRef.m_pObject);
    Actor *actor = asActor(arspOutRef.m_pObject);
    if (actor && isInitiallyDisabled(actor)) {
      ProcessLists *lists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
      ActorHandle handle;
      ProcessLists_RemoveReference(lists, Actor_GetActorHandle(actor, handle), Actor_GetCurrentProcessType(actor));
      AIProcess *process = actor->pCurrentProcess;
      actor->pCurrentProcess = 0;
      if (process) {
        AIProcess_dtor(process);
        MemoryManager::Instance().Deallocate(process, false);
      }
    }
  }
  BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
  TESDataHandler_bSaveLoad = false;
  pLastLoadedCell = 0;
  pLastLoadedWorld = 0;
}
extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) bool TESDataHandler_bPromoteReferences;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 100; }
  ~MemoryContext() { etMemContextS = previous; }
};
template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;

public:
  ~BSTObjectArena();
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
  __forceinline void append(const T &value) {
    if (!tail || endValue == tail->values + N) {
      Page *page = free;
      if (page)
        free = page->next;
      else
        page = static_cast<Page *>(Allocate(sizeof(Page)));
      if (page) {
        page->next = 0;
        *next = page;
        next = &page->next;
        tail = page;
      } else {
        tail = 0;
      }
      endValue = reinterpret_cast<T *>(tail);
      if (!firstValue)
        firstValue = endValue;
    }
    T *slot = endValue++;
    ++size;
    new (slot) T(value);
  }
};
struct RefIDSet : BSTObjectArenaScrapAlloc {
  struct Page {
    unsigned keys[8];
    Page *children[9];
    unsigned count;
  };
  unsigned size, capacity;
  Page *root, *free;
  RefIDSet() : size(0), capacity(8), root(0), free(0) {
    Page *page = static_cast<Page *>(Allocate(128));
    page->count = 0;
    page->children[0] = 0;
    root = page;
  }
};
extern void BSTBTreePolicy_dtor_uint_BSTScrapSet(RefIDSet *);
extern bool BSTBTreePolicy_SetAtIfNotPresentImpl_uint_BSTScrapSet(RefIDSet *, const unsigned &, const unsigned &);
struct IDSet : RefIDSet {
  ~IDSet() { BSTBTreePolicy_dtor_uint_BSTScrapSet(this); }
};

extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
struct ArrayFunctor {
  const void *vtable;
  void *allocator;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTArray<RefHandle, BSTArrayHeapAllocator> PromotedArray;
typedef BSTArray<UnloadedRefData, BSTArrayHeapAllocator> RefDataArray;

// GetHandle writes through its second argument and returns the address of that copy.
extern const RefHandle &TESObjectREFR_GetHandle(TESObjectREFR *self, RefHandle &result);

struct RefIterator {
  const UnloadedRefData *entry;
  RefIterator(const UnloadedRefData *p) : entry(p) {}
  const UnloadedRefData &operator*() const { return *entry; }
  RefIterator &operator++() {
    ++entry;
    return *this;
  }
  bool operator!=(const RefIterator &other) const { return entry != other.entry; }
};
static inline bool empty(const RefDataArray &a) { return a.size == 0; }
static inline RefIterator begin(const RefDataArray &a) {
  return empty(a) ? 0 : static_cast<const UnloadedRefData *>(a.data);
}
static inline RefIterator end(const RefDataArray &a) {
  return empty(a) ? 0 : static_cast<const UnloadedRefData *>(a.data) + a.size;
}
static inline void Add(PromotedArray *array, const RefHandle &value) {
  unsigned cap = array->capacity;
  ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array};
  unsigned index = array->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                           cap, sizeof(RefHandle));
  f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
  new (static_cast<RefHandle *>(array->data) + index) RefHandle(value);
}
class BGSSaveLoadGame {
public:
  char saveData[0x360];
  unsigned flags;
  bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
};
extern BGSSaveLoadGame *pSaveLoadGame;
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *, unsigned);
extern void BGSSaveLoadGame_LoadCreatedReference(BGSSaveLoadGame *, unsigned);

extern void BGSSaveLoadGame_InitForms(BGSSaveLoadGame *, bool);
class BGSDynamicPersistenceManager {
public:
  bool PromoteReference(TESObjectREFR *, TESForm *);
  void PromoteReferences(const RefDataArray *apRefDataArray, TESForm *apOwner,
                         PromotedArray *apPromotedReferences);
};
// src: PC_PDB_2019 0x14018b9d0
void BGSDynamicPersistenceManager::PromoteReferences(const RefDataArray *apRefDataArray,
                                                     TESForm *apOwner,
                                                     PromotedArray *apPromotedReferences) {
  MemoryContext context;
  if (apPromotedReferences->data)
    apPromotedReferences->size = 0;
  IDSet refIDsToLoadMap;
  typedef BSTObjectArena<const UnloadedRefData *, BSTObjectArenaScrapAlloc, 32> RefArena;
  RefArena loadedRefA;
  for (const UnloadedRefData &data : *apRefDataArray) {
    TESForm *form = TESForm_GetFormByNumericID(data.iRefID);
    if (form) {
      TESObjectREFR *ref = form->IsReference();
      NiPointer<TESObjectREFR> existing(ref);
      if (ref && PromoteReference(ref, apOwner)) {
        RefHandle handle;
        Add(apPromotedReferences, TESObjectREFR_GetHandle(ref, handle));
      }
    } else if (BSTBTreePolicy_SetAtIfNotPresentImpl_uint_BSTScrapSet(&refIDsToLoadMap, data.iRefID, data.iRefID))
      loadedRefA.append(&data);
  }
  TESDataHandler_bPromoteReferences = true;
  NiPointer<TESObjectREFR> spref;

  for (RefArena::Iterator it = loadedRefA.begin(), last = loadedRefA.end(); it.value != last.value;
       it.advance()) {
    const UnloadedRefData *data = *it.value;
    unsigned id = data->iRefID;
    if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, id)) {
      BGSSaveLoadGame_LoadCreatedReference(pSaveLoadGame, id);
      TESForm *form = TESForm_GetFormByNumericID(id);
      if (form && form->IsReference())
        spref = static_cast<TESObjectREFR *>(form);
    } else {
      ConstructUnloadedRef(*data, spref);
    }
    if (spref.m_pObject && PromoteReference(spref.m_pObject, apOwner)) {
      RefHandle handle;
      Add(apPromotedReferences, TESObjectREFR_GetHandle(spref.m_pObject, handle));
    }
  }
  TESDataHandler_bPromoteReferences = false;
  if (!pSaveLoadGame->IsLoading())
    BGSSaveLoadGame_InitForms(pSaveLoadGame, false);
}
