// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"
#include <new.h>
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "BSTSingletonImplicit.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FormFactoryBase.h"
#include "shared/QUEST_DATA.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ConsoleLog.h"
#include "Actor.h"
#include "shared/TESCondition.h"
#include "BSTEventSink.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSLocation.h"
#include "types/BGSQuestInstanceText.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESTopicInfo.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BGSSaveLoadGame.h"
#include "types/BGSScene.h"
#include "types/TESFullName.h"
#include "types/BGSQuestObjective.h"
#include "types/TESTopic.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSRefAlias.h"
#include "types/BGSRefCollectionAlias.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/TESObjectCELL.h"
#include "types/TESQuestStageItem.h"
#include "enums/BSContainer.h"

// @f4 0x1405d4b60  shared/tesforms/character/TESQuest.cpp:5018
namespace ns_TESQuest_Load {
class BGSLocAlias;
class BGSQuestObjective;
class BGSRefAlias;
class BGSRefCollectionAlias;
class MemoryManager;
class TESFile;
class TESForm;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
class TESQuestTarget;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize, fileSize, fileOffset;
};
extern int TESFile_GetTESForm(TESFile *self);
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern void TESQuest_SetOffsetForFile(TESQuest *self, class TESFile *apFile,
                          unsigned int aOffset);
extern int TESFile_GetTESChunk(TESFile *self);
extern void *operator_new(unsigned __int64 aSize);
extern bool TESQuestStageItem_Load(TESQuestStageItem *self, class TESFile *apFile);
extern void TESQuestStage_AddStageItem(TESQuestStage *self, class TESQuestStageItem *apItem);
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern unsigned int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias(void *self, class BGSLocAlias *aP0);
extern unsigned int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias(void *self, class BGSRefCollectionAlias *aP0);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias(void *self, class BGSRefAlias *aP0);
extern void TESQuestStage_Load(TESQuestStage *self, class TESFile *apFile);
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);
extern class BSFixedString &BSFixedString_operator_shl(BSFixedString *self,
                                          char const *apString);
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile);
extern void TESCondition_Load(TESCondition *self, class TESFile *apFile);
extern void TESQuestTarget_Load(TESQuestTarget *self, class TESFile *apFile);
extern void TESQuest_AddObjectiveSorted(TESQuest *self, class BGSQuestObjective *apObjective);
extern void BGSQuestObjective_AddTarget(BGSQuestObjective *self,
                          class TESQuestTarget *apTarget);
extern bool TESFile_NextChunk(TESFile *self);
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile);
extern void BGSQuestObjective_Load(BGSQuestObjective *self, class TESFile *apFile);
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile);
extern void TESFullName_LoadFullNameChunk(class TESFullName *apFullName, class TESFile *apFile);
extern void TESQuestStageItem_LoadLogEntry(TESQuestStageItem *self, class TESFile &arFile);
class TESForm {
public:
  virtual ~TESForm();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void InitializeData();
  virtual void ClearData();
  virtual void Load();
  virtual void LoadPartial();
  virtual void LoadEdit();
  virtual void CreateDuplicateForm();
  virtual void AddChange();
  virtual void RemoveChange();
  virtual void FindInFileFast();
  virtual void CheckSaveGame();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void InitLoadGame();
  virtual void FinishLoadGame();
  virtual void Revert();
  virtual void InitItemImpl();
  virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile();
  virtual void GetSavedFormType();
  virtual void GetFormDetailedString();
  virtual void GetKnown();
  virtual void GetRandomAnim();
  virtual void GetPlayable();
  virtual void IsHeadingMarker();
  virtual void IsHeadtrackMarker();
  virtual void GetDangerous();
  virtual void QHasCurrents();
  virtual void GetObstacle();
  virtual void QIsLODLandObject();
  virtual void GetOnLocalMap();
  virtual void GetMustUpdate();
  virtual void SetOnLocalMap();
  virtual void GetIgnoredBySandbox();
  virtual void SetDelete();
  virtual void SetAltered();
  virtual void SaveObjectBound();
  virtual void LoadBoundObjectData(TESFile *);
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform(TESFile *);
  virtual void IsBoundObject();
  virtual void IsObject();
  virtual void IsMagicItem();
  virtual void IsWater();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void GetRefCount();
  virtual void GetTextForParsedSubTag();
  virtual void Copy();
  virtual void BelongsInGroup();
  virtual void CreateGroupData();
  virtual void GetFormEditorIDLength();
  virtual void GetFormEditorID();
  virtual bool SetFormEditorID(const char *);
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void *GetObjectTemplate();
  char formData[0x18];
};

class TESQuest;
class BGSStoryManagerTreeForm : public TESForm {
  char treeState[8];
};
class TESQuestTarget {
public:
  unsigned flags;
  TESCondition objConditions;
  char targetData[0x38 - 0x10];
  TESQuestTarget();
};
class BGSQuestObjective {
public:
  void *strDisplayText;
  TESQuest *pOwnerQuest;
  char objectiveData[0x28 - 0x10];
  BGSQuestObjective();
};
class TESQuestStageItem {
public:
  TESCondition objConditions;
  TESQuest* m_pNextQuest;
  unsigned LogEntry;
  unsigned char m_Data, ucIndex;
  bool m_bHasLogEntry;
  char itemState[0x28 - 0x17];
  TESQuestStageItem();
};
class TESQuestStage {
public:
  char stageData[32];
  TESQuestStage();
};
class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  virtual void Load(TESFile *);
};
class BGSRefAlias : public BGSBaseAlias {
public:
  char aliasState[0x48 - 8];
  BGSRefAlias(TESQuest *, unsigned);
};
extern BGSRefCollectionAlias *BGSRefCollectionAlias_ctor_TESQuest_uint(BGSRefCollectionAlias *, TESQuest *,
                                            unsigned);
class BGSRefCollectionAlias : public BGSBaseAlias {
public:
  char aliasState[0x50 - 8];
  BGSRefCollectionAlias(TESQuest *, unsigned);
};
class BGSLocAlias : public BGSBaseAlias {
public:
  char aliasState[0x60 - 8];
  BGSLocAlias(TESQuest *, unsigned);
};
class TESGlobal;
struct ArrayAllocation {
  const void *methods;
  BSTArrayHeapAllocator *allocator;
};
extern const void *const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *const BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
template <class T> struct BSTArray : public BSTArrayHeapAllocator {
  BSTArrayBase base;

  void Add(T value, bool checkIndex) {
    ArrayAllocation f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = BSTArrayBase_AddUninitialized(&base, &f, capacity, sizeof(T));
    f.methods = BSTArrayBase_IAllocatorFunctor_vftable;
    if (!checkIndex || i != ~0u)
      new (static_cast<T *>(data) + i) T(value);
  }
};
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  char instanceData[0x70 - 0x38];
  BSTArray<BGSBaseAlias *> pAliasesA;
  char aliasesState[0xd8 - 0x88];
  BGSLocation *pNonDormantLocation;
  TESGlobal *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  struct QuestData {
    float delay;
    unsigned short flags;
    unsigned char priority, type;
  } data;
  unsigned uiEventID;
  BSTArray<TESQuestStage *> m_listStages;
  char stageState[0x198 - 0x118];
  TESCondition StoryManagerConditions;
  char dialogueState[0x2a8 - 0x1a0];
  BSTArray<TESGlobal *> *pTextGlobalA;
  TESCondition *GetConditions() {
    typedef TESCondition *(*Fn)(TESQuest *);
    return (*reinterpret_cast<Fn **>(this))[0x260 / 8](this);
  }
  virtual bool Load(TESFile *);
};
struct QuestMapEntry {
  TESQuest *key;
  void *value;
  QuestMapEntry *next;
};
extern QuestMapEntry *PartialQuestDataFileMap_pTable;
extern QuestMapEntry *PartialQuestDataFileMap_pTerminator;
extern unsigned PartialQuestDataFileMap_uiSize, PartialQuestDataFileMap_uiFree;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// src: PC_PDB_2019 0x1405d4b60
bool TESQuest::Load(TESFile *apFile) {
  if (static_cast<unsigned char>(TESFile_GetTESForm(apFile)) != 80)
    return false;
  TESQuestStage *stage = 0;
  TESQuestStageItem *item = 0;
  BGSQuestObjective *objective = 0;
  TESQuestTarget *target = 0;
  bool story = false;
  TESForm_LoadForm(this, apFile);
  TESForm_SetInitialized(this, false);
  MemoryContext questContext(0x62);
  bool persistent = (data.flags & 0x8000) != 0;
  unsigned char itemIndex = 0;
  TESQuest_SetOffsetForFile(this, apFile, apFile->fileOffset);
  if (PartialQuestDataFileMap_pTable) {
    unsigned index =
        static_cast<unsigned>(reinterpret_cast<size_t>(this) >> 3) &
        (PartialQuestDataFileMap_uiSize - 1);
    QuestMapEntry *entry = PartialQuestDataFileMap_pTable + index;
    if (entry->next) {
      QuestMapEntry *prev = 0;
      do {
        if (entry->key == this) {
          QuestMapEntry *next = entry->next;
          if (next == PartialQuestDataFileMap_pTerminator) {
            if (prev)
              prev->next = PartialQuestDataFileMap_pTerminator;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = 0;
          }
          ++PartialQuestDataFileMap_uiFree;
          break;
        }
        prev = entry;
        entry = entry->next;
      } while (entry != PartialQuestDataFileMap_pTerminator);
    }
  }
  while (int chunk = TESFile_GetTESChunk(apFile)) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext editorContext(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_uint(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'LMBO':
    case 'ETBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, apFile);
      break;
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(this, apFile);
      break;

    case 'ATAD': {
      struct OldData {
        unsigned char flags, priority;
        float delay;
        unsigned type;
      } olddata;
      olddata.flags = 0;
      olddata.priority = 0;
      olddata.delay = 0;
      olddata.type = 0;
      TESFile_GetChunkData_uint(apFile, &olddata, sizeof(olddata));
      data.delay = olddata.delay;
      data.flags = olddata.flags;
      data.priority = olddata.priority;
      data.type = olddata.type;
      break;
    }
    case 'MAND': {
      struct PersistData {
        unsigned short flags;
        unsigned char priority, reserved;
        float delay;
        unsigned char type;
        unsigned char padding[3];
      } persistData;
      TESFile_GetChunkData_uint(apFile, &persistData, sizeof(persistData));
      data.flags = persistData.flags;
      data.delay = persistData.delay;
      data.priority = persistData.priority;
      data.type = persistData.type;
      break;
    }
    case 'MANE':
      TESFile_GetChunkData_uint(apFile, &uiEventID, 4);
      break;
    case 'MANF': {
      unsigned uiflags = 0;
      TESFile_GetChunkData_uint(apFile, &uiflags, 4);
      break;
    }
    case 'MANL': {
      unsigned uitempint = 0;
      TESFile_GetChunkData_uint(apFile, &uitempint, 4);
      pNonDormantLocation =
          reinterpret_cast<BGSLocation *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'MANX': {
      unsigned uitempint = 0;
      TESFile_GetChunkData_uint(apFile, &uitempint, 4);
      pQuestCompleteXPGlobal =
          reinterpret_cast<TESGlobal *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'MANS': {
      char cfile[260];
      TESFile_GetChunkData_uint(apFile, cfile, sizeof(cfile));
      BSFixedString_operator_shl(&cSWFFile, cfile);
      break;
    }
    case 'TXEN':
      story = true;
      break;
    case 'ADTC':
      if (item)
        TESCondition_Load(&item->objConditions, apFile);
      else if (target)
        TESCondition_Load(&target->objConditions, apFile);
      else if (story)
        TESCondition_Load(&StoryManagerConditions, apFile);
      else
        TESCondition_Load(GetConditions(), apFile);
      break;
    case 'LGTQ': {
      unsigned uiglobid = 0;
      TESFile_GetChunkData_uint(apFile, &uiglobid, 4);
      if (uiglobid) {
        if (!pTextGlobalA) {
          void *storage = operator_new(sizeof(BSTArray<TESGlobal *>));
          BSTArray<TESGlobal *> *globals;
          if (storage) {
            globals = static_cast<BSTArray<TESGlobal *> *>(storage);
            BSTArrayHeapAllocator_ctor(globals);
            BSTArrayBase_ctor(&globals->base);
          } else
            globals = 0;
          pTextGlobalA = globals;
        }
        pTextGlobalA->Add(
            reinterpret_cast<TESGlobal *>(static_cast<size_t>(uiglobid)),
            false);
      }
      break;
    }
    case 'MANC':
      if (item) {
        TESQuestStageItem_LoadLogEntry(item, *apFile);
        item->m_bHasLogEntry = true;
      }
      break;
    case 'JBOQ': {
      void *storage = operator_new(sizeof(BGSQuestObjective));
      objective = storage ? new (storage) BGSQuestObjective : 0;
      BGSQuestObjective_Load(objective, apFile);
      objective->pOwnerQuest = this;
      TESQuest_AddObjectiveSorted(this, objective);
      break;
    }
    case 'ATSQ': {
      stage = 0;
      item = 0;
      void *storage = operator_new(sizeof(TESQuestTarget));
      target = storage ? new (storage) TESQuestTarget : 0;
      TESQuestTarget_Load(target, apFile);
      if (!objective) {
        storage = operator_new(sizeof(BGSQuestObjective));
        objective = storage ? new (storage) BGSQuestObjective : 0;
        objective->pOwnerQuest = this;
        TESQuest_AddObjectiveSorted(this, objective);
      }
      BGSQuestObjective_AddTarget(objective, target);
      break;
    }
    case 'XDNI': {
      void *storage = operator_new(sizeof(TESQuestStage));
      stage = storage ? new (storage) TESQuestStage : 0;
      TESQuestStage_Load(stage, apFile);
      m_listStages.Add(stage, true);
      itemIndex = 0;
      break;
    }
    case 'TDSQ':
      if (stage) {
        void *storage = operator_new(sizeof(TESQuestStageItem));
        item = storage ? new (storage) TESQuestStageItem : 0;
        TESQuestStageItem_Load(item, apFile);
        item->ucIndex = itemIndex++;
        TESQuestStage_AddStageItem(stage, item);
      }
      continue;
    case 'ADCS':
    case 'DSLS':
    case 'RHCS':
    case 'MANQ':
    case 'ORCS':
    case 'RVCS':
    case 'VRCS':
    case 'XTCS':
      if (item) {
        TESQuestStageItem_Load(item, apFile);
        continue;
      }
      break;
    case 'TSLA': {
      unsigned uiID = 0;
      TESFile_GetChunkData_uint(apFile, &uiID, 4);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      void *storage =
          MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                        sizeof(BGSRefAlias), 0, false);
      BGSRefAlias *alias = storage ? new (storage) BGSRefAlias(this, uiID) : 0;
      BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    case 'SCLA': {
      unsigned uiID = 0;
      TESFile_GetChunkData_uint(apFile, &uiID, 4);
      void *storage = operator_new(sizeof(BGSRefCollectionAlias));
      BGSRefCollectionAlias *alias =
          storage ? BGSRefCollectionAlias_ctor_TESQuest_uint(static_cast<BGSRefCollectionAlias *>(storage),
                                  this, uiID)
                  : 0;
      BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    case 'SLLA': {
      unsigned uiID = 0;
      TESFile_GetChunkData_uint(apFile, &uiID, 4);
      void *storage = operator_new(sizeof(BGSLocAlias));
      BGSLocAlias *alias = storage ? new (storage) BGSLocAlias(this, uiID) : 0;
      BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    }
    if (!TESFile_NextChunk(apFile))
      break;
  }
  if (persistent)
    data.flags |= 0x8000;
  else
    data.flags &= 0x7fff;
  return true;
}
}   // namespace ns_TESQuest_Load

// @f4 0x1405d67d0  shared/tesforms/character/TESQuest.cpp:4442
namespace ns_TESQuest_CalcKeepInstance {
class TESQuestStage {
public:
    char pad[0x1a];
    unsigned char cFlags;
};

class BGSInstancedQuestObjective {
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arOtherObj) const;
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
};

class IterBase {
public:
    ~IterBase() {}
};

template <class T>
struct BSTIter : IterBase {
    T* ptr;
    BSTIter(T* p) : ptr(p) {}
    T& operator*() const { return *ptr; }
    BSTIter& operator++() { ++ptr; return *this; }
    bool operator!=(const BSTIter& o) const { return ptr != o.ptr; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline BSTIter<T> begin() { if (!size) return BSTIter<T>(0); return BSTIter<T>(static_cast<T*>(data)); }
    __forceinline BSTIter<T> end() { if (!size) return BSTIter<T>(0); return BSTIter<T>(static_cast<T*>(data) + size); }
    __forceinline int Find(const T& arItem) const {
        int index = -1;
        unsigned int uiSize = size;
        for (unsigned int i = 0; i < uiSize && index == -1; ++i)
            if (static_cast<T*>(data)[i] == arItem)
                index = i;
        return index;
    }
};

class PlayerCharacter {
public:
    char pad[0x7d8];
    BSTArray<BGSInstancedQuestObjective> objectives;
};
extern PlayerCharacter* pPlayer_2;

struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short sFlags;
    char cPriority;
    char cType;
};

class TESQuest {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool GetKeepInstance() const { return (data.sFlags >> 13) & 1; }
    void SetKeepInstance() {
        if (!GetKeepInstance()) {
            data.sFlags |= 0x2000;
            AddChange(2);
        }
    }
    void CalcKeepInstance();

    char pad08[0x50 - 8];
    unsigned int uiCurrentInstanceID;
    char pad54[0xf0 - 0x54];
    QUEST_DATA data;
    char padf8[0x100 - 0xf8];
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
};

// src: PC_PDB_2019 0x1405d67d0
void TESQuest::CalcKeepInstance()
{
    if (GetKeepInstance())
        return;
    bool bKeep = false;
    for (BSTIter<BGSQuestObjective*> it = m_listObjectives.begin(); it != m_listObjectives.end() && !bKeep; ++it) {
        BGSInstancedQuestObjective objInst(*it, uiCurrentInstanceID);
        bKeep = pPlayer_2->objectives.Find(objInst) != -1;
    }
    if (!bKeep) {
        for (BSTIter<TESQuestStage*> it = m_listStages.begin(); it != m_listStages.end() && !bKeep; ++it)
            bKeep = ((*it)->cFlags & 8) && ((*it)->cFlags & 1);
    }
    if (bKeep)
        SetKeepInstance();
}
}   // namespace ns_TESQuest_CalcKeepInstance

// @f4 0x1405d6dc0  shared/tesforms/character/TESQuest.cpp:6416
namespace ns_TESQuest_GetStageIndexForStageItem {

struct ItemEntry
{
    uint8_t unk00[0x18];
    uint16_t id;  // 18

    TESQuestStageItem* TESQuestStage_GetStageItem(uint8_t kind);
};

struct ItemEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        ItemEntry** ptr;

        iterator(ItemEntry** p) : ptr(p) {}
        ~iterator() {}
        ItemEntry*& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<ItemEntry**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<ItemEntry**>(data) + size); }
};

struct TESQuest
{
    uint8_t unk00[0x100];
    ItemEntryArray entries;  // 100

    uint16_t TESQuest_GetStageIndexForStageItem(TESQuestStageItem* form);
};

// Returns the id of the first entry that resolves to the form, or 0.
uint16_t TESQuest::TESQuest_GetStageIndexForStageItem(TESQuestStageItem* apStageItem)
{
    bool found = false;
    uint16_t result = 0;
    for (ItemEntryArray::iterator it = entries.begin(); it != entries.end() && !found; ++it)
    {
        if (*it && apStageItem == (*it)->TESQuestStage_GetStageItem(apStageItem->ucIndex))
        {
            found = true;
            result = (*it)->id;
        }
    }
    return result;
}
}   // namespace ns_TESQuest_GetStageIndexForStageItem

// @f4 0x1405d76e0  shared/tesforms/character/TESQuest.cpp:5665
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESQuest_ResetQuest {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apCur) { pCur[0] = apCur; }
        T& operator*() const { return *pCur[0]; }
        iterator& operator++() { ++pCur[0]; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur[0] != arOther.pCur[0]; }
        T* pCur[1];
    };
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { T* p; if (!size) p = 0; else { T* d = static_cast<T*>(this->data); p = d + size; } return iterator(p); }
};

template <class K, class V>
class BSTHashMapStub {
public:
    struct Entry {
        K first;        // 00
        V second;       // 08
        Entry* pNext;   // 10
    };
    class iterator {
    public:
        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}
        Entry& operator*() const { return *pCur; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        Entry* pCur;
        Entry* pEnd;
    };
    iterator begin() { Entry* p = 0; Entry* e = 0; if (pEntries) { p = pEntries; e = pEntries + uiCapacity; for (bool b = true; b; ) { if (p < e && !p->pNext) ++p; else b = false; } } return iterator(p, e); }
    iterator end() { Entry* p; if (pEntries) p = pEntries + uiCapacity; else p = 0; return iterator(p, p); }

