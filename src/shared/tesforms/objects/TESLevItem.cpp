// Functions of shared/tesforms/objects/TESLevItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/HashEntry.h"
#include "shared/IFormFactory.h"
#include "shared/InstancePool.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/PoolState.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"
#include "shared/FixedString.h"
#include "shared/RefPtr.h"
#include "shared/BGSLocalizedString.h"

// @f4 0x14031c630  bsmain/Setting.h:704
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESLevItem_lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14031c650  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESLevItem_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14031c6b0  bsmain/Setting.h:728
// TESLevItem_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESLevItem_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESLevItem_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14031c720  shared/tesforms/objects/TESLevItem.cpp:33
namespace ns_TESLevItem_ctor {
extern "C" void TESBoundObject_ctor(void* self);
extern "C" void TESLeveledList_ctor(void* self);
extern "C" void TESForm_InitializeData(void* self);
extern "C" void* TESLevItem_vftable_TESBoundObject;
extern "C" void* TESLevItem_vftable_TESLeveledList;

struct TESLevItem {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x4d];
    void* vtable68;
};

extern "C" TESLevItem* TESLevItem_ctor(TESLevItem* self)
{
    TESBoundObject_ctor(self);
    TESLeveledList_ctor(&self->vtable68);
    self->vtable = &TESLevItem_vftable_TESBoundObject;
    self->cFormType = 0x38;
    self->vtable68 = &TESLevItem_vftable_TESLeveledList;
    TESForm_InitializeData(self);
    return self;
}
}   // namespace ns_TESLevItem_ctor

// @f4 0x14031c770  shared/tesforms/objects/TESLevItem.cpp:41
namespace ns_TESLevItem_dtor {
struct TESLevItem;

struct TESLevItem
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
};

extern unsigned char TESLevItem_vftable_TESBoundObject[];
extern unsigned char TESLevItem_vftable_TESLeveledList[];
extern unsigned char AllOverrideNamesMap_at_8[];
extern void* AllOverrideNamesMap_pTable;
void TESLeveledList_dtor(void*);
void BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(void*, void*, int, void*, void*);
void TESBoundObject_dtor(void*);
void BSCRC32_GenerateCRC_uint64(void*, TESLevItem*, int);

void TESLevItem_dtor(TESLevItem* apArg1)
{
    {
        void* tmp;
        int tmp2;
        char tmp3;
        tmp = apArg1;
        apArg1->m0 = TESLevItem_vftable_TESBoundObject;
        apArg1->m68 = TESLevItem_vftable_TESLeveledList;
        BSCRC32_GenerateCRC_uint64(&tmp2, apArg1, 0);
        BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(AllOverrideNamesMap_at_8, AllOverrideNamesMap_pTable, tmp2, &tmp, &tmp3);
    }
    TESLeveledList_dtor(&apArg1->m68);
    TESBoundObject_dtor(apArg1);
}
}   // namespace ns_TESLevItem_dtor

// @f4 0x14031c7f0  shared/tesforms/objects/TESLevItem.cpp:115
// mov eax, dword ptr [rip -> TESLevItem_iLevItemLevelDifferenceMax_uValue_str]. // src: reasoned name

extern "C" { extern int TESLevItem_iLevItemLevelDifferenceMax_uValue_str; }

int TESLevItem_GetMaxLevelDifference(void)
{
    return TESLevItem_iLevItemLevelDifferenceMax_uValue_str;
}

// @f4 0x14031c800  shared/tesforms/objects/TESLevItem.cpp:103
namespace ns_TESLevItem_GetOverrideName {
struct NamedForm;
struct FullNameComponent;

struct NameEntry
{
    const NamedForm* form;
    FixedString name;
    NameEntry* next;
};

extern NameEntry* AllOverrideNamesMap_pTable;
extern NameEntry* AllOverrideNamesMap_pTerminator;
extern uint32_t AllOverrideNamesMap_uiSize;

void BGSLocalizedString_ctor(FixedString* name);
const char* BGSLocalizedString_QString(const FixedString* name);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const NamedForm* form, uint32_t seed);
void BSFixedStringCS_dtor(FixedString* name);
void BSFixedStringCS_operator_assign(FixedString* destination, const FixedString* source);

