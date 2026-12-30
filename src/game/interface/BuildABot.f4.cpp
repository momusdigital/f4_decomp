// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <algorithm>
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "BSExtraData.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTEventSource.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"
#include "BSTSingletonImplicit.h"
#include "AIProcess.h"
#include "types/BSInputEventReceiver.h"
#include "types/BaseExtraList.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSFadeNode.h"
#include "types/BGSKeyword.h"
#include "types/BSInputEventQueue.h"
#include "enums/BSContainer.h"

// @f4 0x1409e6e20  game/interface/BuildABot.cpp:671
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_SetEnable {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class A, class B> struct BSTTuple {
  BSTTuple(const A &a, const B &b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &arOther) : first(arOther.first), second(arOther.second) {}
  bool operator==(const BSTTuple &arOther) const { return first == arOther.first && second == arOther.second; }
  A first;
  B second;
};

template <class T> class HeapArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
  class iterator {
  public:
    iterator(T *apItem) : pItem(apItem) {}
    ~iterator() {}
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
    T *pItem;
  };
  typedef const T *const_iterator;

  T *GetData() { return static_cast<T *>(this->data); }
  const T *GetData() const { return static_cast<const T *>(this->data); }
  iterator begin() { return iterator(!this->size ? 0 : GetData()); }
  iterator end() { return iterator(!this->size ? 0 : GetData() + this->size); }
  const_iterator begin() const { return !this->size ? 0 : GetData(); }
  const_iterator end() const { return !this->size ? 0 : GetData() + this->size; }
  bool empty() const { return this->size == 0; }
  uint32_t AddSlot() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return this->AddUninitialized(functor, this->QAllocSize(), sizeof(T));
  }
  __forceinline void Add(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    if (uiIndex != 0xffffffff)
      new (GetData() + uiIndex) T(arItem);
  }
  __forceinline void push_back(const T &arItem) {
    uint32_t uiIndex = AddSlot();
    new (GetData() + uiIndex) T(arItem);
  }
  template <class Functor> __forceinline void ForEach(Functor &arFunctor) {
    iterator it = begin();
    iterator kEnd = end();
    iterator *pIt = &it;
    for (; it != kEnd; ++*pIt)
      arFunctor(*it);
  }
  unsigned int Find(const T &arItem) const {
    unsigned int uiIndex = 0xffffffff;
    uint32_t uiCount = this->size;
    for (uint32_t i = 0; i < uiCount && uiIndex == 0xffffffff; ++i) {
      if (GetData()[i] == arItem)
        uiIndex = i;
    }
    return uiIndex;
  }
  void clear() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSListForm : public TESForm {
public:
  unsigned int QSizeOfArray() const;
  TESForm *GetItemAtIndex(unsigned int auiIndex);
  const TESForm *GetItemAtIndex(unsigned int auiIndex) const;
  HeapArray<TESForm *> ArrayOfForms;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

struct NoOpPreviousValueFunctor {
  void operator()(unsigned int &) {}
};
template <class K, class V> struct ScatterTable {
  struct Entry {
    K key;
    V value;
    Entry *pNext;
  };
  unsigned int uiPad;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pEOL;
  void *pAllocatorPad;
  Entry *pTable;
  unsigned int size() const { return uiSize - uiFree; }
  bool empty() const { return size() == 0; }
};
extern void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(ScatterTable<unsigned int, unsigned int> *self);
extern bool BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(ScatterTable<unsigned int, unsigned char> *self, void *apTable, unsigned int auiHashValue,
                          const unsigned int &aKey, const unsigned char &aValue, NoOpPreviousValueFunctor &arPrev);
extern void BSTScatterTableBase_Rehash_uint_uchar(ScatterTable<unsigned int, unsigned char> *self);

inline unsigned int HashOf(unsigned int aKey) {
  unsigned int uiCRC;
  BSCRC32::GenerateCRC(uiCRC, aKey, 0);
  return uiCRC;
}
typedef ScatterTable<unsigned int, unsigned int> UIntTable;
extern UIntTable::Entry *BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(UIntTable *self, UIntTable::Entry *apTable);

// @f4-second-body 0x1400345a0
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(UIntTable *self, UIntTable::Entry *apTable, unsigned int auiHashValue, const unsigned int &aKey,
                   const unsigned int &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler) {
  typedef UIntTable::Entry Entry;
  bool bResult = false;
  if (apTable) {
    Entry *home = apTable + (static_cast<size_t>(auiHashValue) & (self->uiSize - 1));
    if (!home->pNext) {
      Entry *next = self->pEOL;
      home->key = aKey;
      home->value = aValue;
      home->pNext = next;
      --self->uiFree;
      bResult = true;
    } else {
      Entry *p = home;
      do {
        if (p->key == aKey) {
          arPreviousValueHandler(p->value);
          p->value = aValue;
          bResult = true;
          // A key hit exits the search and skips the free-entry lookup.
          return bResult;
        }
        p = p->pNext;
      } while (p != self->pEOL);
      Entry *slot = BSTScatterTableKernel_GetNewEntry_BGSAnimationSubGraphDataSingleton(self, apTable);
      if (slot) {
        unsigned int hash = HashOf(home->key);
        Entry *prev = apTable + (static_cast<size_t>(hash) & (self->uiSize - 1));
        if (home == prev) {
          Entry *next = home->pNext;
          slot->key = aKey;
          slot->value = aValue;
          slot->pNext = next;
          home->pNext = slot;
        } else {
          while (prev->pNext != home)
            prev = prev->pNext;
          memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
          prev->pNext = slot;
          Entry *next = self->pEOL;
          home->key = aKey;
          home->value = aValue;
          home->pNext = next;
        }
        bResult = true;
      } else {
        bResult = false;
      }
    }
  }
  return bResult;
}

__forceinline void SetAt(ScatterTable<unsigned int, unsigned int> &arTable, const unsigned int &aKey,
                         const unsigned int &aValue) {
  unsigned int uiHash = HashOf(aKey);
  NoOpPreviousValueFunctor kPrev;
  while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&arTable, arTable.pTable, uiHash, aKey, aValue, kPrev))
    BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&arTable);
}
__forceinline void SetAt(ScatterTable<unsigned int, unsigned char> &arTable, const unsigned int &aKey,
                         const unsigned char &aValue) {
  unsigned int uiHash = HashOf(aKey);
  NoOpPreviousValueFunctor kPrev;
  while (!BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(&arTable, arTable.pTable, uiHash, aKey, aValue, kPrev))
    BSTScatterTableBase_Rehash_uint_uchar(&arTable);
}

struct GeometrySet {
  struct Entry {
    void *pKey;
    Entry *pNext;
  };
  unsigned int uiPad;
  unsigned int uiSize;
  unsigned int uiFree;
  unsigned int uiLastFree;
  Entry *pEOL;
  void *pAllocatorPad;
  Entry *pTable;
  void Clear();
};
extern void BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(GeometrySet::Entry *apKey, GeometrySet::Entry *apValue);
inline void GeometrySet::Clear() {
  if (pTable) {
    Entry *pEntry = pTable;
    for (unsigned int ui = uiSize; ui; ++pEntry) {
      --ui;
      if (pEntry->pNext) {
        BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(pEntry, pEntry);
        pEntry->pNext = 0;
      }
    }
  } else {
    uiSize = 0;
  }
  uiFree = uiSize;
  uiLastFree = uiSize;
}