    unsigned int unk00;       // 00
    unsigned int unk04;       // 04
    unsigned int unk08;       // 08
    unsigned int uiCapacity;  // 0c
    unsigned int uiFree;      // 10
    unsigned int uiGood;      // 14
    Entry* pSentinel;         // 18
    void* pAllocator;         // 20
    Entry* pEntries;          // 28
};


class TESQuest;

struct TESQuestStage {
    char unk00[0x1a];
    unsigned char cFlags;   // 1a
};

struct BGSQuestObjective {
    char unk00[0x1f];
    bool bDisplayed;        // 1f
};

namespace TESQuestEvent {
struct Event {
    unsigned int eType;     // 00
    TESQuest* pQuest;       // 08
};
}


struct BSSpinLockInit : BSSpinLock {
    BSSpinLockInit() { owningThread = 0; lockCount = 0; }
};

template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : bNotifying(false) {}
    ~BSTEventSource();
    void Notify(const Event& arEvent);

    BSSpinLockInit kLock;                                     // 00
    BSTArray<BSTEventSink<Event>*> SinksA;                  // 08
    BSTArray<BSTEventSink<Event>*> PendingRegisterA;        // 20
    BSTArray<BSTEventSink<Event>*> PendingUnregisterA;      // 38
    bool bNotifying;                                        // 50
};


class TESQuest : public TESForm {
public:
    void ResetQuest();

    char unk20[0xf0 - 0x20];
    QUEST_DATA data;                                                    // f0
    unsigned int uiEventID;                                             // f8
    BSTArray<TESQuestStage*> m_listStages;                              // 100
    BSTArray<BGSQuestObjective*> m_listObjectives;                      // 118
    char unk130[0x1a0 - 0x130];
    BSTHashMapStub<void*, BSTArray<TESTopic*>*> BranchedDialogueA[2];   // 1a0
    BSTArray<TESTopic*> TopicsA[6];                                     // 200
    char unk290[0x2b4 - 0x290];
    unsigned short usCurrentStage;                                      // 2b4
    bool bAlreadyRun;                                                   // 2b6
    char unk2b7[0x2e8 - 0x2b7];
};

// Q14: the function-local static event source, its guard and its atexit destructor have no names in the symbol map
extern BSTEventSource<TESQuestEvent::Event> evtSource_TESQuest_2;
extern unsigned int S4_TESQuest;
void atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource();

static __forceinline void ClearSaidOnce(BSTArray<TESTopic*>* apTopicsA)
{
    if (apTopicsA) {
        for (TESTopic* pTopic : *apTopicsA)
            pTopic->ClearSaidOnceInfos();
    }
}

// src: PC_PDB_2019 0x1405d76e0
void TESQuest::ResetQuest()
{
    for (TESQuestStage* pStage : m_listStages)
        pStage->cFlags &= ~1;
    usCurrentStage = 0;
    for (BGSQuestObjective* pObjective : m_listObjectives)
        pObjective->bDisplayed = false;
    for (unsigned int i = 0; i < 2; ++i) {
        for (auto& entry : BranchedDialogueA[i])
            ClearSaidOnce(entry.second);
    }
    for (unsigned int i = 0; i < 6; ++i)
        ClearSaidOnce(&TopicsA[i]);
    if (data.usFlags & 2) {
        data.usFlags &= ~2;
        AddChange(2);
    }
    TESQuestEvent::Event evt;
    evt.eType = 1;
    evt.pQuest = this;
    if (!(S4_TESQuest & 1)) {
        S4_TESQuest |= 1;
        new (&evtSource_TESQuest_2) BSTEventSource<TESQuestEvent::Event>();
        atexit(atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource);
    }
    evtSource_TESQuest_2.Notify(evt);
    if (data.usFlags & 0x40) {
        data.usFlags &= ~0x40;
        AddChange(2);
    }
    data.usFlags &= ~0x20;
}
}   // namespace ns_TESQuest_ResetQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405d9090  shared/tesforms/character/TESQuest.cpp:6249
namespace ns_TESQuest_Revert {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
static __forceinline void FreeBlock(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

class BGSLoadFormBuffer {
public:
  char pad[0x44];
  unsigned flags;
  bool Test(unsigned bit) const { return (flags >> bit) & 1; }
};

struct WriteLock {
  BSReadWriteLock *lock;
  explicit WriteLock(BSReadWriteLock *l) : lock(l) { lock->LockForWrite(); }
  ~WriteLock() {
    if (lock)
      lock->UnlockWrite();
  }
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(T *o) const { return ptr != o; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  T *items() const { return static_cast<T *>(data); }
  iterator begin() const {
    if (!size)
      return iterator(0);
    return iterator(items());
  }
  T *end() const {
    if (!size)
      return 0;
    return items() + size;
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

class TESQuestStage {
public:
  char pad[0x1a];
  unsigned char flags;
};
class BGSQuestObjective {
public:
  char pad[0x1f];
  bool flag;
};
extern void BGSQuestInstanceText_dtor(BGSQuestInstanceText *);

class BGSStoryEvent {
public:
  static void operator delete(void *p) { FreeBlock(p); }
};

class IOTask {
public:
  virtual ~IOTask();
  char pad[0x28];
  long refCount;
};
class QueuedPromoteQuestTask : public IOTask {};
class IOManager;
extern IOManager *pIOManager_2;
extern void IOManager_CancelTask(IOManager *self, IOTask *apTask, void *apTaskOwner);

struct LocEntry {
  unsigned key;
  BGSLocation *value;
  LocEntry *next;
};
extern void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(unsigned const &, BGSLocation *const &);
struct LocMap {
  unsigned long long allocatorState;
  unsigned state, capacity;
  unsigned long long freeSlots;
  LocEntry *sentinel;
  void *allocator;
  LocEntry *entries;
  __forceinline void clear() {
    if (entries) {
      LocEntry *e = entries;
      for (unsigned remaining = capacity; remaining--; ++e) {
        if (e->next) {
          BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(e->key, e->value);
          e->next = 0;
        }
      }
      FreeBlock(entries);
      entries = 0;
    }
    capacity = 0;
    freeSlots = 0;
  }
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
};
struct HandleList : BSTSmallArrayHeapAllocatorCore {
  unsigned capacity, pad;
  union {
    unsigned local[2];
    unsigned *heap;
  };
  unsigned size, pad2;
  unsigned *items() { return (capacity & 0x80000000) ? local : heap; }
  void clear() {
    if (items()) {
      Deallocate();
      size = 0;
    }
  }
};

class TESQuest;
extern void TESForm_Revert(TESForm *self, BGSLoadFormBuffer *);

class TESQuest {
public:
  virtual ~TESQuest();
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
  char pad08[0x30];
  BSTArray<BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  char pad54[0x34];
  LocMap pAliasedLocMap;
  BSTArray<HandleList> hAliasedHandlesA;
  BSReadWriteLock AliasAccessLock;
  char padd8[0x18];
  unsigned padf0[4];
  BSTArray<TESQuestStage *> m_listStages;
  BSTArray<BGSQuestObjective *> m_listObjectives;
  char pad130[0x2b0 - 0x130];
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  char pad2b7[0x2c8 - 0x2b7];
  BGSStoryEvent *pStartEventData;
  QueuedPromoteQuestTask *spPromoteTask;
  BSTArray<unsigned> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405d9090
void TESQuest::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  WriteLock lock(&AliasAccessLock);
  TESForm_Revert(reinterpret_cast<TESForm *>(this), apLoadGameBuffer);
  if (apLoadGameBuffer->flags & 0x80000000) {
    BSTArray<TESQuestStage *>::iterator it = m_listStages.begin();
    TESQuestStage **end = m_listStages.end();
    for (; it != end; ++it)
      (*it)->flags &= 0xfe;
    usCurrentStage = 0;
  }
  if (apLoadGameBuffer->Test(29)) {
    BSTArray<BGSQuestObjective *>::iterator it = m_listObjectives.begin();
    BGSQuestObjective **end = m_listObjectives.end();
    for (; it != end; ++it)
      (*it)->flag = false;
  }
  if (apLoadGameBuffer->Test(28)) {
    delete pStartEventData;
    pStartEventData = 0;
  }
  if (apLoadGameBuffer->Test(27)) {
    uiCurrentInstanceID = 0;
    BSTArray<BGSQuestInstanceText *>::iterator it = InstanceDataA.begin();
    BGSQuestInstanceText **end = InstanceDataA.end();
    for (; it != end; ++it) {
      BGSQuestInstanceText *instance = *it;
      if (instance) {
        BGSQuestInstanceText_dtor(instance);
        FreeBlock(instance);
      }
    }
    InstanceDataA.clear();
  }
  if (apLoadGameBuffer->Test(26))
    bAlreadyRun = false;
  if (spPromoteTask) {
    IOManager_CancelTask(pIOManager_2, spPromoteTask, 0);
    QueuedPromoteQuestTask *task = spPromoteTask;
    if (task) {
      spPromoteTask = 0;
      if (_InterlockedDecrement(&task->refCount) == 0)
        delete task;
    }
  }
  PromotedRefsArray.clear();
  pAliasedLocMap.clear();
  {
    BSTArray<HandleList>::iterator it = hAliasedHandlesA.begin();
    HandleList *end = hAliasedHandlesA.end();
    for (; it != end; ++it)
      (*it).clear();
  }
  uiTotalRefsAliased = 0;
}
}   // namespace ns_TESQuest_Revert

// @f4 0x1405da140  shared/tesforms/character/TESQuest.cpp:1124
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_FillAliases {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// TESQuest::FillAliases
// src: PC_PDB_2019 0x1405da140

class TESQuest;
class TESFile;


extern __declspec(thread) unsigned int etMemContextS;

struct AutoMemContext
{
	AutoMemContext(unsigned int auiContext) : uiOld(etMemContextS) { etMemContextS = auiContext; }
	~AutoMemContext() { etMemContextS = uiOld; }
	unsigned int uiOld;
};

class BSAutoWriteLock
{
public:
	explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
	~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
	BSReadWriteLock* pLock;
};

inline bool operator==(const BSFixedString& aLHS, const BSFixedString& aRHS) { return aLHS.pData == aRHS.pData; }

extern TESQuest* TESQuest_pCurrPartialQuest;
extern unsigned int TESQuest_uiCurrPartialAliasIdx;

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;
extern BSFixedString BGSLocAlias_Type;

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& aOther) : U(aOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& aOther) { this->iBits = aOther.iBits; return *this; }
	bool operator==(const BSPointerHandle& aOther) const { return this->iBits == aOther.iBits; }
	bool operator!=(const BSPointerHandle& aOther) const { return this->iBits != aOther.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern RefHandle hPlayer_2;

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
	class Entry
	{
	public:
		bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
		unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
		unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

		unsigned int iHandleEntryBits;
		NiPointer<BSHandleRefObject> spPointer;
	};
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class ManagerClass>
class BSPointerHandleManagerInterface
{
public:
	// @f4-second-body 0x14000ab60
	static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
	{
		if (arHandle.iBits)
		{
			const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
			const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
			const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
			arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
			if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
			{
				arHandle.iBits = 0;
				arspSmartPointerOut = 0;
			}
		}
		else
		{
			arspSmartPointerOut = 0;
		}
		return arspSmartPointerOut != 0;
	}
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
	// Q14: cast union member aInlineBits instead of (const char*)this + 8 to avoid Q4.
	inline const RefHandle* QBuffer() const
	{
		return (uiMode & 0x80000000) ? reinterpret_cast<const RefHandle*>(aInlineBits) : pData;
	}
	inline const RefHandle& operator[](unsigned int auiIndex) const
	{
		const RefHandle* p = (auiIndex < uiCount) ? &QBuffer()[auiIndex] : &BSUntypedPointerHandle_21_5_hNull;
		return *p;
	}
	inline RefHandle GetFirst() const
	{
		const RefHandle* p = (0 < uiCount) ? QBuffer() : &BSUntypedPointerHandle_21_5_hNull;
		return *p;
	}
	unsigned int QSize() const { return uiCount; }

	unsigned int uiMode;
	unsigned int unknown004;
	union
	{
		RefHandle* pData;
		unsigned int aInlineBits[N];
	};
	unsigned int uiCount;
	unsigned int unknown014;
};

namespace BSContainer
{
	enum ForEachResult
	{
		kContinue = 0,
		kStop = 1
	};

	template <class T>
	struct ArrayElementDeleter
	{
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	// Q14: element read through the allocator's inline buffer accessor; dead const-ref temporaries align pass-2 SIB order.
	T& operator[](unsigned int auiIndex)
	{
		T* const& rpKey0 = static_cast<T*>(this->QBuffer()) + 0;
		T* const& rpKey1 = static_cast<T*>(this->QBuffer()) + 1;
		(void)rpKey0;
		(void)rpKey1;
		return static_cast<T*>(this->QBuffer())[auiIndex];
	}
	const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
	template <class Functor>
	BSContainer::ForEachResult ForEach(Functor& arFunctor);
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiValue2);
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiValue2);
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	void* pHeap;
	Entry* pTable;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value mapped_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
	typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::key_type key_type;
	typedef typename Traits::mapped_type mapped_type;
	typedef typename Traits::entry_type entry_type;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& aFunctor);

	unsigned int unk00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiGood;
	entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::entry_type entry_type;
	typedef typename Traits::key_type key_type;
	typedef typename Traits::mapped_type mapped_type;
	typedef BSTScatterTableKernel<Traits> kernel_type;

	inline unsigned int Hash(unsigned int aKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, aKey, 0);
		return uiHash;
	}

	inline unsigned int Hash(const void* aKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
		return uiHash;
	}

	inline const entry_type* FindEntry(unsigned int auiHash, key_type aKey) const
	{
		const entry_type* pFound = 0;
		if (kAllocator.pTable)
		{
			const entry_type* pEntry = &kAllocator.pTable[auiHash & (this->uiSize - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == aKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != this->pTerminator);
			}
		}
		return pFound;
	}

	inline bool Contains(key_type aKey) const
	{
		unsigned int uiHash = Hash(aKey);
		return FindEntry(uiHash, aKey) != 0;
	}

	inline bool GetAt(key_type aKey, mapped_type& aValue) const
	{
		unsigned int uiHash = Hash(aKey);
		const entry_type* pEntry = FindEntry(uiHash, aKey);
		if (pEntry)
		{
			aValue = pEntry->value;
			return true;
		}
		return false;
	}

	inline void SetAt(const key_type& aKey, const mapped_type& aValue)
	{
		unsigned int uiHash = Hash(aKey);
		typename kernel_type::NoOpPreviousValueFunctor kFunctor;
		while (!static_cast<kernel_type&>(*this).SetAt(kAllocator.pTable, uiHash, aKey, aValue, kFunctor))
			Rehash();
	}

	unsigned int size() const { return this->uiSize - this->uiFree; }

	typename Traits::allocator_type kAllocator;

private:
	void Rehash();
};

struct BSTScatterTableHeader
{
	void* unknown000;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
	virtual ~BSTHashMap();
};


struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int M>
class BSTBTreePolicy
{
public:
	struct Node
	{
		unsigned int aKeys[8];
		Node* apChildren[9];
		unsigned int uiCount;
		unsigned int unknown06c;
		unsigned int unknown070;
		unsigned int unknown074;
		unsigned int unknown078;
		unsigned int unknown07c;
	};

	BSTBTreePolicy()
	{
		unknown008 = 0;
		unknown00c = 8;
		pRoot = 0;
		unknown018 = 0;
		Node* pNode = static_cast<Node*>(allocator.Allocate(0x80));
		pNode->uiCount = 0;
		pNode->apChildren[0] = 0;
		pRoot = pNode;
	}
	~BSTBTreePolicy();
	bool SetAtImpl(const Key& arKey, const Value& arValue);
	bool Contains(Key aValue) const
	{
		if (!pRoot)
			return false;
		const Node* pNode = pRoot;
		do
		{
			// Q14: cache uiCount to match the single load and empty-node jump at +0x068f/+0x07bd.
			const unsigned int uiCount = pNode->uiCount;
			unsigned int uiLow = 0;
			unsigned int uiHigh = uiCount;
			while (uiLow < uiHigh)
			{
				unsigned int uiMid = (uiLow + uiHigh) >> 1;
				if (aValue <= pNode->aKeys[uiMid])
					uiHigh = uiMid;
				else
					uiLow = uiMid + 1;
			}
			if (uiHigh < uiCount && pNode->aKeys[uiHigh] == aValue)
				return true;
			pNode = pNode->apChildren[uiHigh];
		} while (pNode);
		return false;
	}

	Allocator allocator;
	unsigned int unknown008;
	unsigned int unknown00c;
	Node* pRoot;
	void* unknown018;
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
		T key;
		T value;
	};
	bool Contains(T aValue) const { return policy.Contains(aValue); }
	bool Insert(const T& arValue) { return policy.SetAtImpl(arValue, arValue); }

private:
	BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> policy;
};

class BSPrecisionTimer
{
public:
	static __int64 GetTimer();

	__int64 iStartTime;
	__int64 iTargetTime;
};

class PeriodicUpdateTimer : public BSPrecisionTimer
{
public:
	bool IsTimeUp() const { return GetTimer() - iStartTime > iTargetTime; }

	unsigned int uiUpdateCount;
	bool bStopped;
};

class BGSStoryEvent
{
public:
	BGSStoryEvent(const BGSStoryEvent& aEvent);
	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

	unsigned int uiID;
	unsigned int uiIndex;
	unsigned __int64 MemberArray[6];
};

class BGSBaseAlias
{
public:
	virtual ~BGSBaseAlias();
	virtual bool Load(TESFile* apFile);
	virtual void InitItem(TESForm* apForm);
	virtual const BSFixedString& QType() const = 0;
	virtual TESQuest* QExternalQuest() const = 0;
	virtual void ClearExternalQuest() = 0;
	virtual void UpdateFromExternalAlias() const = 0;
	virtual BGSBaseAlias* GetLinkedAlias() const = 0;

	unsigned int QForceToAlias() const;
	bool IsOptional() const { return ((uiFlags >> 1) & 1) != 0; }
	bool IsCreated() const { return ((uiFlags >> 11) & 1) != 0; }

	BSFixedString AliasName;
	TESQuest* pOwningQuest;
	unsigned int uiAliasID;
	unsigned int uiFlags;
	unsigned short eFillType;
};

class BGSRefAlias : public BGSBaseAlias
{
};

class BGSLocAlias : public BGSBaseAlias
{
};

typedef BSTHashMap<const BGSBaseAlias*, unsigned int, BSTDefaultScatterTable> ForceIntoMap;
extern ForceIntoMap BGSBaseAlias_AllForceIntoMap;

inline unsigned int QForcedIntoAlias(const BGSBaseAlias* apAlias)
{
	unsigned int uiForced = (unsigned int)-1;
	BGSBaseAlias_AllForceIntoMap.GetAt(apAlias, uiForced);
	return uiForced;
}

namespace
{
	struct SharedConditionCache
	{
	};
}

extern BSTArray<SharedConditionCache*, BSTArrayHeapAllocator> ConditionCacheA;

class TESGlobal;
class TESConditionItem;
class TESQuest : public TESForm
{
public:
	bool FillAliases(const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool* apOutTimeOut);
	void ClearPartialAliasFill();
	void ReserveAliasedForms(bool abForce) const;
	BGSLocation* FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const;
	BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
	void StoreRefHandleInAlias(unsigned int auiAliasID, RefHandle ahHandle);

