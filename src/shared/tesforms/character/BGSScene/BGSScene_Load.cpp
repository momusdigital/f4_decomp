#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include <new>

#include "IKeywordFormBase.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "shared/NoOpPreviousValueFunctor.h"

static inline void *HeapAllocate(size_t size) {
  return MemoryManager::Instance().Allocate(size, 0, false);
}
static inline void HeapFree(void *mem) { MemoryManager::Instance().Deallocate(mem, false); }

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESFile {
public:
  char fileData[0x2b8];
  unsigned m_actualChunkSize;
};

class BGSKeywordForm {
public:
  BGSKeywordForm();
  char data[0x20];
};
class BGSScenePhase {
public:
  BGSScenePhase();
  ~BGSScenePhase();
  char data[0x18];
};
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  virtual bool Load(TESFile *apFile);
};
class TESQuest;

template <class T>
static __forceinline void Append(BSTArray<T, BSTArrayHeapAllocator> &array, const T &item) {
  unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array),
                                          array.capacity, sizeof(T));
  if (index != 0xffffffff)
    new (static_cast<T *>(array.data) + index) T(item);
}

class BGSScene : public TESForm, public IKeywordFormBase {
public:
  unsigned m_uFlags;
  BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> PhasesA;
  BSTArray<unsigned, BSTArrayHeapAllocator> ActorsA;
  BSTArray<unsigned, BSTArrayHeapAllocator> ActorFlagsA;
  BSTArray<unsigned, BSTArrayHeapAllocator> ActorProgressionFlagsA;
  BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  TESCondition RepeatConditions;
  bool Load(TESFile *apFile);
};

// Direct member calls pass their object first.
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, uint64_t auiData, unsigned int aInitialValue);
// The chunk dispatch compares the full 32-bit tag.
extern CHUNK_ID TESFile_GetTESChunk(TESFile *self);
extern void BGSKeywordForm_Load(BGSKeywordForm *self, class TESFile *apFile);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
// Both Add calls receive the actor array first. Only the progression flags pass by reference.
extern unsigned int BSTArray_unsigned_int_BSTArrayHeapAllocator_Add(BSTArray<unsigned, BSTArrayHeapAllocator> *self,
                                  unsigned int const &aValue);
extern unsigned int BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_int(BSTArray<unsigned, BSTArrayHeapAllocator> *self, int flags);
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile);
extern void TESCondition_Load(TESCondition *self, class TESFile *apFile);
extern void BGSScene_SetDialogueCameraDistance(BGSScene *self, float afDistance);
// The action type comes from a two-byte chunk and is zero-extended for the factory.
extern class BGSSceneAction *BGSSceneAction_CreateAction(int aeType);
extern void BGSScene_AddAction(BGSScene *self, class BGSSceneAction *apAction);
extern bool BGSScenePhase_Load(BGSScenePhase *self, class TESFile *apFile);
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile);
extern void BGSScene_SetMaxDialogueFOV(BGSScene *self, float afFOV);
extern void BGSScene_SetMaxDialogueDistance(BGSScene *self, float afDistance);
extern void BGSMod_Template_Items_Load(BGSMod::Template::Items *self, class TESFile *apFile);
extern void BGSScene_SetQuestStages(BGSScene *self, unsigned short ausBeginStage, unsigned short ausEndStage);
extern bool TESFile_NextChunk(TESFile *self);

