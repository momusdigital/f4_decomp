// Functions of game/interface/PipboyQuestData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140c35e90  game/interface/PipboyQuestData.cpp:356
class BSFixedString {
public:
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};
class BSFixedStringCS {
public:
  explicit BSFixedStringCS(const char *);
  ~BSFixedStringCS();
  const char *data;
};

class PipboyValue {
public:
  PipboyValue(unsigned __int64 parent);
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
class PipboyObject : public PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
  char elementsAndTracking[0x80-sizeof(PipboyValue)];
};

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

static inline void *AllocateValue(unsigned __int64 size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}
static inline void FreeBlock(void *mem) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(mem, false);
}

struct BSString {
  char *data;
  unsigned short length;
  unsigned short capacity;
  BSString() : data(0), length(0), capacity(0) {}
  BSString(const char *text);
  ~BSString() {
    if (data) {
      FreeBlock(data);
      data = 0;
    }
  }
};
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *self, char const *apString,
                          unsigned __int64 auiMaxLen);
inline BSString::BSString(const char *text) : data(0), length(0), capacity(0) {
  BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0);
}

struct TESFullName {
  virtual void v0();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void v5();
  virtual void v6();
  virtual void GetFullNameLength();
  virtual const char *GetFullName() const;
};

class TESQuest {
public:
    char formState[0x14];
    unsigned formID;
    char formData[0x28-0x18];
    TESFullName fullName;
    char questState[0x50-0x30];
    unsigned uiCurrentInstanceID;
    char questRecords[0xe8-0x54];
    BSFixedString editorID;
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority, ucQuestType;
    bool GetActive() const;
    bool IsCompleted() const { return (static_cast<unsigned char>(usFlags >> 1) & 1) != 0; }
};
class BGSQuestObjective {
public:
    void *displayText;
    TESQuest *pOwningQuest;
};
class BGSInstancedQuestObjective {
public:
    BGSQuestObjective *pObjective;
    unsigned uiInstanceID;
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Objectives : BSTArrayHeapAllocator, BSTArrayBase {
    Objectives() { BSTArrayHeapAllocator_ctor(this); BSTArrayBase_ctor(this); }
};
struct QuestKey {
    TESQuest *quest;
    unsigned __int64 instance;
    QuestKey(TESQuest *q, unsigned __int64 id) : quest(q), instance(id) {}
    QuestKey(const QuestKey &other) : quest(other.quest), instance(other.instance) {}
};
extern QuestKey PipboyQuestData_MiscQuestKeySC;
static inline QuestKey GetKey(const BGSInstancedQuestObjective &objective) {
    TESQuest *quest = objective.pObjective->pOwningQuest;
    return quest && quest->ucQuestType == 6 ? PipboyQuestData_MiscQuestKeySC : QuestKey(quest, objective.uiInstanceID);
}
struct PreviousValueHandler {};
struct ObjectiveMap;
extern void BSCRC32_GenerateCRC(unsigned &aiCRC, const void *apData, unsigned aiByteCount, unsigned aInitialValue);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(ObjectiveMap *, void *table, unsigned hash, const QuestKey &key, Objectives *const &value, PreviousValueHandler &handler);
extern void BSTScatterTableBase_Rehash_BGSInstancedQuestObjective(ObjectiveMap *);
struct ObjectiveMap {
    unsigned flags, capacity, freeCount, lastFree;
    void *sentinel, *allocator, *entries;
    __forceinline void Set(QuestKey storedKey, Objectives *const &value) {
        unsigned crc;
        BSCRC32_GenerateCRC(crc, &storedKey, sizeof(storedKey), 0);
        unsigned hash = crc;
        PreviousValueHandler handler;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTTuple_TESQuest_PipboyQuestData(this, entries, hash, storedKey, value, handler))
            BSTScatterTableBase_Rehash_BGSInstancedQuestObjective(this);
    }
};
extern PipboyObject &PipboyArray_CreateElement_PipboyObject(PipboyArray *self);
extern void BGSQuestInstanceText_ParseString(BSString &aInOutText, const TESQuest *apQuest, unsigned auiInstanceID);
extern void *PipboyObject_CreateMember_BSFixedStringCS(PipboyObject *, const BSFixedString &, const BSFixedStringCS &);
extern void *PipboyObject_CreateMember_BSFixedString(PipboyObject *, const BSFixedString &, const BSFixedString &);
extern void PipboyObject_AddMember(PipboyObject *, const BSFixedString &, PipboyValue *);
extern void *PipboyObject_CreateMember_unsigned_int(PipboyObject *, const BSFixedString &, const unsigned &);
extern void TESQuest_GetJournalTextForInstance(const TESQuest *, BSString &, unsigned);
extern BSFixedString PipboyQuestData_TextKeySC, PipboyQuestData_SWFFileKeySC, PipboyQuestData_FormIDKeySC, PipboyQuestData_InstanceKeySC;
extern BSFixedString PipboyQuestData_ActiveKeySC, PipboyQuestData_EnableKeySC, PipboyQuestData_TypeKeySC, PipboyQuestData_ObjectiveArrayKeySC, PipboyQuestData_SortValKeySC, PipboyQuestData_DescriptionKeySC;
extern const char str_empty[];
template<class T> static __forceinline void AddPrimitive(PipboyObject &owner, const BSFixedString &name, T value) {
    void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<T>));
    PipboyPrimitiveValue<T> *member = mem ? new (mem) PipboyPrimitiveValue<T>(&owner, value) : 0;
    PipboyObject_AddMember(&owner, name, member);
}
class PipboyQuestData {
    char dataGroup[0xa8];
    unsigned uiSortIndex;
    PipboyArray &rQuestArray;
    struct { void *base; ObjectiveMap kernel; } ObjectivesByQuest;
    void PopulateObjectivesData(int aiQuestId, unsigned aiInstanceId, PipboyArray *apObjectiveArray);
    PipboyObject *GenerateStandardQuest(const BGSInstancedQuestObjective *apQuestObjective);
};