	uint64_t unk020;
	uint64_t unk028;
	uint64_t strFullName_StringData_pData;
	BSTArray<void*, BSTArrayHeapAllocator> InstanceDataA;
	unsigned int uiCurrentInstanceID;
	BSTArray<void*, BSTArrayHeapAllocator> FileOffsetA;
	BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
	// Q14: split BSTHashMap vptr from scatter base to omit spurious derived-to-base null check on this+0x88.
	void* pAliasedLocMap_vptr;
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8> > pAliasedLocMap;
	BSTArray<BSTSmallArray<RefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
	BSReadWriteLock AliasAccessLock;
	BGSLocation* pNonDormantLocation;
	TESGlobal* pQuestCompleteXPGlobal;
	BSFixedString cSWFFile;
	uint64_t data;
	unsigned int uiEventID;
	BSTArray<void*, BSTArrayHeapAllocator> m_listStages;
	BSTArray<void*, BSTArrayHeapAllocator> m_listObjectives;
	uint64_t unk130;
	uint64_t StageTable_pTableA;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t unk150;
	uint64_t ObjectiveTable_pTableA;
	uint64_t unk160;
	uint64_t unk168;
	uint64_t unk170;
	uint64_t AliasesTable_pTableA;
	uint64_t unk180;
	uint64_t unk188;
	TESConditionItem* objConditions;
	TESConditionItem* StoryManagerConditions;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t unk1f0;
	uint64_t unk1f8;
	uint64_t unk200;
	uint64_t unk208;
	uint64_t unk210;
	uint64_t unk218;
	uint64_t unk220;
	uint64_t unk228;
	uint64_t unk230;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	BSTArray<void*, BSTArrayHeapAllocator> ScenesA;
	void* pTextGlobalA;
	unsigned int uiTotalRefsAliased;
	unsigned short usCurrentStage;
	bool bAlreadyRun;
	uint64_t cFormEditorID_pString;
	uint64_t cFormEditorID_uiLength;
	const BGSStoryEvent* pStartEventData;

private:
	// Q14: defined later in the same unit (0x1405e0950); __declspec(noalias) preserves its callee-escape behavior.
	__declspec(noalias) RefHandle FindRefsForAlias(BGSRefAlias* apAlias, BSTSmallArray<RefHandle, 1>* apHandles, const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool& arTimedOut) const;
	void AddAliasedRefAt(unsigned int auiAliasID, RefHandle ahHandle);
	unsigned int GetAliasIndex(unsigned int auiAliasID) const;
	inline const RefHandle& GetAliasedRefAt(unsigned int auiIndex) const
	{
		return (0 < hAliasedHandlesA[auiIndex].QSize()) ? hAliasedHandlesA[auiIndex].QBuffer()[0] : BSUntypedPointerHandle_21_5_hNull;
	}
};

inline BGSRefAlias* AsRefAlias(BGSBaseAlias* apAlias)
{
	if (apAlias && (apAlias->QType() == BGSRefAlias_Type || apAlias->QType() == BGSRefAlias_CollType))
		return static_cast<BGSRefAlias*>(apAlias);
	return 0;
}

inline BGSLocAlias* AsLocAlias(BGSBaseAlias* apAlias)
{
	if (apAlias && apAlias->QType() == BGSLocAlias_Type)
		return static_cast<BGSLocAlias*>(apAlias);
	return 0;
}

bool TESQuest::FillAliases(const BGSStoryEvent* apTriggerEvent, PeriodicUpdateTimer* apTimer, bool* apOutTimeOut)
{
	bool bResult = true;
	// Q14: hoist bAnyForced declaration so NColor keeps forcefilledmap in r14 and this in r13.
	bool bAnyForced = false;
	if (apOutTimeOut)
		*apOutTimeOut = false;

	bool bfindtimedout = false;
	// Q14: place rLocMap after bfindtimedout so lea r14, [rcx+0x90] schedules at +0x004e.
	BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8> >& rLocMap = pAliasedLocMap;
	bool bContinuing = this == TESQuest_pCurrPartialQuest;
	unsigned int uiStartIndex = bContinuing ? TESQuest_uiCurrPartialAliasIdx : 0;
	// Q14: query pAliasedLocMap.size() directly to match Gopt reassociation at +0x006d..+0x0075.
	if (bContinuing || (pAliasedLocMap.size() + uiTotalRefsAliased == 0 && !pStartEventData))
	{
		BSAutoWriteLock lock(AliasAccessLock);
		pStartEventData = apTriggerEvent;

		unsigned int uiAliasCount = pAliasesA.size;
		for (unsigned int uiIndex = uiStartIndex; uiIndex < uiAliasCount && bResult; ++uiIndex)
		{
			BGSBaseAlias* pAlias = pAliasesA[uiIndex];
			bool bOptional = pAliasesA[uiIndex]->IsOptional();
			BGSRefAlias* pRefAlias = AsRefAlias(pAlias);
			if (pRefAlias)
			{
				if (pRefAlias->QType() == BGSRefAlias_CollType)
				{
					if (hAliasedHandlesA[uiIndex].QSize() == 0)
					{
						FindRefsForAlias(pRefAlias, &hAliasedHandlesA[uiIndex], apTriggerEvent, apTimer, bfindtimedout);
						if (!bfindtimedout)
						{
							unsigned int uiCount = hAliasedHandlesA[uiIndex].QSize();
							if (uiCount)
								uiTotalRefsAliased += uiCount;
							else if (!bOptional)
								bResult = false;
						}
					}
				}
				else if ((pRefAlias ? GetAliasedRefAt(uiIndex).iBits : BSUntypedPointerHandle_21_5_hNull.iBits) == BSUntypedPointerHandle_21_5_hNull.iBits && !pRefAlias->IsCreated())
				{
					RefHandle href;
					href = FindRefsForAlias(pRefAlias, 0, apTriggerEvent, apTimer, bfindtimedout);
					if (!bfindtimedout)
					{
						NiPointer<TESObjectREFR> spref;
						BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
						if (spref)
						{
							AddAliasedRefAt(uiIndex, href);
							StoreRefHandleInAlias(pRefAlias->QForceToAlias(), href);
						}
						else if (!bOptional)
							bResult = false;
					}
				}
			}
			else
			{
				BGSLocAlias* pLocAlias = AsLocAlias(pAliasesA[uiIndex]);
				if (pLocAlias)
				{
					// Q14: location lookup written as hash plus entry search with the key read once (a Contains wrapper is not inlined).
					const unsigned int uiKey = pLocAlias->uiAliasID;
					if (!rLocMap.FindEntry(rLocMap.Hash(uiKey), uiKey) && !pLocAlias->IsCreated())
					{
						BGSLocation* ploc = FindLocForAlias(pLocAlias, apTriggerEvent);
						if (ploc)
						{
							unsigned int uiAliasID = pLocAlias->uiAliasID;
							rLocMap.SetAt(uiAliasID, ploc);
							unsigned int uiforceinto = pLocAlias->QForceToAlias();
							// Q14: signed -1 comparison merges with DecRefCount -1 temp, lowering max_live 41 -> 40 for R3.
							if ((int)uiforceinto != -1)
								rLocMap.SetAt(uiforceinto, ploc);
						}
						else if (!bOptional)
							bResult = false;
					}
				}
			}
			// Q14: direct if/else-if avoids synthetic bContinue local and matches R4 reload scheduling.
			if (!bfindtimedout && (!bResult || uiIndex + 1 >= uiAliasCount))
			{
				if (bContinuing)
				{
					TESQuest_pCurrPartialQuest = 0;
					TESQuest_uiCurrPartialAliasIdx = 0;
				}
			}
			else if (bfindtimedout || (apTimer && apTimer->IsTimeUp()))
			{
				TESQuest_pCurrPartialQuest = this;
				TESQuest_uiCurrPartialAliasIdx = bfindtimedout ? uiIndex : uiIndex + 1;
				bResult = false;
				if (apOutTimeOut)
					*apOutTimeOut = true;
				pStartEventData = 0;
			}
		}
		if (this != TESQuest_pCurrPartialQuest)
		{
			if (bResult)
			{
				BSTScrapSet<unsigned int> forcefilledmap;
				for (unsigned int uiAliasIndex = 0; uiAliasIndex < uiAliasCount; ++uiAliasIndex)
				{
					const BGSBaseAlias* pAlias = pAliasesA[uiAliasIndex];
					unsigned int uiforced = QForcedIntoAlias(pAlias);
					if (uiforced != -1 && !forcefilledmap.Contains(uiforced))
					{
						bool bFilled = false;
						if (pAlias->IsCreated())
						{
							// Q14: set bAnyForced inside both branches to keep mov sil, 1 at +0x06ca and forcefilledmap > L1 offset.
							bAnyForced = true;
							bFilled = true;
						}
						else
						{
							bAnyForced = true;
							unsigned int uiAliasID = pAlias->uiAliasID;
							// Q14: aliased handle read written out at the call site.
							unsigned int uiBits;
							if (uiAliasID == (unsigned int)-2)
								uiBits = hPlayer_2.iBits;
							else
							{
								unsigned int uiIndex = GetAliasIndex(uiAliasID);
								uiBits = (uiIndex != (unsigned int)-1) ? hAliasedHandlesA[uiIndex][0].iBits : BSUntypedPointerHandle_21_5_hNull.iBits;
							}
							bFilled = (uiBits != BSUntypedPointerHandle_21_5_hNull.iBits) || (GetAliasedLoc(uiAliasID) != 0);
						}
						if (bFilled)
							forcefilledmap.Insert(uiforced);
					}
				}
				if (bAnyForced)
				{
					// Q14: uiAliasIndex < uiAliasCount && bResult triggers add rdi, 8 IVR in Loop 2 (R5-R9 exact).
					for (unsigned int uiAliasIndex = 0; uiAliasIndex < uiAliasCount && bResult; ++uiAliasIndex)
					{
						BGSBaseAlias* pAlias = pAliasesA[uiAliasIndex];
						if (pAlias->IsCreated() && !pAlias->IsOptional() && !forcefilledmap.Contains(pAlias->uiAliasID))
							bResult = false;
					}
				}
			}

			if (bResult)
			{
				ReserveAliasedForms(true);
				if (pStartEventData)
				{
					AutoMemContext kContext(0x57);
					pStartEventData = new BGSStoryEvent(*pStartEventData);
				}
				AddChange(0x10000000);
			}
			else
			{
				ClearPartialAliasFill();
			}

			BSContainer::ArrayElementDeleter<SharedConditionCache> kDeleter;
			ConditionCacheA.ForEach(kDeleter);
			if (ConditionCacheA.data)
			{
				ConditionCacheA.Deallocate();
				ConditionCacheA.size = 0;
			}
		}
	}
	return bResult;
}
}   // namespace ns_TESQuest_FillAliases
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405daa60  shared/tesforms/character/TESQuest.cpp:1442
namespace ns_TESQuest_ClearAliases {

template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* buffer() const { return static_cast<T*>(data); }
    BSTArrayIterator<T> begin() const {
        T* current = 0;
        if (size) current = buffer();
        return BSTArrayIterator<T>(current);
     }
    BSTArrayIterator<T> end() const {
        T* last = 0;
        if (size) last = buffer() + size;
        return BSTArrayIterator<T>(last);
     }
    T& operator[](unsigned index) { return buffer()[index]; }
};
class TESQuest;
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load() = 0;
    virtual void InitItem() = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual TESQuest* QExternalQuest() const = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() const = 0;
    virtual BGSBaseAlias* GetLinkedAlias() const = 0;
    BSFixedString aliasName;
    TESQuest* owningQuest;
    unsigned aliasID, flags;
    bool HasExternalLink() const { return ((flags >> 20) & 1) != 0; }
    void DetachFromAlias(BGSBaseAlias*);
    void UpdateLinkedAliases() const;
};
struct BSWriteLockGuard {
    BSReadWriteLock* lock;
    explicit BSWriteLockGuard(BSReadWriteLock* ptr) : lock(ptr) { lock->LockForWrite(); }
    ~BSWriteLockGuard() { if (lock) lock->UnlockWrite(); }
};
class IOManager;
extern IOManager* pIOManager_2;
class IOTask {
public:
    virtual ~IOTask();
    char taskState[0x28];
    volatile long refCount;
};
class IOManager { public: void CancelTask(IOTask*, void*); };
struct HandleArray {
    unsigned capacity;
    union { unsigned local; unsigned* heap; };
    BSTArrayBase items;
    unsigned* buffer() { return capacity & 0x80000000 ? &local : heap; }
    void eraseFirst() {
        unsigned remaining = items.size - 1;
        unsigned count = remaining < 1 ? remaining : 1;
        unsigned source = items.size - count;
        items.MoveItems(buffer(), 0, source, count, sizeof(unsigned));
        --items.size;
    }
};
struct LocationEntry {
    unsigned key;
    BGSLocation* value;
    LocationEntry* next;
};
extern void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(unsigned const&, BGSLocation* const&);
struct LocationMap {
    char metadata[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    char allocator[16];
    LocationEntry* entries;
    __forceinline void clear() {
        if (entries) {
            LocationEntry* entry = entries;
            for (unsigned left = capacity; left--; ++entry) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            LocationEntry* storage = entries;
            MemoryManager::Instance().Deallocate(storage, false);
            entries = 0;
            capacity = 0;
        } else {
            capacity = 0;
        }

        freeCount = 0;
        freeOffset = 0;
    }
};
struct RefPromoteAutoLock { RefPromoteAutoLock(); ~RefPromoteAutoLock(); };
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(RefPromoteAutoLock*);
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(RefPromoteAutoLock*);
inline RefPromoteAutoLock::RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(this); }
inline RefPromoteAutoLock::~RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(this); }
extern BSFixedString BGSRefAlias_Type, BGSRefAlias_CollType;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class H> class BSPointerHandle : public H {
public:
    explicit BSPointerHandle(unsigned ref) { value = ref; }
    BSPointerHandle(const BSPointerHandle& ref) { value = ref.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class BGSRefAlias : public BGSBaseAlias {
public:
    void RemoveFromRef(RefHandle) const;
};
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void BGSDynamicPersistenceManager_DemoteReferences(BGSDynamicPersistenceManager*, const BSTArray<unsigned>*, TESForm*);
class TESQuest : public TESForm {
public:
    char instanceAndFileData[0x50];
    BSTArray<BGSBaseAlias*> pAliasesA;
    LocationMap pAliasedLocMap;
    BSTArray<HandleArray> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    char questData[0x1d8];
    unsigned uiTotalRefsAliased;
    char stageAndEditorID[0x14];
    const class BGSStoryEvent* pStartEventData;
    IOTask* spPromoteTask;
    BSTArray<unsigned> PromotedRefsArray;
    void ReserveAliasedForms(bool) const;
    void ClearAliases();
};

// src: PC_PDB_2019 0x1405daa60
void TESQuest::ClearAliases() {
    RefPromoteAutoLock promotelocker;
    {
        BSWriteLockGuard guard(&AliasAccessLock);
        ReserveAliasedForms(false);
        if (spPromoteTask) {
            pIOManager_2->CancelTask(spPromoteTask, 0);
            IOTask* task = spPromoteTask;
            if (task) {
                spPromoteTask = 0;
                if (!_InterlockedDecrement(&task->refCount))
                    delete task;
            }
        }
        for (unsigned i = 0; i < pAliasesA.size; ++i) {
            BGSBaseAlias* alias = pAliasesA[i];
            if (alias && (alias->QType().pData == BGSRefAlias_Type.pData ||
                          alias->QType().pData == BGSRefAlias_CollType.pData)) {
                while (hAliasedHandlesA[i].items.size) {
                    RefHandle ref(hAliasedHandlesA[i].buffer()[0]);
                    hAliasedHandlesA[i].eraseFirst();
                    --uiTotalRefsAliased;
                    if (ref.value != BSUntypedPointerHandle_21_5_hNull)
                        static_cast<BGSRefAlias*>(alias)->RemoveFromRef(ref);
                }
            }
        }
        if (PromotedRefsArray.size) {
            BGSDynamicPersistenceManager_DemoteReferences(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, &PromotedRefsArray, this);
            if (PromotedRefsArray.data) {
                PromotedRefsArray.Deallocate();
                PromotedRefsArray.size = 0;
            }
        }

        pAliasedLocMap.clear();
        void* eventData = const_cast<BGSStoryEvent*>(pStartEventData);
        MemoryManager::Instance().Deallocate(eventData, false);
        pStartEventData = 0;
        RemoveChange(0x10000000);
        for (auto alias : pAliasesA) {
            if (alias) {
                if (alias->HasExternalLink()) {
                    BGSBaseAlias* linked = alias->GetLinkedAlias();
                    if (linked)
                        alias->DetachFromAlias(linked);
                }
                alias->UpdateLinkedAliases();
            }
        }
    }
}
}   // namespace ns_TESQuest_ClearAliases

// @f4 0x1405dadd0  shared/tesforms/character/TESQuest.cpp:1514
namespace ns_TESQuest_ClearPartialAliasFill {


// Holds a lock for writing for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true);

private:
    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        typename Traits::entry_type* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// BSTScatterTableKernel<...unsigned int, BGSLocation*...>::NoOpFunctor (0x14049d660): its decorated name is not in the
// shared symbol map, so the location map's Clear passes it under its address name
void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation(const unsigned int& arKey, BGSLocation* const& arValue);

typedef BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8>
    AliasedLocTraits;

template <>
inline void BSTScatterTableBase<AliasedLocTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_uint_BGSLocation, abFreeMemory);
}

// ---- BSTSmallArray / BSTArray (the iterator recipe) ----
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();   // 0x141b11be0

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };   // 0x08
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray::Clear(bool), kept copies e.g. 0x141439fc0)
    void Clear(bool abFreeMemory = true)
    {
        if (this->QBuffer())
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle<TESObjectREFR>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// The visitor TESQuest::ClearPartialAliasFill runs over its aliased references.  src: PC_PDB_2019
// (<lambda_70f841fb9da9444230baebd0b11ce1ca>, ForEachAliasedRef's functor; it captures nothing)
struct lambda_70f841fb9da9444230baebd0b11ce1ca
{
    // Q14: a lambda's closure has a constructor; built through it the empty temporary stores nothing (a value-initialized
    // POD struct would store a zero byte), and being a temporary it lets the unlock at the end become a tail call
    lambda_70f841fb9da9444230baebd0b11ce1ca() {}
};

// src: PC_PDB_2019 (TESQuest, 752 bytes): the members this function uses, at their PDB offsets
class TESQuest
{
public:
    void ClearPartialAliasFill();

    template <class F>
    void ForEachAliasedRef(const F& aFunctor) const;   // ForEachAliasedRef<lambda_70f841fb...> 0x1405e8d10

    char pad000[0x88];
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;                                                       // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;          // 0xb8
    BSReadWriteLock AliasAccessLock;                                                                            // 0xd0
    char pad0d8[0x2b0 - 0xd8];
    unsigned int uiTotalRefsAliased;                                                                            // 0x2b0
    unsigned short usCurrentStage;                                                                              // 0x2b4
    bool bAlreadyRun;                                                                                           // 0x2b6
    char pad2b7[0x2c8 - 0x2b7];
    const BGSStoryEvent* pStartEventData;                                                                       // 0x2c8
};

// src: PC_PDB_2019 0x1405dadd0
void TESQuest::ClearPartialAliasFill()
{
    BSAutoWriteLock kLock(&AliasAccessLock);
    ForEachAliasedRef(lambda_70f841fb9da9444230baebd0b11ce1ca());
    pAliasedLocMap.Clear();
    for (BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator>::iterator it = hAliasedHandlesA.begin(), itEnd = hAliasedHandlesA.end(); it != itEnd; ++it)
        (*it).Clear();
    uiTotalRefsAliased = 0;
    pStartEventData = 0;
}
}   // namespace ns_TESQuest_ClearPartialAliasFill

// @f4 0x1405daf40  shared/tesforms/character/TESQuest.cpp:1755
namespace ns_TESQuest_ClearRefAlias {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// Holds a write lock for a scope.  src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

class GlobalLock {
public:
    GlobalLock();

    uint8_t unk00;
};

void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(GlobalLock* lock);

class BGSRefAlias {
public:
    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual void** GetOwner();
};

extern void* BGSRefAlias_CollType;

struct TESQuest {
    void TESQuest_ClearRefAlias(BGSRefAlias* object);
    uint32_t TESQuest_GetAliasIndex_BGSBaseAlias(BGSRefAlias* object);
    void TESQuest_ClearAliasAtIndex(uint32_t index);

    uint8_t unk000[0xd0];
    BSReadWriteLock lock;
};

// Unregisters the object unless it belongs to the global owner.
void TESQuest::TESQuest_ClearRefAlias(BGSRefAlias* object) {
    if (!object) {
        return;
    }
    if (*object->GetOwner() == BGSRefAlias_CollType) {
        return;
    }
    GlobalLock globalLock;
    {
        BSAutoWriteLock guard(&lock);
        uint32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(object);
        if (index != 0xffffffff) {
            TESQuest_ClearAliasAtIndex(index);
        }
    }
    BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&globalLock);
}
}   // namespace ns_TESQuest_ClearRefAlias

// @f4 0x1405db200  shared/tesforms/character/TESQuest.cpp:1649
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_ClearRefCollectionAlias {
#define BSTARRAYHEAP_SPECIAL_MEMBERS




template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) { Manager::GetSmartPointer(arHandle, *this); }
};


// The handle manager's entry table: 16-byte entries holding the entry bits and the referenced object.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle entry table

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.iBits;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || static_cast<uint32_t>(smartPointer->m_uiRefCount) >> 11 != index)
        {
            handle.iBits = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

// src: PDB 1.10.155 (the small-array heap allocator core: members, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};



// src: PDB 1.10.155 (class template BSTArray over the shared allocator and base: begin, end, operator[] and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(pbegin()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(pend()); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

protected:
    T* pbegin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->QBuffer());
    }

    T* pend()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->QBuffer()) + size;
    }
};