inline uint32_t HashForm(const NamedForm* form)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, form, 0);
    return hash;
}

inline const NameEntry* FindFormName(const NamedForm* form, uint32_t hash)
{
    const NameEntry* found = 0;
    NameEntry* entries = AllOverrideNamesMap_pTable;
    if (entries)
    {
        NameEntry* entry = entries + ((AllOverrideNamesMap_uiSize - 1) & hash);
        if (entry && entry->next)
        {
            const NameEntry* chainEnd = AllOverrideNamesMap_pTerminator;
            do
            {
                if (entry->form == form)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found;
}

const char* TESLevItem_GetOverrideName(const FullNameComponent* fullName)
{
    FixedString temp;
    BGSLocalizedString_ctor(&temp);
    const size_t fullNameBaseOffset = 0x68;
    const NamedForm* form = reinterpret_cast<const NamedForm*>(
        reinterpret_cast<const char*>(fullName) - fullNameBaseOffset);
    const NameEntry* entry = FindFormName(form, HashForm(form));
    if (entry)
        BSFixedStringCS_operator_assign(&temp, &entry->name);
    const char* result = BGSLocalizedString_QString(&temp);
    BSFixedStringCS_dtor(&temp);
    return result;
}
}   // namespace ns_TESLevItem_GetOverrideName

// @f4 0x14031c8b0  shared/tesforms/objects/TESLevItem.cpp:123
extern bool TESContainer_ContainerCanHoldType(uint32_t flags);
// src: RTTI for TESLevItem, reasoned acceptance of common changes and the
// item-specific flag.
bool AcceptLeveledItemChange(void *item, uint32_t flags) {
  (void)item;
  return TESContainer_ContainerCanHoldType(flags) || flags == 8;
}

// @f4 0x14031c8e0  shared/tesforms/objects/TESLevItem.cpp:49
namespace ns_TESLevItem_Load {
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
};
class TESForm;
extern void TESForm_SetInitialized(TESForm *self, bool abInit) throw();
extern unsigned char TESFile_GetTESForm(TESFile *self) throw();
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile) throw();
extern int TESFile_GetTESChunk(TESFile *self) throw();
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile) throw();
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile) throw();
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile) throw();
extern bool TESFile_NextChunk(TESFile *self) throw();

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

class TESGlobal;
class ContainerItemExtra {
public:
  TESForm *ownerForm;
  void *ownerData;
  float healthMult;
  ContainerItemExtra() throw();
};
struct LEVELED_OBJECT {
  TESForm *form;
  ContainerItemExtra *itemExtra;
};
class TESBoundObject : public TESForm {
  char boundObjectData[0x48];
};
class TESLeveledList {
public:
  void AllocateNewLeveledListArray(unsigned char auiCount) throw();
  void SetChanceNone(unsigned char acChance) throw();
  void SetSpecialGlobal(class TESGlobal *apGlobal) throw();
  struct LEVELED_OBJECT *AddLeveledObject(unsigned short asLevel, unsigned short asCount,
                                       unsigned char acChanceNone, class TESForm *apForm,
                                       class ContainerItemExtra *apExtra) throw();
  virtual ~TESLeveledList() throw();
  TESGlobal *chanceGlobal;
  void *keywordChances;
  LEVELED_OBJECT *leveledLists, **scriptAddedLists;
  unsigned char scriptListCount, baseListCount, chanceNone, llFlags, maxUseAllCount;
};
class TESLevItem : public TESBoundObject, public TESLeveledList {
public:
  virtual bool Load(TESFile *apFile) throw();
};
struct FileLeveledObject {
  unsigned short level;
  unsigned formID;
  unsigned short count;
  unsigned char chanceNone;
};
extern LEVELED_OBJECT *plastload_TESLevItem;
extern void BGSTypedFormValuePair_Load(void *arpPairs, class TESFile *apFile) throw();
extern bool ContainerItemExtra_Load(ContainerItemExtra *self, class TESFile *apFile) throw();