class BSInputEnableLayer {
public:
  unsigned int DecRef();
  static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
  unsigned int uiLayerID;
};
template <> class BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> {
public:
  void reset() {
    BSInputEnableLayer *pOld = pPtr;
    if (pOld) {
      pPtr = 0;
      if (!pOld->DecRef())
        delete pOld;
    }
  }
  BSInputEnableLayer *operator->() const { return pPtr; }
  BSInputEnableLayer *pPtr;
};
typedef BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> InputLayerPtr;
namespace UserEvents {
enum SENDER_ID { kSenderNone, kSenderGameplay, kSenderMenu, kSenderScript };
}
namespace BuildABot {
void SetEnable(bool abEnabled);
}
class BSInputEnableManager {
public:
  bool AllocateNewLayer(InputLayerPtr &arpNewLayer, const char *asDebugName);

private:
  friend void BuildABot::SetEnable(bool);
  void EnableUserEvent(unsigned int auiLayer, unsigned int auiUserEventFlags, bool abEnable,
                       UserEvents::SENDER_ID aeSenderID);
};

namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}

extern bool IAnimationGraphManagerHolder_HasAnimationGraphManager(const IAnimationGraphManagerHolder *self);
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor();

namespace BuildABot {
struct ModTreeNode {
  ~ModTreeNode();
  static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
};
struct PreviewObject {
  virtual ~PreviewObject();
};
namespace VATSHighlightUtils {
void ClearHighlightedMod();
}
void InitializeAnimation(Actor &arRobot);
void FillModSwapData(BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> &arReplacementA,
                     const BGSListForm &arOriginalModList, const BGSListForm &arReplacementModList);
} // namespace BuildABot

struct ModPairVisitor {
  TESForm **ppRemoval;
};
extern void BGSListForm_ForEachInList_lambda_64928907(TESForm *apList, ModPairVisitor &arVisitor);
extern void BGSListForm_ForEachInList_lambda_d2a1c1bd(TESForm *apList, ModPairVisitor &arVisitor);
struct RaceVisitor {};
extern BSContainer::ForEachResult BuildABot_lambda_c21c5f34_operator_call(RaceVisitor *self, TESForm *apForm);

extern bool BuildABot_bEnabled;
extern ObjectRefHandle BuildABot_hBuildRobot;
extern BuildABot::ModTreeNode *BuildABot_pModRootNode;
extern void *BuildABot_pCurrentModNode;
extern void *BuildABot_pPreviousMod;
extern bool BuildABot_PreviousModSet;
extern BuildABot::PreviewObject *BuildABot_pOriginalObjectInstanceExtra;
extern bool BuildABot_QueueRevertMod;
extern unsigned int BuildABot_OriginalCarryWeight;
extern unsigned int BuildABot_OriginalHealth;
extern void *BuildABot_pQueuedPreviewMod;
extern bool BuildABot_QueuedPreviewMod;
extern bool BuildABot_InitializedAnimation;
extern GeometrySet BuildABot_SelectionDirectionalExcludedMods_at_8;
extern GeometrySet BuildABot_SelectionExcludedMods_at_8;
extern HeapArray<void *> BuildABot_ModAndIdxRemovedFromCurrentNodeA;
extern InputLayerPtr BuildABot_spInputLayer;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern BSInputEventReceiver BuildABot_inputHandler;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern ScatterTable<unsigned int, unsigned int> BuildABot_ModFormToRaceFormMap_at_8;
extern BGSListForm *RobotWorkBench_RaceChangeList_pForm;
extern BGSListForm *RobotWorkBench_ModRaceChangeList_pForm;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_CodsworthReplacementA;
extern BGSListForm *RobotWorkBench_CodsworthOriginalModList_pForm;
extern BGSListForm *RobotWorkBench_CodsworthReplacementModList_pForm;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_CurieReplacementA;
extern BGSListForm *RobotWorkBench_CurieOriginalModList_pForm;
extern BGSListForm *RobotWorkBench_CurieReplacementModList_pForm;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_ModExclusionA;
extern BGSListForm *RobotWorkBench_ModExclusionList_pForm;
extern BGSListForm *RobotWorkBench_ModExclusionRemovalList_pForm;
extern HeapArray<BSTTuple<unsigned int, unsigned int> > BuildABot_DirectionalExclusionA;
extern ScatterTable<unsigned int, unsigned char> BuildABot_AssignedModToIndexMap_at_8;
extern const BGSListForm *RobotWorkBench_ModIndexAssignmentList_pForm;
extern ScatterTable<unsigned int, unsigned int> BuildABot_EquipWeapFirstKeywords_at_8;
extern const BGSListForm *RobotWorkBench_EquipWeapFirstKeywordList_pForm;

inline Actor *AsActor(TESForm *apForm) {
  return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}
inline bool IsModOrList(const TESForm *apForm) {
  if (!apForm) return false;
  if (apForm->cFormType == 0x90) return true;
  if (apForm->cFormType == 0x5e) return true;
  return false;
}