struct KeywordEntry {
  void Set(const BGSScene *const &aKey, BGSKeywordForm *const &aValue, KeywordEntry *link) {
    key = aKey;
    value = aValue;
    next = link;
  }
  const BGSScene *key;
  BGSKeywordForm *value;
  KeywordEntry *next;
};
struct KeywordTable;
// Rehash takes the same table object as the insertion it retries.
extern void BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm(KeywordTable *self);
struct KeywordTable {
  unsigned flags, capacity, freeCount, lastFree;
  KeywordEntry *sentinel;
  void *allocator;
  KeywordEntry *entries;
  __forceinline KeywordEntry *Find(const BGSScene *const &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(key), 0);
    KeywordEntry *match = 0;
    if (entries) {
      KeywordEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
};

// GetFreeEntry returns a slot in the supplied keyword table.
extern KeywordEntry *BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(KeywordTable *self, KeywordEntry *apTable);

// SetAt receives the table object first. The key and value arguments point to pointer slots.
// @f4-second-body 0x140593870
bool BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(KeywordTable *self, KeywordEntry *apTable, unsigned auiHashValue,
                   const BGSScene *const &aKey, BGSKeywordForm *const &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    KeywordEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      slot->Set(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      KeywordEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        KeywordEntry *available = BSTScatterTableKernel_GetNewEntry_BGSScene_BGSKeywordForm(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(slot->key), 0);
          KeywordEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            available->Set(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(KeywordEntry), slot, sizeof(KeywordEntry));
            head->next = available;
            slot->Set(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
extern KeywordTable BGSScene_AllKeywordDataMap_at_8;
extern unsigned uiActorProgressionFlagDefaults;
extern const unsigned short TESQuestStage_usInvalidStageIndexC;

struct QuestStages {
  unsigned short usBegin, usEnd;
  QuestStages() : usBegin(TESQuestStage_usInvalidStageIndexC), usEnd(TESQuestStage_usInvalidStageIndexC) {}
};

enum SceneChunk {
  kCTDA = 0x41445443,
  kVMAD = 0x44414d56,
  kEDID = 0x44494445,
  kALID = 0x44494c41,
  kOBND = 0x444e424f,
  kOBTE = 0x4554424f,
  kOBML = 0x4c4d424f,
  kANAM = 0x4d414e41,
  kCNAM = 0x4d414e43,
  kDNAM = 0x4d414e44,
  kFNAM = 0x4d414e46,
  kHNAM = 0x4d414e48,
  kLNAM = 0x4d414e4c,
  kPNAM = 0x4d414e50,
  kTNAM = 0x4d414e54,
  kPTRN = 0x4e525450,
  kSTCP = 0x50435453,
  kCRIS = 0x53495243,
  kSCQS = 0x53514353,
  kOBLT = 0x544c424f,
  kNEXT = 0x5458454e,
  kACTV = 0x56544341,
  kKSIZ = 0x5a49534b
};

// src: PC_PDB_2019 0x14058b160
bool BGSScene::Load(TESFile *apFile) {
  unsigned uiid = 0;
  bool bResult = true;
  TESForm_LoadForm(this, apFile);
  TESForm_SetInitialized(this, false);
  BGSKeywordForm *pKeywordData = 0;
  KeywordEntry *pEntry = BGSScene_AllKeywordDataMap_at_8.Find(this);
  if (pEntry)
    pKeywordData = pEntry->value;
  do {
    int chunk = TESFile_GetTESChunk(apFile);
    if (!chunk)
      break;
    if (chunk == kKSIZ) {
      if (!pKeywordData) {
        void *mem = HeapAllocate(sizeof(BGSKeywordForm));
        pKeywordData = mem ? new (mem) BGSKeywordForm : 0;
      }
      const BGSScene *key = this;
      unsigned hash;
      BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(this), 0);
      unsigned hashValue = hash;
      KeywordTable &table = BGSScene_AllKeywordDataMap_at_8;
      NoOpPreviousValueFunctor handler;
      while (!BSTScatterTableKernel_SetAt_BGSScene_BGSKeywordForm_NoOpPreviousValueFunctor(&table, table.entries, hashValue, key, pKeywordData, handler))
        BSTScatterTableBase_Rehash_BGSScene_BGSKeywordForm(&table);
    }
    switch (chunk) {
    case kEDID: {
      MemoryContext nameContext(98);
      MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
      char *text = static_cast<char *>(buffer.pPtr);
      TESFile_GetChunkData_uint(apFile, text, apFile->m_actualChunkSize);
      SetFormEditorID(text);
      break;
    }
    case kOBND:
      LoadObjectBound(apFile);
      break;
    case kVMAD:
      TESForm_LoadVMData(this, apFile);
      break;
    case kCTDA:
      TESCondition_Load(&RepeatConditions, apFile);
      break;
    case kALID: {
      unsigned idata = 0xffffffff;
      TESFile_GetChunkData_uint(apFile, &idata, 4);
      Append(ActorsA, idata);
      BSTArray_unsigned_int_BSTArrayHeapAllocator_Add(&ActorProgressionFlagsA, uiActorProgressionFlagDefaults);
      BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_int(&ActorFlagsA, 0);
      break;
    }
    case kOBTE:
    case kOBML:
    case kOBLT:
      if (BGSMod::Template::Items *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, apFile);
      break;
    case kANAM: {
      unsigned short itype = 0;
      TESFile_GetChunkData_uint(apFile, &itype, 2);
      BGSSceneAction *pAction = BGSSceneAction_CreateAction(itype);
      if (bResult && pAction->Load(apFile))
        BGSScene_AddAction(this, pAction);
      else
        delete pAction;
      break;
    }
    case kCNAM: {
      float fvalue = 0.0f;
      TESFile_GetChunkData_uint(apFile, &fvalue, 4);
      if (fvalue > 0.0f)
        BGSScene_SetDialogueCameraDistance(this, fvalue);
      break;
    }
    case kDNAM: {
      unsigned idata = 0;
      TESFile_GetChunkData_uint(apFile, &idata, 4);
      static_cast<unsigned *>(ActorProgressionFlagsA.data)[uiid++] = idata;
      break;
    }
    case kFNAM:
      TESFile_GetChunkData_uint(apFile, &uiFlags, 4);
      break;
    case kHNAM: {
      MemoryContext phaseContext(107);
      void *mem = HeapAllocate(sizeof(BGSScenePhase));
      BGSScenePhase *pPhase = mem ? new (mem) BGSScenePhase : 0;
      if (bResult && BGSScenePhase_Load(pPhase, apFile)) {
        Append(PhasesA, pPhase);
      } else if (pPhase) {
        pPhase->~BGSScenePhase();
        HeapFree(pPhase);
      }
      break;
    }
    case kLNAM: {
      unsigned idata = 0;
      TESFile_GetChunkData_uint(apFile, &idata, 4);
      static_cast<unsigned *>(ActorFlagsA.data)[uiid] = idata;
      break;
    }
    case kPNAM: {
      unsigned idata = 0;
      TESFile_GetChunkData_uint(apFile, &idata, 4);
      pParentQuest = reinterpret_cast<TESQuest *>(static_cast<size_t>(idata));
      break;
    }
    case kTNAM: {
      unsigned iid;
      TESFile_GetChunkData_uint(apFile, &iid, 4);
      pTemplateScene = reinterpret_cast<BGSScene *>(static_cast<size_t>(iid));
      break;
    }
    case kPTRN:
      LoadPreviewTransform(apFile);
      break;
    case kSTCP:
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case kCRIS: {
      float fvalue = 0.0f;
      TESFile_GetChunkData_uint(apFile, &fvalue, 4);
      if (fvalue > 20.0f)
        BGSScene_SetMaxDialogueFOV(this, fvalue);
      else
        BGSScene_SetMaxDialogueFOV(this, 0.0f);
      break;
    }
    case kSCQS: {
      QuestStages kdata;
      TESFile_GetChunkData_uint(apFile, &kdata, 4);
      BGSScene_SetQuestStages(this, kdata.usBegin, kdata.usEnd);
      break;
    }
    case kNEXT:
      bResult = true;
      break;
    case kACTV: {
      float fvalue = 0.0f;
      TESFile_GetChunkData_uint(apFile, &fvalue, 4);
      if (fvalue > 0.0f)
        BGSScene_SetMaxDialogueDistance(this, fvalue);
      break;
    }
    case kKSIZ:
      BGSKeywordForm_Load(pKeywordData, apFile);
      break;
    }
    bResult = TESFile_NextChunk(apFile);
  } while (bResult);
  return bResult;
}
