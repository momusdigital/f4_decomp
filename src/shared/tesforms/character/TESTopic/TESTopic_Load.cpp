#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/NoOpPreviousValueFunctor.h"

void *__cdecl operator new[](size_t);

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion, formVersionFlags;
  unsigned currentChunk;
  unsigned uiChunkSize;
  unsigned m_filesize;
  unsigned uiFileOffset;
};
class TESForm;
class TESTopic;
extern void TESForm_SetInitialized(TESForm *self, bool abInit) throw();
extern unsigned char TESFile_GetTESForm(TESFile *self) throw();
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile) throw();
extern int TESFile_GetTESChunk(TESFile *self) throw();
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile) throw();
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile) throw();
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile) throw();
extern bool TESFile_NextChunk(TESFile *self) throw();
extern void TESFullName_LoadFullNameChunk(void *apName, TESFile *apFile) throw();
extern unsigned short TESTopic_GetDialogueSubtypeFrom4CC(unsigned int auiID) throw();
extern TESFile *TESForm_GetFile(TESForm *self, int aiIndex) throw();
extern void TESForm_AddCompileIndex(unsigned int &auiFormID, TESFile *apFile) throw();
extern TESForm *TESForm_GetFormByNumericID(unsigned int auiFormID) throw();

class TESForm {
public:
  virtual ~TESForm() throw();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void InitializeData();
  virtual void ClearData() throw();
  virtual bool Load(TESFile *) throw();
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
  virtual void LoadBoundObjectData(TESFile *) throw();
  virtual void SavePreviewTransform();
  virtual void LoadPreviewTransform(TESFile *) throw();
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
  virtual bool SetFormEditorID(const char *) throw();
  virtual void IsParentForm();
  virtual void IsParentFormTree();
  virtual void IsFormTypeChild();
  virtual void LoopingActivate();
  virtual void Activate();
  virtual void SetFormID();
  virtual void GetObjectTypeName();
  virtual void QAvailableInGame();
  virtual void *GetObjectTemplate() throw();
  char formData[0x18];
};

class TESQuest : public TESForm {};
class BGSDialogueBranch;
class BGSKeyword;
class TESTopicInfo;

struct DIALOGUE_DATA {
  unsigned char cFlags;
  unsigned char cType;
  unsigned short sSubtype;
};
struct TopicTypeInfo {
  unsigned char cType;
  char pad[39];
};
extern TopicTypeInfo pTopicSubtypeData_0_eType[];

class TESTopic : public TESForm {
public:
  virtual bool Load(TESFile *pFile) throw();
  void SetTopicPriority(float afPriority) throw();
  __forceinline void SetJournalIndex(unsigned short asIndex) { uiJournalIndex = asIndex; }
  void *pFullNameVtbl;
  const char *pFullName;
  DIALOGUE_DATA m_Data;
  unsigned uiJournalIndex : 24;
  unsigned uiPriority : 8;
  BGSDialogueBranch *pOwnerBranch;
  TESQuest *pOwnerQuest;
  BGSKeyword *pSubtypeKeyword;
  TESTopicInfo **pTopicInfosA;
  void *pInfoTree;
  unsigned uiNumTopicInfos;
  unsigned uiTopicInfoAllocSize;
  unsigned uiFirstFileOffset;
  const char *cFormEditorID;
};
extern TESTopic *TESTopic_pLastTopic;

extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  BSCRC32_GenerateCRC_uint64(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct QuestTopicTable {
  char header[32];
  void *entries;
  bool BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(void *, unsigned, TESTopic *const &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash_TESTopic_uint() throw();
  __forceinline void Insert(TESTopic *const &key, const unsigned &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_TESTopic_uint();
  }
  __forceinline void SetAt(TESTopic *const &key, const unsigned &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern QuestTopicTable OldFileFormIDMap_at_8;

// src: PC_PDB_2019 0x140618cc0
bool TESTopic::Load(TESFile *pFile) throw() {
  if (TESFile_GetTESForm(pFile) != 0x4e)
    return false;
  if (uiFirstFileOffset == 0)
    uiFirstFileOffset = pFile->uiFileOffset;
  TESForm_LoadForm(this, pFile);
  union {
    unsigned uinumInfos;
    unsigned uiID;
    NoOpPreviousValueFunctor previous;
  } temp;
  int chunk;
  while ((chunk = TESFile_GetTESChunk(pFile)) != 0) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(pFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      TESFile_GetChunkData_uint(pFile, buffer, pFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      TESForm_LoadVMData(this, pFile);
      break;
    case 'CFIT':
      if (uiNumTopicInfos == 0) {
        temp.uinumInfos = 0;
        TESFile_GetChunkData_uint(pFile, &temp.uinumInfos, 4);
        if (temp.uinumInfos) {
          pTopicInfosA = new TESTopicInfo *[temp.uinumInfos];
          for (unsigned i = 0; i < temp.uinumInfos; ++i)
            pTopicInfosA[i] = 0;
        }
        uiTopicInfoAllocSize = temp.uinumInfos;
        uiNumTopicInfos = temp.uinumInfos;
      }
      break;
    case 'ATAD':
      TESFile_GetChunkData_uint(pFile, &m_Data, 4);
      break;
    case 'DNBO':
      LoadBoundObjectData(pFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, pFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(&pFullNameVtbl, pFile);
      break;
    case 'MANB': {
      unsigned iid;
      TESFile_GetChunkData_uint(pFile, &iid, 4);
      pOwnerBranch = reinterpret_cast<BGSDialogueBranch *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'MANS': {
      temp.uiID = 0;
      TESFile_GetChunkData_uint(pFile, &temp.uiID, 4);
      m_Data.sSubtype = TESTopic_GetDialogueSubtypeFrom4CC(temp.uiID);
      if (m_Data.sSubtype == 0x7d)
        m_Data.sSubtype = 0;
      m_Data.cType = pTopicSubtypeData_0_eType[m_Data.sSubtype].cType;
      break;
    }
    case 'MANQ': {
      unsigned uiid;
      TESFile_GetChunkData_uint(pFile, &uiid, 4);
      pOwnerQuest = reinterpret_cast<TESQuest *>(static_cast<uintptr_t>(uiid));
      uiid = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pOwnerQuest));
      if (uiid) {
        TESForm_AddCompileIndex(uiid, TESForm_GetFile(this, -1));
        pOwnerQuest = dynamic_cast<TESQuest *>(TESForm_GetFormByNumericID(uiid));
        if (!pOwnerQuest)
          OldFileFormIDMap_at_8.SetAt(this, uiid, temp.previous);
      }
      break;
    }
    case 'MANP': {
      float fpriority = 0.0f;
      TESFile_GetChunkData_uint(pFile, &fpriority, 4);
      SetTopicPriority(fpriority);
      break;
    }
    case 'MANK': {
      unsigned iid;
      TESFile_GetChunkData_uint(pFile, &iid, 4);
      pSubtypeKeyword = reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'NRTP':
      LoadPreviewTransform(pFile);
      break;
    case 'XDIX': {
      int ijournalIndex;
      TESFile_GetChunkData_uint(pFile, &ijournalIndex, 4);
      SetJournalIndex(static_cast<unsigned short>(ijournalIndex));
      break;
    }
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, pFile);
      break;
    }
    if (!TESFile_NextChunk(pFile))
      break;
  }
  TESForm_SetInitialized(this, false);
  TESTopic_pLastTopic = this;
  return true;
}