// src: PDB 1.10.155 (class template BSTSmallArray over BSTArray with the small-array heap allocator)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};


// src: PDB 1.10.155 (class BGSDynamicPersistenceManager, the nested RefPromoteAutoLock struct of size 0x1 and its constructor and destructor)
class BGSDynamicPersistenceManager {
public:
    class RefPromoteAutoLock {
    public:
        RefPromoteAutoLock();
        ~RefPromoteAutoLock();
    };
};




// src: PC_PDB_2019 0x1405db200 (ClearRefCollectionAlias); src: PDB 1.10.155 (class TESQuest, the members
// hAliasedHandlesA, AliasAccessLock and uiTotalRefsAliased, the size 0x2f0)
class TESQuest : public TESForm {
public:
    void ClearRefCollectionAlias(const BGSRefCollectionAlias& arAlias);

protected:
    void ClearAliasFromRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef);

private:
    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;

public:
    uint8_t unknown020[0x98];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    uint8_t unknown0d8[0x1d8];
    uint32_t uiTotalRefsAliased;
};

// src: PC_PDB_2019 0x1405db200
void TESQuest::ClearRefCollectionAlias(const BGSRefCollectionAlias& arAlias)
{
    BGSDynamicPersistenceManager::RefPromoteAutoLock promotelocker;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AliasAccessLock);
    unsigned int uiIndex = GetAliasIndex(arAlias);
    if (uiIndex != 0xFFFFFFFF) {
        for (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href : hAliasedHandlesA[uiIndex]) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(href);
            if (spref)
                ClearAliasFromRef(arAlias, *spref);
        }
        BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>& handles = hAliasedHandlesA[uiIndex];
        uiTotalRefsAliased -= handles.size;
        handles.Clear(true);
    }
    arAlias.UpdateLinkedAliases();
}
}   // namespace ns_TESQuest_ClearRefCollectionAlias
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405db3c0  shared/tesforms/character/TESQuest.cpp:1675
namespace ns_TESQuest_AddRefToCollectionAlias {
class GlobalLock {
public:
    GlobalLock();
};

void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(GlobalLock* lock);


void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock {
    __forceinline explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) {
        BSReadWriteLock_LockForWrite(lock);
    }
    __forceinline ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Actor;
struct Package;
void TESObjectREFR_GetHandle(Package* package, uint32_t* id);
void BGSBaseAlias_UpdateLinkedAliases(Actor* actor);

struct TESQuest {
    void TESQuest_AddRefToCollectionAlias(Actor* actor, Package* package);
    int32_t TESQuest_GetAliasIndex_BGSBaseAlias(Actor* actor);
    bool TESQuest_AddUniqueAliasedRefAt(int32_t index, const uint32_t* id);
    void TESQuest_AddAliasToRef(Actor* actor, Package* package);

    uint8_t unk00[0xd0];
    BSReadWriteLock lock;
};

// Re-registers the actor's package when its slot accepts the package ID.
void TESQuest::TESQuest_AddRefToCollectionAlias(Actor* arAlias, Package* arRef) {
    GlobalLock promotelocker;
    {
        BSAutoWriteLock locker(&lock);
        int32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(arAlias);
        if (index != -1) {
            uint32_t href;
            TESObjectREFR_GetHandle(arRef, &href);
            uint32_t key = href;
            if (TESQuest_AddUniqueAliasedRefAt(index, &key)) {
                TESQuest_AddAliasToRef(arAlias, arRef);
            }
        }
        BGSBaseAlias_UpdateLinkedAliases(arAlias);
    }
    BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&promotelocker);
}
}   // namespace ns_TESQuest_AddRefToCollectionAlias

// @f4 0x1405db540  shared/tesforms/character/TESQuest.cpp:1719
namespace ns_TESQuest_GetRefCollectionCount {

// One aliased ref collection: a small array of object handles (24 bytes).  // src: PDB 1.10.155
struct RefCollectionEntry {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t iSize;
    uint32_t pad14;
};

// Array of ref collections indexed by alias index.  // src: PDB 1.10.155
struct RefCollectionArray {
    RefCollectionEntry* pBuffer;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t iSize;
    uint32_t pad14;
};

class BGSRefCollectionAlias;
class TESQuest;

// BSReadWriteLock::LockForRead
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
// BSReadWriteLock::UnlockRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
// TESQuest::GetAliasIndex  // src: PDB 1.10.155
unsigned int TESQuest_GetAliasIndex_BGSBaseAlias(TESQuest* quest, const BGSRefCollectionAlias* alias);

// Scoped read lock on a BSReadWriteLock.
struct AliasReadLock {
    AliasReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~AliasReadLock()
    {
        if (lock != nullptr) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class TESQuest {
public:
    // TESQuest::GetRefCollectionCount  // src: PDB 1.10.155
    unsigned int GetRefCollectionCount(const BGSRefCollectionAlias& arAlias);

private:
    char pad0[0xb8];
    RefCollectionArray hAliasedHandlesA;  // src: PDB 1.10.155
    BSReadWriteLock AliasAccessLock;      // src: PDB 1.10.155
};

unsigned int TESQuest::GetRefCollectionCount(const BGSRefCollectionAlias& arAlias)
{
    AliasReadLock lock(&this->AliasAccessLock);
    unsigned int aliasIndex = TESQuest_GetAliasIndex_BGSBaseAlias(this, &arAlias);
    unsigned int count;
    if (aliasIndex == -1) {
        count = 0;
    } else {
        count = this->hAliasedHandlesA.pBuffer[aliasIndex].iSize;
    }
    return count;
}
}   // namespace ns_TESQuest_GetRefCollectionCount

// @f4 0x1405db5b0  shared/tesforms/character/TESQuest.cpp:1731
namespace ns_TESQuest_GetAtRefCollection {

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};





template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arpSmartPointer);
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity;
    union
    {
        T* pHeap;
        char cLocal[sizeof(T) * N];
    };
    T* GetBuffer() { return (uiCapacity & 0x80000000) ? (T*)cLocal : pHeap; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return ((T*)data)[i]; }
};


extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class TESQuest
{
public:
    void GetAtRefCollection(const BGSRefCollectionAlias& arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR>& arpOutRef);
private:
    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;
public:
    char pad00[0xb8];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
};

// src: PC_PDB_2019 0x1405db5b0
void TESQuest::GetAtRefCollection(const BGSRefCollectionAlias& arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR>& arpOutRef)
{
    BSAutoReadLock lock(&AliasAccessLock);
    arpOutRef = 0;
    unsigned int uiIndex = GetAliasIndex((const BGSBaseAlias&)arAlias);
    if (uiIndex != 0xFFFFFFFF)
    {
        BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& handles = hAliasedHandlesA[uiIndex];
        BSPointerHandle<TESObjectREFR> hRef = handles.GetSize() > auiIndex ? handles.GetBuffer()[auiIndex] : BSUntypedPointerHandle_21_5_hNull;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, arpOutRef);
    }
}
}   // namespace ns_TESQuest_GetAtRefCollection

// @f4 0x1405db890  shared/tesforms/character/TESQuest.cpp:1853
namespace ns_TESQuest_ForceLocIntoAlias {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a130
// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline void SetAtVal(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BGSLocation {
public:
    uint8_t unk00[0x14];
    uint32_t uiFormID;
};

class TESQuest;

class BGSBaseAlias {
public:
    struct ClassInfo {
        const void* pType;
    };

    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual ClassInfo* GetType() const;

    bool TestBoolFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    void UpdateLinkedAliases() const;

    uint8_t unk08[0x14];
    uint32_t uiFlags;
};

class BGSLocAlias : public BGSBaseAlias {
};

class BGSQuestInstanceText {
public:
    void UpdateValueForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
};

extern BGSBaseAlias* TESQuest_pPlayerDefaultAlias;
extern const void* BGSLocAlias_Type;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TESQuest_ReservedFormMap;

class TESQuest {
public:
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLoc);

private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    void OnLocAliasRemoved(BGSLocation* apLoc, const BGSLocAlias& arAlias);

public:
    BGSQuestInstanceText* GetInstanceData(unsigned int auiInstanceID);
    void ClearCachedTextDataOnAliases();

    uint8_t unk00[0x50];
    unsigned int uiCurrentInstanceID;
    uint8_t unk54[0x1c];
    BGSBaseAlias** pAliasesA;
    uint8_t unk78[0x10];
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    uint8_t unkB8[0x18];
    BSReadWriteLock AliasAccessLock;
};

// src: PC_PDB_2019 0x1405db890
void TESQuest::ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLoc)
{
    BGSBaseAlias* pAlias = 0;
    if (auiAliasID == 0xFFFFFFFE)
        pAlias = TESQuest_pPlayerDefaultAlias;
    else {
        unsigned int uiIndex = GetAliasIndex(auiAliasID);
        if (uiIndex != 0xFFFFFFFF)
            pAlias = pAliasesA[uiIndex];
    }
    unsigned int uicount = 0;
    if (pAlias && pAlias->GetType()->pType == BGSLocAlias_Type && apLoc) {
        BSAutoWriteLock kLock(AliasAccessLock);
        BGSLocation* pOldLoc = 0;
        pAliasedLocMap.RemoveAt(auiAliasID, pOldLoc);
        OnLocAliasRemoved(pOldLoc, *static_cast<BGSLocAlias*>(pAlias));
        pAliasedLocMap.SetAt(auiAliasID, apLoc);
        if (pAlias->TestBoolFlag(0)) {
            TESQuest_ReservedFormMap.GetAt(apLoc->uiFormID, uicount);
            ++uicount;
            TESQuest_ReservedFormMap.SetAtVal(apLoc->uiFormID, uicount);
        }
        if (pAlias->TestBoolFlag(8)) {
            BGSQuestInstanceText* pInstance = GetInstanceData(uiCurrentInstanceID);
            if (pInstance) {
                pInstance->UpdateValueForAlias(pAlias, this);
                ClearCachedTextDataOnAliases();
            }
        }
        pAlias->UpdateLinkedAliases();
    }
}
}   // namespace ns_TESQuest_ForceLocIntoAlias

// @f4 0x1405dbf30  shared/tesforms/character/TESQuest.cpp:2026
namespace ns_TESQuest_ReserveAliasedForms {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a130
// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline void SetAtVal(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}


class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char cLocal[8];
    };
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

struct ReserveFunctor {
    bool& abReserve;
    void TESQuest_lambda_eee2d8e3_operator_call(unsigned int auiFormID) const;
};

struct ReserveHandleFunctor {
    const ReserveFunctor& reserver;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
public:
    T* GetData() { return bLocal ? reinterpret_cast<T*>(cLocal) : static_cast<T*>(pHeap); }
    const T& GetFirst()
    {
        if (0 < uiSize)
            return GetData()[0];
        return BSUntypedPointerHandle_21_5_hNull;
    }

    void BSTArray_ForEach_lambda_efb4f767(const ReserveHandleFunctor& functor);

    uint32_t uiSize;
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BGSLocation {
public:
    uint8_t unk00[0x14];
    uint32_t uiFormID;
};

class BGSBaseAlias {
public:
    struct ClassInfo {
        const void* pType;
    };

    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual ClassInfo* GetType() const;

    bool TestBoolFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint8_t unk08[0x10];
    uint32_t uiAliasID;
    uint32_t uiFlags;
    unsigned short usFillType;
};

extern const void* BGSRefAlias_CollType;
extern const void* BGSRefAlias_Type;
extern const void* BGSLocAlias_Type;

template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};


class TESQuest {
public:
    void ReserveAliasedForms(bool abReserve) const;

    uint8_t unk00[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>* hAliasedHandlesA;
    uint8_t unkC0[0x10];
    mutable BSReadWriteLock AliasAccessLock;
};

inline bool IsFlag14(const TESForm* apForm) { return (apForm->iFormFlags >> 14) & 1; }
inline bool IsRefAlias(const BGSBaseAlias* apAlias)
{
    return apAlias && (apAlias->GetType()->pType == BGSRefAlias_Type || apAlias->GetType()->pType == BGSRefAlias_CollType);
}

// src: PC_PDB_2019 0x1405dbf30
void TESQuest::ReserveAliasedForms(bool abReserve) const
{
    BSAutoReadLock kLock(AliasAccessLock);
    ReserveFunctor reserver = { abReserve };
    const BSTArray<BGSBaseAlias*>& aliases = pAliasesA;
    uint32_t uiCount = aliases.size;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (aliases[i]->TestBoolFlag(0)) {
            if (aliases[i] && aliases[i]->GetType()->pType == BGSRefAlias_CollType) {
                ReserveHandleFunctor functor = { reserver };
                hAliasedHandlesA[i].BSTArray_ForEach_lambda_efb4f767(functor);
            } else if (IsRefAlias(aliases[i])) {
                BSPointerHandle<TESObjectREFR> href = 0 < hAliasedHandlesA[i].uiSize ? hAliasedHandlesA[i].GetData()[0] : BSUntypedPointerHandle_21_5_hNull;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
                if (spref) {
                    if (aliases[i]->usFillType != 4 || !IsFlag14(spref))
                        reserver.TESQuest_lambda_eee2d8e3_operator_call(spref->iFormID);
                }
            } else if (aliases[i] && aliases[i]->GetType()->pType == BGSLocAlias_Type) {
                BGSLocation* pLoc;
                if (pAliasedLocMap.GetAt(aliases[i]->uiAliasID, pLoc) && pLoc)
                    reserver.TESQuest_lambda_eee2d8e3_operator_call(pLoc->uiFormID);
            }
        }
    }
}
}   // namespace ns_TESQuest_ReserveAliasedForms

// @f4 0x1405dc1e0  shared/tesforms/character/TESQuest.cpp:3914
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_TESQuest_FindLocForAlias {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405dc1e0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types)

class TESFile;
class TESObjectREFR;
class TESQuest;
class BGSLocation;
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

enum MEM_CONTEXT
{
    MC_QUEST = 0x64
};

// the thread's memory context, set for the scope
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};


template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static void Destroy(const ObjectRefHandle& ahHandle);
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& arspObject);

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const ObjectRefHandle& ahHandle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, *this); }
};

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid handle
extern const ObjectRefHandle hPlayer_2;   // the player's handle