// src: PC_PDB_2019 0x1409e6e20
void BuildABot::SetEnable(bool abEnabled) {
  BuildABot_bEnabled = abEnabled;
  NiPointer<TESObjectREFR> sprobot;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectRefHandle(BuildABot_hBuildRobot), sprobot);
  if (sprobot && AsActor(sprobot) &&
      IAnimationGraphManagerHolder_HasAnimationGraphManager(sprobot.m_pObject))
    InitializeAnimation(*AsActor(sprobot));

  if (!BuildABot_bEnabled) {
    VATSHighlightUtils::ClearHighlightedMod();
    delete BuildABot_pModRootNode;
    BuildABot_pModRootNode = 0;
    BuildABot_pCurrentModNode = 0;
    BuildABot_pPreviousMod = 0;
    BuildABot_PreviousModSet = false;
    delete BuildABot_pOriginalObjectInstanceExtra;
    BuildABot_pOriginalObjectInstanceExtra = 0;
    BuildABot_QueueRevertMod = false;
    BuildABot_OriginalCarryWeight = 0;
    BuildABot_OriginalHealth = 0;
    BuildABot_pQueuedPreviewMod = 0;
    BuildABot_QueuedPreviewMod = false;
    BuildABot_InitializedAnimation = false;
    BuildABot_SelectionDirectionalExcludedMods_at_8.Clear();
    BuildABot_SelectionExcludedMods_at_8.Clear();
    BuildABot_ModAndIdxRemovedFromCurrentNodeA.clear();
    ImageSpaceEffectVatsTarget_ClearOverrideColor();
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderExit");
    BuildABot_spInputLayer.reset();
  } else {
    UIUtils::PlayMenuSound("DLC01UIWorkshopRobotBuilderEnter");
    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue->RestartTimeCount(BuildABot_inputHandler);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(BuildABot_spInputLayer, "Build-A-Bot Input Layer");
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 0xffffffff, false, UserEvents::kSenderMenu);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 8, true, UserEvents::kSenderMenu);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 0x10, true, UserEvents::kSenderMenu);
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(BuildABot_spInputLayer->uiLayerID, 0x100, false, UserEvents::kSenderMenu);
  }

  if (BuildABot_ModFormToRaceFormMap_at_8.empty()) {
    BGSListForm *pRaceList = RobotWorkBench_RaceChangeList_pForm;
    if (pRaceList) {
      BGSListForm *pModLists = RobotWorkBench_ModRaceChangeList_pForm;
      if (pModLists) {
        unsigned int uiCount = pRaceList->QSizeOfArray();
        for (unsigned int uiRace = 0; uiRace < uiCount; ++uiRace) {
          TESForm *pRace = pRaceList->GetItemAtIndex(uiRace);
          if (pRace) {
            TESForm *pMods = pModLists->GetItemAtIndex(uiRace);
            if (pMods && pMods->cFormType == 0x5e) {
              unsigned int raceFormID = pRace->iFormID;
              static_cast<BGSListForm *>(pMods)->ArrayOfForms.ForEach([&](TESForm *apMod) {
                if (apMod && apMod->cFormType == 0x90) {
                  unsigned int modFormID = apMod->iFormID;
                  SetAt(BuildABot_ModFormToRaceFormMap_at_8, modFormID, raceFormID);
                }
              });
            }
          }
        }
      }
    }
  }

  if (BuildABot_CodsworthReplacementA.empty()) {
    const BGSListForm *pOriginal = RobotWorkBench_CodsworthOriginalModList_pForm;
    if (pOriginal) {
      const BGSListForm *pReplacement = RobotWorkBench_CodsworthReplacementModList_pForm;
      if (pReplacement)
        FillModSwapData(BuildABot_CodsworthReplacementA, *pOriginal, *pReplacement);
    }
  }
  if (BuildABot_CurieReplacementA.empty()) {
    const BGSListForm *pOriginal = RobotWorkBench_CurieOriginalModList_pForm;
    if (pOriginal) {
      const BGSListForm *pReplacement = RobotWorkBench_CurieReplacementModList_pForm;
      if (pReplacement)
        FillModSwapData(BuildABot_CurieReplacementA, *pOriginal, *pReplacement);
    }
  }

  if (BuildABot_ModExclusionA.empty()) {
    BGSListForm *pRemovalList = RobotWorkBench_ModExclusionList_pForm;
    if (pRemovalList) {
      BGSListForm *pExclusionList = RobotWorkBench_ModExclusionRemovalList_pForm;
      if (pExclusionList) {
        unsigned int uiCount = pRemovalList->QSizeOfArray();
        for (unsigned int uiItem = 0; uiItem < uiCount; ++uiItem) {
          TESForm *pexclusionListItem = pRemovalList->GetItemAtIndex(uiItem);
          TESForm *premovalListItem = pExclusionList->GetItemAtIndex(uiItem);
          if (IsModOrList(premovalListItem) && IsModOrList(pexclusionListItem)) {
            if (pexclusionListItem->cFormType == 0x5e) {
              static_cast<BGSListForm *>(pexclusionListItem)->ArrayOfForms.ForEach([&](TESForm *apRemoval) {
                if (apRemoval && apRemoval->cFormType == 0x90) {
                  if (premovalListItem->cFormType == 0x90) {
                    BuildABot_ModExclusionA.push_back(BSTTuple<unsigned int, unsigned int>(
                        apRemoval->iFormID, premovalListItem->iFormID));
                  } else {
                    ModPairVisitor kVisitor = {&apRemoval};
                    BGSListForm_ForEachInList_lambda_64928907(premovalListItem, kVisitor);
                  }
                }
              });
            } else if (premovalListItem->cFormType == 0x90) {
              BuildABot_ModExclusionA.push_back(BSTTuple<unsigned int, unsigned int>(
                  pexclusionListItem->iFormID, premovalListItem->iFormID));
            } else {
              ModPairVisitor kVisitor = {&pexclusionListItem};
              BGSListForm_ForEachInList_lambda_d2a1c1bd(premovalListItem, kVisitor);
            }
          }
        }
      }
    }
  }

  if (BuildABot_DirectionalExclusionA.empty()) {
    BuildABot_ModExclusionA.ForEach([&](BSTTuple<unsigned int, unsigned int> aPair) {
      if (BuildABot_ModExclusionA.Find(BSTTuple<unsigned int, unsigned int>(aPair.second, aPair.first)) == -1)
        BuildABot_DirectionalExclusionA.Add(aPair);
    });
  }

  if (BuildABot_AssignedModToIndexMap_at_8.empty()) {
    const BGSListForm *pList = RobotWorkBench_ModIndexAssignmentList_pForm;
    if (pList) {
      for (unsigned int ui = 0; ui < pList->QSizeOfArray(); ++ui) {
        const TESForm *pItem = pList->GetItemAtIndex(ui);
        if (IsModOrList(pItem)) {
          auto kInsert = [&](const TESForm *apMod) {
            unsigned int modFormID = apMod->iFormID;
            SetAt(BuildABot_AssignedModToIndexMap_at_8, modFormID, static_cast<unsigned char>(ui));
          };
          if (pItem->cFormType == 0x90) {
            kInsert(pItem);
          } else {
            const HeapArray<TESForm *> &rForms = static_cast<const BGSListForm *>(pItem)->ArrayOfForms;
            for (HeapArray<TESForm *>::const_iterator it = rForms.begin(), kEnd = rForms.end(); it != kEnd; ++it) {
              const TESForm *pMod = *it;
              if (pMod && pMod->cFormType == 0x90)
                kInsert(pMod);
            }
          }
        }
      }
    }
  }

  if (BuildABot_EquipWeapFirstKeywords_at_8.empty()) {
    const BGSListForm *pList = RobotWorkBench_EquipWeapFirstKeywordList_pForm;
    if (pList) {
      RaceVisitor kVisitor;
      for (HeapArray<TESForm *>::const_iterator it = pList->ArrayOfForms.begin(), kEnd = pList->ArrayOfForms.end();
           it != kEnd; ++it) {
        if (BuildABot_lambda_c21c5f34_operator_call(&kVisitor, *it) == BSContainer::kStop)
          break;
      }
    }
  }
}
}   // namespace ns_BuildABot_SetEnable
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409e89c0  game/interface/BuildABot.cpp:1488
namespace ns_BuildABot_VATSHighlightUtils_SetHightlightedAvObject {
class MemoryManager;

// The game's heap and its initialization state (no symbols yet).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
		}
		return MemoryManager_Instance_cbuffer;
	}

	void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAligned);
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apMemory, unsigned int* apState);
};


class VatsEffectTarget
{
public:
	VatsEffectTarget(NiAVObject* apObject);
	~VatsEffectTarget();

	void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
	void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	volatile long uiRefCount;
	unsigned char pad04[0xa8 - 4];
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	explicit BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
		{
			_InterlockedIncrement(&pObject->uiRefCount);
		}
	}
	~BSTSmartPointer()
	{
		T* object = pObject;
		if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
		{
			delete object;
		}
	}

	T* pObject;
};

class VatsEffectControl
{
public:
	static void Enable(bool abEnable, bool abImmediate);
	static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& arspTarget);
};

namespace BuildABot
{
	namespace VATSHighlightUtils
	{
		void SetHightlightedAvObject(NiAVObject* apObject);
	}
}

// src: PC_PDB_2019 0x1409e89c0
void BuildABot::VATSHighlightUtils::SetHightlightedAvObject(NiAVObject* apObject)
{
	VatsEffectControl::Enable(false, false);
	VatsEffectControl::AddTarget(BSTSmartPointer<VatsEffectTarget>(new VatsEffectTarget(apObject)));
}
}   // namespace ns_BuildABot_VATSHighlightUtils_SetHightlightedAvObject