// src: PC_PDB_2019 0x140c35e90
PipboyObject *PipboyQuestData::GenerateStandardQuest(const BGSInstancedQuestObjective *apQuestObjective) {
    TESQuest *quest = apQuestObjective->pObjective->pOwningQuest;
    void *storage = AllocateValue(sizeof(Objectives));
    Objectives *list = storage ? new (storage) Objectives : 0;
    ObjectivesByQuest.kernel.Set(GetKey(*apQuestObjective), list);
    PipboyObject &object = PipboyArray_CreateElement_PipboyObject(&rQuestArray);
    BSString strquestTitle(quest->fullName.GetFullName());
    BGSQuestInstanceText_ParseString(strquestTitle, quest, apQuestObjective->uiInstanceID);
    PipboyObject_CreateMember_BSFixedStringCS(&object, PipboyQuestData_TextKeySC, BSFixedStringCS(strquestTitle.data ? strquestTitle.data : str_empty));
    PipboyObject_CreateMember_BSFixedString(&object, PipboyQuestData_SWFFileKeySC, BSFixedString(quest->editorID));
    AddPrimitive(object, PipboyQuestData_FormIDKeySC, quest->formID);
    AddPrimitive(object, PipboyQuestData_InstanceKeySC, apQuestObjective->uiInstanceID);
    AddPrimitive(object, PipboyQuestData_ActiveKeySC, quest->GetActive() && quest->uiCurrentInstanceID == apQuestObjective->uiInstanceID);
    AddPrimitive(object, PipboyQuestData_EnableKeySC, !quest->IsCompleted() && quest->uiCurrentInstanceID == apQuestObjective->uiInstanceID);
    AddPrimitive(object, PipboyQuestData_TypeKeySC, static_cast<unsigned>(quest->ucQuestType));
    PipboyObject_CreateMember_unsigned_int(&object, PipboyQuestData_SortValKeySC, uiSortIndex);
    --uiSortIndex;
    BSString strquestDesc;
    TESQuest_GetJournalTextForInstance(quest, strquestDesc, apQuestObjective->uiInstanceID);
    PipboyObject_CreateMember_BSFixedStringCS(&object, PipboyQuestData_DescriptionKeySC, BSFixedStringCS(strquestDesc.data ? strquestDesc.data : str_empty));
    void *mem = AllocateValue(sizeof(PipboyArray));
    PipboyArray *objectives = mem ? new (mem) PipboyArray(&object) : 0;
    PipboyObject_AddMember(&object, PipboyQuestData_ObjectiveArrayKeySC, objectives);
    PopulateObjectivesData(quest->formID, apQuestObjective->uiInstanceID, objectives);
    return &object;
}