class BSFixedStringCS {
public:
  const char *pText;
  ~BSFixedStringCS() throw();
};
class BGSLocalizedString : public BSFixedStringCS {
public:
  BGSLocalizedString() throw();
  void LoadChunk(TESFile &) throw();
  bool QEmpty() const throw();
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  BSCRC32_GenerateCRC_uint64(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct NameTable {
  char header[32];
  void *entries;
  bool BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor(void *, unsigned, TESLevItem *const &, const BGSLocalizedString &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString() throw();
  __forceinline void Insert(TESLevItem *const &key, const BGSLocalizedString &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString();
  }
  __forceinline void SetAt(TESLevItem *const &key, const BGSLocalizedString &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern NameTable AllOverrideNamesMap_at_8;

// src: PC_PDB_2019 0x14031c8e0
bool TESLevItem::Load(TESFile *apFile) throw() {
  if (TESFile_GetTESForm(apFile) != 0x38)
    return false;
  TESForm_LoadForm(this, apFile);
  union {
    unsigned char uccount;
    unsigned char cdata;
    unsigned itempint;
    NoOpPreviousValueFunctor previous;
  } temp;
  do {
    switch (TESFile_GetTESChunk(apFile)) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      TESFile_GetChunkData_uint(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, apFile);
      break;
    case 'MANO': {
      BGSLocalizedString name;
      name.LoadChunk(*apFile);
      if (!name.QEmpty())
        AllOverrideNamesMap_at_8.SetAt(this, name, temp.previous);
      break;
    }
    case 'CKLL':
      BGSTypedFormValuePair_Load(&keywordChances, apFile);
      break;
    case 'FLVL':
      TESFile_GetChunkData_uint(apFile, &llFlags, 1);
      break;
    case 'MLVL':
      TESFile_GetChunkData_uint(apFile, &maxUseAllCount, 1);
      break;
    case 'DLVL': {
      temp.cdata = 0;
      TESFile_GetChunkData_uint(apFile, &temp.cdata, sizeof(temp.cdata));
      SetChanceNone(temp.cdata);
      break;
    }
    case 'GLVL': {
      temp.itempint = 0;
      TESFile_GetChunkData_uint(apFile, &temp.itempint, sizeof(temp.itempint));
      chanceGlobal = reinterpret_cast<TESGlobal *>(static_cast<uintptr_t>(temp.itempint));
      break;
    }
    case 'GSVL': {
      temp.itempint = 0;
      TESFile_GetChunkData_uint(apFile, &temp.itempint, sizeof(temp.itempint));
      SetSpecialGlobal(reinterpret_cast<TESGlobal *>(static_cast<uintptr_t>(temp.itempint)));
      break;
    }
    case 'FOLL':
    case 'ADTC':
    case 'DEOC':
    case 'OLVL':
    case 'TCLL':
      switch (TESFile_GetTESChunk(apFile)) {
      case 'TCLL': {
        temp.uccount = 0;
        TESFile_GetChunkData_uint(apFile, &temp.uccount, sizeof(temp.uccount));
        AllocateNewLeveledListArray(temp.uccount);
        break;
      }
      case 'OLVL': {
        FileLeveledObject fileLevObj = {};
        TESFile_GetChunkData_uint(apFile, &fileLevObj, sizeof(fileLevObj));
        if (apFile->formVersion < 69)
          fileLevObj.chanceNone = 0;
        plastload_TESLevItem = AddLeveledObject(
            fileLevObj.level, fileLevObj.count, fileLevObj.chanceNone,
            reinterpret_cast<TESForm *>(static_cast<uintptr_t>(fileLevObj.formID)), 0);
        break;
      }
      case 'DEOC':
        if (plastload_TESLevItem) {
          MemoryContext context(0x62);
          void *memory = MemoryManager::Instance().Allocate(sizeof(ContainerItemExtra), 0, false);
          ContainerItemExtra *extra = memory ? new (memory) ContainerItemExtra : 0;
          ContainerItemExtra_Load(extra, apFile);
          plastload_TESLevItem->itemExtra = extra;
        }
        break;
      }
      break;
    }
  } while (TESFile_NextChunk(apFile));
  TESForm_SetInitialized(this, false);
  return true;
}
}   // namespace ns_TESLevItem_Load

// @f4 0x14031cdf0  shared/tesforms/objects/TESLevItem.cpp:94
namespace ns_TESLevItem_ClearData {
class TESLevItem {
public:
    virtual void ClearData();
};

class LeveledItemTable;
class LeveledItemEntry;
extern LeveledItemTable AllOverrideNamesMap_at_8;
extern LeveledItemEntry* AllOverrideNamesMap_pTable;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(LeveledItemTable* table, LeveledItemEntry* entries,
                   uint32_t hash, TESLevItem* const& key, void* scratch);

// src: TESLevItem RTTI slot 8 and TESForm::ClearData in CommonLibF4.
void TESLevItem::ClearData()
{
    TESLevItem* key = this;
    uint32_t hash;
    uint8_t scratch;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uintptr_t>(this), 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(&AllOverrideNamesMap_at_8, AllOverrideNamesMap_pTable, hash, key, &scratch);
}
}   // namespace ns_TESLevItem_ClearData

// @f4 0x14031ce40  shared/tesforms/objects/TESLevItem.cpp:131
void TESForm_SaveGame(void*, void*);
void TESLeveledList_SaveGame(void*, void*);

void TESLevItem_SaveGame(void* apArg1, void* apArg2)
{
    TESForm_SaveGame(apArg1, apArg2);
    TESLeveledList_SaveGame((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031ce80  shared/tesforms/objects/TESLevItem.cpp:139
void TESForm_LoadGame(void*, void*);
void TESLeveledList_LoadGame(void*, void*);

void TESLevItem_LoadGame(void* apArg1, void* apArg2)
{
    TESForm_LoadGame(apArg1, apArg2);
    TESLeveledList_LoadGame((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031cec0  shared/tesforms/objects/TESLevItem.cpp:147
void TESForm_Revert(void*, void*);
void TESLeveledList_Revert(void*, void*);

void TESLevItem_Revert(void* apArg1, void* apArg2)
{
    TESForm_Revert(apArg1, apArg2);
    TESLeveledList_Revert((uint8_t*)apArg1 + 0x68, apArg2);
}

// @f4 0x14031cef0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESLevItem: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESLevItem(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14031cf10  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESLevItem_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESLevItem_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESLevItem_BSIntToType

// @f4 0x14031cf30  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue { void* data; };
extern void BSFixedStringCS_dtor(ScatterTableValue* value);

struct ScatterTableEntry
{
    uint64_t key;
    ScatterTableValue value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                    } else {
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString

// @f4 0x14031d030  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESLevItem {
void BSFixedStringCS_operator_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_TESLevItem(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
    ChainNode* found = 0;
    if (apTable != 0) {
        ChainNode* node = &apTable[(table->bucket_count - 1) & auiHashValue];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_operator_assign(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESLevItem

// @f4 0x14031d0a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESLevItem_BGSLocalizedString {
// BSTScatterTableBase_KillTable_TESLevItem_BGSLocalizedString: clears a hash map keyed by names. Every occupied entry is passed to
// a_visitor before its name is released. When a_release is set the entry block goes back to
// the pool. The free and good counts are reset to the remaining capacity.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);


void BSFixedStringCS_dtor(BGSLocalizedString* a_key);

struct NameEntry
{
    void* value;
    BGSLocalizedString key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, BGSLocalizedString* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void BSTScatterTableBase_KillTable_TESLevItem_BGSLocalizedString(NameMap* a_map, EntryVisitor aFunctor, bool abFreeMemory)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                aFunctor(entry, &entry->key);
                entry->next = 0;
                BSFixedStringCS_dtor(&entry->key);
            }
            ++entry;
        }
        if (abFreeMemory) {
            NameEntry* block = a_map->entries;
            if (MemoryManager_Instance_uiinitFence.state != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESLevItem_BGSLocalizedString

// @f4 0x14031d180  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor {
struct BGSLocalizedString {
    uint64_t StringData;
};

extern "C" {
void BSFixedStringCS_ctor_2(BGSLocalizedString* dst, const BGSLocalizedString* src);
void BSFixedStringCS_operator_assign(BGSLocalizedString* dst, const BGSLocalizedString* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_TESLevItem(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const BGSLocalizedString* value);

struct ScatterEntry {
    uint64_t key;
    BGSLocalizedString value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const BGSLocalizedString& newValue) {
        key = newKey;
        BSFixedStringCS_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const BGSLocalizedString* value);
};

// src: PC_PDB_2019 0x14031d180
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const BGSLocalizedString* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSFixedStringCS_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_TESLevItem(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_TESLevItem(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor

// @f4 0x14031d2f0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESLevItem_BGSLocalizedString_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString(table);
    }
}

// @f4 0x14031d430  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_TESLevItem_BGSLocalizedString_ctor {

void BSFixedStringCS_ctor_2(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_TESLevItem_BGSLocalizedString_ctor(RefCountedHolder* self, const RefCountedHolder* aKey, const RefPtr* aValue)
{
    self->unk00 = aKey->unk00;
    BSFixedStringCS_ctor_2(&self->unk08, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESLevItem_BGSLocalizedString_ctor

// @f4 0x14031d460  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_TESLevItem {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_TESLevItem(Result* self, uint64_t apNext, uint64_t* aKey, void* aValue)
{
    self->unk00 = *aKey;
    BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, aValue);
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_TESLevItem

// @f4 0x14031d4d0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESLevItem_56_ctor {
class TESLevItem;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevItem, 56>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(56, this);
}
}   // namespace ns_ConcreteFormFactory_TESLevItem_56_ctor

// @f4 0x14031d580  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESLevItem_BGSLocalizedString {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor_TESLevItem_BGSLocalizedString(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_TESLevItem_BGSLocalizedString(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_TESLevItem_BGSLocalizedString(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedStringCS_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESLevItem_BGSLocalizedString

// @f4 0x14031d6c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESLevItem_56_dtor {
class TESLevItem;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(56);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESLevItem_56_dtor

// @f4 0x14031d734
namespace ns_TESLevItem_vector_deleting_dtor {
struct TESLevItemPrimaryBase {
    virtual ~TESLevItemPrimaryBase();
    char pad[0x60];
};

struct TESLevItemSecondaryBase {
    virtual ~TESLevItemSecondaryBase();
};

class TESLevItem : public TESLevItemPrimaryBase, public TESLevItemSecondaryBase {
public:
    // src: RTTI 0x14031d734
    virtual ~TESLevItem();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESLevItem>();
}   // namespace ns_TESLevItem_vector_deleting_dtor

// @f4 0x14031d740
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESLevItem_BGSLocalizedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESLevItem_BGSLocalizedString(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESLevItem_BGSLocalizedString

// @f4 0x14031d7b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESLevItem_56_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevItem, 56>* ConcreteFormFactory_TESLevItem_56_scalar_deleting_dtor(ConcreteFormFactory<TESLevItem, 56>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESLevItem_56_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031d820
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLevItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESLevItem, 56>* ConcreteObjectFormFactory_TESLevItem_56_18_1_scalar_deleting_dtor(ConcreteFormFactory<TESLevItem, 56>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLevItem, 56>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031d890
namespace ns_TESLevItem_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESLevItem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESLevItem_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESLevItem_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESLevItem_scalar_deleting_dtor

// @f4 0x14031d8f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESLevItem_BGSLocalizedString {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>: one slot of the hash table.
struct TESLevItemBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESLevItemBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>>
struct TESLevItemBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESLevItem_BGSLocalizedString(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESLevItemBGSLocalizedStringEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESLevItem_BGSLocalizedString(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(TESLevItemBGSLocalizedStringEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESLevItem_BGSLocalizedString

// @f4 0x14031d940  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_TESLevItem {
struct DataNode
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedStringCS_ctor_2(uint64_t* field, uint64_t value, const uint64_t* source);

void BSTScatterTableKernel_ConstructEntry_TESLevItem(DataNode* apEntry, uint64_t apNext, const uint64_t* aKey, uint64_t aValue)
{
    if (apEntry)
    {
        apEntry->unknown000 = *aKey;
        BSFixedStringCS_ctor_2(&apEntry->unknown008, aValue, aKey);
        apEntry->unknown010 = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESLevItem

// @f4 0x14031da10  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESLevItem_BGSLocalizedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESLevItem_BGSLocalizedString(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESLevItem_BGSLocalizedString

// @f4 0x14031da80  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESLevItem_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TESLevItem_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TESLevItem_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESLevItem_2

// @f4 0x14031dae0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESLevItem {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedStringCS_operator_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_TESLevItem(HashTable* table, uint64_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedStringCS_operator_assign(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESLevItem

// @f4 0x14031db80  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESLevItem_56_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLevItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x38);
}
}   // namespace ns_ConcreteFormFactory_TESLevItem_56_GetFormID

// @f4 0x14031db90  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESLevItem_56_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESLevItem_56_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESLevItem_56_GetFormName

// @f4 0x14031dba0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString {
// BSTScatterTableEntry<TESLevItem*, BGSLocalizedString>: one slot of the hash table.
struct TESLevItemBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESLevItemBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys TESLevItem* and values BGSLocalizedString: the counts of a hash table.
struct TESLevItemBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLevItemBGSLocalizedStringEntry* BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString(TESLevItemBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLevItemBGSLocalizedStringEntry* TESLevItemBGSLocalizedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString(TESLevItemBGSLocalizedStringEntry* apTable)
{
    TESLevItemBGSLocalizedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString

// @f4 0x14031dc00  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLevItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_GetObjectCategory

// @f4 0x14031dc10  shared/formcomponents/TESForm.h:233
void* ConcreteObjectFormFactory_TESLevItem_56_18_1_GetObjectName(void** block)
{
    return block[1];
}

// @f4 0x14031dc20  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESLevItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESLevItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x12);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLevItem_56_18_1_GetObjectType

// @f4 0x14031dc30  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESLevItem_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESLevItem_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESLevItem_Hash

// @f4 0x14031dcc0  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_TESLevItem_BGSLocalizedString()
{
}

// @f4 0x14031dcd0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESLevItem_BGSLocalizedString_QKey(void* self) { return self; }

// @f4 0x14031dce0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESLevItem_BGSLocalizedString(void* self) { return self; }

// @f4 0x14031dcf0  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESLevItem_BGSLocalizedString[];

void* BSTScatterTableKernel_QTerminatorAddr_TESLevItem_BGSLocalizedString()
{
    return BSTScatterTableKernel_deadbeef_TESLevItem_BGSLocalizedString;
}

// @f4 0x14031dd00  bscore/BSTScatterTable.h:1616
// Returns the address of a field at offset 8. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_TESLevItem_BGSLocalizedString_QValue(void* self)
{
    return (char*)self + 8;
}

// @f4 0x14031dd10  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESLevItem_BGSLocalizedString {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESLevItem_BGSLocalizedString(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESLevItem_BGSLocalizedString

// @f4 0x14031dd20  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031de30  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESLevItem_BGSLocalizedString {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESLevItem_BGSLocalizedString(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESLevItem_BGSLocalizedString

// @f4 0x14031de80  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESLevItem_BGSLocalizedString {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESLevItem_BGSLocalizedString(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESLevItem_BGSLocalizedString

// @f4 0x14031dea0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESLevItem_BGSLocalizedString {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, const void* value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(void* self, void* buckets, uint32_t hash, const void* key, void* found);

// The owner's bucket array lives at offset 0x20.
struct KeyedTable { char pad[0x20]; void* buckets; };

// BSTScatterTableBase_RemoveImpl_TESLevItem_BGSLocalizedString: hash the key's id, then remove the matching entry.
// Parameters are opaque pointers: typed struct parameters make MSVC home them
// and shift the home-space slots for `found`, saved rbx and `hash`.
bool BSTScatterTableBase_RemoveImpl_TESLevItem_BGSLocalizedString(void* self, const void* aKey) {
    uint32_t hash;
    bool found;
    BSCRC32_GenerateCRC_uint64(&hash, *(const void* const*)aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESLevItem_BGSLocalizedString(self, ((KeyedTable*)self)->buckets, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESLevItem_BGSLocalizedString

// @f4 0x14031df00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_TESLevItem_BGSLocalizedString(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x14031e050  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_TESLevItem_BGSLocalizedString_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_TESLevItem_BGSLocalizedString();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESLevItem_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x1429c3fc0  shared/tesforms/objects/TESLevItem.cpp:28
namespace ns_init_TESLevItem_iLevItemLevelDifferenceMax {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESLevItem_iLevItemLevelDifferenceMax[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESLevItem_iLevItemLevelDifferenceMax();
int atexit_atonexit(void (*callback)());

// src: string iLevItemLevelDifferenceMax; registers the game setting and its exit handler.
int RegisterILevItemLevelDifferenceMax() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESLevItem_iLevItemLevelDifferenceMax);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESLevItem_iLevItemLevelDifferenceMax);
}
}   // namespace ns_init_TESLevItem_iLevItemLevelDifferenceMax

// @f4 0x1429c4020  shared/tesforms/objects/TESLevItem.cpp:23
namespace ns_init_AllOverrideNamesMap {
extern uint8_t atexit_AllOverrideNamesMap;
void* atexit_atonexit(void*);

void* init_AllOverrideNamesMap(void) {
    return atexit_atonexit(&atexit_AllOverrideNamesMap);
}
}   // namespace ns_init_AllOverrideNamesMap

// @f4 0x1429c4030  shared/tesforms/objects/TESLevItem.cpp:20
namespace ns_init_sLeveledItemFactory {
extern void* sLeveledItemFactory;
extern void* ConcreteObjectFormFactory_TESLevItem_56_18_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLeveledItemFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLeveledItemFactory()
{
	IFormFactory_RegisterFormFactory(0x38, &sLeveledItemFactory);
	sLeveledItemFactory = ConcreteObjectFormFactory_TESLevItem_56_18_1_vftable;
	atexit_atonexit(atexit_sLeveledItemFactory);
}
}   // namespace ns_init_sLeveledItemFactory

// @f4 0x142b641d0
namespace ns_atexit_TESLevItem_iLevItemLevelDifferenceMax {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iLevItemLevelDifferenceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESLevItem_iLevItemLevelDifferenceMax;

void SettingDestructor_iLevItemLevelDifferenceMax()
{
    TESLevItem_iLevItemLevelDifferenceMax = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESLevItem_iLevItemLevelDifferenceMax);

    Setting_dtor(&TESLevItem_iLevItemLevelDifferenceMax);
}
}   // namespace ns_atexit_TESLevItem_iLevItemLevelDifferenceMax

// @f4 0x142b64210
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllOverrideNamesMap_at_8;
void BSTScatterTableBase_dtor_TESLevItem_BGSLocalizedString(void *object);

void atexit_AllOverrideNamesMap() { BSTScatterTableBase_dtor_TESLevItem_BGSLocalizedString(&AllOverrideNamesMap_at_8); }