// @f4 0x1409e8e80  game/interface/BuildABot.cpp:1273
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_BuildModTree {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESActorBase;



class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;

    void* pVTable;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v005();
    virtual void v006(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void v050();
    virtual void v051(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID();
    virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent();
    virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v076(); virtual void v077(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl();
    virtual void AddWornItem(); virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode();
    virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v139();
    virtual NiAVObject* Get3D() const;

    uint64_t uiPad08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usPad18;
    uint8_t cFormType;
    uint8_t ucPad1b;
    uint32_t uiPad1c;

    bool GetFlag7() const { return (iFormFlags >> 7) & 1; }
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

class BGSObjectInstanceExtra
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
    char padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList;
};



template <class T>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline BSTArray() {}
    __forceinline ~BSTArray()
    {
        if (data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    __forceinline void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIdx;
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

typedef BSScrapArray<ModAndIdx> ModAndIdxArray;

struct ModIndexCollector
{
    bool* pbDummy;
    ModAndIdxArray** ppModAndIdxA;
};

struct ModIndexVisitor
{
    ModIndexCollector* pCollector;
};

class BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48_ : public BGSObjectInstanceExtra
{
public:
    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(ModIndexVisitor& arVisitor);
};

extern BSPointerHandle<TESObjectREFR> BuildABot_hBuildRobot;
extern TESForm* RobotWorkBench_Codsworth_pForm;
extern TESActorBase* RobotWorkBench_Curie_pForm;
extern const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> BuildABot_CodsworthReplacementA;
extern const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> BuildABot_CurieReplacementA;

namespace BuildABot
{
    class ModTreeNode
    {
    public:
        static ModTreeNode* BuildModTree(ModAndIdxArray& arModAndIdxA);
        static bool AddNodesFor3DConnectPoints(ModTreeNode& arRoot, NiAVObject* apRoot3D);
    };

    extern ModTreeNode* BuildABot_pModRootNode;

    bool SwapMods(TESObjectREFR& arRobot, ModAndIdxArray& arModAndIdxA, const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arModSwapA);
    void SwapRace(TESObjectREFR& arRobot);
    void UpdateActorModEffects(Actor& arActor);
    void UpdateSelectionExcludedMods();

// src: PC_PDB_2019 0x1409e8e80
void BuildModTree()
{
    BSPointerHandle<TESObjectREFR> hrobot = BuildABot_hBuildRobot;
    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hrobot, sprobot);

    BGSObjectInstanceExtra* pinstanceExtra;
    {
        ExtraDataList* plist = sprobot->spExtraList;
        BSAutoReadLock locker(&plist->kExtraRWLock);
        pinstanceExtra = (BGSObjectInstanceExtra*)plist->kExtraData.GetExtraData(0x35);
    }

    if (!BuildABot_pModRootNode && pinstanceExtra)
    {
        ModAndIdxArray modAndIdxA;
        ModAndIdxArray* pmodAndIdxA = &modAndIdxA;
        bool bdummy = false;
        ModIndexCollector collector = { &bdummy, &pmodAndIdxA };
        ModIndexVisitor visitor = { &collector };
        ((BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48_*)pinstanceExtra)->BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(visitor);

        bool bswapped = false;
        if (RobotWorkBench_Codsworth_pForm && RobotWorkBench_Codsworth_pForm == sprobot->pObjectReference)
            bswapped = SwapMods(*sprobot, modAndIdxA, BuildABot_CodsworthReplacementA);
        else
        {
            TESActorBase* pbase = RobotWorkBench_Curie_pForm;
            if (pbase && pbase == sprobot->spExtraList->GetLevCreaOriginalBase())
                bswapped = SwapMods(*sprobot, modAndIdxA, BuildABot_CurieReplacementA);
        }

        for (int i = (int)modAndIdxA.size - 1; i >= 0; --i)
        {
            const BGSMod::Attachment::Mod* pmod = modAndIdxA[i].first;
            if (pmod && pmod->GetFlag7())
            {
                pinstanceExtra->RemoveMod(pmod, modAndIdxA[i].second);
                modAndIdxA.RemoveAt(i);
            }
        }

        BuildABot_pModRootNode = ModTreeNode::BuildModTree(modAndIdxA);
        if (BuildABot_pModRootNode)
            ModTreeNode::AddNodesFor3DConnectPoints(*BuildABot_pModRootNode, sprobot->Get3D());
        UpdateSelectionExcludedMods();
        if (bswapped)
        {
            SwapRace(*sprobot);
            Actor* pactor = sprobot->cFormType == 0x41 ? (Actor*)(TESObjectREFR*)sprobot : 0;
            if (pactor)
            {
                UpdateActorModEffects(*pactor);
                pactor->CastPermanentMagic(true, true);
            }
        }
    }
}
}
}   // namespace ns_BuildABot_BuildModTree
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ea780  game/interface/BuildABot.cpp:2436
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_UpdateActorModEffects {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
bool BaseExtraList_RemoveExtra_uchar(void*, uint8_t);
struct WriteGuard {
    void* held;
    WriteGuard(void* lock) : held(lock) { BSReadWriteLock_LockForWrite(held); }
    ~WriteGuard() { if (held) BSReadWriteLock_UnlockWrite(held); }
};
struct ExtraDataList {
    void remove(uint8_t kind) { WriteGuard guard(lock()); BaseExtraList_RemoveExtra_uchar(entries(), kind); }
    void* entries() { return this + 8; }
    void* lock() { return this + 0x20; }
};
struct Actor {
    TESBoundObject* object() { return *(TESBoundObject**)(this + 0xe0); }
    ExtraDataList* extra() { return *(ExtraDataList**)(this + 0x100); }
};
struct FormList : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};
struct InstanceData {
    FormList* items() { return *(FormList**)(this + 0x10); }
};
template<class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T* appendSlot() {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (index != 0xffffffffu) {
            T* slot = static_cast<T*>(data) + index;
            return slot;
        }
        return 0;
    }
};
typedef BSScrapArray<TESBoundObject*> ItemArray;
struct Visitor {
    TESForm** item;
    ItemArray* array;
    bool* found;
};
extern uint8_t BuildABot_EquipWeapFirstKeywords_at_8[];
extern uint8_t BuildABot_InitializedAnimation;
extern uint8_t BuildABot_bQueueAnimInit;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pBuffer;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap;
extern uint32_t BuildABot_AnimLoadFormBuffer_Buffer_uiSize;
extern void* BuildABot_AnimLoadFormBuffer_iBufferSize;
bool BaseExtraList_RemoveExtra_uchar(void*, uint8_t);
InstanceData* ExtraDataList_CreateInstanceData(ExtraDataList*, TESBoundObject*, bool);
InstanceData* ExtraDataList_GetInstanceData(ExtraDataList*);
bool TESContainer_ContainerCanHoldForm(const TESForm*);
void TESObjectREFR_InitLeveledItems(Actor*);
void BuildABot_RemoveInstanceDataEffects(Actor&);
bool BuildABot_DoesEquipWeaponHaveOrderHint(const Actor&);
void BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c(ItemArray*, Actor**);
void BSTScatterTableBase_ForEachImpl_lambda_a2667641(void*, Visitor**);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void ScrapHeap_Deallocate(void*, void*);

void BuildABot_UpdateActorModEffects(Actor& arRobot) {
    bool hadOrderHint = BuildABot_DoesEquipWeaponHaveOrderHint(arRobot);
    BuildABot_RemoveInstanceDataEffects(arRobot);
    arRobot.extra()->remove(0xba);
    ExtraDataList_CreateInstanceData(arRobot.extra(), arRobot.object(), true);
    TESObjectREFR_InitLeveledItems(&arRobot);
    InstanceData* instance = ExtraDataList_GetInstanceData(arRobot.extra());
    if (!instance || !instance->items()) return;
    FormList* list = instance->items();
    ItemArray forcedInvItemA;
    for (TESForm* item : *list) {
        if (item && TESContainer_ContainerCanHoldForm(item)) {
            bool found = false;
            if (item->cFormType == 0x2b) {
                Visitor visit = { &item, &forcedInvItemA, &found };
                Visitor* visitor = &visit;
                BSTScatterTableBase_ForEachImpl_lambda_a2667641(BuildABot_EquipWeapFirstKeywords_at_8, &visitor);
                if (found) continue;
            }
            TESBoundObject** slot = forcedInvItemA.appendSlot();
            if (slot) *slot = static_cast<TESBoundObject*>(item);
        }
    }
    {
        Actor* actor = &arRobot;
        BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c(&forcedInvItemA, &actor);
    }
    if (hadOrderHint != BuildABot_DoesEquipWeaponHaveOrderHint(arRobot)) {
        BuildABot_bQueueAnimInit = 1;
        ScrapHeap_Deallocate(BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap, BuildABot_AnimLoadFormBuffer_Buffer_pBuffer);
        BuildABot_AnimLoadFormBuffer_Buffer_pBuffer = 0;
        BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap = 0;
        BuildABot_AnimLoadFormBuffer_Buffer_uiSize = 0;
        BuildABot_AnimLoadFormBuffer_iBufferSize = 0;
        BuildABot_InitializedAnimation = 0;
    }
}
}   // namespace ns_BuildABot_UpdateActorModEffects
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409eb680  game/interface/BuildABot.cpp:911
namespace ns_BuildABot_UpdateRobotAndModTreeSelection {
class BGSInventoryList;
class TESBoundObject;
class TESFile;



// src: reasoned from the scoped read lock in the extra-data lookup.
template <class T>
struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(uint8_t type) const
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> readLock(lock);
        return extraData.GetExtraData(type);
    }
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }





class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

namespace BuildABot
{
    // src: reasoned from the state passed to the mod-index visitor.
    struct UpdateModSelection
    {
        BGSObjectInstanceExtra*& robotInstance;
        BGSObjectInstanceExtra*& selectedInstance;
        bool& modTreeChanged;
    };

    struct MatchModSelection
    {
        bool& foundMod;
        const UpdateModSelection& updateSelection;
    };

    struct VisitSelectedMod
    {
        const MatchModSelection& matchSelection;
    };

    enum { kObjectInstanceExtra = 0x35 };
    bool UpdateRobotAndModTreeSelection(TESObjectREFR& arRobot, BGSObjectInstanceExtra* apObjectInstanceExtra);
}

extern const void* BuildABot_pModRootNode;

// BGSObjectInstanceExtra::ForEachModIndexData for the selection visitor.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(const BGSObjectInstanceExtra* instance,
                   const BuildABot::VisitSelectedMod& visitor);

// src: PC_PDB_2019 0x1409eb680
bool BuildABot::UpdateRobotAndModTreeSelection(TESObjectREFR& arRobot,
                                              BGSObjectInstanceExtra* apObjectInstanceExtra)
{
    bool modTreeChanged = false;
    if (apObjectInstanceExtra && BuildABot_pModRootNode)
    {
        BGSObjectInstanceExtra* probotObjectInstanceExtra =
            reinterpret_cast<BGSObjectInstanceExtra*>(arRobot.spExtraList->GetExtraData(kObjectInstanceExtra));

        const UpdateModSelection updateSelection = {
            probotObjectInstanceExtra, apObjectInstanceExtra, modTreeChanged
        };
        bool foundMod = false;
        const MatchModSelection matchSelection = { foundMod, updateSelection };
        const VisitSelectedMod visitor = { matchSelection };
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(apObjectInstanceExtra, visitor);
        return modTreeChanged;
    }
    return false;
}
}   // namespace ns_BuildABot_UpdateRobotAndModTreeSelection

// @f4 0x1409eb8a0  game/interface/BuildABot.cpp:1105
namespace ns_BuildABot_DetachMod3d {
struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct NiAVObject;
struct NiNode {
  void **methods;
  void detach(NiAVObject *child) {
    typedef void (*Detach)(NiNode *, NiAVObject *);
    reinterpret_cast<Detach>(methods[61])(this, child);
  }
};
struct NiAVObject {
  char base[0x28];
  NiNode *parent;
};
struct ChunkQueueCopy : ChunkQueue<NiAVObject *> {
  ~ChunkQueueCopy();
};
struct LocalChunkQueue : ChunkQueue<BSFadeNode *> {
  ~LocalChunkQueue();
};
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
namespace BuildABot {
typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;
struct CollectModNodes {
  BGSObjectInstanceExtra *&extra;
  const ModAndIndex &mod;
  ChunkQueueCopy &geometry;
  LocalChunkQueue &fadeNodes;
};
void BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f(NiAVObject *, const CollectModNodes &);
// src: PC_PDB_2019 0x1409eb8a0
void DetachMod3d(NiAVObject *ap3d,
                 BGSObjectInstanceExtra *apObjectInstanceExtra,
                 const ModAndIndex &arModAndIdx) {
  ChunkQueueCopy modGeomA;
  LocalChunkQueue fadeNodeA;
  {
    CollectModNodes visitor = {apObjectInstanceExtra, arModAndIdx, modGeomA,
                               fadeNodeA};
    BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f(ap3d, visitor);
  }
  for (NiAVObject *object : modGeomA) {
    if (object->parent)
      object->parent->detach(object);
  }
  for (BSFadeNode *node : fadeNodeA)
    node->UpdateGeomArray(-1);
}
} // namespace BuildABot
}   // namespace ns_BuildABot_DetachMod3d

// @f4 0x1409ebba0  game/interface/BuildABot.cpp:1153
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_SwapMods {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSInventoryList;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// TESForm::GetFormByNumericID (non-virtual static, not yet declared in TESForm.h)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

template <class A, class B>
struct BSTTuple {
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

    BSReadWriteLock* pLock;
};


class ExtraDataList {
public:
    void* pVTable;
    BaseExtraList kExtraData;
    BSReadWriteLock kExtraRWLock;
};

namespace BGSMod {
    namespace Attachment {
        class Mod : public TESForm {};
    }
}

class BGSObjectInstanceExtra {
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucAttachIndex, unsigned char aucRank, bool abRemoveRankZero);
};


