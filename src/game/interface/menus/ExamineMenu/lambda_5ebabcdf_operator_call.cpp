#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include <string.h>
namespace Scaleform { namespace GFx { class Movie; class Value; } }
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;
class TESContainer;
class TESBoundObject : public TESForm {};
struct BGSInventoryItem;
class FavoritesManager;
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
extern bool FavoritesManager_IsComponentFavorite(const FavoritesManager*, const TESBoundObject*) throw(); // Q14: non-throwing inventory operation.
extern void FavoritesManager_ToggleComponentFavorite(FavoritesManager*, const TESBoundObject*) throw(); // Q14: non-throwing inventory operation.
extern void Scaleform_RefCountImpl_AddRef(Movie*) throw(); // Q14: non-throwing inventory operation.
extern void Scaleform_GFx_Movie_Release(Movie*) throw(); // Q14: non-throwing inventory operation.
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self) throw(); // Q14: non-throwing inventory operation.
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self) throw(); // Q14: non-throwing inventory operation.
extern TESContainer *TESObjectREFR_HasContainer(TESObjectREFR const *self) throw(); // Q14: non-throwing inventory operation.
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem() throw(); // Q14: non-throwing inventory operation.
class TESFullName { public: static const char* GetFullName(const TESForm*); };

struct BGSInventoryItem {
  TESBoundObject *object;
  void *stack;
};

class BGSInventoryList {
public:
  unsigned char eventSource[0x58];
  BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
  bool empty() const { return DataA.size == 0; }
  BGSInventoryItem* begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(DataA.data); }
  BGSInventoryItem* end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(DataA.data) + DataA.size; }
};

struct ItemIter {
  BGSInventoryItem *p;
  ItemIter(BGSInventoryItem *q) : p(q) {}
  BGSInventoryItem &operator*() const { return *p; }
  ItemIter &operator++() { ++p; return *this; }
  bool operator!=(BGSInventoryItem *e) const { return p != e; }
};

struct ReadLock {
  BSReadWriteLock *lock;
  explicit ReadLock(BSReadWriteLock *l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadLock() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};

struct ModChoiceData {
  void* pMod;
  void* pRecipe;
  void* pRequiredItems;
  unsigned char perksAndRank[0x20];
};
class WorkbenchMenuBase {
public:
  unsigned char menuState[0x40];
  Movie* movie;
  unsigned char menuData[0x98];
  TESObjectREFR* spSharedContainerRef;
  unsigned char containersAndModels[0x168];
  BGSInventoryList OptimizedAutoBuildInv;
  ModChoiceData* ModChoiceArray;
  unsigned char modChoiceAllocation[0x10];
  unsigned uiModChoiceIndex;
};
class ExamineMenu : public WorkbenchMenuBase {};
extern bool WorkbenchMenuBase_GenerateBestRecipe(WorkbenchMenuBase *self, void *requiredItems,
                          BGSInventoryList const &list, void *outItems) throw(); // Q14: non-throwing inventory operation.
extern int MiscItemFinder_operator_call(void *self, BGSInventoryItem const &item) throw(); // Q14: non-throwing inventory operation.
struct ModContainerVisit {
  BGSInventoryItem &scratch;
  void *inner;
};
extern void TESContainer_ForEachContainerObject_lambda_56d307b5(TESContainer *container, ModContainerVisit *visitor) throw(); // Q14: non-throwing inventory operation.

struct ScrapTuples : BSScrapArrayAllocator, BSTArrayBase {
  ~ScrapTuples() throw() { // Q14: non-throwing inventory operation.
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

struct MiscItemFinder {
  ScrapTuples outItems;
  TESBoundObject *component;
  Value *outArray;
  Movie *movie;
  uint32_t total;
  uint32_t accountedFor;
  MiscItemFinder(ExamineMenu &arExamineMenu, TESBoundObject *apIngredient, Value *apOutArray,
                 Movie &arUIMovie, unsigned auiCount, void *apRequiredItems,
                 const BGSInventoryList &arOptimizedList) {
    Movie *m = &arUIMovie;
    component = apIngredient;
    outArray = apOutArray;
    if (m)
      Scaleform_RefCountImpl_AddRef(m);
    movie = m;
    total = auiCount;
    accountedFor = 0;
    WorkbenchMenuBase_GenerateBestRecipe(&arExamineMenu, apRequiredItems, arOptimizedList, &outItems);
  }
  ~MiscItemFinder() {
    if (movie)
      Scaleform_GFx_Movie_Release(movie);
  }
};

struct lambda_5ebabcdff3c73801d9e6f0f7cf481b40 {
  ExamineMenu *menu;
  Value *outArray;
  unsigned &count;
  const unsigned &flags;
  int operator()(TESForm *apForm, unsigned auiCount) const;
};

// src: PC_PDB_2019 0x140b22850
int lambda_5ebabcdff3c73801d9e6f0f7cf481b40::operator()(TESForm *apForm, unsigned auiCount) const {
  if (apForm->IsBoundObject()) {
    TESBoundObject *ingredient = static_cast<TESBoundObject*>(apForm);
    const char *name = TESFullName::GetFullName(ingredient);
    if (strlen(name)) {
      MiscItemFinder invfunc(*menu, ingredient, outArray, *menu->movie, count++,
                             menu->ModChoiceArray[menu->uiModChoiceIndex].pRequiredItems, menu->OptimizedAutoBuildInv);
      BGSInventoryList *list = menu->spSharedContainerRef->pInventoryList;
      if (list) {
        ReadLock lock(&list->RWLock);
        ItemIter it(list->begin());
        BGSInventoryItem *end = list->end();
        for (; it != end; ++it) {
          if (MiscItemFinder_operator_call(&invfunc, *it) != 1)
            break;
        }
      } else {
        TESContainer *cont = TESObjectREFR_HasContainer(menu->spSharedContainerRef);
        if (cont) {
          ModContainerVisit visit = {BGSInventoryItem_GetScratchItem(), &invfunc};
          TESContainer_ForEachContainerObject_lambda_56d307b5(cont, &visit);
        }
      }
      if (flags & 2) {
        if (!FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, ingredient) && invfunc.accountedFor < auiCount)
          FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, ingredient);
      } else if ((flags & 1) && FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, ingredient)) {
        FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, ingredient);
      }
    }
  }
  return 1;
}