template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return data[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <class T>
class BSTSmallArray1 : public BSTArrayBase
{
};

struct HandleSmallArray
{
    BSTSmallArrayHeapAllocatorCore Core;
    unsigned int size;
    unsigned int pad14;

    const ObjectRefHandle* QBuffer() const { return static_cast<const ObjectRefHandle*>(Core.uiUsingInternalBuffer ? (const void*)Core.Buffer.InternalA : Core.Buffer.pExternal); }
    const ObjectRefHandle& operator[](unsigned int i) const { return QBuffer()[i]; }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray(unsigned int auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount = 1)
    {
        unsigned int uiRest = size - auiIndex - auiCount;
        unsigned int uiMove = uiRest < auiCount ? uiRest : auiCount;
        MoveItems(QBuffer(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class ExtraDataList
{
public:
    void SetLocation(BGSLocation* apLocation);
};

class ExtraDataListPtr
{
public:
    ExtraDataList* operator->() const { return pPtr; }
    ExtraDataList* pPtr;
};

class BGSLocation : public TESForm
{
public:
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);

    uint8_t unknown020[0x50];
    ObjectRefHandle hWorldLocMarker;   // 70
    uint8_t unknown074[0xcc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void* operator new(size_t aSize);
    TESObjectREFR();
    virtual void Unk_4a();
    virtual void Unk_4b();
    virtual void Unk_4c();
    virtual void Unk_4d();
    virtual void Unk_4e();
    virtual void Unk_4f();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5a();
    virtual void Unk_5b();
    virtual void Unk_5c();
    virtual void Unk_5d();
    virtual void Unk_5e();
    virtual void Unk_5f();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6a();
    virtual void Unk_6b();
    virtual void Unk_6c();
    virtual void Unk_6d();
    virtual void Unk_6e();
    virtual void Unk_6f();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7a();
    virtual void Unk_7b();
    virtual void Unk_7c();
    virtual void Unk_7d();
    virtual void Unk_7e();
    virtual void Unk_7f();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8a();
    virtual void Unk_8b();
    virtual void Unk_8c();
    virtual void Unk_8d();
    virtual void Unk_8e();
    virtual void Unk_8f();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9a();
    virtual void Unk_9b();
    virtual void Unk_9c();
    virtual void Unk_9d();
    virtual void Unk_9e();
    virtual void Unk_9f();
    virtual void Unk_a0();
    virtual void Unk_a1();
    virtual void Unk_a2();
    virtual void Unk_a3();
    virtual void Unk_a4();
    virtual void Unk_a5();
    virtual void Unk_a6();
    virtual void Unk_a7();
    virtual void Unk_a8();
    virtual void Unk_a9();
    virtual void SetObjectReference(TESBoundObject* apObject);

    BGSLocation* GetCurrentLocation() const;
    ObjectRefHandle GetHandle();

    uint8_t unknown030[0x90];
    OBJ_REFR data;                  // c0
    uint8_t unknown0f0[0x10];
    ExtraDataListPtr spExtraList;   // 100
    uint8_t unknown108[0x8];
};

// TESForm::SetTemporary
void TESForm_SetTemporary(TESForm* apForm);

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apSubject, TESObjectREFR* apTarget, const TESForm* apQuest);

    uint8_t unknown000[0x70];
};

class TESConditionItem;

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile) = 0;
    virtual void InitItem(TESForm* apForm) = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual TESQuest* QExternalQuest() const = 0;

    bool QAllowReserved() const { return (uiFlags >> 9) & 1; }
    bool QAllowReuse() const { return (uiFlags >> 3) & 1; }
    bool QAllowCleared() const { return (uiFlags >> 16) & 1; }
    unsigned int QFillType() const { return eFillType; }

    void* AliasName;               // 08
    TESQuest* pOwningQuest;        // 10
    unsigned int uiAliasID;        // 18
    unsigned int uiFlags;          // 1c
    unsigned short eFillType;      // 20
    uint8_t unknown022[0x6];
};

class BGSLocAlias : public BGSBaseAlias
{
public:
    BGSLocation* pForcedLoc;               // 28
    BGSKeyword* pForcedFromAliasFilter;    // 30
    TESQuest* pExternalQuest;              // 38
    TESCondition* pConditions;             // 40
    unsigned int uiForcedFromAlias;        // 48
    unsigned int uiForcedFromEvent;        // 4c
    unsigned int uiForcedEventData;        // 50
    unsigned int uiExternalAlias;          // 54
    unsigned int uiClosestToAlias;         // 58

    unsigned int QForcedEventData() const { return uiForcedEventData; }
};

// the checked cast to a location alias
BGSLocAlias* BGSLocAlias_IsLocAlias_TESQuest(BGSBaseAlias* apAlias);


// BGSStoryEvent::QBaseForm
TESForm* BGSStoryEvent_QKeyword(const BGSStoryEvent* apEvent, unsigned int auiIndex);

class BGSStoryEventMember
{
public:
    unsigned int eType;
    uint8_t unknown004[0x14];
};

class BGSStoryEventManager
{
public:
    const BSTArray<BGSStoryEventMember>* GetEventMemberArray(unsigned int auiEventID) const;
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

class TESDataHandler
{
public:
    uint8_t unknown000[0xa70];
    BSTArray<TESForm*> LocationArray;   // a70
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;     // TESDataHandler::pinstanceS
extern TESBoundObject* pXMarker;
extern BGSBaseAlias* TESQuest_pPlayerDefaultAlias;

inline TESForm** FormBegin(BSTArray<TESForm*>& arArray)
{
    TESForm** p = 0;
    if (arArray.size)
        p = static_cast<TESForm**>(arArray.data);
    return p;
}

inline TESForm** FormEnd(BSTArray<TESForm*>& arArray)
{
    TESForm** p = 0;
    if (arArray.size)
        p = static_cast<TESForm**>(arArray.data) + arArray.size;
    return p;
}

struct FormIterator
{
    FormIterator(TESForm** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FormIterator& aIt) const { return pCurrent != aIt.pCurrent; }
    TESForm*& operator*() const { return *pCurrent; }
    FormIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    TESForm** pCurrent;
};

struct GetAllGoodLocationsFunctor
{
    BGSLocAlias* palias;                        // 00
    NiPointer<TESObjectREFR> sptestref;         // 08
    BSScrapArray<BGSLocation*>* pclearedlocs;   // 10
    BSScrapArray<BGSLocation*>* punclearedlocs; // 18
    const TESQuest* pquest;                     // 20
    TESForm* ptarget;                           // 28
    bool bfound;                                // 30

    GetAllGoodLocationsFunctor(BGSLocAlias* apAlias, BSScrapArray<BGSLocation*>& arCleared, BSScrapArray<BGSLocation*>& arUncleared, const TESQuest* apQuest, TESForm* apTarget)
        : palias(apAlias), pclearedlocs(&arCleared), punclearedlocs(&arUncleared), pquest(apQuest), ptarget(apTarget), bfound(false)
    {
    }
};

// `anonymous namespace'::GetAllGoodLocationsFunctor::operator()
BSContainer::ForEachResult GetAllGoodLocationsFunctor_operator_call(GetAllGoodLocationsFunctor* apThis, TESForm* apForm);

// the closest-first sort's lambda: the reference, captured by value
struct ClosestLocSort
{
    ClosestLocSort(const NiPointer<TESObjectREFR>& arspRef) : spref(arspRef) {}
    NiPointer<TESObjectREFR> spref;
};

// QuickSort<BGSLocation*, lambda, BSScrapArrayAllocator>
void QuickSort_BGSLocation_lambda_650bd8fc_BSScrapArrayAllocator(BSScrapArray<BGSLocation*>* apArray, const ClosestLocSort& arSort);

inline bool IsDeleted(const TESForm* apForm) { return (apForm->iFormFlags >> 5) & 1; }

struct LocMapEntry
{
    unsigned int uiKey;
    BGSLocation* pValue;
    LocMapEntry* pNext;
};

struct LocMapIterator
{
    LocMapIterator(LocMapEntry* apEntry, LocMapEntry* apEnd) : pEntry(apEntry), pEnd(apEnd)
    {
        while (pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
    }
    LocMapIterator& operator++()
    {
        ++pEntry;
        while (pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
        return *this;
    }

    LocMapEntry* pEntry;
    LocMapEntry* pEnd;
};

class TESQuest : public TESForm
{
public:
    BGSLocation* FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const;
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
    static bool CanLocBeAlias(BGSLocation* apLoc, bool abAllowReserved, bool abAllowCleared);
    static bool IsFormReserved(unsigned int auiFormID);
    __declspec(noalias) static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();

private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    ObjectRefHandle DoGetAliasedRef(unsigned int auiAliasID) const;
    bool CheckIsLocAlreadyAliased(BGSLocation* apLoc) const;

public:
    __forceinline ObjectRefHandle DoGetAliasedRefInline(unsigned int auiAliasID) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(const_cast<BSReadWriteLock&>(AliasAccessLock));
        ObjectRefHandle hResult = BSUntypedPointerHandle_21_5_hNull;
        if (auiAliasID == 0xFFFFFFFE)
            hResult = hPlayer_2;
        else
        {
            unsigned int uiIndex = GetAliasIndex(auiAliasID);
            if (uiIndex != 0xFFFFFFFF)
                hResult = 0 < hAliasedHandlesA[uiIndex].size ? hAliasedHandlesA[uiIndex][0] : BSUntypedPointerHandle_21_5_hNull;
        }
        return hResult;
    }

    LocMapIterator LocMapBegin() const
    {
        if (!pLocMapTable)
            return LocMapIterator(0, 0);
        return LocMapIterator(pLocMapTable, pLocMapTable + uiLocMapSize);
    }
    LocMapIterator LocMapEnd() const
    {
        if (!pLocMapTable)
            return LocMapIterator(0, 0);
        return LocMapIterator(pLocMapTable + uiLocMapSize, pLocMapTable + uiLocMapSize);
    }

    uint8_t unknown020[0x50];
    BSTArray<BGSBaseAlias*> pAliasesA;               // 70
    uint8_t unknown088[0xc];
    unsigned int uiLocMapSize;                        // 94
    uint8_t unknown098[0x18];
    LocMapEntry* pLocMapTable;                        // b0
    BSTArray<HandleSmallArray> hAliasedHandlesA;      // b8
    BSReadWriteLock AliasAccessLock;                  // d0
};

// src: PC_PDB_2019 0x1405dc1e0
BGSLocation* TESQuest::FindLocForAlias(BGSLocAlias* apAlias, const BGSStoryEvent* apTriggerEvent) const
{
    BGSLocation* ploc = 0;
    if (apAlias)
    {
        TESForm* ptarget = 0;
        switch (apAlias->QFillType())
        {
        case 4:
            if (apAlias->uiExternalAlias != 0xFFFFFFFF && apAlias->QExternalQuest())
            {
                unsigned int uiExternalAlias = apAlias->uiExternalAlias;
                ploc = apAlias->QExternalQuest()->GetAliasedLoc(uiExternalAlias);
                if (ploc && IsDeleted(ploc))
                    ploc = 0;
            }
            break;

        case 3:
        {
            if (!apTriggerEvent || apTriggerEvent->uiIndex != apAlias->uiForcedFromEvent || apAlias->uiForcedEventData == 0xFFFFFFFF)
                break;
            const BSTArray<BGSStoryEventMember>* pmembers = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberArray(apTriggerEvent->uiIndex);
            if (!pmembers || pmembers->size <= apAlias->QForcedEventData())
                break;
            unsigned int eType = (*pmembers)[apAlias->QForcedEventData()].eType;
            if (eType == 2)
            {
                ploc = static_cast<BGSLocation*>(apTriggerEvent->QForm(apAlias->QForcedEventData()));
                if (ploc)
                {
                    if (IsDeleted(ploc))
                        ploc = 0;
                    else
                    {
                        if (apAlias->pConditions->pHead)
                        {
                            AutoMemContext kMemContext(MC_QUEST);
                            NiPointer<TESObjectREFR> spref(new TESObjectREFR);
                            TESForm_SetTemporary(spref);
                            spref->SetObjectReference(pXMarker);
                            spref->spExtraList->SetLocation(ploc);
                            ObjectRefHandle hMarker = ploc->hWorldLocMarker;
                            NiPointer<TESObjectREFR> splocref;
                            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hMarker, splocref);
                            if (splocref)
                                spref->data.Location = splocref->data.Location;
                            ConditionCheckParams paramdata(spref, 0, this);
                            if (!apAlias->pConditions->IsTrue(paramdata))
                                ploc = 0;
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(spref->GetHandle());
                        }
                        if (ploc && !CanLocBeAlias(ploc, apAlias->QAllowReserved(), apAlias->QAllowCleared()))
                            ploc = 0;
                    }
                }
                break;
            }
            if (eType != 4)
                break;
            ptarget = BGSStoryEvent_QKeyword(apTriggerEvent, apAlias->QForcedEventData());
            if (!ptarget)
                break;
        }
        // fall through
        case 0:
        {
            AutoMemContext kMemContext(MC_QUEST);
            BSScrapArray<BGSLocation*> clearedlocs(16);
            BSScrapArray<BGSLocation*> unclearedlocs(16);
            GetAllGoodLocationsFunctor func(apAlias, clearedlocs, unclearedlocs, this, ptarget);
            func.sptestref = GetGoodLocationsTestCharacter();

            BSTArray<TESForm*>& rArray = BSTSingletonSDMBase_pinstanceS_TESDataHandler->LocationArray;
            FormIterator it(FormBegin(rArray));
            FormIterator* pit = &it;
            for (FormIterator end(FormEnd(rArray)); *pit != end; ++*pit)
            {
                if (**pit && GetAllGoodLocationsFunctor_operator_call(&func, **pit) == BSContainer::Stop)
                    break;
            }

            BSScrapArray<BGSLocation*>* plocs = &unclearedlocs;
            if (!unclearedlocs.size)
                plocs = &clearedlocs;
            BGSBaseAlias* pnearalias = 0;
            if (apAlias->uiClosestToAlias == 0xFFFFFFFE)
                pnearalias = TESQuest_pPlayerDefaultAlias;
            else
            {
                unsigned int uiIndex = GetAliasIndex(apAlias->uiClosestToAlias);
                if (uiIndex != 0xFFFFFFFF)
                    pnearalias = pAliasesA[uiIndex];
            }
            if (pnearalias)
            {
                NiPointer<TESObjectREFR> spnearref;
                if (BGSLocAlias_IsLocAlias_TESQuest(pnearalias))
                {
                    BGSLocation* pnearloc = GetAliasedLoc(pnearalias->uiAliasID);
                    ObjectRefHandle hMarker = pnearloc->hWorldLocMarker;
                    spnearref = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hMarker);
                }
                else
                {
                    ObjectRefHandle hRef = DoGetAliasedRefInline(pnearalias->uiAliasID);
                    spnearref = BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >(hRef);
                }
                if (spnearref)
                    QuickSort_BGSLocation_lambda_650bd8fc_BSScrapArrayAllocator(plocs, ClosestLocSort(spnearref));
            }

            unsigned int uiCount = plocs->size;
            while (uiCount && !ploc)
            {
                unsigned int uiIndex = 0;
                if (!pnearalias)
                    uiIndex = BSRandom::UnsignedInt(uiCount);
                ploc = (*plocs)[uiIndex];
                if (!ploc || (!apAlias->QAllowReuse() && CheckIsLocAlreadyAliased(ploc)))
                {
                    plocs->RemoveFast(uiIndex);
                    --uiCount;
                    ploc = 0;
                }
            }
            break;
        }

        case 2:
            if (apAlias->uiForcedFromAlias != 0xFFFFFFFF)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(DoGetAliasedRef(apAlias->uiForcedFromAlias));
                if (spref)
                {
                    ploc = spref->GetCurrentLocation();
                    if (ploc)
                    {
                        ploc = ploc->FindLocationWithKeyword(apAlias->pForcedFromAliasFilter);
                        if (ploc)
                        {
                            if (IsDeleted(ploc))
                                ploc = 0;
                            else if (!CanLocBeAlias(ploc, apAlias->QAllowReserved(), apAlias->QAllowCleared()))
                                ploc = 0;
                        }
                    }
                }
            }
            break;

        case 1:
            ploc = apAlias->pForcedLoc;
            if (ploc)
            {
                if (IsDeleted(ploc))
                    ploc = 0;
                else if (!apAlias->QAllowReserved() && IsFormReserved(ploc->iFormID))
                    ploc = 0;
            }
            break;
        }
    }
    return ploc;
}

bool TESQuest::CheckIsLocAlreadyAliased(BGSLocation* apLoc) const
{
    bool bAliased = false;
    LocMapIterator it = LocMapBegin();
    LocMapIterator itEnd = LocMapEnd();
    while (it.pEntry != itEnd.pEntry && !bAliased)
    {
        BGSLocation* pLoc = it.pEntry ? it.pEntry->pValue : 0;
        ++it;
        if (pLoc && pLoc == apLoc)
            bAliased = true;
    }
    return bAliased;
}
}   // namespace ns_TESQuest_FindLocForAlias
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1405dca50  shared/tesforms/character/TESQuest.cpp:4194
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_OutputAliases {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405dca50 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases and layouts of the stand-in types)

class TESQuest;

namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class, PrintLine and its parameters)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);

    static ConsoleLog* GetSingleton();
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // ConsoleLog::pinstanceS

inline ConsoleLog* ConsoleLog::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned int aValue, unsigned int aSeed);
}



// src: PDB 1.10.155 (the class template, its member)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut);

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid handle


// src: PDB 1.10.155 (class over the kit's allocator and base: begin, end, operator[])
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : this->QBuffer() + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class, members, QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.uiUsingInternalBuffer ? ExtendedBuffer.Core.Buffer.InternalA : ExtendedBuffer.Core.Buffer.pExternal; }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
};



// src: PDB 1.10.155 (class, virtual slots, AliasName, QName, QType)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile) = 0;
    virtual void InitItem(TESForm* apForm) = 0;
    virtual const BSFixedString& QType() const = 0;

    const BSFixedString& QName() const { return AliasName; }

    BSFixedString AliasName;       // 08
    TESQuest* pOwningQuest;        // 10
    unsigned int uiAliasID;        // 18
    unsigned int uiFlags;          // 1c
    unsigned short eFillType;      // 20
    uint8_t unknown022[0x6];
};

class BGSRefAlias : public BGSBaseAlias
{
};

extern BSFixedString BGSRefAlias_Type;   // BGSRefAlias::Type
extern BSFixedString BGSRefAlias_CollType;   // BGSRefAlias::CollType
extern BSFixedString BGSLocAlias_Type;   // BGSLocAlias::Type

// the checked cast to a reference alias: the alias when its type is a reference or a reference collection
inline BGSRefAlias* AsRefAlias(BGSBaseAlias* apAlias)
{
    BGSRefAlias* pResult = 0;
    if (apAlias && (apAlias->QType().pData == BGSRefAlias_Type.pData || apAlias->QType().pData == BGSRefAlias_CollType.pData))
        pResult = static_cast<BGSRefAlias*>(apAlias);
    return pResult;
}


// src: PDB 1.10.155 (the scatter table: members, GetAt)
template <class Key, class Value>
class BSTDefaultScatterTableMap
{
public:
    struct Entry
    {
        Key key;          // 00
        Value value;      // 08
        Entry* pNext;     // 10
    };

    Entry* Find(Key aKey, unsigned int auiCRC)
    {
        if (!pTable)
            return 0;
        Entry* pEntry = &pTable[auiCRC & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        Entry* pResult = 0;
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    bool GetAt(Key aKey, Value& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        Entry* pResult = Find(aKey, uiCRC);
        if (pResult)
        {
            arValue = pResult->value;
            return true;
        }
        return false;
    }

    uint8_t unknown00[0xc];
    unsigned int uiSize;      // 0c
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    Entry* pSentinel;         // 18
    uint8_t unknown20[0x8];
    Entry* pTable;            // 28
};

// the lambda in OutputAliases: the alias and the running index, captured by reference
struct OutputAliasesCollFunctor
{
    BGSRefAlias*& prefalias;
    unsigned int& uiindex;
};

BSContainer::ForEachResult TESQuest_lambda_7f5663dd_operator_call(const OutputAliasesCollFunctor* apThis, ObjectRefHandle aHandle);

// prints one alias line with no form
inline void PrintAliasNone(const char* apFormat, const char* apAliasName)
{
    ConsoleLog::GetSingleton()->PrintLine(apFormat, apAliasName);
}

// prints one alias line with the form it is filled with
inline void PrintAliasForm(const char* apFormat, const char* apAliasName, const TESForm* apForm, unsigned int auiFormID)
{
    ConsoleLog::GetSingleton()->PrintLine(apFormat, apAliasName, apForm->GetFormEditorID(), auiFormID);
}

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x2f0)
class TESQuest : public TESForm
{
public:
    void OutputAliases();

    uint8_t unknown020[0x50];
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 70
    BSTDefaultScatterTableMap<unsigned int, BGSLocation*> pAliasedLocMap;      // 88
    BSTArray<BSTSmallArray<ObjectRefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // b8
    BSReadWriteLock AliasAccessLock;   // d0
};

// src: PC_PDB_2019 0x1405dca50
void TESQuest::OutputAliases()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> aliasLock(AliasAccessLock);

    unsigned int uiindex;
    const unsigned int uiCount = pAliasesA.QSize();
    ConsoleLog::GetSingleton()->PrintLine("- %u Aliases for quest '%s' (%08X)-", uiCount, GetFormEditorID(), GetFormID());

    for (unsigned int i = 0; i < uiCount; ++i)
    {
        BGSRefAlias* prefalias = AsRefAlias(pAliasesA[i]);

        if (prefalias)
        {
            if (prefalias->QType().pData == BGSRefAlias_CollType.pData)
            {
                if (hAliasedHandlesA[i].QSize())
                {
                    uiindex = 0;
                    OutputAliasesCollFunctor kFunctor = { prefalias, uiindex };
                    BSTSmallArray<ObjectRefHandle, 1>& rHandles = hAliasedHandlesA[i];
                    const unsigned int uiSize = rHandles.QSize();
                    BSTArrayIterator<ObjectRefHandle> it(uiSize == 0 ? 0 : static_cast<ObjectRefHandle*>(rHandles.QBuffer()));
                    BSTArrayIterator<ObjectRefHandle>* pit = &it;
                    for (BSTArrayIterator<ObjectRefHandle> end(uiSize == 0 ? 0 : static_cast<ObjectRefHandle*>(rHandles.QBuffer()) + uiSize); *pit != end; ++*pit)
                    {
                        if (TESQuest_lambda_7f5663dd_operator_call(&kFunctor, **pit) != BSContainer::Continue)
                            break;
                    }
                }
                else
                {
                    PrintAliasNone("REF COLL '%s' -> NONE", prefalias->QName().QString());
                }
            }
            else
            {
                ObjectRefHandle hRef(hAliasedHandlesA[i].QSize() > 0 ? hAliasedHandlesA[i][0] : BSUntypedPointerHandle_21_5_hNull);
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hRef, spref);
                if (spref)
                    PrintAliasForm("REF '%s'-> '%s' (%08X)", prefalias->QName().QString(), spref, spref->GetFormID());
                else
                    PrintAliasNone("REF '%s'-> NONE", prefalias->QName().QString());
            }
        }
        else
        {
            BGSBaseAlias* pLocAlias = pAliasesA[i];
            if (pLocAlias && pLocAlias->QType().pData == BGSLocAlias_Type.pData)
            {
                BGSLocation* pLocation = 0;
                if (pAliasedLocMap.GetAt(pLocAlias->uiAliasID, pLocation) && pLocation)
                    PrintAliasForm("LOC '%s'-> '%s' (%08X)", pLocAlias->QName().QString(), pLocation, (pLocation)->GetFormID());
                else
                    PrintAliasNone("LOC '%s'-> NONE", pLocAlias->QName().QString());
            }
        }
    }
}
}   // namespace ns_TESQuest_OutputAliases
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405dcf60  shared/tesforms/character/TESQuest.cpp:4255
namespace ns_TESQuest_GetAliasedRef {

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};


class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t aiAliasID) const;
private:
    BSPointerHandle<TESObjectREFR> DoGetAliasedRef(uint32_t aiAliasID) const;
public:
    char pad0[0xd0];
    mutable BSReadWriteLock kAliasLock;
};

// src: PC_PDB_2019 0x1405dcf60
BSPointerHandle<TESObjectREFR> TESQuest::GetAliasedRef(uint32_t aiAliasID) const
{
    BSAutoReadLock kLock(&kAliasLock);
    return DoGetAliasedRef(aiAliasID);
}
}   // namespace ns_TESQuest_GetAliasedRef