class TESBoundObject;
struct OBJ_REFR {
    NiPoint3 Angle;
    float fAnglePad;
    NiPoint3 Location;
    float fLocationPad;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void RefrVirtual4A();
    virtual void RefrVirtual4B();
    virtual void RefrVirtual4C();
    virtual void RefrVirtual4D();
    virtual void RefrVirtual4E();
    virtual void RefrVirtual4F();
    virtual void RefrVirtual50();
    virtual void RefrVirtual51();
    virtual void RefrVirtual52();
    virtual void RefrVirtual53();
    virtual void RefrVirtual54();
    virtual void RefrVirtual55();
    virtual void RefrVirtual56();
    virtual void RefrVirtual57();
    virtual void RefrVirtual58();
    virtual void RefrVirtual59();
    virtual void RefrVirtual5A();
    virtual void RefrVirtual5B();
    virtual void RefrVirtual5C();
    virtual void RefrVirtual5D();
    virtual void RefrVirtual5E();
    virtual void RefrVirtual5F();
    virtual void RefrVirtual60();
    virtual void RefrVirtual61();
    virtual void RefrVirtual62();
    virtual void RefrVirtual63();
    virtual void RefrVirtual64();
    virtual void RefrVirtual65();
    virtual void RefrVirtual66();
    virtual void RefrVirtual67();
    virtual void RefrVirtual68();
    virtual void RefrVirtual69();
    virtual void RefrVirtual6A();
    virtual void RefrVirtual6B();
    virtual void RefrVirtual6C();
    virtual void RefrVirtual6D();
    virtual void RefrVirtual6E();
    virtual void RefrVirtual6F();
    virtual void RefrVirtual70();
    virtual void RefrVirtual71();
    virtual void RefrVirtual72();
    virtual void RefrVirtual73();
    virtual void RefrVirtual74();
    virtual void RefrVirtual75();
    virtual void RefrVirtual76();
    virtual void SetChanged(unsigned int auiFlags);
    virtual void RefrVirtual78();
    virtual void RefrVirtual79();
    virtual void RefrVirtual7A();
    virtual void RefrVirtual7B();
    virtual void RefrVirtual7C();
    virtual void RefrVirtual7D();
    virtual void RefrVirtual7E();
    virtual void RefrVirtual7F();
    virtual void RefrVirtual80();
    virtual void RefrVirtual81();
    virtual void RefrVirtual82();
    virtual void RefrVirtual83();
    virtual void RefrVirtual84();
    virtual void RefrVirtual85();
    virtual void RefrVirtual86();
    virtual void RefrVirtual87();
    virtual void RefrVirtual88();
    virtual void RefrVirtual89();
    virtual void RefrVirtual8A();
    virtual void RefrVirtual8B();
    virtual NiAVObject* Get3D() const;

    void* pActiveGraphSinkVtbl;
    void* pAnimGraphSinkVtbl;
    void* pInventorySinkVtbl;
    void* pAnimGraphHolderVtbl;
    void* pKeywordBaseVtbl;
    void* pActorValueOwnerVtbl;
    uint64_t ActorValueEventSource[11];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    void* pExtraCellField;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

template <class Key, class T>
struct BSTScatterTableEntry {
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class T, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    static unsigned int Hash(Key aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    __forceinline Entry* Find(const Key& arKey) const {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries) {
            return 0;
        }
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext) {
            return 0;
        }
        Entry* pResult = 0;
        do {
            if (pEntry->key == arKey) {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    __forceinline bool GetValue(Key aKey, T& arValue) const {
        Entry* pEntry = Find(aKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

extern BSTHashMap<unsigned int, unsigned char, BSTDefaultScatterTable> BuildABot_AssignedModToIndexMap;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() {}
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }
        iterator& operator++() { ++pItem; return *this; }
        iterator& operator--() { --pItem; return *this; }
        iterator operator+(int aiOffset) const { return iterator(pItem + aiOffset); }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    __forceinline iterator begin() { return !size ? 0 : static_cast<T*>(data); }
    __forceinline iterator end() { return !size ? 0 : static_cast<T*>(data) + size; }
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t auiIndex) const { return QData()[auiIndex]; }

    __forceinline iterator insert(iterator aPos, const T& arItem) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pItem - static_cast<T*>(data));
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), data, capacity, uiIndex, sizeof(T))) {
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
            return static_cast<T*>(data) + uiIndex;
        }
        return end();
    }

    __forceinline void RemoveAt(uint32_t auiIndex) {
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    __forceinline iterator erase(iterator aPos) {
        uint32_t uiIndex = static_cast<uint32_t>(aPos.pItem - static_cast<T*>(data));
        RemoveAt(uiIndex);
        return !size ? 0 : static_cast<T*>(data) + (uiIndex - 1);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIdx;

namespace BuildABot {
    void DetachMod3d(NiAVObject* apRoot, BGSObjectInstanceExtra* apInstanceExtra, const ModAndIdx& arModAndIdx);
    void RemoveInstanceDataEffects(TESObjectREFR& arRobot);

    // src: PC_PDB_2019 0x1409ebba0
    bool SwapMods(TESObjectREFR& arRobot, BSScrapArray<ModAndIdx>& arModAndIdxA, const BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator>& arModSwapA) {
        BGSObjectInstanceExtra* pInstanceExtra;
        {
            ExtraDataList* pList = arRobot.spExtraList;
            BSAutoReadLock locker(&pList->kExtraRWLock);
            pInstanceExtra = reinterpret_cast<BGSObjectInstanceExtra*>(pList->kExtraData.GetExtraData(0x35));
        }
        bool bChanged = false;
        for (ModAndIdx* it = arModAndIdxA.begin().pItem; it != arModAndIdxA.end().pItem; ++it) {
            if (it->first) {
                unsigned int uiModID = it->first->iFormID;
                unsigned int uiSwapIndex = 0xFFFFFFFF;
                for (unsigned int i = 0; i < arModSwapA.GetSize() && uiSwapIndex == 0xFFFFFFFF; ++i) {
                    if (uiModID == arModSwapA[i].first) {
                        uiSwapIndex = i;
                    }
                }
                if (uiSwapIndex != 0xFFFFFFFF) {
                    unsigned int uiNewID = arModSwapA[uiSwapIndex].second;
                    bChanged = true;
                    ModAndIdx& rModAndIdx = *it;
                    BGSMod::Attachment::Mod* pNewMod = static_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(uiNewID));
                    pInstanceExtra->RemoveMod(rModAndIdx.first, rModAndIdx.second);
                    DetachMod3d(arRobot.Get3D(), pInstanceExtra, rModAndIdx);
                    if (pNewMod) {
                        unsigned char ucIndex = rModAndIdx.second;
                        BuildABot_AssignedModToIndexMap.GetValue(pNewMod->iFormID, ucIndex);
                        rModAndIdx.first = pNewMod;
                        rModAndIdx.second = ucIndex;
                        pInstanceExtra->AddMod(*pNewMod, ucIndex, 1, false);
                        for (unsigned int j = uiSwapIndex + 1; j < arModSwapA.GetSize() && arModSwapA[j].first == uiModID; ++j) {
                            BGSMod::Attachment::Mod* pExtraMod = static_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(arModSwapA[j].second));
                            if (pExtraMod) {
                                unsigned char ucExtraIndex = rModAndIdx.second;
                                BuildABot_AssignedModToIndexMap.GetValue(pExtraMod->iFormID, ucExtraIndex);
                                pInstanceExtra->AddMod(*pExtraMod, ucExtraIndex, 1, false);
                                it = arModAndIdxA.insert(it + 1, ModAndIdx(pExtraMod, ucExtraIndex)).pItem;
                            }
                        }
                    } else {
                        it = arModAndIdxA.erase(it).pItem;
                    }
                }
            }
        }
        if (bChanged) {
            RemoveInstanceDataEffects(arRobot);
            arRobot.SetChanged(0x33);
        }
        return bChanged;
    }
}
}   // namespace ns_BuildABot_SwapMods
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ecab0  game/interface/BuildABot.cpp:2064
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_lambda_7de3b4a7_operator_call {
// src: PC_PDB_2019 0x1409ecab0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSObjectInstanceExtra;
namespace BGSMod { namespace Attachment { class Mod; } }

template <class T1, class T2> struct BSTTuple { T1 first; T2 second; };
typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int auiSeed);
}

class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void Unk_04c(); virtual void Unk_04d();
    virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef();
    virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene();
    virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause();
    virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle();
    virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void Unk_070(); virtual void Unk_071();
    virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget();
    virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok();
    virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach(); virtual void Unk_08b();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)  src: PC_PDB_2019 0x140405e50
};


class BGSObjectInstanceExtra
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char acIndex);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return GetData()[index]; }
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>&, bool);

template <class T, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& array, const Value& value)
{
    uint32_t index = UINT32_MAX;
    for (uint32_t i = 0; i < array.QSize() && index == UINT32_MAX; ++i) {
        if (array[i] == value)
            index = i;
    }
    return index;
}

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiCount)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    class iterator
    {
    public:
        iterator(T* ap) : p(ap) {}
        iterator(const iterator& a) : p(a.p) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& a) const { return p != a.p; }
        T* p;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};


namespace BuildABot
{
class ModTreeNode
{
public:
    void SetSelectedMod(const BGSMod::Attachment::Mod* mod)
    {
        uint32_t index = Find(AvailableModA, mod);
        if (index != UINT32_MAX && index != SelectedModIdx) {
            SelectedModIdx = index;
            ClearArray(ChildrenA, true);
            if (AvailableModA[SelectedModIdx])
                RebuildChildArray();
        }
    }
    void RebuildChildArray();

    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
};

ModTreeNode* FindModTreeNode(ModTreeNode& arRoot, const BGSMod::Attachment::Mod* apMod, unsigned char acIndex);
void CollectModsUnderNode(const ModTreeNode& arNode, BSScrapArray<ModAndIndex>& arMods);
void DetachMod3d(NiAVObject* apObject, BGSObjectInstanceExtra* apExtra, const ModAndIndex& arModAndIdx);
}

struct BSTSetEntry
{
    const BGSMod::Attachment::Mod* key;
    BSTSetEntry* pNext;
};

// BSTSet<const BGSMod::Attachment::Mod*>  src: reasoned
class ModSet
{
public:
    unsigned int Hash(const BGSMod::Attachment::Mod* const& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
        return uiHash;
    }

    BSTSetEntry* GetAtImpl(BSTSetEntry* apTable, unsigned int auiHash, const BGSMod::Attachment::Mod* const& akKey) const
    {
        if (apTable) {
            BSTSetEntry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey)
                        return pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEOL);
            }
        }
        return 0;
    }

    bool Contains(const BGSMod::Attachment::Mod* const& akKey) const
    {
        return GetAtImpl(pTable, Hash(akKey), akKey) != 0;
    }

    unsigned __int64 uiUnknown00;    // meaning unknown
    unsigned int uiUnknown08;        // meaning unknown
    unsigned int uiSize;             // 0x0c
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BSTSetEntry* pEOL;               // 0x18
    unsigned __int64 uiAllocator;    // 0x20
    BSTSetEntry* pTable;             // 0x28
};

extern ModSet BuildABot_SelectionExcludedMods;
extern BuildABot::ModTreeNode* BuildABot_pModRootNode;

struct lambda_7de3b4a761200dacb87051375312a49a
{
    int operator()(const ModAndIndex& arModAndIdx) const;
    NiPointer<TESObjectREFR>& sprobot;
    BGSObjectInstanceExtra*& pobjectInstanceExtra;
};

int lambda_7de3b4a761200dacb87051375312a49a::operator()(const ModAndIndex& arModAndIdx) const
{
    if (BuildABot_SelectionExcludedMods.Contains(arModAndIdx.first)) {
        BuildABot::ModTreeNode* pnode = BuildABot::FindModTreeNode(*BuildABot_pModRootNode, arModAndIdx.first, arModAndIdx.second);
        if (pnode) {
            BSScrapArray<ModAndIndex> modAndIdxForRemovalA(0x14);
            BuildABot::CollectModsUnderNode(*pnode, modAndIdxForRemovalA);
            for (auto& rModAndIdx : modAndIdxForRemovalA) {
                BuildABot::DetachMod3d(sprobot->Get3D(), pobjectInstanceExtra, rModAndIdx);
                if (rModAndIdx.first)
                    pobjectInstanceExtra->RemoveMod(rModAndIdx.first, rModAndIdx.second);
            }
            pnode->SetSelectedMod(0);
        }
    }
    return 1;
}
}   // namespace ns_BuildABot_lambda_7de3b4a7_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ecf00  game/interface/BuildABot.cpp:2130
namespace ns_BuildABot_QueuePreviewMod {
class BaseExtraList;
class TBO_InstanceData;
class ActorValueInfo;


class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BSAutoReadLock;
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const;
  char data[0x18];
};

class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

class BGSObjectInstanceExtra {
public:
  static BGSObjectInstanceExtra *MakeCopy(const BSExtraData &arCopy);
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&refCount)); }
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((newRefCount & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned refCount;
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arActorValue) const;
};

class BSTEventSinkPad {
public:
  virtual ~BSTEventSinkPad();
  char pad[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkPad, public ActorValueOwner {
public:
  char pad60[0x100 - 0x60];
  ExtraDataList *extraList;
};

class Actor : public TESObjectREFR {};

class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pCarryWeight;
};

extern float Actor_GetMaxCarryWeight(Actor *self);

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iHandle(other.iHandle) {}
  unsigned iHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iHandle) {
      unsigned index = aHandle.iHandle & 0x1fffff;
      unsigned age = aHandle.iHandle & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (spSmartPointerOut.pObject->refCount >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

template <class I> class BSPointerHandleSmartPointer;
template <class T>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> ahHandle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, *this);
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(T *p) {
    T *old = pObject;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pObject = p;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
  T *pObject;
};

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct ModTreeNode {
  char pad00[0x20];
  const BGSMod::Attachment::Mod **pMods;
  unsigned capacity;
  char pad2c[4];
  unsigned size;
  char pad34[0x48 - 0x34];
  unsigned uiSelected;
};

extern BSPointerHandle<TESObjectREFR> BuildABot_hBuildRobot;
extern BGSObjectInstanceExtra *BuildABot_pOriginalObjectInstanceExtra;
extern const BGSMod::Attachment::Mod *BuildABot_pQueuedPreviewMod;
extern bool BuildABot_QueuedPreviewMod;
extern bool BuildABot_PreviousModSet;
extern BSTSmartPointer<TBO_InstanceData> BuildABot_spOriginalInstanceData;
extern float BuildABot_OriginalHealth;
extern float BuildABot_OriginalCarryWeight;
extern ModTreeNode *BuildABot_pCurrentModNode;
extern const BGSMod::Attachment::Mod *BuildABot_pPreviousMod;

namespace BuildABot {
void QueuePreviewMod(const BGSMod::Attachment::Mod *apNewMod, const BGSMod::Attachment::Mod *apPrevMod);
}

// src: PC_PDB_2019 0x1409ecf00
void BuildABot::QueuePreviewMod(const BGSMod::Attachment::Mod *apNewMod, const BGSMod::Attachment::Mod *apPrevMod) {
  BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(
      BuildABot_hBuildRobot);
  BuildABot_pQueuedPreviewMod = apNewMod;
  BuildABot_QueuedPreviewMod = true;
  if (!BuildABot_pOriginalObjectInstanceExtra) {
    BuildABot_pOriginalObjectInstanceExtra = BGSObjectInstanceExtra::MakeCopy(*sprobot->extraList->GetByType(0x35));
    Actor *pactor = sprobot->cFormType == 0x41 ? static_cast<Actor *>(sprobot.pObject) : 0;
    BuildABot_spOriginalInstanceData = pactor->extraList->GetInstanceData();
    ActorValue &ractorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    BuildABot_OriginalHealth = pactor->GetActorValue(*ractorValues.pCarryWeight);
    BuildABot_OriginalCarryWeight = Actor_GetMaxCarryWeight(pactor);
  }
  if (apNewMod && !BuildABot_PreviousModSet) {
    if (apPrevMod) {
      BuildABot_pPreviousMod = apPrevMod;
    } else {
      ModTreeNode *pnode = BuildABot_pCurrentModNode;
      unsigned uiIndex = pnode->uiSelected;
      BuildABot_pPreviousMod = uiIndex < pnode->size ? pnode->pMods[uiIndex] : 0;
    }
    BuildABot_PreviousModSet = true;
  }
}
}   // namespace ns_BuildABot_QueuePreviewMod