// @f4 0x1405dd290  shared/tesforms/character/TESQuest.cpp:2209
namespace ns_TESQuest_GetGoodLocationsTestCharacter {
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x1405dd290
class TESForm{public:virtual void slot0();virtual void GetFormComponentType();virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void slot5();virtual void slot6();virtual void InitializeData();virtual void ClearData();virtual void Load();virtual void LoadPartial();virtual void LoadEdit();virtual void CreateDuplicateForm();virtual void AddChange();virtual void RemoveChange();virtual void FindInFileFast();virtual void CheckSaveGame();virtual void SaveGame();virtual void LoadGame();virtual void InitLoadGame();virtual void FinishLoadGame();virtual void Revert();virtual void InitItemImpl();virtual void GetRevertFile();virtual void GetDescriptionOwnerFile();virtual void GetSavedFormType();virtual void GetFormDetailedString();virtual void GetKnown();virtual void GetRandomAnim();virtual void GetPlayable();virtual void IsHeadingMarker();virtual void IsHeadtrackMarker();virtual void GetDangerous();virtual void QHasCurrents();virtual void GetObstacle();virtual void QIsLODLandObject();virtual void GetOnLocalMap();virtual void GetMustUpdate();virtual void SetOnLocalMap();virtual void GetIgnoredBySandbox();virtual void SetDelete();virtual void SetAltered();virtual void SaveObjectBound();virtual void LoadObjectBound();virtual void SavePreviewTransform();virtual void LoadPreviewTransform();virtual void IsBoundObject();virtual void IsObject();virtual void IsMagicItem();virtual void IsWater();virtual void slot50();virtual void slot51();virtual void GetRefCount();virtual void GetTextForParsedSubTag();virtual void Copy();virtual void BelongsInGroup();virtual void CreateGroupData();virtual void GetFormEditorIDLength();virtual void GetFormEditorID();virtual void SetFormEditorID();virtual void IsParentForm();virtual void IsParentFormTree();virtual void IsFormTypeChild();virtual void LoopingActivate();virtual void Activate();virtual void SetFormID();virtual void GetObjectTypeName();virtual void QAvailableInGame();virtual void GetObjectTemplate();virtual void GetPreviewTransform();virtual void GetSoundTagComponent();virtual void GetFilledSlots();virtual void GetFilledSlotsImpl();virtual void GetDesirability();virtual void Predestroy();virtual void PreModelLoaderQueueing();virtual void slot76();virtual void slot77();virtual void IsTalking();virtual void ForceEditorLocation();virtual void Update3DPosition();virtual void UpdateSoundCallBack();virtual void SetDialoguewithPlayer();virtual void AddDynamicIdleCRC();virtual void GetPreviousDynamicIdleCRCS();virtual void GetFullLODRef();virtual void SetFullLODRef();virtual void GetSequencer();virtual void QCanUpdateSync();virtual void GetAllowPromoteToPersistent();virtual void DoesFloat();virtual void CheckForCurrentAliasPackage();virtual void GetCurrentScene();virtual void SetCurrentScene();virtual void UpdateInDialogue();virtual void GetExclusiveBranch();virtual void SetExclusiveBranch();virtual void StopCurrentDialogue();virtual void FadeCurrentDialogue();virtual void PauseCurrentDialogue();virtual void ResumeCurrentDialogue();virtual void SetActorCause();virtual void GetActorCause();virtual void GetActorWidthOrRefDiameter();virtual void GetActorHeightOrRefBound();virtual void GetStartingAngle();virtual void GetStartingLocation();virtual void SetStartingPosition();virtual void UpdateRefLight();virtual void RemoveItem();virtual void AddWornOutfitImpl();virtual void AddWornItem();virtual void slot112();virtual void slot113();virtual void SetEquipStateLocked();virtual void SendContainerChangedEvent();virtual void UnequipArmorFromSlot();virtual void RemoveAllObjectsWorn();virtual void PostRemoveWornObject();virtual void Set3DUpdateFlag();virtual void ClearAll3DUpdateFlags();virtual void AdjustItemWeight();virtual void AddObjecttoContainer();virtual void GetLookingAtLocation();virtual void GetMagicCaster();virtual void GetMagicTarget();virtual void IsChild();virtual void GetTemplateActorBase();virtual void SetTemplateActorBase();virtual void GetFaceNodeSkinned();virtual void GetFaceNode();virtual void ClampToGround();virtual void DetachHavok();virtual void InitHavok();virtual void Load3D();virtual void Release3DRelatedData();virtual void Set3D();virtual void ShouldBackgroundClone();virtual void IsReadyForAttach();virtual void slot139();virtual void slot140();virtual void GetFullyLoaded3D();virtual void Is3rdPersonVisible();virtual void PopulateGraphProjectsToLoad();virtual void GetTESModel();virtual void GetVisualsRace();virtual void GetPhysicsTransform();virtual void GetBoundMin();virtual void GetBoundMax();virtual void GetBehaviorRootNameOverrides();virtual void GetBehaviorRootNameReplacement();virtual void GetBehaviorRootData();virtual void OnHeadInitialized();virtual void InitNonNPCAnimation();virtual void CheckAndFixSkinAndBoneOrder();virtual void ModifyAnimationUpdateData();virtual void ShouldSaveAnimationOnUnloading();virtual void ShouldSaveAnimationOnSaving();virtual void ShouldPerformRevert();virtual void UpdateAnimation();virtual void CollectPickNodes();virtual void slot161();virtual void slot162();virtual void GetCurrentBiped();virtual void SetBiped();virtual void AttachWeapon();virtual void RemoveWeapon();virtual void CreateInventoryList();virtual void DestroyInventoryList();virtual void SetRunsInLow();virtual void SetBase(void*);void*f8;void*f10;void*f18;void SetTemporary();};class NiRefObject{public:virtual void slot0();virtual void DeleteThis();long refs;void Inc(){_InterlockedIncrement(&refs);}void Dec(){long next=_InterlockedExchangeAdd(&refs,-1)-1;if((next&0x3ff)==0)DeleteThis();}};class TESObjectREFR:public TESForm,public NiRefObject{public:void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;TESObjectREFR();};template<class T>class NiPointer{public:T*m_pObject;NiPointer(T*p):m_pObject(p){if(p)p->Inc();m_pObject=p;}NiPointer(const NiPointer&o):m_pObject(o.m_pObject){if(m_pObject)m_pObject->Inc();}~NiPointer(){if(m_pObject)m_pObject->Dec();}};extern TESObjectREFR*TESQuest_pLocationsTestCharacter;extern void*pXMarker;
class TESQuest{public:static NiPointer<TESObjectREFR>GetGoodLocationsTestCharacter();};
NiPointer<TESObjectREFR> TESQuest::GetGoodLocationsTestCharacter(){Tag tag(0x57);if(!TESQuest_pLocationsTestCharacter){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(TESObjectREFR),0x10,true);TESObjectREFR*next=memory?new(memory)TESObjectREFR:0;TESObjectREFR*current=TESQuest_pLocationsTestCharacter;if(current!=next){TESObjectREFR*old=current;if(next)next->Inc();current=next;TESQuest_pLocationsTestCharacter=next;if(old){old->Dec();current=TESQuest_pLocationsTestCharacter;}}current->SetTemporary();TESQuest_pLocationsTestCharacter->SetBase(pXMarker);}return NiPointer<TESObjectREFR>(TESQuest_pLocationsTestCharacter);}
}   // namespace ns_TESQuest_GetGoodLocationsTestCharacter

// @f4 0x1405ddde0  shared/tesforms/character/TESQuest.cpp:6455
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESQuest_LoadAllChildDataForAllQuests {
// src: PC_PDB_2019 0x1405ddde0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
	Stop = 0,
	Continue = 1,
	SkipChildren = 2
};
}

class TESQuest;
class BGSScene;



template <class T, class BlockAllocator>
class BSTArray;

template <class T, class Sorter, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Sorter& arkSorter, unsigned int aiLow, unsigned int aiHigh);

// src: PDB 1.10.155 (function name); a private stand-in until include/ has the array's header form with its sort
// helpers. The partition swaps the misplaced elements either side of the first element's key and swaps that
// element into its final seat.
template <class T> void Swap(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <class T, class Sorter, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Sorter& arkSorter, unsigned int aiLow, unsigned int aiHigh)
{
    unsigned int low = aiLow;
    unsigned int high = aiHigh;
    if (low < high)
    {
        T& pivot = arArray[aiLow];
        while (low < high)
        {
            T rightPivot = pivot;
            while (low < high && arkSorter(arArray[high], rightPivot))
                --high;
            while (low < high && !arkSorter(arArray[low], pivot))
                ++low;
            if (low < high)
                Swap(arArray[low], arArray[high]);
        }
        Swap(arArray[aiLow], arArray[high]);
    }
    return high;
}

// src: PDB 1.10.155 (base types, QSize and QEmpty); the array over the shared BSTArray.h base types, with begin,
// end, element access, append and destruction as its inline members define them. A private stand-in until
// include/ has BSTArray itself.
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (this->QBuffer())
		{
			this->Deallocate();
			size = 0;
		}
	}

	unsigned int QSize() const { return size; }
	bool QEmpty() const { return size == 0; }

	BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
	BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

	T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
    unsigned int Find(const T& item) const
    {
        unsigned int result = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < size && result == static_cast<unsigned int>(-1); ++i)
            if ((*this)[i] == item)
                result = i;
        return result;
    }

	void push_back(const T& arkItem)
	{
		unsigned int uiIndex;
		{
			BSTArrayAllocatorFunctor<BlockAllocator> kAllocator(this);
			uiIndex = AddUninitialized(kAllocator, this->QAllocSize(), sizeof(T));
		}
		if (uiIndex != static_cast<unsigned int>(-1))
		{
			T* pItem = &(*this)[uiIndex];
			if (pItem)
				*pItem = arkItem;
		}
	}
};

// BSScrapArray<T> is BSTArray<T, BSScrapArrayAllocator> (BSScrapArray.h); written as the derived
// class because this compiler takes no alias template here.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + this->size); }
};

// The first partition is made here; the two sides are sorted by the recursive helper the game keeps out of line.
template <class T, class Sorter, class Allocator>
void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Sorter& arkSorter)
{
    if (arArray.QSize() > 1)
    {
        unsigned int first = 0;
        unsigned int last = arArray.QSize() - 1;
        if (first < last)
        {
            unsigned int low = first;
            unsigned int high = last;
            T& pivot = arArray[first];
            while (low < high)
            {
                T rightPivot = pivot;
                while (low < high && arkSorter(arArray[high], rightPivot))
                    --high;
                while (low < high && !arkSorter(arArray[low], pivot))
                    ++low;
                if (low < high)
                {
                    T& lowItem = arArray[low];
                    T& highItem = arArray[high];
                    Swap(lowItem, highItem);
                }
            }
            Swap(arArray[first], arArray[high]);
            if (high > first)
                ArrayQuickSortRecursive(arArray, arkSorter, first, high - 1);
            if (high < arArray.QSize() - 1)
                ArrayQuickSortRecursive(arArray, arkSorter, high + 1, last);
        }
    }
}

// src: PDB 1.10.155 (class, base, members and methods); a private stand-in until include/ has TESForm with
// InitItem, which the shared header lacks. Only the members this function touches are named.
class TESForm
{
public:
	virtual ~TESForm();

	bool GetInitialized() const { return (iFormFlags >> 3) & 1; }
	void InitItem();

	uint8_t unknown008[0x8];
	unsigned int iFormFlags;    // 0x10
	unsigned int iFormID;       // 0x14
	unsigned short sInGameFormFlags;  // 0x18
	unsigned char cFormType;    // 0x1a
	uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (class, base and method); a private stand-in until include/ has it
class BGSScene : public TESForm
{
public:
	void CopyInheritedPhasesAndActions();
};

// src: PDB 1.10.155 (closure, its call operator); a private stand-in. The flag is cleared on construction.
class LoadTopicInfo
{
public:

	bool unknown000;  // 0x0
};

// src: PDB 1.10.155 (class, members, the member template ForEachTopicInfo with its parameter, the static
// LoadAllChildDataForAllQuests); a private stand-in until include/ has TESQuest. Members the function does
// not touch are named by their offsets.
class TESQuest : public TESForm
{
public:
	bool QUnknown0F4Bit15() const { return (data_usFlags >> 15) & 1; }

	template <class TopicFunctor>
	BSContainer::ForEachResult ForEachTopicInfo(const TopicFunctor& arkFunctor) const;

	static void LoadAllChildDataForAllQuests();

	uint8_t unknown020[0xD4];
	unsigned short data_usFlags;  // 0xF4, in the quest data words
	uint8_t unknown0F6[0x19A];
	BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 0x290
	uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (class and method); a private stand-in until include/ has it
class BGSStoryTeller
{
public:
	// src: PC_PDB_2019 BGSStoryTeller fields; kept getter 0x1400d9f10.
    bool GetIsQuestStarted(TESQuest* apQuest) const
    {
        return RunningQuestsA.Find(apQuest) != static_cast<unsigned int>(-1)
            || QueuedStartQuestsA.Find(apQuest) != static_cast<unsigned int>(-1)
            || QueuedStopQuestsA.Find(apQuest) != static_cast<unsigned int>(-1);
    }
    uint8_t unknown000[0x40];
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStartQuestsA;
    BSTArray<TESQuest*, BSTArrayHeapAllocator> RunningQuestsA;
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStopQuestsA;
};

// src: PDB 1.10.155 (class and the form array member); a private stand-in until include/ has it
class TESDataHandler
{
public:
	uint8_t unknown000[0x68];
	BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA[159];  // 0x68
	uint8_t unknownF50[0xD0];
};

// src: PDB 1.10.155 (class, members and methods); a private stand-in until include/ has it
class BGSSaveLoadGame
{
public:
	bool LoadForm(TESForm* apForm);
	void InitForms(bool abForce);
	bool GetDeferInitForms() const { return (iGlobalFlags >> 1) & 1; }

	uint8_t unknown000[0x360];
	unsigned int iGlobalFlags;  // 0x360
};

// The handler singleton, read through its placeholder.
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
// The story teller singleton, read through its placeholder.
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
// The save-load manager, read through its placeholder.
extern BGSSaveLoadGame* pSaveLoadGame;
// The thread-local flag this function sets while it loads and restores afterwards, through its placeholder.
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

// A guard that sets the thread-local flag for the loading below and restores the saved value when it goes
// out of scope at the end of the function. A private stand-in until include/ has the game's own guard.
class ChildDataLoadGuard
{
public:
	ChildDataLoadGuard() : bSavedThreadFlag(TESDataHandler_bSaveLoad) { TESDataHandler_bSaveLoad = true; }
	~ChildDataLoadGuard() { TESDataHandler_bSaveLoad = bSavedThreadFlag; }

private:
	bool bSavedThreadFlag;
};

// src: PDB 1.10.155 (struct name and the two arrays its call reads); the functor the compiled-file walk is
// handed, carrying the two arrays by their addresses
struct QuestChildLoadFunctor
{
	BSScrapArray<TESQuest*>& queststoloadA;
	BSScrapArray<TESForm*>& loadedformsA;
};

// src: PDB 1.10.155 (the compiled-file walk over the handler with this functor); declared by the name the
// shared map gives it
int LoadQuestChildDataFromCompiledFiles(TESDataHandler* apHandler, QuestChildLoadFunctor* apFunctor);

namespace
{

// src: PDB 1.10.155 (struct, its call operator); orders quests by form identifier
struct QuestSorter
{
	bool operator()(TESQuest* const& arkQuestA, TESQuest* const& arkQuestB) const
	{
		return arkQuestA->iFormID > arkQuestB->iFormID;
	}
};

}

void TESQuest::LoadAllChildDataForAllQuests()
{
	QuestSorter sorter;
	BSScrapArray<TESQuest*> queststoloadA;

	for (TESForm* pForm : BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[80])
	{
		if (!pForm)
			continue;
		if (pForm->cFormType != 0x50)  // the quest form type
			continue;
		TESQuest* pQuest = static_cast<TESQuest*>(pForm);
		if (!BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetIsQuestStarted(pQuest))
			continue;
		if (pQuest->QUnknown0F4Bit15())
			continue;
		queststoloadA.push_back(pQuest);
	}

	ArrayQuickSort<TESQuest*, QuestSorter, BSScrapArrayAllocator>(queststoloadA, sorter);

	const bool savedLoading = TESDataHandler_bSaveLoad;
	TESDataHandler_bSaveLoad = true;
	BSScrapArray<TESForm*> loadedformsA;
    {
        QuestChildLoadFunctor kFunctor = { queststoloadA, loadedformsA };
        LoadQuestChildDataFromCompiledFiles(BSTSingletonSDMBase_pinstanceS_TESDataHandler, &kFunctor);
    }

	for (TESForm* pForm : loadedformsA)
	{
		if (pForm && !pForm->GetInitialized())
			pForm->InitItem();
	}

	for (TESForm* pForm : loadedformsA)
	{
		if (pForm->cFormType == 0x7e)  // the scene form type
			static_cast<BGSScene*>(pForm)->CopyInheritedPhasesAndActions();
	}

	for (TESQuest* pQuest : queststoloadA)
	{
		pQuest->ForEachTopicInfo(LoadTopicInfo());
		for (BGSScene* pScene : pQuest->ScenesA)
		{
			pSaveLoadGame->LoadForm(pScene);
			pScene->iFormFlags &= ~0x200000u;
		}
	}

	if (!pSaveLoadGame->GetDeferInitForms())
		pSaveLoadGame->InitForms(false);
	TESDataHandler_bSaveLoad = savedLoading;
}

}   // namespace ns_TESQuest_LoadAllChildDataForAllQuests
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405de630  shared/tesforms/character/TESQuest.cpp:6692
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_FreeAllChildData {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405de630 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

class BGSScene;
class TESFile;
class TESGlobal;
class TESQuest;
class TESQuestStage;
class TESTopic;
class TESTopicInfo;
class QueuedPromoteQuestTask;
struct BSStringPoolEntry;

namespace BSContainer
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    ~BSTArrayConstIterator() {}

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, QEmpty,
// QSize, begin, end, GetIndex, RemoveFast, Clear and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    unsigned int QSize() const { return size; }

    __forceinline BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()));
    }
    __forceinline BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    __forceinline unsigned int GetIndex(BSTArrayIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    unsigned int GetIndex(BSTArrayConstIterator<T> aWhere) const
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<const T*>(this->QBuffer()));
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
    {
        const unsigned int uiRemaining = size - aiIndex - aiHowMany;
        const unsigned int uiMoveCount = uiRemaining < aiHowMany ? uiRemaining : aiHowMany;
        this->MoveItems(this->QBuffer(), aiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= aiHowMany;
    }

    __forceinline BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        RemoveFast(uiIndex, 1);
        aWhere = BSTArrayIterator<T>(!size ? static_cast<T*>(0) : static_cast<T*>(this->QBuffer()) + uiIndex);
        return aWhere;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    __forceinline BSContainer::ForEachResult ForEach(const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and
// QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name
    static void NoOpFunctor(const typename TTraits::KeyType&, const typename TTraits::ValueType&);

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
                            TLookup, TStored, TStorage, THashPolicy<TLookup>,
                            TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and Clear)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (the virtual destructor and the size, 0x20); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};



// src: PDB 1.10.155 (base and the member; the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (struct QUEST_DATA: the members)
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// src: PDB 1.10.155 (class TESCondition: the member)
class TESCondition
{
public:
    class TESConditionItem* pHead;
};


// src: PDB 1.10.155 (base)
class TESTopicInfo : public TESForm
{
};

// src: PC_PDB_2019 0x14058da70 (SetSceneActive); src: PDB 1.10.155 (bases, the members with their offsets; the
// size, 0xe8)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual ~BGSScene();

    void SetSceneActive(bool abActive);

    uint8_t unknown028[0x80];
    TESQuest* pParentQuest;       // a8
    BGSScene* pTemplateScene;     // b0
    uint8_t unknown0B8[0x30];
};

// src: PC_PDB_2019 0x140cdc9d0 (UnloadForm with its parameters); src: PDB 1.10.155 (class)
class BGSSaveLoadGame
{
public:
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);
};

// pSaveLoadGame (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PC_PDB_2019 0x14010ec30 (ReleaseForm with its parameter); src: PDB 1.10.155 (class)
class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

// the data handler (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PDB 1.10.155 (member, the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the member at its offset)
class PlayerCharacter
{
public:
    uint8_t unknown000[0xd70];
    BGSScene* pAllowDialogueCameraScene;   // d70
    uint8_t unknown0D78[0x98];
};

// pPlayer (src: PDB 1.10.155): a global the shared map does not name, read through its placeholder
extern NiPointer<PlayerCharacter> pPlayer_2;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. The shared map names its type for the ForEachTopicInfo
// instance below; its call operator is declared only: it runs only inside that instance.
// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter)
class QuestTopicInfoUnloader
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const;
};

// src: PDB 1.10.155 (the class, its bases and members at their offsets; the size, 0x2f0)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    // src: PDB 1.10.155 (the nested functor class and its call operator)
    class ClearArraysFunctor
    {
    public:
        ClearArraysFunctor() {}

        BSContainer::ForEachResult operator()(BGSDialogueBranch* apBranch,
                                              BSTArray<TESTopic*, BSTArrayHeapAllocator>* apTopics) const;
    };

    template <class TFunctor>
    BSContainer::ForEachResult ForEachTopicInfo(const TFunctor& arFunctor) const;

    template <class TFunctor>
    void ForEachTopicArray(const TFunctor& arFunctor);

    bool QHasDialogueData() const { return ((data.usFlags >> 15) & 1) != 0; }
    bool GetStartsEnabled() const { return ((data.usFlags >> 4) & 1) != 0; }
    bool QWantDormant() const { return ((data.usFlags >> 14) & 1) != 0; }

    void FreeAllChildData(bool abForce);

    uint8_t unknown038[0xa0];
    BGSLocation* pNonDormantLocation;   // d8
    TESGlobal* pQuestCompleteXPGlobal;  // e0
    BSFixedString cSWFFile;             // e8
    QUEST_DATA data;                    // f0
    unsigned int uiEventID;             // f8
    uint8_t unknown0FC[0x4];
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;        // 100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 118
    uint8_t unknown130[0x60];
    TESCondition objConditions;             // 190
    TESCondition StoryManagerConditions;    // 198
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTDefaultScatterTable>
        BranchedDialogueA[2];   // 1a0
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];   // 200
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;       // 290
    uint8_t unknown2A8[0x48];
};