// @f4 0x1409ed490  game/interface/BuildABot.cpp:2203
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BuildABot_AttemptRemovedModsAttach {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t count) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), count, sizeof(T)); }
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if ((*this)[i] == item)
                index = i;
        }
        return index;
    }
    void Clear(bool freeBuffer)
    {
        if (this->data) {
            if (freeBuffer)
                this->Deallocate();
            size = 0;
        }
    }
    void Remove(uint32_t index)
    {
        if (size == 1) {
            Clear(false);
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& other) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    BSScrapArray(uint32_t count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};

class BGSKeyword {
public:
    enum KeywordType {
        KEYWORD_ATTACH_POINT = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

class BGSTypedKeywordValueArray {
public:
    uint32_t QSize() const { return size; }
    uint16_t operator[](uint32_t index) const { return values[index]; }

    uint16_t* values;
    uint32_t size;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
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
    BGSTypedKeywordValueArray attachParents;
};
}
}

class BGSObjectInstanceExtra {
public:
    void AddMod(const BGSMod::Attachment::Mod& mod, unsigned char attachIndex, unsigned char rank, bool update);
};

template <class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>& items, bool freeBuffer);

namespace BuildABot {
class ModTreeNode {
    ModTreeNode* AddChild(const BGSKeyword& keyword, unsigned char index, bool unk);

public:
    __forceinline void SelectMod(uint32_t index)
    {
        modIndex = index;
        ClearArray(children, true);
        const BGSMod::Attachment::Mod*& selected = mods[modIndex];
        if (selected) {
            if (parent && parent->attachIndex)
                attachIndex = parent->attachIndex;
            const BGSMod::Attachment::Mod* mod = selected;
            if (mod) {
                for (uint32_t i = 0; i < mod->attachParents.QSize(); ++i) {
                    BGSKeyword* keyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KEYWORD_ATTACH_POINT, mod->attachParents[i]);
                    if (keyword)
                        AddChild(*keyword, attachIndex, true);
                }
            }
        }
    }
    uint64_t unk00;
    BSTArray<ModTreeNode*, BSTArrayHeapAllocator> children;
    BSTArray<const BGSMod::Attachment::Mod*, BSTArrayHeapAllocator> mods;
    ModTreeNode* parent;
    uint64_t unk40;
    uint32_t modIndex;
    unsigned char attachIndex;
};

void AttemptRemovedModsAttach(BGSObjectInstanceExtra* apObjectInstanceExtra);

// @f4-second-body 0x1409e9350
inline ModTreeNode* FindModTreeNode(ModTreeNode& node, const BGSMod::Attachment::Mod* mod, unsigned char attachIndex)
{
    ModTreeNode* found = 0;
    if (node.attachIndex == attachIndex && node.mods.Find(mod) != 0xffffffff)
        return &node;
    for (uint32_t i = 0; i < node.children.QSize() && !found; ++i) {
        if (node.children[i])
            found = FindModTreeNode(*node.children[i], mod, attachIndex);
    }
    return found;
}
}

typedef BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> ModAndIndex;

extern BuildABot::ModTreeNode* BuildABot_pCurrentModNode;
extern BSTArray<ModAndIndex, BSTArrayHeapAllocator> BuildABot_ModAndIdxRemovedFromCurrentNodeA;

// src: PC_PDB_2019 0x1409ed490
void BuildABot::AttemptRemovedModsAttach(BGSObjectInstanceExtra* apObjectInstanceExtra)
{
    if (BuildABot_pCurrentModNode) {
        BSScrapArray<ModAndIndex> tempModAndIdxForRemovalA(BuildABot_ModAndIdxRemovedFromCurrentNodeA.QSize());
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.CopyTo(tempModAndIdxForRemovalA);

        bool attached;
        do {
            attached = false;
            for (uint32_t i = 0; i < tempModAndIdxForRemovalA.QSize() && !attached; ++i) {
                ModTreeNode* root = BuildABot_pCurrentModNode;
                const BGSMod::Attachment::Mod* mod = tempModAndIdxForRemovalA[i].first;
                ModTreeNode* node = FindModTreeNode(*root, mod, tempModAndIdxForRemovalA[i].second);
                if (node && root != node) {
                    attached = true;
                    uint32_t index = node->mods.Find(mod);
                    if (index != 0xffffffff && index != node->modIndex)
                        node->SelectMod(index);
                    if (apObjectInstanceExtra)
                        apObjectInstanceExtra->AddMod(*tempModAndIdxForRemovalA[i].first, tempModAndIdxForRemovalA[i].second, 1, true);
                    tempModAndIdxForRemovalA.Remove(i);
                }
            }
        } while (attached);
    }
}
}   // namespace ns_BuildABot_AttemptRemovedModsAttach
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409ed760  game/interface/BuildABot.cpp:2342
namespace ns_BuildABot_DoesEquipWeaponHaveOrderHint {
struct EquippedItemArray;

// Private stand-in until Actor lands in include/.
struct ActorBase {
    uint64_t reserved[96];
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* process);
EquippedItemArray* AIProcess_GetEquippedItemArray(AIProcess* process);

struct HintFinder {
    bool* found;
};
void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(EquippedItemArray* items, HintFinder* functor);

namespace BuildABot {
// src: PC_PDB_2019 0x1409ed760
bool DoesEquipWeaponHaveOrderHint(const Actor& arRobot);
}

bool BuildABot::DoesEquipWeaponHaveOrderHint(const Actor& arRobot)
{
    bool hasEquippedWeapWithHint = false;
    AIProcess* process = arRobot.pCurrentProcess;
    if (process) {
        HintFinder finder = { &hasEquippedWeapWithHint };
        BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
        EquippedItemArray* items = AIProcess_GetEquippedItemArray(process);
        if (items) {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(items, &finder);
        }
    }
    return hasEquippedWeapWithHint;
}
}   // namespace ns_BuildABot_DoesEquipWeaponHaveOrderHint

// @f4 0x1409edb70  game/interface/BuildABot.cpp:2489
namespace ns_BuildABot_lambda_5340594c_operator_call {
class TBO_InstanceData;
struct InstanceDispatch {
    void* (*destroy)(TBO_InstanceData*, unsigned int flags);
};
class TBO_InstanceData {
public:
    InstanceDispatch* methods;
    volatile long references;
    void release() {
        if (_InterlockedDecrement(&references) == 0)
            methods->destroy(this, 1);
    }
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        if (data) data->release();
    }
    TESForm* form;
    TBO_InstanceData* data;
};
class ActorEquipManager {
public:
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int, void*, bool, bool, bool, bool, bool);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
struct EquipVisitor {
    Actor* actor;
    int BuildABot_lambda_5340594c_operator_call(TESForm* form) const;
};
// src: PC_PDB_2019 0x1409edb70
int EquipVisitor::BuildABot_lambda_5340594c_operator_call(TESForm* apObj) const {
    BGSObjectInstance object(apObj, 0);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(actor, object, 0, 1, 0, false, false, false, true, false);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_5340594c_operator_call

// @f4 0x1409efe70  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_0180d530 {
// AIProcess_ForEachEquippedItem_lambda_0180d530: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_0180d530(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_0180d530