// src: PC_PDB_2019 0x1405de630
void TESQuest::FreeAllChildData(bool abForce)
{
    if (!abForce && (!QHasDialogueData() || (GetStartsEnabled() && !QWantDormant())))
        return;

    ForEachTopicInfo(QuestTopicInfoUnloader());

    ScenesA.ForEach(
        [](BGSScene* apScene) -> BSContainer::ForEachResult
        {
            pSaveLoadGame->UnloadForm(apScene, false);
            return BSContainer::Continue;
        });

    data.usFlags &= 0x7fff;
    if (!abForce)
    {
        ScenesA.ForEach(
            [](BGSScene* apScene) -> BSContainer::ForEachResult
            {
                if (apScene)
                    apScene->SetSceneActive(false);
                return BSContainer::Continue;
            });
    }

    ForEachTopicArray(ClearArraysFunctor());
    for (unsigned int uiIndex = 0; uiIndex < 2; ++uiIndex)
        BranchedDialogueA[uiIndex].Clear(false);

    BSTArray<BGSScene*, BSTArrayHeapAllocator>& rScenes = ScenesA;
    BSTArrayIterator<BGSScene*> iter = rScenes.begin();
    while (iter != rScenes.end() && true)
    {
        BGSScene* pScene = *iter;
        if (pScene && pScene->pTemplateScene)
        {
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->ReleaseForm(pScene);
            pScene->pParentQuest = 0;
            if (pPlayer_2 && pPlayer_2->pAllowDialogueCameraScene == pScene)
                pPlayer_2->pAllowDialogueCameraScene = 0;
            delete pScene;
            iter = rScenes.RemoveFast(iter);
        }
        else
        {
            ++iter;
        }
    }

    ScenesA.ForEach(
        [](BGSScene* apScene) -> BSContainer::ForEachResult
        {
            if (apScene)
            {
                if (pPlayer_2 && pPlayer_2->pAllowDialogueCameraScene == apScene)
                    pPlayer_2->pAllowDialogueCameraScene = 0;
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->ReleaseForm(apScene);
                apScene->pParentQuest = 0;
                delete apScene;
            }
            return BSContainer::Continue;
        });

    ScenesA.Clear(true);
}
}   // namespace ns_TESQuest_FreeAllChildData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405df6f0  shared/tesforms/character/TESQuest.cpp:6798
namespace ns_TESQuest_IsSafeToFreeInfos {
// src: PC_PDB_2019 0x1405df6f0

class AIProcess;
class BGSScene;
class DialogueItem;
class TESQuest;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <int V0, int V1>
class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: iterator wrapper for begin() paired with const T* end() matches the game's register assignment for both loops
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const T* apOther) const { return p != apOther; }
    };

    const_iterator cbegin() const
    {
        if (!size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(data));
    }

    const T* end() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data) + size;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const_iterator it = cbegin();
        const T* endIt = end();
        for (; it != endIt; ++it)
        {
            eResult = arFunc.Check(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068;
    uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t pAliasedLocMap_pTerminator; uint64_t unk0a8;
    uint64_t unk0b0; uint64_t unk0b8; uint64_t unk0c0; uint64_t unk0c8;
    uint64_t unk0d0; uint64_t unk0d8; uint64_t pQuestCompleteXPGlobal; uint64_t unk0e8;
    uint64_t pLoadedData; uint64_t unk0f8; uint64_t m_listStages_pBuffer; uint64_t unk108;
    uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168;
    uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8;
    uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8;
    uint64_t pSinksA_pBuffer; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8;
    uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228;
    uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288;
    uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8;
    uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8;
    uint64_t pEditorLocForm; uint64_t unk2f8;
    AIProcess* pCurrentProcess; // 0x300
};

class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();
};

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema_hSemaphore;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray; // 0x40
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;

class BGSScene : public TESForm
{
public:
    uint64_t unk20;
    uint32_t m_uFlags; // 0x28
};

class DialogueItem
{
public:
    uint64_t lResponses_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    TESTopicInfo* pInfo; // 0x18
    uint64_t pTopic;
    TESQuest* pQuest; // 0x28
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias reflects that GetSmartPointer does not retain spActor's address across later calls
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

class TESQuest : public TESForm
{
public:
    bool IsSafeToFreeInfos();

    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t pAliasedLocMap_pTerminator; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t pQuestCompleteXPGlobal; uint64_t unk0e8; uint64_t pLoadedData; uint64_t unk0f8;
    uint64_t m_listStages_pBuffer; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t pPendingRegistersA_pBuffer; uint64_t unk198;
    uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    uint64_t unk1c0; uint64_t unk1c8; uint64_t pSinksA_pBuffer; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288;
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA; // 0x290
};

namespace
{
    struct ActorDialogueChecker
    {
        TESQuest* pQuest;
        bool bSafe;

        ActorDialogueChecker(TESQuest* apQuest) : pQuest(apQuest), bSafe(true) {}

        // Q14: the game inlines operator() inside HighActorHandleArray.ForEach while calling 0x1405f01c0 out of line for the player handle; noalias reflects that pQuest is not modified across loop calls
        __declspec(noalias) BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor);

        BSContainer::ForEachResult Check(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor)
        {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
            if (spActor)
            {
                AIProcess* pProcess = spActor->pCurrentProcess;
                DialogueItem* pGreeting = pProcess ? pProcess->GetGreetingInfo() : nullptr;
                bSafe = !pGreeting || !pGreeting->pInfo || pGreeting->pQuest != pQuest;
            }
            return bSafe ? BSContainer::Continue : BSContainer::Stop;
        }
    };
}

bool TESQuest::IsSafeToFreeInfos()
{
    // Q14: folded entry branch keeps this's home slot unused so hActor, hPlayer, and spActor occupy [rsp+0x78..0x88]
    bool bSkip = false;
    if (bSkip)
        return false;

    ActorDialogueChecker actorchecker(this);
    BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray.ForEach(actorchecker);
    if (actorchecker.bSafe)
        actorchecker(hPlayer_2);
    bool bSafe = actorchecker.bSafe;
    if (bSafe)
    {
        BSTArray<BGSScene*, BSTArrayHeapAllocator>::const_iterator it = ScenesA.cbegin();
        BGSScene* const* endIt = ScenesA.end();
        for (; it != endIt; ++it)
        {
            bSafe = ((*it)->m_uFlags & 1) == 0;
            if (!bSafe)
                break;
        }
    }
    return bSafe;
}
}   // namespace ns_TESQuest_IsSafeToFreeInfos

// @f4 0x1405e3650  shared/tesforms/character/TESQuest.cpp:2156
namespace ns_TESQuest_lambda_2c176e51_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The captures of the lambda: the found flag by reference and the form ID to look for.
struct Unknown_Lambda {
    // Sets the flag when the handle's reference has the form ID; stops once it is set.
    BSContainer::ForEachResult TESQuest_lambda_2c176e51_operator_call(uint32_t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;

    bool& rbFound;
    uint32_t uiFormID;
};

// src: PC_PDB_2019 0x1405e3650 (a lambda's operator())
BSContainer::ForEachResult Unknown_Lambda::TESQuest_lambda_2c176e51_operator_call(uint32_t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref && spref->iFormID == uiFormID) {
        rbFound = true;
    }
    return rbFound ? BSContainer::FOR_EACH_STOP : BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_TESQuest_lambda_2c176e51_operator_call

// @f4 0x1405e3cd0  shared/tesforms/character/TESQuest.cpp:4210
namespace ns_TESQuest_lambda_7f5663dd_operator_call {
// A form; its id is at +0x14 and its 59th virtual function returns its name.
class TESForm {
public:
    virtual void Slot00() throw();
    virtual void GetFormComponentType() throw();
    virtual void InitializeDataComponent() throw();
    virtual void ClearDataComponent() throw();
    virtual void InitComponent() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void InitializeData() throw();
    virtual void ClearData() throw();
    virtual void Load() throw();
    virtual void LoadPartial() throw();
    virtual void LoadEdit() throw();
    virtual void CreateDuplicateForm() throw();
    virtual void AddChange() throw();
    virtual void RemoveChange() throw();
    virtual void FindInFileFast() throw();
    virtual void CheckSaveGame() throw();
    virtual void SaveGame() throw();
    virtual void LoadGame() throw();
    virtual void InitLoadGame() throw();
    virtual void FinishLoadGame() throw();
    virtual void Revert() throw();
    virtual void InitItemImpl() throw();
    virtual void GetRevertFile() throw();
    virtual void GetDescriptionOwnerFile() throw();
    virtual void GetSavedFormType() throw();
    virtual void GetFormDetailedString() throw();
    virtual void GetKnown() throw();
    virtual void GetRandomAnim() throw();
    virtual void GetPlayable() throw();
    virtual void IsHeadingMarker() throw();
    virtual void IsHeadtrackMarker() throw();
    virtual void GetDangerous() throw();
    virtual void QHasCurrents() throw();
    virtual void GetObstacle() throw();
    virtual void QIsLODLandObject() throw();
    virtual void GetOnLocalMap() throw();
    virtual void GetMustUpdate() throw();
    virtual void SetOnLocalMap() throw();
    virtual void GetIgnoredBySandbox() throw();
    virtual void SetDelete() throw();
    virtual void SetAltered() throw();
    virtual void SaveObjectBound() throw();
    virtual void LoadObjectBound() throw();
    virtual void SavePreviewTransform() throw();
    virtual void LoadPreviewTransform() throw();
    virtual void IsBoundObject() throw();
    virtual void IsObject() throw();
    virtual void IsMagicItem() throw();
    virtual void IsWater() throw();
    virtual void Slot50() throw();
    virtual void Slot51() throw();
    virtual void GetRefCount() throw();
    virtual void GetTextForParsedSubTag() throw();
    virtual void Copy() throw();
    virtual void BelongsInGroup() throw();
    virtual void CreateGroupData() throw();
    virtual void GetFormEditorIDLength() throw();
    virtual const char* GetName() throw();

    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    uint32_t value;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &reference);
    return reference;
}

// Keeps the count taken on a resolved reference and gives it back at the end.
struct ResolvedReference {
    ResolvedReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ResolvedReference() throw()
    {
        if (reference) {
            reference->DecRef();
        }
    }

    TESObjectREFR* reference;
};

struct BSFixedString;
const char* BSFixedString_QString(const BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    const char* c_str() const throw() { return BSFixedString_QString(this); }

    void* data;
};

// A named collection of references.
struct ReferenceCollection {
    uint64_t unk00;
    BSFixedString name;
};

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Prints the members of a collection, one per call, counting them.
struct PrintCollectionFunctor {
    uint32_t TESQuest_lambda_7f5663dd_operator_call(const ObjectRefHandle& handle);

    ReferenceCollection** collection;
    uint32_t* index;
};

// Prints one member: its name and form id, or NONE when the handle no longer refers to anything.
uint32_t PrintCollectionFunctor::TESQuest_lambda_7f5663dd_operator_call(const ObjectRefHandle& ahRef)
{
    ResolvedReference resolved(Resolve(ahRef));
    TESObjectREFR* reference = resolved.reference;
    if (reference) {
        uint32_t formID = reference->formID;
        const char* collectionName = (*collection)->name.c_str();
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(log, "REF COLL '%s' %u -> '%s' (%08X)", collectionName, *index, reference->GetName(), formID);
    } else {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "REF COLL '%s' %u -> NONE", (*collection)->name.c_str(), *index);
    }
    ++*index;
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_7f5663dd_operator_call

// @f4 0x1405e3f70  shared/tesforms/character/TESQuest.cpp:5895
namespace ns_TESQuest_lambda_aef0cb91_operator_call {
class ExtraDataList;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (ExtraDataList; only the functions used here)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;          // src: PC_PDB_2019 0x140090360
    BGSLocation* GetEditorLocation() const;    // src: PC_PDB_2019 0x140090470
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSLocationRefType* GetFirstLocationRefType() const;   // src: PC_PDB_2019 0x140480c70

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    TESObjectCELL* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer; only the members used here)
// src: reasoned layout (the buffer at 08, its size at 10, the write position at 14)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();   // 00

    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    // src: PC_PDB_2019 0x140d09eb0
    void SaveDataEndian(const void* apData, unsigned int auiCount, unsigned int auiSize, unsigned int auiFlags);

    // src: PC_PDB_2019 (BGSSaveGameBuffer::SaveData, one overload per value type; 0x140043f00 is the byte one)
    // Saves auiCount values: a single value is copied straight to the write position, growing the buffer first
    // when it is full; several values go through SaveDataEndian.
    template <class T>
    void SaveData(const T* apData, unsigned int auiCount, unsigned int auiFlags)
    {
        if (auiCount == 1)
        {
            T value = *apData;
            uint32_t uiNewPosition = iBufferPosition + sizeof(T);
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiCount, sizeof(T), auiFlags);
        }
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(unsigned int auiSize);

public:
    uint8_t* pBuffer;               // 08
    uint32_t iBufferSize;           // 10
    uint32_t iBufferPosition;       // 14
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (<lambda_aef0cb9124e0518d5e0daec59236e7f7>, a TESQuest.cpp lambda)
// src: reasoned layout (the save buffer and the count of saved entries, both captured by reference)
struct lambda_aef0cb9124e0518d5e0daec59236e7f7
{
    BSContainer::ForEachResult operator()(uint32_t auiID, BSPointerHandle<TESObjectREFR>& ahRef) const;

    BGSSaveGameBuffer& rSaveGameBuffer;   // 00
    uint32_t& ruiCount;                   // 08
};

// src: PC_PDB_2019 0x1405e3f70
// Saves one entry: its ID, whether the location data of its reference follows, the reference and, if so,
// the reference's base object, its locations and its first location reference type.
BSContainer::ForEachResult lambda_aef0cb9124e0518d5e0daec59236e7f7::operator()(uint32_t auiID,
    BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; an owning
    // holder handed straight to GetSmartPointer re-reads the pointer from the stack after every call.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
    // The location data is saved for a reference with form flag 0x4000.
    bool btemp = spref ? ((spref->iFormFlags >> 14) & 1) != 0 : false;
    rSaveGameBuffer.SaveData(&auiID, 1, 0);
    rSaveGameBuffer.SaveData(&btemp, 1, 0);
    rSaveGameBuffer.SaveFormID(spref, 0);
    if (spref && btemp)
    {
        rSaveGameBuffer.SaveFormID(spref->data_objectReference, 0);
        rSaveGameBuffer.SaveFormID(spref->spExtraList->GetLocation(), 0);
        rSaveGameBuffer.SaveFormID(spref->spExtraList->GetEditorLocation(), 0);
        rSaveGameBuffer.SaveFormID(spref->GetFirstLocationRefType(), 0);
    }
    ++ruiCount;
    return BSContainer::kContinue;
}
}   // namespace ns_TESQuest_lambda_aef0cb91_operator_call

// @f4 0x1405e7150  game/ai/ProcessLists.h:546
namespace ns_ProcessLists_ForAllActors_CheckRefAgainstConditionsFunc {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace
{
    struct CheckRefAgainstConditionsFunc;
}

// src: PC_PDB_2019 0x1405f02a0 (`anonymous namespace'::CheckRefAgainstConditionsFunc::operator())
BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESQuest(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckRefAgainstConditionsFunc, a functor of
    // Shared/TESForms/Character/TESQuest.cpp that tests references against conditions)
    struct CheckRefAgainstConditionsFunc
    {
        // Looks the actor of a handle up as a reference and tests it; a handle that no longer resolves is
        // passed over and the walk goes on.
        BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahActor));
            if (spref)
                eResult = CheckRefAgainstConditionsFunc_operator_call_TESQuest(this, spref);
            return eResult;
        }
    };
}



// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    // Hands every element to the functor in order and stops early when the functor asks to.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        // Q14: the answer is declared before the two iterators; declared after them, it is set to kContinue
        // again in front of every array instead of keeping the value the outer loop has just tested.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        iterator it = ElementsBegin();
        iterator itEnd = ElementsEnd();
        for (; it != itEnd; ++it)
        {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const iterator& itCurrent = it;
            eResult = functor(*itCurrent);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForAllActors(const Visitor& aVisitor) const;

    void* pEventSinkVtbl;                                                       // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                                    // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                                     // 10
    float fCrimeUpdateTimer;                                                    // 18
    float fRemoveExcessDeadTimer;                                               // 1c
    int iNumberHighActors;                                                      // 20
    int iNumberFullyEnabledHighActors;                                          // 24
    int iCrimeNumber;                                                           // 28
    BSPointerHandle<Actor> hStatdetect;                                         // 2c
    bool bRunDetection;                                                         // 30
    bool bShowDetectionStats;                                                   // 31
    bool bProcessHigh;                                                          // 32
    bool bProcessLow;                                                           // 33
    bool bProcessMHigh;                                                         // 34
    bool bProcessMLow;                                                          // 35
    bool bProcessSche;                                                          // 36
    bool bShowSubtitle;                                                         // 37
    bool bUpdatingLowList;                                                      // 38
    float fSecondsPassedNoProcess;                                              // 3c
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> HighActorHandleArray;        // 40
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> LowActorHandleArray;         // 58
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MiddleHighActorHandleArray;  // 70
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MiddleLowActorHandleArray;   // 88
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>* AllProcessArrays[4];        // a0  the four arrays above
};

// src: PC_PDB_2019 0x1405e7150
// Hands every actor of the four process lists to the visitor, until the visitor asks to stop.
template <>
BSContainer::ForEachResult ProcessLists::ForAllActors<CheckRefAgainstConditionsFunc>(
    const CheckRefAgainstConditionsFunc& aVisitor) const
{
    // Q14: the count is tested before the visitor's answer; with the answer tested first, or with a plain loop over
    // the four lists that returns early, the loop is laid out differently.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < 4 && eResult == BSContainer::kContinue; ++i)
        eResult = AllProcessArrays[i]->ForEach(aVisitor);
    return eResult;
}
}   // namespace ns_ProcessLists_ForAllActors_CheckRefAgainstConditionsFunc

// @f4 0x1405e7880  bscore/BSTArray.h:700
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_32645187 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one TESQuest::ForEachTopicInfo passes to this ForEach instance (inside its lambda over the branch
// map) and the one TESQuest::FreeAllChildData passes to ForEachTopicInfo, which it calls.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures'
// members, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor);
};



// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};


// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// FreeAllChildData's lambda, which unloads each topic info's saved changes
struct TopicInfoUnloader
{
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame->UnloadForm(apInfo, false);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
struct TopicInfoVisitor
{
    TopicInfoVisitor(BSContainer::ForEachResult& eresult, const TopicInfoUnloader& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const TopicInfoUnloader& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach<TopicInfoVisitor>(
    const TopicInfoVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayIterator<TESTopic*> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_32645187
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e8080  bscore/BSTArray.h:712
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_c61225d1 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one TESQuest::ForEachTopicInfo passes to this ForEach instance (for each of its topic arrays) and
// the one TESQuest::FreeAllChildData passes to ForEachTopicInfo, which it calls.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures'
// members, layouts)

// The heap allocator's const buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x1400248f0); the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, the const begin and end and the const
// member template ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const;
};



// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};


// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// FreeAllChildData's lambda, which unloads each topic info's saved changes
struct TopicInfoUnloader
{
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame->UnloadForm(apInfo, false);
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter; the closure's
// name is ours): ForEachTopicInfo's lambda for its topic arrays, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
struct TopicInfoVisitor
{
    TopicInfoVisitor(BSContainer::ForEachResult& eresult, const TopicInfoUnloader& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const TopicInfoUnloader& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's: each item is passed to the
// functor until it answers anything but Continue, which is then returned.
template <>
template <>
BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach<TopicInfoVisitor>(
    const TopicInfoVisitor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayConstIterator<TESTopic*> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_c61225d1
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e8590  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_Actor_CheckRefAgainstConditionsFunc {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};





// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace
{
    struct CheckRefAgainstConditionsFunc;
}

// src: PC_PDB_2019 0x1405f02a0 (`anonymous namespace'::CheckRefAgainstConditionsFunc::operator())
BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESQuest(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckRefAgainstConditionsFunc, a functor of
    // Shared/TESForms/Character/TESQuest.cpp that tests references against conditions)
    struct CheckRefAgainstConditionsFunc
    {
        // Looks the actor of a handle up as a reference and tests it; a handle that no longer resolves is
        // passed over and the walk goes on.
        BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahActor));
            if (spref)
                eResult = CheckRefAgainstConditionsFunc_operator_call_TESQuest(this, spref);
            return eResult;
        }
    };
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// Hands every element to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1405e8590
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach<CheckRefAgainstConditionsFunc>(
    const CheckRefAgainstConditionsFunc& functor)
{
    iterator it = ElementsBegin();
    iterator itEnd = ElementsEnd();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd; ++it)
    {
        // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
        // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const iterator& itCurrent = it;
        eResult = functor(*itCurrent);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_Actor_CheckRefAgainstConditionsFunc

// @f4 0x1405e8d10  shared/tesforms/character/TESQuest.h:859
namespace ns_TESQuest_ForEachAliasedRef_lambda_70f841fb {
class TESFile;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: a written-out copy constructor; with the implicit one the copy handed to RemoveReference is made in a
    // register instead of in memory and the body changes.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class TESObjectREFR;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    // src: PC_PDB_2019 0x1403b6850
    void RemoveReference(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: reasoned name (form flag bit 14: the reference is persistent)
    bool IsPersistentRef() const { return ((formFlags >> 14) & 1) != 0; }

    // src: PC_PDB_2019 0x140481020
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
    // src: PC_PDB_2019 0x1405f3550
    static void Destroy(BSPointerHandle<T>& handle);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<4>)
// src: modding-community layout (the capacity with the local-buffer flag in its top bit, then the buffer)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements: the local buffer, or the heap block)
    void* GetBuffer() const { return (capacity & 0x80000000) ? const_cast<char*>(local) : heap; }

    uint32_t capacity;          // 00
    union
    {
        void* heap;
        char local[N];
    };                          // 08
};

// src: reasoned name (the elements of a heap-allocated array)
inline void* GetElements(const BSTArrayHeapAllocator& arAllocator) { return arAllocator.data; }

// src: reasoned name (the elements of a small array)
template <uint32_t N>
inline void* GetElements(const BSTSmallArrayHeapAllocator<N>& arAllocator) { return arAllocator.GetBuffer(); }

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(GetElements(*this))[index]; }
};

// src: PC_PDB_2019 (BSTSmallArray<T,N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<TESFile *,unsigned int>)
template <class T1, class T2>
struct BSTTuple;

// src: PC_PDB_2019 (BSTHashMap<unsigned int,BGSLocation *,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (the scatter table members)
class BSTHashMapLocations
{
public:
    uint64_t unk00;             // 00
    uint32_t unk08;             // 08
    uint32_t uiCapacity;        // 0c
    uint32_t uiFree;            // 10
    uint32_t uiLastFree;        // 14
    void* pSentinel;            // 18
    uint64_t unk20;             // 20
    void* pEntries;             // 28
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the lambda of Shared/TESForms/Character/TESQuest.cpp handed to ForEachAliasedRef)
struct lambda_70f841fb9da9444230baebd0b11ce1ca
{
    // Removes a persistent aliased reference from its cell, clears its linked reference and frees its handle.
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias, BSPointerHandle<TESObjectREFR> ahRef) const
    {
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        if (spref && spref->IsPersistentRef())
        {
            TESObjectCELL* pCell = spref->parentCell;
            if (pCell)
                pCell->RemoveReference(ahRef);
            spref->SetLinkedRef(0, 0);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(ahRef);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (TESQuest; 0x2f0 bytes: BGSStoryManagerTreeForm at 00, TESFullName at 28, then the members)
class TESQuest : public TESForm
{
public:
    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;

    // src: modding-community layout (BGSStoryManagerTreeForm's last visitor, then TESFullName's members)
    uint32_t uiLastVisitorID;                                                       // 20
    void* fullNameVtable;                                                           // 28
    const char* pFullName;                                                          // 30
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;           // 38
    uint32_t uiCurrentInstanceID;                                                   // 50
    BSTArray<BSTTuple<TESFile*, uint32_t>, BSTArrayHeapAllocator> FileOffsetA;      // 58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;                       // 70
    BSTHashMapLocations pAliasedLocMap;                                             // 88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;  // b8
};

// Hands every aliased reference handle, with its alias, to the functor, and stops early when the functor asks to.
// src: PC_PDB_2019 0x1405e8d10
template <>
void TESQuest::ForEachAliasedRef<lambda_70f841fb9da9444230baebd0b11ce1ca>(
    const lambda_70f841fb9da9444230baebd0b11ce1ca& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < pAliasesA.size && eResult == BSContainer::kContinue; ++i)
    {
        const BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& handles = hAliasedHandlesA[i];
        for (uint32_t j = 0; j < handles.size && eResult == BSContainer::kContinue; ++j)
            eResult = arFunc(pAliasesA[i], handles[j]);
    }
}
}   // namespace ns_TESQuest_ForEachAliasedRef_lambda_70f841fb

// @f4 0x1405e9750  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2506c8c6 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the ones TESQuest::ForEachTopicInfo passes to this ForEachImpl instance (inside its lambda over the branch
// map) and the one TESQuest::LoadAllChildData passes to ForEachTopicInfo, which it calls.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the function-template instance, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};



// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};


// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter):
// LoadAllChildData's lambda, which loads each topic info's saved changes and clears one of its form flags
class lambda_58211eaf473454fd99244719eee1abb8
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame->LoadForm(apInfo);
        apInfo->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
class lambda_72ddcbe0fd2e21d08bdaec2030b3af98
{
public:
    lambda_72ddcbe0fd2e21d08bdaec2030b3af98(BSContainer::ForEachResult& eresult, const lambda_58211eaf473454fd99244719eee1abb8& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_58211eaf473454fd99244719eee1abb8& arFunctor;
};

class BGSDialogueBranch;

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameters): ForEachTopicInfo's lambda over the branch map, which passes every topic of a branch to the visitor
// while the branch has topics, and answers with the caller's result
class lambda_2506c8c69bbaf7a62872b932d7dc615d
{
public:
    BSContainer::ForEachResult operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* apArray) const
    {
        if (apArray)
            apArray->ForEach(lambda_72ddcbe0fd2e21d08bdaec2030b3af98(eresult, arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_58211eaf473454fd99244719eee1abb8& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                             BSTScatterTableDefaultKVStorage>
    TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<TopicEntry>, 8>
    TopicTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over ForEachTopicInfo's lambda (src: PDB 1.10.155): the one instance this
    // unit defines; it has no shared-map name of its own.
    void ForEachImpl(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::ForEachImpl(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<TopicTraits>::ForEachImpl(const lambda_2506c8c69bbaf7a62872b932d7dc615d& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2506c8c6
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405e9ad0  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bc51f26d {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the ones TESQuest::ForEachTopicInfo passes to this ForEachImpl instance (inside its lambda over the branch
// map) and the one TESQuest::LoadAllChildDataForAllQuests passes to ForEachTopicInfo, which it calls.
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the function-template instance, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};



// src: PDB 1.10.155 (base, members, the member template VisitTopicInfos with its parameter); a private stand-in until
// include/ has it
class TESTopic : public TESForm
{
public:
    // Each of the topic's infos is passed to the functor while it answers Continue; its last answer is returned.
    template <class InfoFunctor>
    BSContainer::ForEachResult VisitTopicInfos(const InfoFunctor& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; eResult == BSContainer::Continue && i < uiNumTopicInfos; ++i)
            eResult = arFunc(pTopicInfosA[i]);
        return eResult;
    }

    uint8_t unknown020[0x30];
    TESTopicInfo** pTopicInfosA;  // 50
    uint8_t unknown058[0x8];
    unsigned int uiNumTopicInfos;  // 60
    uint8_t unknown064[0x14];
};


// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter):
// LoadAllChildDataForAllQuests' lambda, which loads each topic info's saved changes and clears one of its form flags
class lambda_7d47fbdd9a8504bed856d3d07d0aebe7
{
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* apInfo) const
    {
        pSaveLoadGame->LoadForm(apInfo);
        apInfo->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameter): the lambda inside ForEachTopicInfo's lambda, which passes every info of a topic to the functor and
// keeps the answer in the caller's result
class lambda_2c8a76c0508413733b2b83d458e91fdf
{
public:
    lambda_2c8a76c0508413733b2b83d458e91fdf(BSContainer::ForEachResult& eresult, const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor)
        : eresult(eresult), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(TESTopic* apTopic) const
    {
        eresult = apTopic->VisitTopicInfos(arFunctor);
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor;
};

class BGSDialogueBranch;

// src: PDB 1.10.155 (the closure's members in its order and kind, its call operator with its parameters): ForEachTopicInfo's lambda over the branch map, which passes every topic of a branch to the visitor
// while the branch has topics, and answers with the caller's result
class lambda_bc51f26d83b2a5ee53f5343caef3bc4f
{
public:
    BSContainer::ForEachResult operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* apArray) const
    {
        if (apArray)
            apArray->ForEach(lambda_2c8a76c0508413733b2b83d458e91fdf(eresult, arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult& eresult;
    const lambda_7d47fbdd9a8504bed856d3d07d0aebe7& arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                             BSTScatterTableDefaultKVStorage>
    TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<TopicEntry>, 8>
    TopicTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        ConstIterator(EntryType* apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pCurr = apTable;
                pEnd = apTable + auiSize;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        const EntryType* pEnd;
    };

protected:
    // BSTScatterTableBase<...>::ForEachImpl over ForEachTopicInfo's lambda (src: PDB 1.10.155): the one instance this
    // unit defines; it has no shared-map name of its own.
    void ForEachImpl(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const;

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::ForEachImpl(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}

template void BSTScatterTableBase<TopicTraits>::ForEachImpl(const lambda_bc51f26d83b2a5ee53f5343caef3bc4f& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bc51f26d
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ea7c0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int CheckRefAgainstConditionsFunc_operator_call_TESQuest(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESObjectCELL {
    char field_00[0x70];
    ItemArray ReferencesA;
    char field_88[0x38];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL::ForEachReference(void* aFunc)
{
    SpinLockGuard guard(&lock);
    int result = 1;
    for (int64_t index = static_cast<int>(ReferencesA.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(ReferencesA.allocator.data)[index];
        result = CheckRefAgainstConditionsFunc_operator_call_TESQuest(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc

// @f4 0x1405ea860  shared/tesforms/character/TESQuest.h:809
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_ForEachScene_lambda_47d8dd0d {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESQuest::LoadAllChildDataForAllQuests passes to this ForEachScene instance.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure,
// layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};




// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PDB 1.10.155 (member, the member template ForEachScene with its parameter); a private stand-in until include/
// has it
class TESQuest
{
public:
    template <class SceneFunctor>
    void ForEachScene(const SceneFunctor& arkFunctor);

    uint8_t unknown000[0x290];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 290
    uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// LoadAllChildDataForAllQuests' lambda, which loads each scene's saved changes and clears one of its form flags
struct AllQuestsSceneChangesLoader
{
    BSContainer::ForEachResult operator()(BGSScene* apScene) const
    {
        pSaveLoadGame->LoadForm(apScene);
        apScene->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: every scene of the quest is
// passed to the functor.
template <>
void TESQuest::ForEachScene<AllQuestsSceneChangesLoader>(const AllQuestsSceneChangesLoader& arkFunctor)
{
    ScenesA.ForEach(arkFunctor);
}
}   // namespace ns_TESQuest_ForEachScene_lambda_47d8dd0d
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ea930  shared/tesforms/character/TESQuest.h:809
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESQuest_ForEachScene_lambda_64fa20a5 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESQuest::LoadAllChildData passes to this ForEachScene instance.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure,
// layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy (0x140011fe0);
// the game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and the member template
// ForEach with its parameter); the inline members with their bodies as the template defines them; an empty array
// gives null iterators, as the game's code of ForEach's instances shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};




// pSaveLoadGame (src: PDB 1.10.155), the game's save-load manager: a global the shared map does not name, read through
// its placeholder
extern BGSSaveLoadGame* pSaveLoadGame;

// src: PDB 1.10.155 (member, the member template ForEachScene with its parameter); a private stand-in until include/
// has it
class TESQuest
{
public:
    template <class SceneFunctor>
    void ForEachScene(const SceneFunctor& arkFunctor);

    uint8_t unknown000[0x290];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;  // 290
    uint8_t unknown2A8[0x48];
};

// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter; the closure's name is ours):
// LoadAllChildData's lambda, which loads each scene's saved changes and clears one of its form flags
struct SceneChangesLoader
{
    BSContainer::ForEachResult operator()(BGSScene* apScene) const
    {
        pSaveLoadGame->LoadForm(apScene);
        apScene->iFormFlags &= ~0x200000u;  // a form flag the PDB does not name
        return BSContainer::Continue;
    }
};

// The instance is written as its explicit specialization; the body is the template's: every scene of the quest is
// passed to the functor.
template <>
void TESQuest::ForEachScene<SceneChangesLoader>(const SceneChangesLoader& arkFunctor)
{
    ScenesA.ForEach(arkFunctor);
}
}   // namespace ns_TESQuest_ForEachScene_lambda_64fa20a5
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405edea0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_ctor {
// The constructor of ConcreteObjectFormFactory<TESQuest, 80, 46, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 80 (0x50); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESQuest;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_ctor

// @f4 0x1405ee390  shared/tesforms/character/TESQuest.cpp:3854
namespace ns_GetAllGoodLocationsFunctor_ctor {
class BGSLocAlias;
class BGSLocation;
class BGSKeyword;

template <class T>
class BSScrapArray;


class TESQuest
{
public:
    static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();
};

namespace
{

class GetAllGoodLocationsFunctor
{
public:
    GetAllGoodLocationsFunctor(
        BGSLocAlias* apAlias,
        TESQuest const* apQuest,
        BSScrapArray<BGSLocation*>& arClearedLocs,
        BSScrapArray<BGSLocation*>& arUnclearedLocs,
        BGSKeyword* apForcedKeyword);

    BGSLocAlias* pAlias;
    NiPointer<TESObjectREFR> spCharacter;
    BSScrapArray<BGSLocation*>& rClearedLocs;
    BSScrapArray<BGSLocation*>& rUnclearedLocs;
    TESQuest const* pQuest;
    BGSKeyword* pForcedKeyword;
    bool bFoundGoodLocation;
};

// src: PC_PDB_2019 0x1405ee390
GetAllGoodLocationsFunctor::GetAllGoodLocationsFunctor(
    BGSLocAlias* apAlias,
    TESQuest const* apQuest,
    BSScrapArray<BGSLocation*>& arClearedLocs,
    BSScrapArray<BGSLocation*>& arUnclearedLocs,
    BGSKeyword* apForcedKeyword)
    : pAlias(apAlias)
    , spCharacter()
    , rClearedLocs(arClearedLocs)
    , rUnclearedLocs(arUnclearedLocs)
    , pQuest(apQuest)
    , pForcedKeyword(apForcedKeyword)
    , bFoundGoodLocation(false)
{
    spCharacter = TESQuest::GetGoodLocationsTestCharacter();
}

}
}   // namespace ns_GetAllGoodLocationsFunctor_ctor

// @f4 0x1405ef3b0
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_dtor {
// The destructor of ConcreteFormFactory<TESQuest, 80>: clears the factory slot of form type 80 (0x50), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESQuest;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESQuest_80_46_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESQuest_80_46_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESQuest, 80>::ConcreteObjectFormFactory_TESQuest_80_46_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_dtor

// @f4 0x1405f03c0  shared/tesforms/character/TESQuest.cpp:2432
namespace ns_CheckRefAgainstConditionsFunc_operator_call_BSPointerHandle {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};



template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};




template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace {
struct CheckRefAgainstConditionsFunc;
}
BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESQuest(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace {
struct CheckRefAgainstConditionsFunc {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> ahRef) const;
    void* pUnknown00;
};
}


// src: PC_PDB_2019 0x1405f03c0
BSContainer::ForEachResult CheckRefAgainstConditionsFunc::operator()(BSPointerHandle<TESObjectREFR> ahRef) const {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (spref) {
        result = CheckRefAgainstConditionsFunc_operator_call_TESQuest(this, spref.m_pObject);
    }
    return result;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_operator_call_BSPointerHandle

// @f4 0x1405f49d0  shared/tesforms/character/BGSBaseAlias.h:178
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSBaseAlias_LinkToAlias {
// BGSBaseAlias::LinkToAlias (0x1405f49d0): records this alias among the ones linked to another alias.
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                                public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                   BSTScatterTableDefaultHashPolicy<Key>,
                                                                                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                                   8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void Load();
    virtual void InitItem();
    virtual void QType();
    virtual void QExternalQuest();
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias();     // 30: refresh after the links change

    void LinkToAlias(BGSBaseAlias* apAlias);

    char cPad08[0x20];
};

// the aliases linked to each alias
extern BSTHashMap<const BGSBaseAlias*, BSTArray<BGSBaseAlias*>*, BSTDefaultScatterTable> BGSBaseAlias_AllLinkedExternalMap;

// src: PC_PDB_2019 0x1405f49d0
void BGSBaseAlias::LinkToAlias(BGSBaseAlias* apAlias)
{
    if (!apAlias)
        return;
    BSTArray<BGSBaseAlias*>* plinks = 0;
    BGSBaseAlias_AllLinkedExternalMap.GetValue(apAlias, plinks);
    if (!plinks)
    {
        plinks = new BSTArray<BGSBaseAlias*>;
        BGSBaseAlias_AllLinkedExternalMap.SetAt(apAlias, plinks);
    }
    AddUnique(*plinks, this);
    UpdateFromExternalAlias();
}
}   // namespace ns_BGSBaseAlias_LinkToAlias
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f71d0  shared/tesforms/character/TESQuest.cpp:863
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_QueuedPromoteQuestTask_Run {
#define BSTARRAY_SPECIAL_MEMBERS


enum MEM_CONTEXT { MC_QUEST = 0x64 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext) { iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS); etMemContextS = memContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (Allocator::data) {
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
    uint32_t Add(const T& item) {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(item);
        return uiIndex;
    }
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return Allocator::data[i]; }
    uint32_t QSize() const { return BSTArrayBase::size; }
};

struct UnloadedRefData {
    uint32_t uiRefID;
    uint32_t uiCellID;
    uint32_t uiFlags;
};

class BGSLocation {
public:
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>& arArray);
};

struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    BSTArray<uint32_t, BSTArrayHeapAllocator> kRefIDs;
};

class TESQuest {
public:
    void LoadAllChildData();
    char cPad[0xf4];
    uint16_t usFlags;
    bool QB() const { return ((usFlags >> 14) & 1) != 0; }
};

class QueuedPromoteReferencesTask {
public:
    virtual ~QueuedPromoteReferencesTask();
    virtual void Run();
    char cPad[0x38];
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> PromoteRefArray;
    char cPad2[0x78 - 0x58];
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    virtual void Run();
    TESQuest* pQuest;
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405f71d0
void QueuedPromoteQuestTask::Run()
{
    AutoMemContext kScope(MC_QUEST);
    for (uint32_t i = 0; i < LocationReferencesArray.QSize(); ++i) {
        BGSLocation* pLocation = LocationReferencesArray[i].pLocation;
        BSTArray<UnloadedRefData, BSTArrayHeapAllocator> unloadedDataArray;
        pLocation->LoadPersistentRefChunk(unloadedDataArray);
        uint32_t uiUnloaded = unloadedDataArray.QSize();
        uint32_t uiIDs = LocationReferencesArray[i].kRefIDs.QSize();
        for (uint32_t j = 0; j < uiIDs; ++j) {
            uint32_t uiID = LocationReferencesArray[i].kRefIDs[j];
            bool bFound = false;
            for (uint32_t k = 0; k < uiUnloaded && !bFound; ++k) {
                if (unloadedDataArray[k].uiRefID == uiID) {
                    UnloadedRefData* pD = (UnloadedRefData*)unloadedDataArray.data;
                    PromoteRefArray.Add(pD[k]);
                    bFound = true;
                }
            }
        }
    }
    QueuedPromoteReferencesTask::Run();
    if (!pQuest->QB()) pQuest->LoadAllChildData();
}
}   // namespace ns_QueuedPromoteQuestTask_Run
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f7ec0  bscore/BSTArray.inl:380
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_SetSize_BSTSmallArray {
#define BSTARRAY_SPECIAL_MEMBERS

template<unsigned int, unsigned int> class BSUntypedPointerHandle;
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t allocSize : 31;
    uint32_t internal : 1;
    void* heap;
    void Deallocate();
};

template<class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (internal ? &heap : heap) {
            Deallocate();
            size = 0;
        }
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);
private:
    void ConstructDefaultItems(unsigned int start, unsigned int count);
    void DestructItems(unsigned int start, unsigned int count);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
typedef BSTSmallArray<Handle, 1> Item;

// src: PC_PDB_2019 0x1405f7ec0
template<>
bool BSTArray<Item, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            uint32_t count = size;
            if (count != 0) {
                for (size_t remaining = count; remaining; --remaining, ++item)
                    item->~Item();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            result = Allocate(aiNewSize, sizeof(Item));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(Item));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_SetSize_BSTSmallArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1429d7450  shared/tesforms/character/TESQuest.cpp:177
namespace ns_init_sInvalidTagString {
// src: PC_PDB_2019 0x1429d7450: sInvalidTagString. One definition, two functions: its dynamic initializer 0x1429d7450 and its atexit
// destructor 0x142b6f1d0.
SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");
}   // namespace ns_init_sInvalidTagString

// @f4 0x142b6f1d0
// src: PC_PDB_2019 0x1429d7450: sInvalidTagString. One definition, two functions: its dynamic initializer 0x1429d7450 and its atexit
// destructor 0x142b6f1d0.
SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");

// @f4 0x142b6f210
namespace ns_atexit_sQuestFactory {
// Destroys the global ConcreteFormFactory<TESQuest, 80>: clears the factory slot of form type 80 (0x50), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESQuest;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESQuest (form type 80).
extern ConcreteFormFactory<TESQuest, 80> sQuestFactory;

// Destroys the global factory at shutdown.
void atexit_sQuestFactory()
{
    sQuestFactory.ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sQuestFactory
