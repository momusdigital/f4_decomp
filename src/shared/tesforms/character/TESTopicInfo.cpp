// Functions of shared/tesforms/character/TESTopicInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <new>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BucketNode.h"
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/RefPtr.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTArray_inst.h"
#include "shared/BGSLocalizedString.h"
#include "BSTSingletonImplicit.h"
#include "shared/TESCondition.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSScene.h"
#include "types/TESConditionItem.h"
#include "Actor.h"
#include "types/TESTopicInfo.h"
#include "types/TESResponse.h"
#include "types/ResponseListWrapper.h"
#include "types/BSFixedStringCS.h"
#include "types/TESTopic.h"
#include "types/FORM.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/ScrapHeap.h"
#include "types/TOPIC_INFO_SCENEDATA.h"
#include "types/TOPIC_INFO_DATA.h"
#include "enums/BSContainer.h"
#include "enums/CHARISMA_CHALLENGE_DIFFICULTY.h"
#include "enums/CHARISMA_CHALLENGE_SUCCESS.h"

// @f4 0x14061ef80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTopicInfo_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESTopicInfo_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESTopicInfo_lambda_3917b636_operator_call

// @f4 0x14061efd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopicInfo_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESTopicInfo_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESTopicInfo_lambda_4b841932_operator_call

// @f4 0x14061f040  bsmain/Setting.h:704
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

int TESTopicInfo_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14061f0a0  bsmain/Setting.h:728
// TESTopicInfo_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t TESTopicInfo_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESTopicInfo_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14061f100  shared/tesforms/character/TESTopicInfo.cpp:480
namespace ns_ResponseListWrapper_ClearResponseList {
extern "C" void TESResponse_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;


extern "C" void ResponseListWrapper_ClearResponseList(ResponseListWrapper* self)
{
    TESResponse* node = self->pHead;
    if (node != nullptr) {
        TESResponse* next;
        do {
            next = node->pNext;
            TESResponse_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            node = next;
        } while (next != nullptr);
        self->pHead = next;
        return;
    }
    self->pHead = nullptr;
}
}   // namespace ns_ResponseListWrapper_ClearResponseList

// @f4 0x14061f310  shared/tesforms/character/TESTopicInfo.cpp:576
namespace ns_TESTopicInfo_ctor {
struct TESCondition
{
	char data[0x10];
};

struct TESTopicInfo
{
	void** pVtable;
	char pad08[0x30];
	TESCondition objConditions;
	unsigned __int64 m_ListResponses;
};
void TESForm_ctor(TESTopicInfo* apThis);
extern void* TESTopicInfo_vftable[];
void TESCondition_ctor(void* apThis);
void TESTopicInfo_InitializeData(TESTopicInfo* apThis);

TESTopicInfo* TESTopicInfo_ctor(TESTopicInfo* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = TESTopicInfo_vftable;
	TESCondition_ctor(&apThis->objConditions);
	apThis->m_ListResponses = 0;
	TESTopicInfo_InitializeData(apThis);
	return apThis;
}
}   // namespace ns_TESTopicInfo_ctor

// @f4 0x14061f350  shared/tesforms/character/TESTopicInfo.cpp:587
namespace ns_TESTopicInfo_dtor {
struct TESTopicInfo;
struct TopicForm {
  virtual void DeleteForm();
  char formFields[0x18];
};
class TESConditionItem;
struct TESCondition {
  TESConditionItem* pHead;
  void TESCondition_dtor();
};
class TESResponse;
struct ResponseListWrapper {
  TESResponse* pHead;
  void ResponseListWrapper_ClearResponseList();
};
class TESTopic;
class TESGlobal;
struct TESTopicInfo : TopicForm {
  TESTopic* topic;
  TESGlobal* sharedInfo;
  TESTopicInfo* responses;
  TESCondition conditions;
  void *data;
  ResponseListWrapper responseData;
  void ClearData();
  void ClearChildInfoSaidData();
  virtual ~TESTopicInfo();
};
extern void TESForm_dtor(TopicForm *);
extern void BSCRC32_GenerateCRC_uint64(unsigned *, TESTopicInfo *, unsigned);

template <class Value> struct TopicEntry {
  TESTopicInfo *key;
  Value value;
  TopicEntry *next;
};
struct TopicLinkPair {
  void *first, *second;
};
template <class Value> struct TopicMap {
  typedef TopicEntry<Value> Entry;
  unsigned flags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned hashKey(TESTopicInfo *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
  }
  Entry *bucket(unsigned hash) const {
    return entries + (size_t(capacity - 1) & hash);
  }
};
struct ErasePolicy {};
extern TopicMap<void *> AllPromptMap_at_8, AllSpeakerMap_at_8, AllQuestStageMap_at_8,
    AllGreetDistanceMap_at_8, AllSuccessChallengeMap_at_8;
extern TopicMap<TopicLinkPair> AllSceneListMap_at_8;
extern bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(TopicMap<void *> *, TopicEntry<void *> *, unsigned,
                          TESTopicInfo *const &, const ErasePolicy &);

// src: RTTI and the form's deleting destructor
TESTopicInfo::~TESTopicInfo() {
  ClearData();
  ClearChildInfoSaidData();
  {
    TESTopicInfo *key = this;
    unsigned hash;
    ErasePolicy policy;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(&AllPromptMap_at_8, AllPromptMap_at_8.entries, hash, key, policy);
  }

  {
    auto &table = AllSpeakerMap_at_8;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = AllSceneListMap_at_8;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = AllQuestStageMap_at_8;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = AllGreetDistanceMap_at_8;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }

  {
    auto &table = AllSuccessChallengeMap_at_8;
    unsigned hash = table.hashKey(this);
    if (table.entries) {
      auto *entry = table.bucket(hash);
      if (entry->next) {
        decltype(entry) previous = nullptr;
        do {
          if (entry->key == this) {
            auto *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }
  responseData.ResponseListWrapper_ClearResponseList();
  conditions.TESCondition_dtor();
  TESForm_dtor(this);
}
}   // namespace ns_TESTopicInfo_dtor

// @f4 0x14061f6b0  shared/tesforms/character/TESTopicInfo.cpp:604
namespace ns_TESTopicInfo_KillSDM {
class TESTopicInfo {
public:
    static void KillSDM();
};

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct TOPIC_INFO_SCENEDATA { unsigned scene, phase; };
struct TOPIC_INFO_QUESTSTAGEDATA { unsigned quest, stage; };
enum CHARISMA_CHALLENGE_SUCCESS : unsigned;
typedef BSTArray<unsigned, BSTArrayHeapAllocator> ResponseArray;

extern void BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_BSContainer(void *, void *, bool);
extern void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString(TESTopicInfo const * const &, BGSLocalizedString const &);
extern void BSTScatterTableKernel_NoOpFunctor_TESActorBase(TESTopicInfo const * const &, TOPIC_INFO_SCENEDATA const &);
extern void BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA(TESTopicInfo const * const &, BSFixedString const &);
extern void BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA(TESTopicInfo const * const &, TOPIC_INFO_QUESTSTAGEDATA const &);
extern void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint(TESTopicInfo const * const &, ResponseArray * const &);
extern void BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS(TESTopicInfo const * const &, CHARISMA_CHALLENGE_SUCCESS const &);

template <class Pair> struct ScatterEntry {
  Pair value;
  ScatterEntry *next;
  void clear() {
    if (next) {
      value.visit();
      next = 0;
      value.destroy();
    }
  }
};
template <class Pair> struct ScatterTable {
  unsigned state;
  unsigned capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  const void *sentinel;
  void *allocator;
  ScatterEntry<Pair> *entries;
  typedef ScatterEntry<Pair> Entry;
  void releaseStorage() {
    freeMemory(entries);
    entries = 0;
    capacity = 0;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
  void destroyEntries() {
    Entry *entry = entries;
    for (unsigned remaining = capacity; remaining--; ++entry)
      entry->clear();
  }
  static void freeMemory(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
extern char AllGroupSaidMap_at_8[];
struct TopicLocalized {
  const TESTopicInfo *key;
  BGSLocalizedString data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString(key, data); }
  void destroy() { data.~BGSLocalizedString(); }
};
extern ScatterTable<TopicLocalized> AllPromptMap_at_8;
struct TopicScene {
  const TESTopicInfo *key;
  TOPIC_INFO_SCENEDATA data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_TESActorBase(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicScene> AllSpeakerMap_at_8;
struct TopicFixed {
  const TESTopicInfo *key;
  BSFixedString data;
  size_t storage;
  void visit() { BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicFixed> AllSceneListMap_at_8;
struct TopicQuestStage {
  const TESTopicInfo *key;
  TOPIC_INFO_QUESTSTAGEDATA data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicQuestStage> AllQuestStageMap_at_8;
struct TopicResponses {
  const TESTopicInfo *key;
  ResponseArray * data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicResponses> AllGreetDistanceMap_at_8;
struct TopicChallenge {
  const TESTopicInfo *key;
  CHARISMA_CHALLENGE_SUCCESS data;
  void visit() { BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS(key, data); }
  void destroy() {}
};
extern ScatterTable<TopicChallenge> AllSuccessChallengeMap_at_8;
// src: PC_PDB_2019 0x14061f6b0
void TESTopicInfo::KillSDM() {
    struct ResponseDeleter {} deleter;
    BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_BSContainer(AllGroupSaidMap_at_8, &deleter, true);
  if (AllPromptMap_at_8.entries) {
    AllPromptMap_at_8.destroyEntries();
    AllPromptMap_at_8.releaseStorage();
  } else {
    AllPromptMap_at_8.capacity = 0;
  }
  AllPromptMap_at_8.resetFreeSlots();
  if (AllSpeakerMap_at_8.entries) {
    AllSpeakerMap_at_8.destroyEntries();
    AllSpeakerMap_at_8.releaseStorage();
  } else {
    AllSpeakerMap_at_8.capacity = 0;
  }
  AllSpeakerMap_at_8.resetFreeSlots();
  if (AllSceneListMap_at_8.entries) {
    AllSceneListMap_at_8.destroyEntries();
    AllSceneListMap_at_8.releaseStorage();
  } else {
    AllSceneListMap_at_8.capacity = 0;
  }
  AllSceneListMap_at_8.resetFreeSlots();
  if (AllQuestStageMap_at_8.entries) {
    AllQuestStageMap_at_8.destroyEntries();
    AllQuestStageMap_at_8.releaseStorage();
  } else {
    AllQuestStageMap_at_8.capacity = 0;
  }
  AllQuestStageMap_at_8.resetFreeSlots();
  if (AllGreetDistanceMap_at_8.entries) {
    AllGreetDistanceMap_at_8.destroyEntries();
    AllGreetDistanceMap_at_8.releaseStorage();
  } else {
    AllGreetDistanceMap_at_8.capacity = 0;
  }
  AllGreetDistanceMap_at_8.resetFreeSlots();
  if (AllSuccessChallengeMap_at_8.entries) {
    AllSuccessChallengeMap_at_8.destroyEntries();
    AllSuccessChallengeMap_at_8.releaseStorage();
  } else {
    AllSuccessChallengeMap_at_8.capacity = 0;
  }
  AllSuccessChallengeMap_at_8.resetFreeSlots();
}
}   // namespace ns_TESTopicInfo_KillSDM

// @f4 0x1406203b0  shared/tesforms/character/TESTopicInfo.cpp:718
namespace ns_TESTopicInfo_InitItemImpl {
class TESFile;
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void InitItemImpl();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }
    bool IsDeleted() const { return (formFlags >> 6) & 1; }

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESQuest : public TESForm {
public:
    bool GetHasStage(unsigned short stage) const;
};

class TESTopic : public TESForm {
public:
    char dialogueData[0x20];
    TESQuest* pOwnerQuest;
};

class TESActorBase : public TESForm {};
class TESGlobal : public TESForm {};

class BGSDefaultObjectManager {
public:
    char precedingObjects[0x628];
    BGSSoundOutput* defaultDialogueOutput;
};


class TESCondition {
public:
    void InitItem(TESForm* owner);
    TESConditionItem* firstCondition;
};

class TESResponse {
public:
    void InitItem(TESForm* owner);
    void* responseData;
    TESResponse* next;
};

class ResponseListWrapper {
public:
    TESResponse* head;
};

struct TOPIC_INFO_DATA {
    enum Flag {
        kRandom = 0x0002,
        kRequiresPlayerActivation = 0x0008,
        kRandomEnd = 0x0020,
        kSoundOutputModel = 0x2000,
    };

    uint16_t flags;
    uint16_t resetHours;

    bool HasSoundOutputModel() const { return (flags >> 13) & 1; }
    bool IsInfoGroup() const { return (flags >> 8) & 1; }
    bool UsesRandomChildren() const { return (flags >> 9) & 1; }
    bool RequiresPlayerActivation() const { return (static_cast<uint8_t>(flags >> 3) & 1u) != 0; }

    static void SetFlag(uint16_t& flags, Flag flag, bool enabled) {
        flags = static_cast<uint16_t>(enabled ? flags | flag : flags & ~flag);
    }

    float GetResetHours() const { return resetHours * (1.0f / 65535.0f); }
    void SetResetHours(float hours) { resetHours = static_cast<uint16_t>(hours * 65535.0f); }
};

void SetDwordBitAt10Mask8(uint32_t* form, bool initialized);
int FormatTextBuffer(char* text, size_t capacity, const char* format, ...);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    const Entry* FindEntry(const Entry* storage, unsigned int hash, const Key& key) const {
        const Entry* match = nullptr;
        if (storage) {
            const Entry* entry = storage + ((capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return match;
    }

public:
    bool GetAt(const Key& key, Value& value) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* terminator;
    void* allocatorState;
    const Entry* entries;
};

class TESTopicInfo;
struct TopicInfoQuestStages {
    unsigned short start;
    unsigned short end;
};
extern BSTScatterTableBase<const TESTopicInfo*, TopicInfoQuestStages> AllQuestStageMap_at_8;
extern const unsigned short TESQuestStage_usInvalidStageIndexC;

class TESTopicInfo : public TESForm {
public:
    virtual void InitItemImpl();
    BGSSoundOutput* GetSoundOutputModel() const;
    void SetSoundOutputModel(BGSSoundOutput* model);
    TESTopicInfo* GetParentInfoGroup() const;
    void SetParentInfoGroup(TESTopicInfo* parent);
    TESActorBase* GetSpeaker() const;
    void SetSpeaker(TESActorBase* speaker);
    BGSScene* GetScene() const;
    void SetScene(BGSScene* scene);

private:
    TESQuest* GetOwnerQuest() const { return pParentTopic ? pParentTopic->pOwnerQuest : nullptr; }
    void GetQuestStages(unsigned short& start, unsigned short& end) const {
        TopicInfoQuestStages stages = { TESQuestStage_usInvalidStageIndexC, TESQuestStage_usInvalidStageIndexC };
        AllQuestStageMap_at_8.GetAt(this, stages);
        start = stages.start;
        end = stages.end;
    }

    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;
    ResponseListWrapper m_ListResponses;
};

// src: PC_PDB_2019 0x1406203b0
void TESTopicInfo::InitItemImpl() {
    if (IsInitialized())
        return;

    TESFile* file = GetFile(-1);
    uint32_t tmpID = 0;
    if (m_Data.HasSoundOutputModel()) {
        BGSSoundOutput* output = GetSoundOutputModel();
        if (output) {
            tmpID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(output));
            if (tmpID) {
                AddCompileIndex(tmpID, GetFile(-1));
                output = dynamic_cast<BGSSoundOutput*>(GetFormByNumericID(tmpID));
                if (!output) {
                    m_Data.flags &= static_cast<uint16_t>(~0x2000);
                    output = nullptr;
                }
            }
            SetSoundOutputModel(output);
        } else {
            SetSoundOutputModel(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultDialogueOutput);
        }
    }

    if (pDataInfo) {
        uint32_t dataInfoID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pDataInfo));
        AddCompileIndex(dataInfoID, file);
        TESForm* dataInfo = GetFormByNumericID(dataInfoID);
        if (dataInfo && dataInfo->formType == 0x4f) {
            pDataInfo = static_cast<TESTopicInfo*>(dataInfo);
        } else {
            pDataInfo = nullptr;
            char pinfotext[260];
            if (TESQuest* quest = GetOwnerQuest()) {
                const uint32_t questID = quest->formID;
                const uint32_t infoID = formID;
                const char* editorID = quest->GetFormEditorID();
                FormatTextBuffer(pinfotext, sizeof(pinfotext), "Info (%08X) in quest '%s' (%08X)",
                                 infoID, editorID, questID);
            } else {
                FormatTextBuffer(pinfotext, sizeof(pinfotext), "Info (%08X) in unknown quest", formID);
            }
        }
    }

    TESTopicInfo* parent = GetParentInfoGroup();
    if (parent) {
        uint32_t uitempint = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(parent));
        if (uitempint) {
            AddCompileIndex(uitempint, GetFile(-1));
            if (!(parent = dynamic_cast<TESTopicInfo*>(GetFormByNumericID(uitempint))))
                goto setParentGroup;
        }
        if (IsDeleted())
            parent = nullptr;
    setParentGroup:
        SetParentInfoGroup(parent);
        if (parent) {
            if (!parent->m_Data.IsInfoGroup()) {
                m_Data.SetResetHours(parent->m_Data.GetResetHours());
                pResetGlobal = parent->pResetGlobal;
            }
            if (parent->m_Data.UsesRandomChildren()) {
                uint16_t flags = m_Data.flags;
                TOPIC_INFO_DATA::SetFlag(flags, TOPIC_INFO_DATA::kRandomEnd, false);
                TOPIC_INFO_DATA::SetFlag(flags, TOPIC_INFO_DATA::kRandom, true);
                m_Data.flags = flags;
            }
            if (parent->m_Data.RequiresPlayerActivation())
                m_Data.flags |= TOPIC_INFO_DATA::kRequiresPlayerActivation;
        }
    }

    if (TESActorBase* speaker = GetSpeaker()) {
        uint32_t speakerID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(speaker));
        if (speakerID) {
            AddCompileIndex(speakerID, GetFile(-1));
            speaker = dynamic_cast<TESActorBase*>(GetFormByNumericID(speakerID));
        }
        SetSpeaker(speaker);
    }

    TESCondition* conditions = &objConditions;
    if (conditions)
        conditions->InitItem(this);
    for (TESResponse* response = m_ListResponses.head; response; response = response->next)
        response->InitItem(this);

    if (BGSScene* scene = GetScene()) {
        uint32_t sceneID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(scene));
        if (sceneID) {
            AddCompileIndex(sceneID, GetFile(-1));
            scene = dynamic_cast<BGSScene*>(GetFormByNumericID(sceneID));
        }
        SetScene(scene);
    }

    unsigned short startStage;
    unsigned short endStage;
    GetQuestStages(startStage, endStage);
    TESQuest* startQuest = GetOwnerQuest();
    if (startStage != TESQuestStage_usInvalidStageIndexC && startQuest)
        startQuest->GetHasStage(startStage);
    TESQuest* endQuest = GetOwnerQuest();
    if (endStage != TESQuestStage_usInvalidStageIndexC && endQuest)
        endQuest->GetHasStage(endStage);

    if (!parent || parent->m_Data.IsInfoGroup() || !parent->IsInitialized()) {
        if (TESGlobal* resetGlobal = pResetGlobal) {
            uint32_t resetID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(resetGlobal));
            if (resetID) {
                AddCompileIndex(resetID, GetFile(-1));
                resetGlobal = dynamic_cast<TESGlobal*>(GetFormByNumericID(resetID));
            }
            pResetGlobal = resetGlobal;
        }
    }
    SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(static_cast<TESForm*>(this)), true);
}
}   // namespace ns_TESTopicInfo_InitItemImpl

// @f4 0x1406208b0  shared/tesforms/character/TESTopicInfo.cpp:617
namespace ns_TESTopicInfo_InitializeData {
extern "C" void TESTopicInfo_SetPrompt(void* self, void* a);
extern "C" void TESTopicInfo_SetSpeaker(void* self, uint32_t a);
extern "C" void TESTopicInfo_SetScene(void* self, uint32_t a);
extern "C" void TESTopicInfo_SetGreetDistance(void* self, uint32_t a);
extern "C" void TESTopicInfo_SetQuestStages(void* self, uint16_t a, uint16_t b);
extern "C" char str_empty;
extern "C" uint16_t TESQuestStage_usInvalidStageIndexC;

struct TESTopicInfo {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
    uint8_t unk1b[5];
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    uint64_t pDataInfo;
    uint8_t unk38[8];
    uint64_t unk40;
};

extern "C" void TESTopicInfo_InitializeData(TESTopicInfo* self)
{
    self->unk40 = 0x1ffffULL;
    self->cFormType = 0x4f;
    self->pParentTopic = 0;
    self->pResetGlobal = 0;
    self->pDataInfo = 0;
    TESTopicInfo_SetPrompt(self, &str_empty);
    TESTopicInfo_SetSpeaker(self, 0);
    TESTopicInfo_SetScene(self, 0);
    TESTopicInfo_SetGreetDistance(self, 0);
    uint16_t dx = TESQuestStage_usInvalidStageIndexC;
    TESTopicInfo_SetQuestStages(self, dx, dx);
}
}   // namespace ns_TESTopicInfo_InitializeData

// @f4 0x140620920  shared/tesforms/character/TESTopicInfo.cpp:649
namespace ns_TESTopicInfo_ClearData {
class TESTopicInfo;
class TESGlobal;
extern void TESTopic_RemoveTopicInfo(TESTopic *, TESTopicInfo *);
extern void TESCondition_ClearAllConditionItems(TESCondition *);
extern void ResponseListWrapper_ClearResponseList(ResponseListWrapper *);
extern void TESTopicInfo_SetGreetDistance(TESTopicInfo *, unsigned);
extern void TESTopicInfo_SetQuestStages(TESTopicInfo *, unsigned short, unsigned short);
extern unsigned short TESQuestStage_usInvalidStageIndexC;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);

template <class T> struct TopicTable {
  struct Entry {
    const TESTopicInfo *key;
    T value;
    Entry *next;
  };
  unsigned allocator, capacity, freeCount, freeOffset;
  Entry *sentinel;
  unsigned __int64 allocatorState;
  Entry *entries;
  void MoveEntry(Entry *entry, Entry *next) {
    entry->next = 0;
    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
    next->next = 0;
  }

  void RemoveTail(Entry *entry, Entry *prev) {
    if (prev)
      prev->next = sentinel;
    entry->next = 0;
  }

  Entry *GetBucket(unsigned hash) const {
    return entries + (hash & (capacity - 1));
  }
};
enum CHARISMA_CHALLENGE_DIFFICULTY { ChallengeNone };
extern TopicTable<unsigned> AllForcedREFAliasMap_at_8;
extern TopicTable<CHARISMA_CHALLENGE_DIFFICULTY> AllSpeechChallengeMap_at_8;
extern TopicTable<TESTopicInfo *> AllParentInfoGroupMap_at_8;
extern TopicTable<BSFixedString> AllOverrideFilenameMap_at_8;
extern bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(TopicTable<BSFixedString> *,
                          TopicTable<BSFixedString>::Entry *, unsigned,
                          const TESTopicInfo *const &, AlwaysMatchFunctor &);
class TESFileArray;
class TESTopicInfo {
public:
  virtual void ClearData();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned __int64 formTypeData;
  TESTopic *pParentTopic;
  TESGlobal *pResetGlobal;
  TESTopicInfo *pDataInfo;
  TESCondition objConditions;
  unsigned short iInfoIndex;
  unsigned char ucSubtitlePriority;
  bool bSaidOnce;
  unsigned m_Data;
  ResponseListWrapper m_ListResponses;
  bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
};

// src: PC_PDB_2019 0x140620920
void TESTopicInfo::ClearData() {
  if (!IsTemporary()) {
    if (iInfoIndex != 0xffff && pParentTopic)
      TESTopic_RemoveTopicInfo(pParentTopic, this);
    TESCondition_ClearAllConditionItems(&objConditions);
    ResponseListWrapper_ClearResponseList(&m_ListResponses);
    TESTopicInfo_SetGreetDistance(this, 0);
    TESTopicInfo_SetQuestStages(this, TESQuestStage_usInvalidStageIndexC, TESQuestStage_usInvalidStageIndexC);
  }
  {
    typedef TopicTable<unsigned>::Entry Entry;
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (AllForcedREFAliasMap_at_8.entries) {
      Entry *entry = AllForcedREFAliasMap_at_8.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == AllForcedREFAliasMap_at_8.sentinel) {
              AllForcedREFAliasMap_at_8.RemoveTail(entry, prev);
            } else {
              AllForcedREFAliasMap_at_8.MoveEntry(entry, next);
            }
            ++AllForcedREFAliasMap_at_8.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != AllForcedREFAliasMap_at_8.sentinel);
      }
    }
  }
  {
    typedef TopicTable<CHARISMA_CHALLENGE_DIFFICULTY>::Entry Entry;
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (AllSpeechChallengeMap_at_8.entries) {
      Entry *entry = AllSpeechChallengeMap_at_8.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == AllSpeechChallengeMap_at_8.sentinel) {
              AllSpeechChallengeMap_at_8.RemoveTail(entry, prev);
            } else {
              AllSpeechChallengeMap_at_8.MoveEntry(entry, next);
            }
            ++AllSpeechChallengeMap_at_8.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != AllSpeechChallengeMap_at_8.sentinel);
      }
    }
  }
  {
    typedef TopicTable<TESTopicInfo *>::Entry Entry;
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(this), 0);
    if (AllParentInfoGroupMap_at_8.entries) {
      Entry *entry = AllParentInfoGroupMap_at_8.GetBucket(hash);
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == this) {
            Entry *next = entry->next;
            if (next == AllParentInfoGroupMap_at_8.sentinel) {
              AllParentInfoGroupMap_at_8.RemoveTail(entry, prev);
            } else {
              AllParentInfoGroupMap_at_8.MoveEntry(entry, next);
            }
            ++AllParentInfoGroupMap_at_8.freeCount;
            break;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != AllParentInfoGroupMap_at_8.sentinel);
      }
    }
  }
  {
    const TESTopicInfo *key = this;
    unsigned hash;
    AlwaysMatchFunctor match;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(&AllOverrideFilenameMap_at_8, AllOverrideFilenameMap_at_8.entries, hash, key, match);
  }
}
}   // namespace ns_TESTopicInfo_ClearData

// @f4 0x140620b90  shared/tesforms/character/TESTopicInfo.cpp:683
namespace ns_TESTopicInfo_RemoveInfoFromTopic {
class TESTopic;
class TESTopicInfo;
extern "C" void TESTopic_RemoveTopicInfo(void* rcx, void* rdx);

extern "C" void TESTopicInfo_RemoveInfoFromTopic(TESTopicInfo* rcx, TESTopic* apTopic)
{
    if (apTopic != nullptr)
    {
        TESTopic_RemoveTopicInfo(apTopic, rcx);
    }
}
}   // namespace ns_TESTopicInfo_RemoveInfoFromTopic

// @f4 0x140620bb0  shared/tesforms/character/TESTopicInfo.cpp:935
namespace ns_TESTopicInfo_SetAltered {
struct TESTopic;
typedef void (*TopicStateSetter)(TESTopic*, bool);

struct TESTopic
{
    const void* const* dispatch;
};

class TESFileArray;
struct TESTopicInfo
{
    const void* dispatch;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    TESTopic* pParentTopic;

    void TESTopicInfo_SetAltered(bool enabled);
};

void TESForm_SetAltered(TESTopicInfo* info, bool enabled);

void TESTopicInfo::TESTopicInfo_SetAltered(bool abVal)
{
    const uint32_t flags = iFormFlags;
    const bool isTemporary = (flags >> 14) & 1;
    if (!isTemporary && abVal)
    {
        const bool initialized = (flags >> 3) & 1;
        if (initialized && pParentTopic)
        {
            TESTopic* topic = pParentTopic;
            const size_t stateSetterSlot = 41;
            reinterpret_cast<TopicStateSetter>(topic->dispatch[stateSetterSlot])(topic, true);
        }
    }
    return TESForm_SetAltered(this, abVal);
}
}   // namespace ns_TESTopicInfo_SetAltered

// @f4 0x140620cb0  shared/tesforms/character/TESTopicInfo.cpp:1027
namespace ns_TESTopicInfo_CreateGroupData {
uint64_t TESForm_GetFormByNumericID(uint32_t);

extern uint32_t formEnumString_80_iFormString;
extern uint32_t formEnumString_2_iFormString;


struct FORM_GROUP {
    uint8_t unknown0[8];
    uint32_t GroupData_flags;
    uint32_t GroupData_iFormID;
};

void TESTopicInfo_CreateGroupData(TESTopicInfo* self, FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!(reinterpret_cast<uintptr_t>(apOutGroupFORM) == 0)) {
        apOutGroupFORM->form = 0;
        if (!(reinterpret_cast<uintptr_t>(apParentGroup) == 0)) {
            const uint64_t value401 = reinterpret_cast<uint64_t>(self->pParentTopic);
            if (!(value401 == 0)) {
                const uint32_t value491 = apParentGroup->GroupData_iFormID;
                if (!(value491 == 0)) {
                    if (!(value491 != 10)) {
                        const uint32_t value621 = apParentGroup->GroupData_flags;
                        const uint64_t callResult661 = TESForm_GetFormByNumericID(value621);
                        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value401 + 0x40);
                        if (!(callResult661 != value711)) {
                            const uint32_t value771 = formEnumString_2_iFormString;
                            apOutGroupFORM->iFormID = 7;
                            apOutGroupFORM->form = value771;
                            const uint32_t value921 = *reinterpret_cast<const uint32_t*>(value401 + 0x14);
                            apOutGroupFORM->length = 0;
                            apOutGroupFORM->iVersionControl = 0;
                            apOutGroupFORM->flags = value921;
                        }
                    }
                } else {
                    const uint32_t value1201 = formEnumString_80_iFormString;
                    const uint32_t value1261 = apParentGroup->GroupData_flags;
                    if (!(value1261 != value1201)) {
                        const uint32_t value1321 = formEnumString_2_iFormString;
                        apOutGroupFORM->iFormID = 10;
                        apOutGroupFORM->form = value1321;
                        const uint64_t value1471 = *reinterpret_cast<const uint64_t*>(value401 + 0x40);
                        const uint32_t value1511 = *reinterpret_cast<const uint32_t*>(value1471 + 0x14);
                        apOutGroupFORM->length = 0;
                        apOutGroupFORM->iVersionControl = 0;
                        apOutGroupFORM->flags = value1511;
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESTopicInfo_CreateGroupData

// @f4 0x140620d70  shared/tesforms/character/TESTopicInfo.cpp:1100
namespace ns_TESTopicInfo_GetFormDetailedString {
// src: RTTI .?AVTESTopicInfo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESTopicInfo {
public:
    virtual void GetFormDetailedString();  // vtable slot 26
};

// Does nothing in this class.
void TESTopicInfo::GetFormDetailedString()
{
}
}   // namespace ns_TESTopicInfo_GetFormDetailedString

// @f4 0x140620d80  shared/tesforms/character/TESTopicInfo.cpp:1150
struct TESTopicInfo_GetTopicType_Info
{
    uint32_t value;
    uint8_t  unk04[0x24];
};

extern TESTopicInfo_GetTopicType_Info pTopicSubtypeData_0_eType[];

struct TESTopicInfo_GetTopicType_Data
{
    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

// Reasoned: the table value for the data's type, 8 without data.
struct TESTopicInfo_GetTopicType_Object
{
    uint32_t TESTopicInfo_GetTopicType() const;

    uint8_t             unk00[0x20];
    TESTopicInfo_GetTopicType_Data* data; // 0x20
};

uint32_t TESTopicInfo_GetTopicType_Object::TESTopicInfo_GetTopicType() const
{
    if (data)
        return pTopicSubtypeData_0_eType[data->type].value;
    return 8;
}

// @f4 0x140620db0  shared/tesforms/character/TESTopicInfo.cpp:2009
namespace ns_TESTopicInfo_SetInfoIndex {
struct TESTopicInfo {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    uint64_t pDataInfo;
    uint64_t objConditions;
    uint16_t iInfoIndex;
    void SetInfoIndex(uint16_t value);
};

void TESTopicInfo::SetInfoIndex(uint16_t iIdx) {
    iInfoIndex = iIdx;
}
}   // namespace ns_TESTopicInfo_SetInfoIndex

// @f4 0x140620dc0  shared/tesforms/character/TESTopicInfo.cpp:2019
namespace ns_TESTopicInfo_GetInfoDisplayText {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (class name)
template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    // src: PC_PDB_2019 0x140043110 (this instantiation)
    uint64_t Allocate(uint64_t size, T*& data);
};

// src: PC_PDB_2019 (class name)
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    // src: PC_PDB_2019 0x140044040 (this instantiation)
    bool Set(const T* text, uint64_t maxLength)
    {
        uint64_t length = text ? strlen(text) : 0;
        uint64_t needed = maxLength ? maxLength + 1 : length + 1;
        T* oldData = data;
        if (needed > capacity) {
            uint64_t allocated = this->Allocate(needed, data);
            capacity = (uint16_t)(allocated <= 0xFFFF ? allocated : 0xFFFF);
            if (capacity < needed) {
                needed = capacity;
            }
        }
        if (needed <= length) {
            length = needed - 1;
        }
        if (data) {
            if (text) {
                if (capacity >= 1) {
                    uint64_t room = capacity < length ? capacity : length;
                    if (text + length > data && data + room > text) {
                        memmove_s(data, room, text, length);
                    } else {
                        memcpy_s(data, room, text, length);
                    }
                    data[length] = 0;
                    size = (uint16_t)(length <= 0xFFFF ? length : 0xFFFF);
                } else {
                    size = 0;
                }
            } else if (needed) {
                data[0] = 0;
                size = 0;
            } else {
                data = 0;
                size = 0;
                capacity = 0;
            }
            if (oldData != data && oldData) {
                MemoryManager::Instance().Deallocate(oldData, false);
            }
        }
        return length != 0;
    }

    // src: PC_PDB_2019 0x14006e150
    BSStringT& operator+=(const T* text);

    T* data;            // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 (class name)
class TESResponse
{
public:
    // src: PC_PDB_2019 0x1406123a0
    const char* GetResponseText() const;

    uint64_t ResponseText_StringData_pData;
    TESResponse* next;  // 08
};

// src: PC_PDB_2019 (class name)
class ResponseListWrapper
{
public:
    TESResponse* head;  // 00
};

// src: PC_PDB_2019 (class name)
class TESTopicInfo
{
public:
    // src: PC_PDB_2019 0x140620dc0
    void GetInfoDisplayText(BSString& text, bool firstOnly);

protected:
    // src: PC_PDB_2019 0x140623df0
    ResponseListWrapper* GetResponseList(ResponseListWrapper* buffer);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    TESTopicInfo* sharedInfo;       // 30  src: reasoned name
    uint64_t objConditions_pHead;
    uint64_t unk40;
    ResponseListWrapper responses;  // 48  src: reasoned name
};

extern const char str_empty_27[];

// src: PC_PDB_2019 0x140620dc0
void TESTopicInfo::GetInfoDisplayText(BSString& aString, bool abFirstOnly)
{
    aString.Set(0, 0);

    ResponseListWrapper* list = sharedInfo ? sharedInfo->GetResponseList(0) : &responses;
    if (sharedInfo) {
        TESTopicInfo* shared = sharedInfo;
        list = shared->sharedInfo ? shared->sharedInfo->GetResponseList(0) : &shared->responses;
        aString += "<<Shared>> ";
    }

    for (TESResponse* response = list->head; response; response = response->next) {
        aString += response->GetResponseText();
        if (response->next) {
            aString += str_empty_27;
        }
        if (abFirstOnly) {
            break;
        }
    }
}
}   // namespace ns_TESTopicInfo_GetInfoDisplayText

// @f4 0x140620f20  shared/tesforms/character/TESTopicInfo.cpp:1700
namespace ns_TESTopicInfo_CheckChildInfoSaid {
// The lock guarding the global map.
struct F20Lock {
    char unk00[0x08];  // 00
};

void BSReadWriteLock_LockForRead(F20Lock* lock) throw();   // locks for reading
void BSReadWriteLock_UnlockRead(F20Lock* lock) throw();   // unlocks for reading

// Holds a read lock while in scope.
struct F20ReadLocker {
    F20Lock* lock;

    explicit F20ReadLocker(F20Lock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~F20ReadLocker()
    {
        BSReadWriteLock_UnlockRead(lock);
    }
};

// A list of ids.
struct F20IdList {
    uint32_t* data;        // 00
    char unk08[0x08];      // 08
    uint32_t size;         // 10
};

// One entry of the global map (24 bytes): its form, its id list and the chain link.
struct F20Entry {
    const void* key;       // 00
    F20IdList* ids;        // 08
    F20Entry* next;        // 10
};

// A form as this code reads it: flags at +0x10 and +0x44.
struct TESTopicInfo {
    char unk00[0x10];      // 00
    uint32_t iFormFlags;        // 10
    char unk14[0x30];      // 14
    uint16_t m_Data_usFlags;    // 44
};

// What is looked for: its id at +0x14.
struct F20Item {
    char unk00[0x14];      // 00
    uint32_t id;           // 14
};

extern F20Lock InfoMapLock;       // the map's lock
extern uint32_t AllGroupSaidMap_uiSize;      // the map's capacity
extern F20Entry* AllGroupSaidMap_pTerminator;     // the map's sentinel
extern F20Entry* AllGroupSaidMap_pTable;     // the map's entries

void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed) throw();  // hashes a key

// The id list filed for a form.
__forceinline bool F20Lookup(const TESTopicInfo* form, F20IdList*& ids)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, form, 0);
    F20Entry* found = NULL;
    F20Entry* entries = AllGroupSaidMap_pTable;
    if (entries) {
        F20Entry* entry = &entries[hash & (AllGroupSaidMap_uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == form) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != AllGroupSaidMap_pTerminator);
        }
    }
    const bool hasEntry = found != NULL;
    if (hasEntry) {
        ids = found->ids;
    }
    return hasEntry;
}

inline bool F20Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

inline bool F20Clear16(uint16_t flags, int bit)
{
    return ~(flags >> bit) & 1;
}

// src: reasoned name (whether a form lists an item; the real name is not known yet).
// For a form with flag 6 set and flag 11 of its second flags clear: whether the id list filed for it (under the
// map's read lock) holds the item's id.
bool TESTopicInfo_CheckChildInfoSaid(TESTopicInfo* form, F20Item* arInfo)
{
    bool result = false;
    if (F20Bit(form->iFormFlags, 6) && F20Clear16(form->m_Data_usFlags, 11)) {
        F20ReadLocker locker(&InfoMapLock);
        F20IdList* ids;
        if (F20Lookup(form, ids) && ids) {
            const uint32_t size = ids->size;
            const uint32_t id = arInfo->id;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
                if (ids->data[i] == id) {
                    index = i;
                }
            }
            result = index != 0xFFFFFFFF;
        }
    }
    return result;
}
}   // namespace ns_TESTopicInfo_CheckChildInfoSaid

// @f4 0x140621210  shared/tesforms/character/TESTopicInfo.cpp:1740
namespace ns_TESTopicInfo_ClearChildInfoSaidData {
extern void BSCRC32_GenerateCRC_uint64(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    static void operator delete(void* p) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), p, false);
    }
};


template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key K;
    typedef typename Traits::Value V;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    unsigned int traits, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    static unsigned int Hash(const K& key) {
        unsigned int hash;
        BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key, 0);
        return hash;
    }
    template <class Previous> bool SetAt(Entry* apTable, unsigned int auiHashValue, const K& aKey, const V& aValue, Previous& arPreviousValueHandler) throw();
    __forceinline bool find(const K& key, Entry*& found) const {
        unsigned int hash = Hash(key);
        found = 0;
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found != 0;
    }
    __forceinline bool GetAt(const K& key, V& value) const {
        Entry* entry;
        bool found = find(key, entry);
        if (found)
            value = entry->value;
        return found;
    }
    __forceinline bool RemoveAt(const K& key) {
        unsigned int hash = Hash(key);
        if (entries) {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry->next) {
                Entry* prev = 0;
                do {
                    if (entry->key == key) {
                        Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++freeCount;
                        return true;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
        return false;
    }
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    void Rehash() throw();

public:
    __forceinline void SetAt(typename Traits::Key key, typename Traits::Value value) {

        unsigned int hash = Kernel::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(this->entries, hash, key, value, previous))
            Rehash();
    }
};

class TESTopicInfo;
typedef BSTArray<unsigned int, BSTArrayHeapAllocator> InfoIDArray;
typedef BSTScatterTableEntry<const TESTopicInfo*, InfoIDArray*, BSTScatterTableDefaultKVStorage> InfoSaidEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<const TESTopicInfo*, InfoIDArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>, BSTScatterTableHeapAllocator<InfoSaidEntry>, 8> > InfoSaidMap;

extern BSReadWriteLock InfoMapLock;
extern InfoSaidMap AllGroupSaidMap_at_8;

class TESTopicInfo {
public:
    void* vtable;
    char formBase[8];
    unsigned int formFlags;
    unsigned int formID;
    char topicData[0x44 - 0x18];
    struct {
        unsigned short flags, timeUntilReset;
    } m_Data;

    unsigned int GetFormID() const { return formID; }
    bool IsGroup() const { return (formFlags >> 6) & 1; }
    bool CanRepeatChildren() const { return ((~(m_Data.flags >> 11)) & 1) != 0; }
    void ClearChildInfoSaidData();
};

// src: PC_PDB_2019 0x140621210
void TESTopicInfo::ClearChildInfoSaidData() {
    if (IsGroup()) {
        BSAutoWriteLock lock(&InfoMapLock);
        InfoIDArray* parray;
        if (AllGroupSaidMap_at_8.GetAt(this, parray)) {
            AllGroupSaidMap_at_8.RemoveAt(this);
            delete parray;
        }
    }
}
}   // namespace ns_TESTopicInfo_ClearChildInfoSaidData

// @f4 0x1406213c0  shared/tesforms/character/TESTopicInfo.cpp:1955
namespace ns_TESTopicInfo_SetHasPlayerHeardAlready {
struct TESTopicInfo {
    void* vtable;
    uint8_t unk08[0x3C];
    uint16_t m_Data_usFlags;
};

extern "C" void TESTopicInfo_SetHasPlayerHeardAlready(TESTopicInfo* self, bool abVal)
{
    void** vt = *reinterpret_cast<void***>(self);
    if (abVal) {
        reinterpret_cast<void(__fastcall*)(TESTopicInfo*, uint32_t)>(vt[0x68 / 8])(self, 0x40000000U);
        self->m_Data_usFlags |= 0x4000U;
    } else {
        reinterpret_cast<void(__fastcall*)(TESTopicInfo*, uint32_t)>(vt[0x70 / 8])(self, 0x40000000U);
        self->m_Data_usFlags &= 0xBFFFU;
    }
}
}   // namespace ns_TESTopicInfo_SetHasPlayerHeardAlready

// @f4 0x140621400  shared/tesforms/character/TESTopicInfo.cpp:122
namespace ns_TESTopicInfo_GetParentInfoGroup {
class TESTopicInfo;
extern BSReadWriteLock InfoMapLock;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

struct MapEntry {
    const void* key;
    void* value;
    MapEntry* next;
};

extern uint32_t AllParentInfoGroupMap_uiSize;
extern MapEntry* AllParentInfoGroupMap_pTerminator;
extern MapEntry* AllParentInfoGroupMap_pTable;
// Lookup result: the matching entry, or null.
struct MapIterator {
    MapEntry* entry;
    MapIterator(MapEntry* e) : entry(e) {}
};
inline MapIterator FindEntry(const void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    MapEntry* found = 0;
    if (AllParentInfoGroupMap_pTable) {
        MapEntry* e = &AllParentInfoGroupMap_pTable[hash & (AllParentInfoGroupMap_uiSize - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != AllParentInfoGroupMap_pTerminator);
        }
    }
    return MapIterator(found);
}
// Returns the value mapped to key in the global lock-guarded map, or null.
void* TESTopicInfo_GetParentInfoGroup(const TESTopicInfo* key)
{
    const void* lookup = key;
    BSReadWriteLock_LockForRead(&InfoMapLock);
    void* result = 0;
    MapIterator it = FindEntry(lookup);
    if (it.entry)
        result = it.entry->value;
    BSReadWriteLock_UnlockRead(&InfoMapLock);
    return result;
}
}   // namespace ns_TESTopicInfo_GetParentInfoGroup

// @f4 0x1406214a0  shared/tesforms/character/TESTopicInfo.cpp:135
namespace ns_TESTopicInfo_SetParentInfoGroup {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


class TESTopicInfo;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, TESTopicInfo*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TESTopicInfo*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> AllParentInfoGroupMap_at_8;        // TESTopicInfo -> parent info group

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetParentInfoGroup(TESTopicInfo* apGroup);
};

// src: PC_PDB_2019 0x1406214a0
void TESTopicInfo::SetParentInfoGroup(TESTopicInfo* apGroup)
{
    InfoMapLock.LockForWrite();
    if (apGroup)
        AllParentInfoGroupMap_at_8.SetAt(this, apGroup);
    else
        AllParentInfoGroupMap_at_8.Remove(this);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetParentInfoGroup

// @f4 0x140621620  shared/tesforms/character/TESTopicInfo.cpp:147
namespace ns_TESTopicInfo_GetOverrideFilename {
class BSFixedString
{
public:
    void BSFixedString_ctor();
    void BSFixedString_dtor();
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& rhs);
    unsigned int QLength() const;
    const char* QString() const;
    const char* data;
};

class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
    volatile unsigned int uiWriterThread;
    volatile long iLock;
};

void BSCRC32_GenerateCRC_uint64(unsigned int& crc, unsigned __int64 key, unsigned int seed);

class TESTopicInfo;

struct OverrideEntry
{
    const TESTopicInfo* key;
    BSFixedString value;
    OverrideEntry* next;
};

extern BSReadWriteLock InfoMapLock;
extern unsigned int AllOverrideFilenameMap_uiSize;
extern OverrideEntry* AllOverrideFilenameMap_pTerminator;
extern OverrideEntry* AllOverrideFilenameMap_pTable;

__forceinline OverrideEntry* FindEntry(const TESTopicInfo* const& key)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)key, 0);
    OverrideEntry* pResult = 0;
    if (AllOverrideFilenameMap_pTable)
    {
        OverrideEntry* e = &AllOverrideFilenameMap_pTable[crc & (AllOverrideFilenameMap_uiSize - 1)];
        if (e && e->next != pResult)
        {
            do
            {
                if (e->key == key)
                {
                    pResult = e;
                    break;
                }
                e = e->next;
            } while (e && e != AllOverrideFilenameMap_pTerminator);
        }
    }
    return pResult;
}

__forceinline bool GetAt(const TESTopicInfo* const& key, BSFixedString& value)
{
    OverrideEntry* pEntry = FindEntry(key);
    bool bResult = pEntry != 0;
    if (bResult)
        value.BSFixedString_operator_assign(pEntry->value);
    return bResult;
}

class TESTopicInfo
{
public:
    const char* GetOverrideFilename() const;
    unsigned char pad[0x50];
};

// src: PC_PDB_2019 0x140621620
const char* TESTopicInfo::GetOverrideFilename() const
{
    InfoMapLock.BSReadWriteLock_LockForRead();
    const char* filename = 0;
    BSFixedString str;
    str.BSFixedString_ctor();
    if (GetAt(this, str))
    {
        if (str.QLength())
            filename = str.QString();
    }
    str.BSFixedString_dtor();
    InfoMapLock.BSReadWriteLock_UnlockRead();
    return filename;
}
}   // namespace ns_TESTopicInfo_GetOverrideFilename

// @f4 0x140621710  shared/tesforms/character/TESTopicInfo.cpp:161
namespace ns_TESTopicInfo_SetOverrideFilename {
class TESTopicInfo;
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

extern unsigned char AllOverrideFilenameMap_at_8[];
extern unsigned char InfoMapLock[];
extern void* AllOverrideFilenameMap_pTable;
void* BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(void*, void*, int, void*, void*);
unsigned char BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void* BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(void*);
void* BSCRC32_GenerateCRC_uint64(void*, void*, int);
void* BSReadWriteLock_LockForWrite(void*, void*);
void BSReadWriteLock_UnlockWrite(void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_dtor(void*);

void TESTopicInfo_SetOverrideFilename(TESTopicInfo* apThis, Object* apFilename)
{
    BSReadWriteLock_LockForWrite(InfoMapLock, apFilename);
    {
        unsigned char tmp[16];
        void* tmp2;
        int tmp3;
        char tmp4;
        if (apFilename != 0 && apFilename->m0 != 0)
        {
            tmp2 = apThis;
            void* result2 = BSFixedString_ctor_char(tmp, apFilename);
            BSCRC32_GenerateCRC_uint64(&tmp3, apThis, 0);
            int value4 = tmp3;
            unsigned char result4 = BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(AllOverrideFilenameMap_at_8, AllOverrideFilenameMap_pTable, tmp3, &tmp2, result2, &tmp4);
            if (result4 == 0)
            {
                unsigned char result6;
                do
                {
                    BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(AllOverrideFilenameMap_at_8);
                    result6 = BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(AllOverrideFilenameMap_at_8, AllOverrideFilenameMap_pTable, value4, &tmp2, result2, &tmp4);
                } while (result6 == 0);
            }
            BSFixedString_dtor(tmp);
        }
        else
        {
            tmp2 = apThis;
            BSCRC32_GenerateCRC_uint64(&tmp3, apThis, 0);
            BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(AllOverrideFilenameMap_at_8, AllOverrideFilenameMap_pTable, tmp3, &tmp2, &tmp4);
        }
    }
    BSReadWriteLock_UnlockWrite(InfoMapLock);
}
}   // namespace ns_TESTopicInfo_SetOverrideFilename

// @f4 0x1406218e0  shared/tesforms/character/TESTopicInfo.cpp:185
namespace ns_TESTopicInfo_SetForcedAlias {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> AllForcedREFAliasMap_at_8;        // TESTopicInfo -> forced alias

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetForcedAlias(uint32_t auiAliasID);
};

// src: PC_PDB_2019 0x1406218e0
void TESTopicInfo::SetForcedAlias(uint32_t auiAliasID)
{
    InfoMapLock.LockForWrite();
    if (auiAliasID == (uint32_t)-1)
        AllForcedREFAliasMap_at_8.Remove(this);
    else
        AllForcedREFAliasMap_at_8.SetAt(this, auiAliasID);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetForcedAlias

// @f4 0x140621b00  shared/tesforms/character/TESTopicInfo.cpp:208
namespace ns_TESTopicInfo_SetChallengeLevel {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_DIFFICULTY
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_DIFFICULTY, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_DIFFICULTY,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> AllSpeechChallengeMap_at_8;        // TESTopicInfo -> challenge level

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel);
};

// src: PC_PDB_2019 0x140621b00
void TESTopicInfo::SetChallengeLevel(CHARISMA_CHALLENGE_DIFFICULTY aueLevel)
{
    InfoMapLock.LockForWrite();
    if (aueLevel == CC_CHALLENGE_NONE)
        AllSpeechChallengeMap_at_8.Remove(this);
    else
        AllSpeechChallengeMap_at_8.SetAt(this, aueLevel);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetChallengeLevel

// @f4 0x140621c80  shared/tesforms/character/TESTopicInfo.cpp:219
// Returns the current state value.  src: reasoned name
extern "C" int TESTopicInfo_GetChallengeLevel(void);

// Reports whether the state value is in the small range.
// src: reasoned name
bool TESTopicInfo_IsRepeatableSpeechChallenge()
{
    int result = TESTopicInfo_GetChallengeLevel();
    bool flag = false;
    switch (result)
    {
    case 5:
    case 6:
    case 7:
        flag = true;
        break;
    }
    return flag;
}

// @f4 0x140621d50  shared/tesforms/character/TESTopicInfo.cpp:248
namespace ns_TESTopicInfo_SetSuccessLevel {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_DIFFICULTY
{
};

// src: PC_PDB_2019
enum CHARISMA_CHALLENGE_SUCCESS
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> AllSuccessChallengeMap_at_8;        // TESTopicInfo -> speech challenge success level

// src: PC_PDB_2019
class PlayerCharacter
{
public:
    void AddRepeatableSpeechChallengeTopicInfo(const TESTopicInfo* apInfo);
};

extern PlayerCharacter* pPlayer_2;  // the player

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel);
    CHARISMA_CHALLENGE_DIFFICULTY GetChallengeLevel() const;
};

// src: PC_PDB_2019 0x140621d50
void TESTopicInfo::SetSuccessLevel(CHARISMA_CHALLENGE_SUCCESS aueLevel)
{
    InfoMapLock.LockForWrite();
    if (aueLevel == CC_SUCCESS_NONE) {
        AllSuccessChallengeMap_at_8.Remove(this);
    } else {
        switch (GetChallengeLevel()) {
        case 5:
        case 6:
        case 7:
            pPlayer_2->AddRepeatableSpeechChallengeTopicInfo(this);
            break;
        }
        AllSuccessChallengeMap_at_8.SetAt(this, aueLevel);
    }
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetSuccessLevel

// @f4 0x140621ff0  shared/tesforms/character/TESTopicInfo.cpp:290
namespace ns_TESTopicInfo_SetPrompt {
// Globals used by TESTopicInfo::SetPrompt. // src: PDB 1.10.155
extern "C" unsigned char AllPromptMap_at_8[];
extern "C" unsigned __int64 AllPromptMap_pTable;
extern "C" unsigned char InfoMapLock[];

// BSReadWriteLock::LockForWrite / UnlockWrite.
void __fastcall BSReadWriteLock_LockForWrite(void* lock);
void __fastcall BSReadWriteLock_UnlockWrite(void* lock);

// BGSLocalizedString construction and fixed-string destruction.
struct BGSLocalizedString
{
    const void* StringData;
};
BGSLocalizedString* __fastcall BGSLocalizedString_ctor_char(BGSLocalizedString* dst, const char* src);
void __fastcall BSFixedStringCS_dtor(const void* str);

// BSCRC32::GenerateCRC writes the CRC of the key into the first argument.
void __fastcall BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 key, unsigned int seed);

char __fastcall BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(void* base, void* table, unsigned int crc,
                              const void** key, const BGSLocalizedString* value,
                              NoOpPreviousValueFunctor* previous);
void __fastcall BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(void* base);
void __fastcall BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(void* base, void* table, unsigned int crc,
                              const void** key, AlwaysMatchFunctor* match);

// TESTopicInfo::SetPrompt // src: PDB 1.10.155
void __fastcall TESTopicInfo_SetPrompt(TESTopicInfo* thisPtr, const char* apPrompt)
{
    BSReadWriteLock_LockForWrite(InfoMapLock);

    if (apPrompt != nullptr && *apPrompt != 0)
    {
        BGSLocalizedString value;
        const void* key = thisPtr;
        BGSLocalizedString* storedValue = BGSLocalizedString_ctor_char(&value, apPrompt);
        unsigned int crc;
        BSCRC32_GenerateCRC_uint64(&crc, (unsigned __int64)thisPtr, 0);
        unsigned int hashedCrc = crc;

        NoOpPreviousValueFunctor previous;
        while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(AllPromptMap_at_8, (void*)AllPromptMap_pTable, hashedCrc,
                              &key, storedValue, &previous))
        {
            BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(AllPromptMap_at_8);
        }

        BSFixedStringCS_dtor(&value.StringData);
    }
    else
    {
        const void* key = thisPtr;
        unsigned int crc;
        BSCRC32_GenerateCRC_uint64(&crc, (unsigned __int64)thisPtr, 0);

        AlwaysMatchFunctor match;
        BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(AllPromptMap_at_8, (void*)AllPromptMap_pTable, crc, &key, &match);
    }

    BSReadWriteLock_UnlockWrite(InfoMapLock);
}
}   // namespace ns_TESTopicInfo_SetPrompt

// @f4 0x140622120  shared/tesforms/character/TESTopicInfo.cpp:305
namespace ns_TESTopicInfo_HasPrompt {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint8_t padc[0x4];
    Entry* next;
};

extern unsigned char InfoMapLock[];
extern Entry* AllPromptMap_pTable;
extern uint32_t AllPromptMap_uiSize;
extern Entry* AllPromptMap_pTerminator;

extern "C" void BSReadWriteLock_LockForRead(void*);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);
extern "C" void BSReadWriteLock_UnlockRead(void*);
extern "C" uint64_t TESTopicInfo_GetParentInfoGroup(uint64_t);
extern "C" bool TESTopicInfo_HasPrompt(uint64_t);

struct Owner {
    bool Lookup() const;
};

bool Owner::Lookup() const
{
    uint64_t key = (uint64_t)this;
    BSReadWriteLock_LockForRead(InfoMapLock);

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    Entry* found = 0;
    Entry* table = AllPromptMap_pTable;
    if (table) {
        Entry* e = table + (uint64_t)((AllPromptMap_uiSize - 1) & hash);
        if (e && e->next) {
            Entry* sentinel = AllPromptMap_pTerminator;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }

    bool result = found != 0;
    if (!result) {
        uint64_t parent = TESTopicInfo_GetParentInfoGroup(key);
        if (parent) {
            result = TESTopicInfo_HasPrompt(parent);
        }
    }

    BSReadWriteLock_UnlockRead(InfoMapLock);
    return result;
}
}   // namespace ns_TESTopicInfo_HasPrompt

// @f4 0x140622280  shared/tesforms/character/TESTopicInfo.cpp:339
namespace ns_TESTopicInfo_SetSpeaker {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


class TESActorBase;

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, TESActorBase*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TESActorBase*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> AllSpeakerMap_at_8;        // TESTopicInfo -> speaker

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSpeaker(TESActorBase* apActor);
};

// src: PC_PDB_2019 0x140622280
void TESTopicInfo::SetSpeaker(TESActorBase* apActor)
{
    InfoMapLock.LockForWrite();
    if (!apActor)
        AllSpeakerMap_at_8.Remove(this);
    else
        AllSpeakerMap_at_8.SetAt(this, apActor);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetSpeaker

// @f4 0x1406224a0  shared/tesforms/character/TESTopicInfo.cpp:368
namespace ns_TESTopicInfo_SetGreetDistance {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<OverrideTraits> AllGreetDistanceMap_at_8;        // TESTopicInfo -> greet distance

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetGreetDistance(uint32_t auiDistance);
};

// src: PC_PDB_2019 0x1406224a0
void TESTopicInfo::SetGreetDistance(uint32_t auiDistance)
{
    InfoMapLock.LockForWrite();
    if (auiDistance == 0)
        AllGreetDistanceMap_at_8.Remove(this);
    else
        AllGreetDistanceMap_at_8.SetAt(this, auiDistance);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetGreetDistance

// @f4 0x140622620  shared/tesforms/character/TESTopicInfo.cpp:383
namespace ns_TESTopicInfo_GetScene {
class TESTopicInfo;


extern void BSCRC32_GenerateCRC_uint64(uint32_t& outCrc, uint64_t value, uint32_t seed);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

extern BSReadWriteLock InfoMapLock;

struct SceneData {
    BGSScene* scene;
    uint64_t phaseInfo;
};

struct SceneMapEntry {
    const TESTopicInfo* key;
    SceneData value;
    SceneMapEntry* next;
};

struct SceneMap {
    uint32_t pad0;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    SceneMapEntry* sentinel;
    void* allocator;
    SceneMapEntry* entries;

    SceneMapEntry* FindEntry(const TESTopicInfo* const& key) const {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) return nullptr;
        SceneMapEntry* entry = &entries[hash & (size - 1)];
        if (!entry || !entry->next) return nullptr;
        SceneMapEntry* found = nullptr;
        do {
            if (entry->key == key) { found = entry; break; }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    bool FindAt(const TESTopicInfo* const& key, SceneData& outValue) const {
        SceneMapEntry* found = FindEntry(key);
        if (found) { outValue = found->value; return true; }
        return false;
    }
};

extern SceneMap AllSceneListMap_at_8;

class TESTopicInfo {
public:
    uint8_t pad[80];
    // src: PC_PDB_2019 0x140622620
    BGSScene* GetScene() const;
};

BGSScene* TESTopicInfo::GetScene() const {
    BSReadWriteLock_LockForRead(&InfoMapLock);
    SceneData scenedata;
    scenedata.scene = nullptr;
    const TESTopicInfo* self = this;
    AllSceneListMap_at_8.FindAt(self, scenedata);
    BSReadWriteLock_UnlockRead(&InfoMapLock);
    return scenedata.scene;
}
}   // namespace ns_TESTopicInfo_GetScene

// @f4 0x1406226d0  shared/tesforms/character/TESTopicInfo.cpp:397
namespace ns_TESTopicInfo_GetSceneStartPhaseIndex {

class TESTopicInfo {
public:
    unsigned int GetSceneStartPhaseIndex() const;
};


namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int initial);
}

struct TOPIC_INFO_SCENEDATA {
    BGSScene* scene;
    unsigned int phaseIndex;
};

template <class Key, class Value> class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* FindEntry(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = nullptr;
        if (table) {
            const Entry* entry = table + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        const Entry* entry = FindEntry(entries, hash, key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    unsigned int bookkeeping;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
    Entry* endEntry;
    Entry* entries;
};

extern BSReadWriteLock InfoMapLock;
extern BSTScatterTableBase<const TESTopicInfo*, TOPIC_INFO_SCENEDATA> AllSceneListMap_at_8;

// src: PC_PDB_2019 0x1406226d0
unsigned int TESTopicInfo::GetSceneStartPhaseIndex() const
{
    InfoMapLock.LockForRead();
    TOPIC_INFO_SCENEDATA scenedata;
    scenedata.phaseIndex = 0;
    AllSceneListMap_at_8.GetAt(this, scenedata);
    InfoMapLock.UnlockRead();
    return scenedata.phaseIndex;
}
}   // namespace ns_TESTopicInfo_GetSceneStartPhaseIndex

// @f4 0x140622780  shared/tesforms/character/TESTopicInfo.cpp:411
namespace ns_TESTopicInfo_SetScene {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

// src: PC_PDB_2019 (layout from the code)
struct TOPIC_INFO_SCENEDATA
{
    BGSScene* pScene;           // 00
    uint32_t uiPhaseIndex;      // 08
};

typedef BSTScatterTableTraits<const TESTopicInfo*, TOPIC_INFO_SCENEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TOPIC_INFO_SCENEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SceneDataTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<SceneDataTraits> AllSceneListMap_at_8;       // TESTopicInfo -> scene data

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetScene(BGSScene* apScene);
};

// src: PC_PDB_2019 0x140622780
void TESTopicInfo::SetScene(BGSScene* apScene)
{
    InfoMapLock.LockForWrite();
    if (!apScene) {
        AllSceneListMap_at_8.Remove(this);
    } else {
        TOPIC_INFO_SCENEDATA scenedata;
        scenedata.uiPhaseIndex = 0;
        AllSceneListMap_at_8.GetAt(this, scenedata);
        scenedata.pScene = apScene;
        AllSceneListMap_at_8.SetAt(this, scenedata);
    }
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetScene

// @f4 0x140622970  shared/tesforms/character/TESTopicInfo.cpp:433
namespace ns_TESTopicInfo_SetSceneStartPhase {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

// src: PC_PDB_2019 (layout from the code)
struct TOPIC_INFO_SCENEDATA
{
    BGSScene* pScene;           // 00
    uint32_t uiPhaseIndex;      // 08
};

typedef BSTScatterTableTraits<const TESTopicInfo*, TOPIC_INFO_SCENEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TOPIC_INFO_SCENEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SceneDataTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<SceneDataTraits> AllSceneListMap_at_8;       // TESTopicInfo -> scene data

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSceneStartPhase(BGSScene* apScene, const char* acName, uint32_t auiIndex);
};

// src: PC_PDB_2019 0x140622970
void TESTopicInfo::SetSceneStartPhase(BGSScene* apScene, const char* acName, uint32_t auiIndex)
{
    InfoMapLock.LockForWrite();
    TOPIC_INFO_SCENEDATA scenedata;
    AllSceneListMap_at_8.GetAt(this, scenedata);
    scenedata.pScene = apScene;
    scenedata.uiPhaseIndex = auiIndex;
    AllSceneListMap_at_8.SetAt(this, scenedata);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetSceneStartPhase

// @f4 0x140622ab0  shared/tesforms/character/TESTopicInfo.cpp:452
namespace ns_TESTopicInfo_SetScenePhaseIndex {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

// src: PC_PDB_2019 (layout from the code)
struct TOPIC_INFO_SCENEDATA
{
    TOPIC_INFO_SCENEDATA() : pScene(0) {}

    BGSScene* pScene;           // 00
    uint32_t uiPhaseIndex;      // 08
};

typedef BSTScatterTableTraits<const TESTopicInfo*, TOPIC_INFO_SCENEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, TOPIC_INFO_SCENEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    SceneDataTraits;

extern BSReadWriteLock InfoMapLock;                       // guards the TESTopicInfo override maps
extern BSTScatterTable<SceneDataTraits> AllSceneListMap_at_8;       // TESTopicInfo -> scene data

// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetScenePhaseIndex(uint32_t auiIndex);
};

// src: PC_PDB_2019 0x140622ab0
void TESTopicInfo::SetScenePhaseIndex(uint32_t auiIndex)
{
    InfoMapLock.LockForWrite();
    TOPIC_INFO_SCENEDATA scenedata;
    AllSceneListMap_at_8.GetAt(this, scenedata);
    scenedata.uiPhaseIndex = auiIndex;
    AllSceneListMap_at_8.SetAt(this, scenedata);
    InfoMapLock.UnlockWrite();
}
}   // namespace ns_TESTopicInfo_SetScenePhaseIndex

// @f4 0x140622bf0  shared/tesforms/character/TESTopicInfo.cpp:1609
namespace ns_TESTopicInfo_GetSoundOutputModel {
struct TESTopicInfo;

// One entry of the global form map (24 bytes): its form, value and chain link.
struct G2BF0Entry {
    const TESTopicInfo* key;   // 00
    void* value;            // 08
    G2BF0Entry* next;       // 10
};

// A form as this lookup reads it: its base form at +0x30 and flags at +0x44.
struct TESTopicInfo {
    char unk00[0x30];       // 00
    TESTopicInfo* pDataInfo;        // 30
    char unk38[0x0C];       // 38
    uint16_t m_Data_usFlags;         // 44 (bit 13: has an entry)
    void* GetSoundOutputModel();
};

extern uint32_t AllSoundOutput_uiSize;    // the map's capacity
extern G2BF0Entry* AllSoundOutput_pTerminator; // the map's sentinel
extern G2BF0Entry* AllSoundOutput_pTable; // the map's entries

void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

inline bool G2BF0Bit(uint16_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// The entry filed under a form, or NULL.
__forceinline G2BF0Entry* G2BF0Find(TESTopicInfo* const& key)
{
    G2BF0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    G2BF0Entry* entries = AllSoundOutput_pTable;
    if (entries) {
        G2BF0Entry* entry = &entries[hash & (AllSoundOutput_uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != AllSoundOutput_pTerminator);
        }
    }
    return found;
}

// src: reasoned name (a form's filed value; the real name is not known yet).
// The value filed for the form when it has one, else the one filed for its base form, else NULL.
void* TESTopicInfo::GetSoundOutputModel()
{
    void* value = NULL;
    if (G2BF0Bit(m_Data_usFlags, 13)) {
        G2BF0Entry* entry = G2BF0Find(this);
        if (entry) {
            value = entry->value;
        }
    } else if (pDataInfo && G2BF0Bit(pDataInfo->m_Data_usFlags, 13)) {
        G2BF0Entry* entry = G2BF0Find(pDataInfo);
        if (entry) {
            value = entry->value;
        }
    }
    return value;
}
}   // namespace ns_TESTopicInfo_GetSoundOutputModel

// @f4 0x140622d30  shared/tesforms/character/TESTopicInfo.cpp:1632
namespace ns_TESTopicInfo_SetSoundOutputModel {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class TESTopicInfo;

typedef BSTScatterTableTraits<const TESTopicInfo*, BGSSoundOutput*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, BGSSoundOutput*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    OverrideTraits;

extern BSTScatterTable<OverrideTraits> AllSoundOutput_at_8;        // topic info -> sound output model


// src: PC_PDB_2019
class TESTopicInfo
{
public:
    void SetSoundOutputModel(BGSSoundOutput* apOutputModel);

    uint8_t pad00[0x44];
    TOPIC_INFO_DATA m_Data;     // 44
};

// src: PC_PDB_2019 0x140622d30
void TESTopicInfo::SetSoundOutputModel(BGSSoundOutput* apOutputModel)
{
    const bool bhasModel = apOutputModel != 0;
    if (bhasModel)
        AllSoundOutput_at_8.SetAt(this, apOutputModel);
    else
        AllSoundOutput_at_8.Remove(this);
    if (bhasModel)
        m_Data.usFlags |= 0x2000;
    else
        m_Data.usFlags &= ~0x2000;
}
}   // namespace ns_TESTopicInfo_SetSoundOutputModel

// @f4 0x140622ec0  shared/tesforms/character/TESTopicInfo.cpp:1656
namespace ns_TESTopicInfo_GetQuestStages {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern const unsigned short TESQuestStage_usInvalidStageIndexC; // the "no stage" value (0xffff)

// Scatter-table hash map keyed by pointer (24-byte entries: key, value, next; a sentinel marks the chain end).
template <class Key, class Value> class BSTHashMap
{
public:
	struct Entry
	{
		Key key;
		Value value;
		Entry* pNext;
	};

	Entry* Find(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
		if (!pEntries)
			return 0;
		Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
		if (!pEntry || !pEntry->pNext)
			return 0;
		Entry* pResult = 0;
		do
		{
			if (pEntry->key == arKey)
			{
				pResult = pEntry;
				break;
			}
			pEntry = pEntry->pNext;
		} while (pEntry && pEntry != pSentinel);
		return pResult;
	}

	bool GetAt(const Key& arKey, Value& arValue) const
	{
		Entry* pEntry = Find(arKey);
		if (!pEntry)
			return false;
		arValue = pEntry->value;
		return true;
	}

	char pad00[0xc];
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	Entry* pSentinel;
	char pad20[0x8];
	Entry* pEntries;
};

class TESTopicInfo
{
public:
	struct QuestStageData
	{
		unsigned short usBeginStage;
		unsigned short usEndStage;
	};

	void GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const;
};

extern BSTHashMap<const TESTopicInfo*, TESTopicInfo::QuestStageData> AllQuestStageMap; // scene -> quest stage range

// src: PC_PDB_2019 0x140622ec0
void TESTopicInfo::GetQuestStages(unsigned short& arusBeginStage, unsigned short& arusEndStage) const
{
	QuestStageData kstageData;
	kstageData.usBeginStage = TESQuestStage_usInvalidStageIndexC;
	kstageData.usEndStage = TESQuestStage_usInvalidStageIndexC;
	AllQuestStageMap.GetAt(this, kstageData);
	arusBeginStage = kstageData.usBeginStage;
	arusEndStage = kstageData.usEndStage;
}
}   // namespace ns_TESTopicInfo_GetQuestStages

// @f4 0x140622f80  shared/tesforms/character/TESTopicInfo.cpp:1672
namespace ns_TESTopicInfo_SetQuestStages {
struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t gap;
    HashEntry* entries;
};

struct KeyPair
{
    uint16_t first;
    uint16_t second;
};

extern HashTable AllQuestStageMap_at_8;
extern uint16_t TESQuestStage_usInvalidStageIndexC;

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, uint64_t* key, KeyPair* pair, uint8_t* result);
extern void BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA(HashTable* table);

// Removes the entry for a key from a chained hash table when both values equal the default, otherwise inserts it.
void TESTopicInfo_SetQuestStages(uint64_t key, uint16_t first, uint16_t ausEndStage)
{
    if (first == TESQuestStage_usInvalidStageIndexC && ausEndStage == TESQuestStage_usInvalidStageIndexC) {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        HashEntry* entries = AllQuestStageMap_at_8.entries;
        if (entries) {
            HashEntry* entry = &entries[hash & (AllQuestStageMap_at_8.capacity - 1)];
            if (entry->next) {
                HashEntry* previous = 0;
                do {
                    if (entry->key == key) {
                        HashEntry* next = entry->next;
                        if (next == AllQuestStageMap_at_8.chainEnd) {
                            if (previous)
                                previous->next = AllQuestStageMap_at_8.chainEnd;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++AllQuestStageMap_at_8.freeCount;
                        return;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != AllQuestStageMap_at_8.chainEnd);
            }
        }
    } else {
        uint64_t keyCopy = key;
        KeyPair kstageData;
        kstageData.first = first;
        kstageData.second = ausEndStage;
        uint32_t hash;
        uint8_t result;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        uint32_t hashCopy = hash;
        if (!BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(&AllQuestStageMap_at_8, AllQuestStageMap_at_8.entries, hashCopy, &keyCopy, &kstageData, &result)) {
            do {
                BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA(&AllQuestStageMap_at_8);
            } while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(&AllQuestStageMap_at_8, AllQuestStageMap_at_8.entries, hashCopy, &keyCopy, &kstageData, &result));
        }
    }
}
}   // namespace ns_TESTopicInfo_SetQuestStages

// @f4 0x140623100  shared/tesforms/character/TESTopicInfo.cpp:1758
namespace ns_TESTopicInfo_CloneResponseList {
uint64_t ResponseListWrapper_CopyResponseList(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t TESTopicInfo_GetResponseList(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t TESTopicInfo_CloneResponseList(uint64_t self, uint64_t aResponseListWrapper, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value1 == 0)) {
        return TESTopicInfo_GetResponseList(value1, aResponseListWrapper, arg3, arg4);
    }
    if (!(aResponseListWrapper == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x48);
        return ResponseListWrapper_CopyResponseList(aResponseListWrapper, value2, arg3, arg4);
    }
    return aResponseListWrapper;
}
}   // namespace ns_TESTopicInfo_CloneResponseList

// @f4 0x140623130  shared/tesforms/character/TESTopicInfo.cpp:1574
// Reasoned: TESTopicInfo_CheckCondition_bool with a scratch output it does not use.
struct TESTopicInfo_CheckCondition_Object
{
    void* TESTopicInfo_CheckCondition_bool(uint32_t* scratch, void* a, void* b);
    void* TESTopicInfo_CheckCondition(void* a, void* b);
};

void* TESTopicInfo_CheckCondition_Object::TESTopicInfo_CheckCondition(void* a, void* b)
{
    uint32_t scratch;
    return TESTopicInfo_CheckCondition_bool(&scratch, a, b);
}

// @f4 0x140623150  shared/tesforms/character/TESTopicInfo.cpp:1581
namespace ns_TESTopicInfo_CheckCondition_bool {
struct ConditionCheckParams;
class TESForm
{
public:
    void* vtbl;
    char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    char pad1b[5];

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};


class TESCondition
{
public:
    TESConditionItem* pHead;
    bool IsTrue(struct ConditionCheckParams& arParams) const;
};

class TESQuest : public TESForm
{
public:
    char pad20[0x190 - 0x20];
    TESCondition objDialogueConditions;
};

class TESTopic : public TESForm
{
public:
    char pad20[0x32 - 0x20];
    unsigned short usSubtype;
    char pad34[0x40 - 0x34];
    TESQuest* pOwnerQuest;
};

struct ConditionCheckParams
{
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apQuest);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    TESQuest* pQuest;
    char pad18[0x64 - 0x18];
    bool bDispositionFailure;
    char pad65[0x70 - 0x65];
};

struct TOPIC_INFO_DATA
{
    unsigned short sFlags;
    unsigned short sResetHours;
    bool SayOnce() const { return ((sFlags >> 2) & 1) != 0; }
    bool PlayerActivated() const { return ((sFlags >> 3) & 1) != 0; }
};

class TESGlobal;
class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;
    TESGlobal* pResetGlobal;
    TESTopicInfo* pDataInfo;
    TESCondition objConditions;
    unsigned short iInfoIndex;
    unsigned char ucSubtitlePriority;
    bool bSaidOnce;
    TOPIC_INFO_DATA m_Data;

    bool CheckCondition(bool& abDispositionFailure, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);
};

// src: PC_PDB_2019 0x140623150
bool TESTopicInfo::CheckCondition(bool& abDispositionFailure, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    if (IsDeleted())
        return false;
    TOPIC_INFO_DATA& data = m_Data;
    if (data.SayOnce() && bSaidOnce)
        return false;
    Actor* pActor = apActionRef->cFormType == 0x41 ? static_cast<Actor*>(apActionRef) : 0;
    if (pActor && data.PlayerActivated() && !pActor->GetPlayerActivated())
        return false;

    bool bResult = false;
    ConditionCheckParams paramdata(apActionRef, apTargetRef, pParentTopic->pOwnerQuest);
    if (!paramdata.pQuest || pParentTopic->usSubtype == 0x11 || paramdata.pQuest->objDialogueConditions.IsTrue(paramdata))
        bResult = objConditions.IsTrue(paramdata);
    abDispositionFailure = paramdata.bDispositionFailure;
    return bResult;
}
}   // namespace ns_TESTopicInfo_CheckCondition_bool

// @f4 0x140623660  shared/tesforms/character/TESTopicInfo.cpp:1998


void TESTopicInfo::ResetSaidOnceFlags()
{
	bSaidOnce = 0;
	RemoveChange(0x80000000);
}

// @f4 0x140623960  shared/tesforms/character/TESTopicInfo.cpp:1185
namespace ns_TESTopicInfo_SaveGameStaticData {
class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(void* self, uint32_t count);
extern "C" void BSTScatterTableBase_ForEachImpl_TESTopicInfo(void* a, void* b);
extern "C" uint32_t AllSuccessChallengeMap_uiSize;
extern "C" uint32_t AllSuccessChallengeMap_uiFree;
extern "C" char AllSuccessChallengeMap_at_8;

extern "C" void TESTopicInfo_SaveGameStaticData(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t count = AllSuccessChallengeMap_uiSize - AllSuccessChallengeMap_uiFree;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
    void* p = &apSaveGameBuffer;
    BSTScatterTableBase_ForEachImpl_TESTopicInfo(&AllSuccessChallengeMap_at_8, &p);
}
}   // namespace ns_TESTopicInfo_SaveGameStaticData

// @f4 0x1406239a0  shared/tesforms/character/TESTopicInfo.cpp:1196
namespace ns_TESTopicInfo_LoadGameStaticData {
// src: PC_PDB_2019 0x1406239a0

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

enum CHARISMA_CHALLENGE_SUCCESS {
    CHARISMA_CHALLENGE_SUCCESS_NONE = -1
};

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};


class TESTopicInfo : public TESForm {
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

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
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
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

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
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

    Entry* GetNewEntry(Entry* table)
    {
Entry* found = 0;
 if (freeCount) {
 do {
 --lastFree;
 lastFree &= size - 1;
 Entry* entry = &table[lastFree];
 if (entry->IsEmpty())
 found = entry;
 } while (!found);
 --freeCount;
 }
 return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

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

        Entry* fresh = GetNewEntry(table);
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

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern BSTHashMap<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS> AllSuccessChallengeMap;

void TESTopicInfo::LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uiCount; ++i) {
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        const TESTopicInfo* pTopicInfo = dynamic_cast<TESTopicInfo*>(TESForm::GetFormByNumericID(uiFormID));
        CHARISMA_CHALLENGE_SUCCESS esuccess;
        apLoadGameBuffer->LoadDataEndian(&esuccess, 4, 4);
        AllSuccessChallengeMap.table.SetAt(pTopicInfo, esuccess);
    }
}
}   // namespace ns_TESTopicInfo_LoadGameStaticData

// @f4 0x140623c00  shared/tesforms/character/TESTopicInfo.cpp:1206
namespace ns_TESTopicInfo_RevertStaticData {
// TESTopicInfo::RevertStaticData: on revert, empties the per-info charisma challenge results and frees the
// per-info lists of child infos said.

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class TESTopicInfo;
enum CHARISMA_CHALLENGE_SUCCESS
{
};

namespace BSContainer
{
    template <class Key, class Value>
    class HashMapDeleter
    {
    public:
        void operator()(Key& arKey, Value& arValue) const { delete arValue; }
    };
}

// BSTScatterTableKernel<...CHARISMA_CHALLENGE_SUCCESS...>::NoOpFunctor (empty; no decorated name in the symbols).
void BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS(const TESTopicInfo* const& arKey, const CHARISMA_CHALLENGE_SUCCESS& arValue);

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    friend class TESTopicInfo;

    // Destroy every entry and keep the storage.
    void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

private:
    template <class D>
    void KillTable(D& arDeleter, bool abFree);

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
template <class D>
void BSTScatterTableBase<Traits>::KillTable(D& arDeleter, bool abFree)
{
    if (pEntries)
    {
        entry_type* pEntry = pEntries;
        entry_type* pEnd = pEntries + uiCapacity;
        for (; pEntry < pEnd; ++pEntry)
        {
            if (pEntry->pNext)
            {
                arDeleter(pEntry->kKey, pEntry->kValue);
                pEntry->pNext = 0;
            }
        }
        if (abFree)
        {
            MemoryManager::Instance().Deallocate(pEntries, false);
            pEntries = 0;
            uiCapacity = 0;
        }
    }
    uiFree = uiCapacity;
    uiGood = uiCapacity;
}

typedef BSTScatterTableTraits<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >, 8>
    ChildInfoSaidTraits;
typedef BSTScatterTableTraits<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESTopicInfo*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESTopicInfo*, CHARISMA_CHALLENGE_SUCCESS, BSTScatterTableDefaultKVStorage> >, 8>
    CharismaChallengeTraits;

extern BSTScatterTableBase<ChildInfoSaidTraits> AllGroupSaidMap_at_8;          // the child form IDs said, per info
extern BSTScatterTableBase<CharismaChallengeTraits> AllSuccessChallengeMap_at_8;      // the charisma challenge results, per info


class TESTopicInfo
{
public:
    static void RevertStaticData(BGSLoadGameBuffer* apBuffer);
};

// src: PC_PDB_2019 0x140623c00
void TESTopicInfo::RevertStaticData(BGSLoadGameBuffer*)
{
    AllSuccessChallengeMap_at_8.Clear();
    BSContainer::HashMapDeleter<const TESTopicInfo*, BSTArray<unsigned int, BSTArrayHeapAllocator>*> kDeleter;
    AllGroupSaidMap_at_8.KillTable(kDeleter, true);
}
}   // namespace ns_TESTopicInfo_RevertStaticData

// @f4 0x140623ca0  shared/tesforms/character/TESTopicInfo.cpp:1160
namespace ns_TESTopicInfo_LoadGame {
struct BGSLoadFormBuffer
{
    const void* vtable;
    const void* Buffer_pBuffer;
    uint64_t Buffer_pScrapHeap;
    uint64_t readState18;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    uint32_t iFormID;
    uint32_t uiDataSize;
    uint64_t formState30;
    uint64_t pForm;
    uint32_t iChangeFlags;
};

class TESFileArray;
class TESGlobal;
struct TESTopicInfo
{
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formRuntimeData;
    TESTopic* parentTopic;
    TESGlobal* responses;
    TESTopicInfo* conditions;
    TESConditionItem* responseData;
    uint16_t responseCount;
    uint8_t responseState;
    bool hasBeenSaid;
    uint16_t topicFlags;

    void AddChange(uint32_t change)
    {
        typedef void (*MarkChanged)(TESTopicInfo*, uint32_t);
        reinterpret_cast<MarkChanged>(vtable[13])(this, change);
    }

    void LoadGame(BGSLoadFormBuffer* reader);
};

void TESForm_LoadGame(TESTopicInfo* form, BGSLoadFormBuffer* reader);

void TESTopicInfo::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_LoadGame(this, apLoadGameBuffer);
    const uint32_t saidChange = 0x80000000u;
    const uint32_t flagsChange = 0x40000000u;
    if (apLoadGameBuffer->iChangeFlags & saidChange)
        hasBeenSaid = true;
    if ((static_cast<uint8_t>(apLoadGameBuffer->iChangeFlags >> 30) & uint8_t(1)) != 0)
    {
        AddChange(flagsChange);
        topicFlags |= uint16_t(0x4000);
    }
}
}   // namespace ns_TESTopicInfo_LoadGame

// @f4 0x140623d00  shared/tesforms/character/TESTopicInfo.cpp:1172
namespace ns_TESTopicInfo_Revert {
struct BGSLoadFormBuffer;
class TESTopicInfo;

struct BGSLoadFormBuffer
{
	char pad00[0x44];
	unsigned int iOldChangeFlags;
};

class TESTopicInfo
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange(unsigned int);
	char pad08[0x3b];
	unsigned char bSaidOnce;
	unsigned short m_Data_usFlags;
};

void TESForm_Revert();

void TESTopicInfo_Revert(TESTopicInfo* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
	TESForm_Revert();
	if ((apLoadGameBuffer->iOldChangeFlags & 0x80000000))
	{
	apThis->bSaidOnce = 0;
	}
	if (((unsigned char)(apLoadGameBuffer->iOldChangeFlags >> 0x1e) & 1))
	{
	apThis->RemoveChange(0x40000000);
	apThis->m_Data_usFlags = apThis->m_Data_usFlags & 0xbfff;
	}
}
}   // namespace ns_TESTopicInfo_Revert

// @f4 0x140623d60  shared/tesforms/character/TESTopicInfo.cpp:2277
namespace ns_TESTopicInfo_GetPlayerAddressDataForName {
uint64_t FindPlayerAddressData();
uint64_t Actor_GetSex(uint64_t);
uint64_t BSFixedStringCS_operator_shl(uint64_t, uint64_t);
uint64_t BSFixedString_operator_shl(uint64_t, uint64_t);

extern uint64_t pPlayer_2;
extern uint64_t sDefaultPlayerAddressDisplayFemale_uValue_str;
extern uint64_t sDefaultPlayerAddressFileFemale_uValue_str;
extern uint64_t sDefaultPlayerAddressDisplayMale_uValue_str;
extern uint64_t sDefaultPlayerAddressFileMale_uValue_str;

uint8_t TESTopicInfo_GetPlayerAddressDataForName(uint64_t arPlayerName, uint64_t arOutDisplayName, uint64_t arOutFileName)
{
    const uint64_t callResult1 = FindPlayerAddressData();
    if (!(static_cast<uint8_t>(callResult1) != 0)) {
        const uint64_t value2 = pPlayer_2;
        const uint64_t callResult2 = Actor_GetSex(value2);
        if (!(static_cast<uint32_t>(callResult2) != 0)) {
            const uint64_t value4 = sDefaultPlayerAddressDisplayMale_uValue_str;
            const uint64_t callResult3 = BSFixedStringCS_operator_shl(arOutDisplayName, value4);
            const uint64_t value6 = sDefaultPlayerAddressFileMale_uValue_str;
            const uint64_t callResult4 = BSFixedString_operator_shl(arOutFileName, value6);
            return 0;
        }
        const uint64_t value4 = sDefaultPlayerAddressDisplayFemale_uValue_str;
        const uint64_t callResult3 = BSFixedStringCS_operator_shl(arOutDisplayName, value4);
        const uint64_t value6 = sDefaultPlayerAddressFileFemale_uValue_str;
        const uint64_t callResult4 = BSFixedString_operator_shl(arOutFileName, value6);
        return 0;
    }
    return 1;
}
}   // namespace ns_TESTopicInfo_GetPlayerAddressDataForName

// @f4 0x140623df0  shared/tesforms/character/TESTopicInfo.cpp:1772
namespace ns_TESTopicInfo_GetResponseList {
struct TESTopicInfo
{
    uint8_t unknown000[0x30];
    TESTopicInfo* pDataInfo;
    uint8_t unknown038[0x10];
    TESResponse* m_ListResponses;
};

void ResponseListWrapper_CopyResponseList(void*, void*);

void* TESTopicInfo_GetResponseList(TESTopicInfo* object, ResponseListWrapper* apList)
{
    TESTopicInfo* next = object->pDataInfo;
    while (next != NULL)
    {
        object = next;
        next = next->pDataInfo;
    }
    if (apList != NULL)
    {
        ResponseListWrapper_CopyResponseList(apList, object->m_ListResponses);
        return apList;
    }
    return &object->m_ListResponses;
}
}   // namespace ns_TESTopicInfo_GetResponseList

// @f4 0x140623e80  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESTopicInfo_lambda_0d339d89_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140623eb0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESTopicInfo_lambda_0d339d89_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140623ef0  shared/tesforms/character/TESTopicInfo.cpp:1190
// The object that is configured by the two calls.  src: reasoned name
struct ConfigObject;

// An owner that holds the object pointer by pointer.  src: reasoned name
struct ConfigOwner {
    ConfigObject** object;  // +0x00
};

// The argument that supplies the first value.  src: reasoned name
struct ConfigArg {
    void* value;  // +0x00
};

// Stores a value on the object.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(ConfigObject* object, void* value, uint32_t flags);

// Applies the second batch of settings to the object.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveDataEndian(ConfigObject* object, void* value, uint32_t first, uint32_t second, uint32_t third);

// Configures the object owned by the slot.  src: reasoned name
int ConfigureObject(ConfigOwner* self, ConfigArg* arg, void* value)
{
    BGSSaveGameBuffer_SaveFormID_TESForm(*self->object, arg->value, 0);
    BGSSaveGameBuffer_SaveDataEndian(*self->object, value, 4, 4, 0);
    return 1;
}

// @f4 0x140623ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTopicInfo_lambda_ffc574ff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESTopicInfo_lambda_ffc574ff_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESTopicInfo_lambda_ffc574ff_operator_call

// @f4 0x140624070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTopicInfo_lambda_cbf5f451_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESTopicInfo_lambda_cbf5f451_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESTopicInfo_lambda_cbf5f451_operator_call

// @f4 0x140624100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopicInfo_lambda_088e6daa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESTopicInfo_lambda_088e6daa_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTopicInfo_lambda_088e6daa_operator_call

// @f4 0x140624120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopicInfo_lambda_088e6daa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESTopicInfo_lambda_088e6daa_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTopicInfo_lambda_088e6daa_helper_func_cdecl

// @f4 0x140624170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopicInfo_lambda_85a41eee_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESTopicInfo_lambda_85a41eee_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESTopicInfo_lambda_85a41eee_operator_call

// @f4 0x1406241c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopicInfo_lambda_85a41eee_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTopicInfo_lambda_85a41eee_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESTopicInfo_lambda_85a41eee_helper_func_cdecl

// @f4 0x140624240  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESTopicInfo: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESTopicInfo(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140624260  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESTopicInfo_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESTopicInfo_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESTopicInfo_BSIntToType

// @f4 0x1406242c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo

// @f4 0x140624390  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2 {

// The part of the engine's scatter table (hash map) that does not depend on the allocator.
// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(ScatterTableEntry* entries, uint32_t hash, const uint64_t& key);

    uint32_t                 pad00;
    uint32_t                 capacity; // a power of two
    uint32_t                 free;
    uint32_t                 good;
    const ScatterTableEntry* sentinel;
};

// Removes the entry with the given key from its chain; returns whether it was there.
bool ScatterTableBase::BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t& arKey)
{
    bool removed = false;
    if (apTable)
    {
        ScatterTableEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry->next)
        {
            ScatterTableEntry* previous = NULL;
            do
            {
                if (entry->key == arKey)
                {
                    ScatterTableEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (previous)
                            previous->next = const_cast<ScatterTableEntry*>(sentinel);
                        entry->next = NULL;
                    }
                    else
                    {
                        entry->next = NULL;
                        memcpy_s(entry, sizeof(ScatterTableEntry), next, sizeof(ScatterTableEntry));
                        next->next = NULL;
                    }
                    ++free;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2

// @f4 0x140624460  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray

// @f4 0x140624530  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput

// @f4 0x140624600  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase

// @f4 0x1406246d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x1406247a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value[2];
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

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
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
                    } else {
                        entry->next = 0;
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA

// @f4 0x140624860  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString

// @f4 0x140624960  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    uint64_t key;
    BSFixedString value;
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
                        entry->value.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->value.~BSFixedString();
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString

// @f4 0x140624a60  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x140624b30  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x140624c10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_TESTopicInfo {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The result of a speech challenge.  src: modding community (Buffout 4 PDB, name)
enum CHARISMA_CHALLENGE_SUCCESS {
    kCHARISMA_CHALLENGE_SUCCESS_NONE
};

// A hash table: topic infos to charisma challenge results.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ChallengeTable {
public:
    struct Entry {
        TESTopicInfo* key;
        CHARISMA_CHALLENGE_SUCCESS value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_fa85ed97625a1d3f668d599f648f1786_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_TESTopicInfo(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_fa85ed97625a1d3f668d599f648f1786_: saves each topic info with its result (its type has no name in C++).
struct SaveChallenges {
    BSContainer::ForEachResult operator()(TESTopicInfo*& info, CHARISMA_CHALLENGE_SUCCESS& success)
    {
        buffer->SaveFormID(info, 0);
        buffer->SaveDataEndian(&success, 4, 4, 0);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ChallengeTable::BSTScatterTableBase_ForEachImpl_TESTopicInfo<SaveChallenges>(SaveChallenges& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TESTopicInfo

// @f4 0x140624ce0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESTopicInfo(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo

// @f4 0x140624d50  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSTArray_TESTopicInfo(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140624dc0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140624e30  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_TESActorBase_TESTopicInfo {
struct ScatterEntry
{
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t flags;
    const ScatterEntry* endOfChain;

    ScatterEntry* Find(ScatterEntry* entries, uint32_t hash, const void* const& key) const
    {
        ScatterEntry* result = 0;
        if (entries)
        {
            size_t slot = size_t(capacity - 1) & size_t(hash);
            ScatterEntry* entry = entries + slot;
            if (entry && entry->next)
            {
                const void* sought = key;
                do
                {
                    if (entry->key == sought)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_TESActorBase_TESTopicInfo(const ScatterTable* table, ScatterEntry* apTable, uint32_t auiHashValue,
                   const void* const& aKey, void*& aValue)
{
    ScatterEntry* entry = table->Find(apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_TESActorBase_TESTopicInfo

// @f4 0x140624ea0  bscore/BSTScatterTable.h:342
struct BSTScatterTableKernel_GetAt_TESTopicInfo_2_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableKernel_GetAt_TESTopicInfo_2_Entry* next;
};

struct BSTScatterTableKernel_GetAt_TESTopicInfo_2_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_TESTopicInfo_2_Entry* sentinel;
};

// Looks the key up in its hash chain and copies the found value to the output; false when absent.
bool BSTScatterTableKernel_GetAt_TESTopicInfo_2(BSTScatterTableKernel_GetAt_TESTopicInfo_2_Table* table, BSTScatterTableKernel_GetAt_TESTopicInfo_2_Entry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    BSTScatterTableKernel_GetAt_TESTopicInfo_2_Entry* result = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_TESTopicInfo_2_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}

// @f4 0x140624f10  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor

// @f4 0x140624f80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_3 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESTopicInfo_3(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_3

// @f4 0x140625060  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_4 {
void BSFixedStringCS_operator_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_TESTopicInfo_4(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_4

// @f4 0x1406250d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSFixedString_TESTopicInfo {
void BSFixedString_operator_assign(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSFixedString_TESTopicInfo(ChainTable* table, ChainNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue) {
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
        BSFixedString_operator_assign(aValue, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSFixedString_TESTopicInfo

// @f4 0x140625140  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_5 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESTopicInfo_5(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_5

// @f4 0x1406251b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_6 {

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_TESTopicInfo_6(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint32_t& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_TESTopicInfo_6(HashEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, uint32_t& aValue) const
{
    HashEntry* entry;
    Find(entry, apTable, auiHashValue, aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_6

// @f4 0x1406252b0  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_TESActorBase {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESActorBase : public TESForm
{
public:
    virtual ~TESActorBase();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_TESActorBase(TESActorBase** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<TESActorBase*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_TESActorBase

// @f4 0x140625330  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_TESTopicInfo {

struct TESFile;

TESFile* TESForm_GetFile(const TESForm* form, int32_t fileIndex);
void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

struct TESTopicInfo
{
    union
    {
        uint32_t formID;
        TESTopicInfo* topic;
    };

    bool TESForm_InitItemTT_TESTopicInfo(uint32_t* resolvedID, const TESForm* source);
};

bool TESTopicInfo::TESForm_InitItemTT_TESTopicInfo(uint32_t* auiID, const TESForm* apOwner)
{
    const uint32_t id = formID;
    *auiID = id;
    if (!id || !apOwner)
        return true;

    TESFile* file = TESForm_GetFile(apOwner, -1);
    TESForm_AddCompileIndex(auiID, file);
    TESTopicInfo* resolvedTopic = dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(*auiID));
    const bool resolved = resolvedTopic ? true : false;
    topic = resolvedTopic;
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESTopicInfo

// @f4 0x1406253b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESTopicInfo_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_uint

// @f4 0x140625470  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESTopicInfo_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x140625530  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_uint

// @f4 0x1406255f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSSoundOutput {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSSoundOutput(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSSoundOutput

// @f4 0x1406256b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESActorBase {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESActorBase(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESActorBase

// @f4 0x140625770  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TOPIC_INFO_QUESTSTAGEDATA {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TOPIC_INFO_QUESTSTAGEDATA(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x140625830  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TOPIC_INFO_SCENEDATA {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_KillTable_TOPIC_INFO_SCENEDATA(uint8_t* self, void (*aFunctor)(void*, void*), bool abFreeMemory) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                aFunctor(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (abFreeMemory) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TOPIC_INFO_SCENEDATA

// @f4 0x1406258f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BGSLocalizedString {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);


void BSFixedStringCS_dtor(BGSLocalizedString* value);

struct HashMapEntry {
    uint64_t key;
    BGSLocalizedString value;
    HashMapEntry* next;
};

struct HashMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry* sentinel;
    HashMapEntry* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry* entry, BGSLocalizedString* value);

void BSTScatterTableBase_KillTable_TESTopicInfo_BGSLocalizedString(HashMap* map, HashMapEntryVisitor aFunctor, bool abFreeMemory)
{
    HashMapEntry* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                aFunctor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (abFreeMemory) {
            HashMapEntry* block = map->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BGSLocalizedString

// @f4 0x1406259d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSFixedString {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Entry {
    uint64_t unk00;
    BSFixedString name;
    void* value;
};

typedef void (*EntryCallback)(Entry* entry, BSFixedString* name);

class EntryTable {
public:
    void Clear(EntryCallback callback, bool freeMemory);
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

void EntryTable::Clear(EntryCallback aFunctor, bool abFreeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t n = count;
        if (n) {
                    do {
                --n;
                if (e->value) {
                    aFunctor(e, &e->name);
                    e->value = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (abFreeMemory) {
            HeapFree(entries);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    unk08 = count;
    unk0c = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSFixedString

// @f4 0x140625ab0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CHARISMA_CHALLENGE_DIFFICULTY {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_CHARISMA_CHALLENGE_DIFFICULTY(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x140625b70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CHARISMA_CHALLENGE_SUCCESS {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_CHARISMA_CHALLENGE_SUCCESS(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x140625c30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_BSContainer {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_BSContainer(Table* table, int aFunctor, bool abFreeMemory) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopicInfo_BSTArray_BSContainer

// @f4 0x140625d50  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESTopicInfo {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESTopicInfo; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESTopicInfo(Reader* reader, TESTopicInfo** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESTopicInfo

// @f4 0x140625db0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESTopicInfo(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo

// @f4 0x140625f20  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_2 {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESTopicInfo_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESTopicInfo_2(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_2

// @f4 0x140626090  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor

// @f4 0x140626200  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSSoundOutput(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSoundOutput(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor

// @f4 0x140626370  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESActorBase(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESActorBase(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor

// @f4 0x1406264e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor

// @f4 0x140626650  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_NoOpPreviousValueFunctor {
typedef const char* Key;
struct Val { uint64_t a; uint64_t b; };
struct Entry { Key key; Val val; Entry* next; };

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_SCENEDATA(void* table, Entry* entries);
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, Key key, uint32_t seed);
}

static inline void FillEntry(Entry* dst, Key key, const Val& val, Entry* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Key& key, const Val& val);
};

bool Table::Insert(Entry* entries, uint32_t auiHashValue, const Key& aKey, const Val& aValue) {
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[(capacity - 1) & auiHashValue];
        Key k = aKey;
        if (!slot->next) {
            FillEntry(slot, k, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            Entry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                Entry* spare = BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_SCENEDATA(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, slot->key, 0);
                    Entry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry(spare, aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        Entry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                        prev->next = spare;
                        FillEntry(slot, aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_NoOpPreviousValueFunctor

// @f4 0x1406267f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor {
struct ValObj {
    uint64_t data;
};

extern "C" {
void BSFixedStringCS_ctor_2(ValObj* dst, const ValObj* src);
void BSFixedStringCS_operator_assign(ValObj* dst, const ValObj* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BGSLocalizedString(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const ValObj* value);

struct ScatterEntry {
    uint64_t key;
    ValObj value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const ValObj& newValue) {
        key = newKey;
        BSFixedStringCS_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const ValObj* value);
};

// src: PC_PDB_2019 0x1406267f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const ValObj* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BGSLocalizedString(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BGSLocalizedString(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor

// @f4 0x140626960  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor {
struct ValObj {
    uint64_t data;
};

extern "C" {
void BSFixedString_ctor_2(ValObj* dst, const ValObj* src);
void BSFixedString_operator_assign(ValObj* dst, const ValObj* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BSFixedString(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const ValObj* value);

struct ScatterEntry {
    uint64_t key;
    ValObj value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const uint64_t& newKey, const ValObj& newValue) {
        key = newKey;
        BSFixedString_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const ValObj* value);
};

// src: PC_PDB_2019 0x140626960
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const ValObj* aValue) {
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
                    BSFixedString_operator_assign(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BSFixedString(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BSFixedString(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor

// @f4 0x140626ad0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor

// @f4 0x140626c40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor

// @f4 0x140626db0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableKernel {
struct MapEntry;
struct MapValue;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

// CRC of a pointer key.
inline uint32_t HashKey(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// Hash map keyed by pointer; entries at 0x20.
struct PointerMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20

    void BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableKernel(void* const* key, MapValue* const* value, bool* inserted);
};

bool BSTScatterTableKernel_SetAt_TESTopicInfo(PointerMap* map, MapEntry* entries, uint32_t hash, void* const* key, MapValue* const* value, bool* inserted);
void BSTScatterTableBase_Rehash_TESTopicInfo_uint(PointerMap* map);

// Inserts the pair, growing the table until there is room.
void PointerMap::BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableKernel(void* const* aKey, MapValue* const* aValue, bool* arPreviousValue)
{
    uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo(this, entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TESTopicInfo_uint(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableKernel

// @f4 0x140626e40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTScatterTableKernel

// @f4 0x140626ed0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTArray_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTArray_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTArray_uint_BSTScatterTableKernel

// @f4 0x140626f60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSSoundOutput_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSSoundOutput(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSSoundOutput_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSSoundOutput(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSSoundOutput_BSTScatterTableKernel

// @f4 0x140626ff0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableKernel {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_TESActorBase();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableKernel(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableKernel(const uint64_t& aKey, const TableValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TESActorBase();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableKernel

// @f4 0x140627080  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableKernel

// @f4 0x140627110  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableKernel

// @f4 0x1406271a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSLocalizedString_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSLocalizedString_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSLocalizedString_BSTScatterTableKernel

// @f4 0x140627230  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSFixedString_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSFixedString_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSFixedString_BSTScatterTableKernel

// @f4 0x1406272c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableKernel

// @f4 0x140627350  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableKernel

// @f4 0x140627690  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSFixedStringCS_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFixedStringCS>: a BSTArray<BSFixedStringCS, BSScrapArrayAllocator>.
class BSFixedStringCSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFixedStringCSScrapArray* BSFixedStringCSScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(BSFixedStringCS) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSFixedStringCS_ctor_uint

// @f4 0x140627700  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFixedStringCS, BSScrapArrayAllocator>
class BSFixedStringCSScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFixedStringCSScrapBSTArray* BSFixedStringCSScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(BSFixedStringCS) */);
    return this;
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_ctor_uint

// @f4 0x140627f20  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_TESTopicInfo_BGSLocalizedString_ctor {

void BSFixedStringCS_ctor_2(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_TESTopicInfo_BGSLocalizedString_ctor(RefCountedHolder* self, const RefCountedHolder* aKey, const RefPtr* aValue)
{
    self->unk00 = aKey->unk00;
    BSFixedStringCS_ctor_2(&self->unk08, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESTopicInfo_BGSLocalizedString_ctor

// @f4 0x140627f50  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_TESTopicInfo_BSFixedString_ctor {

void BSFixedString_ctor_2(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_TESTopicInfo_BSFixedString_ctor(RefCountedHolder* self, const RefCountedHolder* aKey, const RefPtr* aValue)
{
    self->unk00 = aKey->unk00;
    BSFixedString_ctor_2(&self->unk08, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESTopicInfo_BSFixedString_ctor

// @f4 0x140628080  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_TESTopicInfo_BGSLocalizedString {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_TESTopicInfo_BGSLocalizedString(Result* self, uint64_t apNext, uint64_t* aKey, void* aValue)
{
    self->unk00 = *aKey;
    BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, aValue);
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_TESTopicInfo_BGSLocalizedString

// @f4 0x1406280c0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_TESTopicInfo_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct Cls {
    void* unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" Cls* BSTScatterTableEntry_ctor_TESTopicInfo_BSFixedString(Cls* self, void* apNext, void** aKey, void* aValue)
{
    self->unk00 = *aKey;
    BSFixedString_ctor_2(&self->unk08, aValue);
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_TESTopicInfo_BSFixedString

// @f4 0x140628350  shared/tesforms/world/TESObjectREFR_Events.h:92
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_TopicResultCallBack_ctor {
// The callback factory object starts with its dispatch table, then a fixed-size
// name buffer, then a single owner link.
struct TopicCallbackFactory {
    void* dispatch;          // +0x00
    char name[0x50];         // +0x08
    void* owner;             // +0x58
};

extern "C" char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack[];
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void*);

TopicCallbackFactory* REFREventCallbacks_ConcreteEventCallbackFactory_TopicResultCallBack_ctor(TopicCallbackFactory* self, const char* apType) {
    self->owner = 0;
    self->dispatch = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack;
    strncpy_s(self->name, sizeof(self->name), apType, sizeof(self->name) - 1);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_TopicResultCallBack_ctor

// @f4 0x1406283a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESTopicInfo_79_ctor {
class TESTopicInfo;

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
ConcreteFormFactory<TESTopicInfo, 79>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(79, this);
}
}   // namespace ns_ConcreteFormFactory_TESTopicInfo_79_ctor

// @f4 0x1406283f0  shared/tesforms/character/TESTopicInfo.cpp:2164
namespace ns_PAFinder_ctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct PAFinder;
struct Object2;

struct PAFinder
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    unsigned int SearchNamesA_iSize; // +0x20
    uint8_t pad24[0x4];
    void* rOutDisplayName; // +0x28
    void* rOutFileName; // +0x30
    unsigned int BestMatch; // +0x38
    unsigned char bFound; // +0x3c
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char PAFinder_vftable[];
void* BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(Object2*, void*);
void* BSStringUtilities_Split_BSFixedString_BSScrapArrayAllocator(void*, const char*, Object2*, int);
void* BSTArrayBase_ctor(void*, void*, void*, void*);
void* BSTArrayBase_InitialReserve(void*, void*, int, int);
void* BSFixedString_QString(void*);

// `anonymous namespace'::PAFinder::PAFinder in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): `anonymous namespace'::PAFinder::PAFinder)
PAFinder* PAFinder_ctor(PAFinder* apArg1, void* arSearchName, void* arOutDisplayName, void* arOutFileName)
{
    StackObj20 tmp;
    apArg1->m0 = PAFinder_vftable;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    BSTArrayBase_ctor(&sub->m18, arSearchName, arOutDisplayName, arOutFileName);
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    tmp.m8 = sub;
    BSTArrayBase_InitialReserve(&sub->m18, &tmp, 8, 8);
    apArg1->rOutDisplayName = arOutDisplayName;
    apArg1->rOutFileName = arOutFileName;
    apArg1->BestMatch = 0xffffffff;
    apArg1->bFound = 0;
    void* result3 = BSFixedString_QString(arSearchName);
    BSStringUtilities_Split_BSFixedString_BSScrapArrayAllocator(result3, " ", sub, 0);
    if (apArg1->SearchNamesA_iSize > 1)
    {
        BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(sub, arSearchName);
    }
    return apArg1;
}
}   // namespace ns_PAFinder_ctor

// @f4 0x140628500
namespace ns_BSScrapArray_BSFixedStringCS_dtor {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_BSFixedStringCS_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSScrapArray_BSFixedStringCS_dtor

// @f4 0x140628560  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_dtor {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_BSFixedStringCS_BSScrapArrayAllocator_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_dtor

// @f4 0x140628880  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESTopicInfo_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_uint

// @f4 0x140628940  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BSTScatterTableHeapAllocator {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTScatterTableHeapAllocator(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESTopicInfo_BSTScatterTableHeapAllocator(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTScatterTableHeapAllocator(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x140628a00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BSTArray {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESTopicInfo_BSTArray(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTArray(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BSTArray

// @f4 0x140628ac0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSSoundOutput {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSSoundOutput(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSSoundOutput(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSSoundOutput(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSSoundOutput

// @f4 0x140628b80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESActorBase {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESActorBase(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESActorBase(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESActorBase(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESActorBase

// @f4 0x140628c40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TOPIC_INFO_QUESTSTAGEDATA {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TOPIC_INFO_QUESTSTAGEDATA(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x140628d00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TOPIC_INFO_SCENEDATA {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_TOPIC_INFO_SCENEDATA(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TOPIC_INFO_SCENEDATA

// @f4 0x140628dc0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BGSLocalizedString {
struct OwnedObject;

struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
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

void BSTScatterTableBase_dtor_TESTopicInfo_BGSLocalizedString(void* tablePtr)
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
                    BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString(entry, &entry->unk08);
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
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BGSLocalizedString

// @f4 0x140628ea0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString {
// BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString: empties a scatter table whose values are fixed strings: hands each entry in use (its key and value)
// to BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSFixedString, marks it free and destroys its value, then gives the entry block back to the heap; the table is
// left with no entries and no capacity. The table is a private stand-in of BSTScatterTable (field names after
// CommonLibF4 BSTHashMap.h); BSFixedString's destructor and MemoryManager::Deallocate are bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the main heap
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(pointer, false);
}

class ScatterTable
{
public:
    struct Pair
    {
        void* key;
        BSFixedString value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    void BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSFixedString(void** key, BSFixedString* value);   // takes leave of an entry's key and value

void ScatterTable::BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString()
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSFixedString(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
    }
    freeIndex = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString

// @f4 0x140628f80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_DIFFICULTY {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_DIFFICULTY(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_DIFFICULTY(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_DIFFICULTY(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x140629040  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_SUCCESS {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_SUCCESS(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x140629360  shared/tesforms/world/TESObjectREFR_Events.h:96
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_TopicResultCallBack_dtor {
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_TopicResultCallBack_dtor(void** apThis)
{
	*apThis = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_TopicResultCallBack_dtor

// @f4 0x140629390  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESTopicInfo_79_dtor {
class TESTopicInfo;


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
ConcreteFormFactory<TESTopicInfo, 79>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(79);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESTopicInfo_79_dtor

// @f4 0x1406293d0
namespace ns_PAFinder_dtor {
class BSFixedString
{
public:
    ~BSFixedString();
    const char* pData;
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();
    ScrapHeap* pAllocator;
    BSFixedString* pData;
    uint32_t uiCapacity;
};

struct ArrayBaseSize { uint32_t uiSize; };
void BSTArrayBase_dtor(ArrayBaseSize* apBase);

struct ScrapStringArray
{
    BSScrapArrayAllocator kAllocator;
    ArrayBaseSize kBase;

    ~ScrapStringArray()
    {
        BSFixedString* pEntry = kAllocator.pData;
        if (pEntry)
        {
            uint32_t uiCount = kBase.uiSize;
            if (uiCount)
            {
                uint64_t uiRemaining = uiCount;
                do
                {
                    pEntry->~BSFixedString();
                    ++pEntry;
                } while (--uiRemaining);
            }
            kAllocator.Deallocate();
            kBase.uiSize = 0;
        }
        BSTArrayBase_dtor(&kBase);
    }
};

struct PAFinder
{
    void* vtable;
    ScrapStringArray kArray;

    void PAFinder_dtor();
};

void PAFinder::PAFinder_dtor()
{
    kArray.~ScrapStringArray();
}
}   // namespace ns_PAFinder_dtor

// @f4 0x140629540  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESActorBase_operator_call {
// src: RTTI
class TESActorBase : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESActorBase.
TESActorBase* TESForm_DefaultFormIDResolver_TESActorBase_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESActorBase*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESActorBase_operator_call

// @f4 0x140629570  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESTopicInfo_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESTopicInfo.
TESTopicInfo* TESForm_DefaultFormIDResolver_TESTopicInfo_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESTopicInfo*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESTopicInfo_operator_call

// @f4 0x1406295a0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_TESTopicInfo {
// The freed object: its heap allocator sits at offset 0 and the array base
// (element count) follows it.  src: RTTI / shared BSTArray headers
struct ArrayObj {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

int BSContainer_HashMapDeleter_operator_call_TESTopicInfo(void*, void*, ArrayObj* apItem) {
    if (apItem) {
        if (apItem->allocator.data) {
            apItem->allocator.Deallocate();
            apItem->base.size = 0;
        }
        BSTArrayBase_dtor(&apItem->base);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_TESTopicInfo

// @f4 0x1406296c0  shared/tesforms/character/TESTopicInfo.cpp:1800
void TESObjectREFR_AdvanceDialogueMenu();

void TopicResultCallBack_operator_call(void)
{
    TESObjectREFR_AdvanceDialogueMenu();
    return;
}

// @f4 0x1406296d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo

// @f4 0x140629720
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2

// @f4 0x140629770
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTArray {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTArray(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSTArray

// @f4 0x1406297c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundOutput {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundOutput(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSoundOutput

// @f4 0x140629810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESActorBase {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESActorBase(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESActorBase

// @f4 0x140629860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TOPIC_INFO_QUESTSTAGEDATA {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TOPIC_INFO_QUESTSTAGEDATA(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x1406298b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TOPIC_INFO_SCENEDATA {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_TOPIC_INFO_SCENEDATA(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TOPIC_INFO_SCENEDATA

// @f4 0x140629900
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BGSLocalizedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BGSLocalizedString(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BGSLocalizedString

// @f4 0x140629970
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSFixedString(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopicInfo_BSFixedString

// @f4 0x1406299e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CHARISMA_CHALLENGE_DIFFICULTY {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CHARISMA_CHALLENGE_DIFFICULTY(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x140629a30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CHARISMA_CHALLENGE_SUCCESS {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CHARISMA_CHALLENGE_SUCCESS(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x140629a80
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_TopicResultCallBack {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfTopicResultCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfTopicResultCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_TopicResultCallBack

// @f4 0x140629af0
namespace ns_ConcreteFormFactory_TESTopicInfo_79_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESTopicInfo (form type 0x4f).
struct TESTopicInfoFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESTopicInfo_79_vftable; // ConcreteFormFactory<TESTopicInfo, 79> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESTopicInfoFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESTopicInfo,79> (scalar deleting destructor)
TESTopicInfoFormFactory* TESTopicInfoFormFactory_DeletingDestructor(TESTopicInfoFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESTopicInfo_79_vftable;
    IFormFactory_UnregisterFormFactory(0x4f);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESTopicInfo_79_scalar_deleting_dtor

// @f4 0x140629b60
namespace ns_TESResponse_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);
void TESResponse_dtor(void* object);

// Scalar deleting destructor: runs the destructor, then returns the block to the memory pool when asked to.
void* TESResponse_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESResponse_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESResponse_scalar_deleting_dtor

// @f4 0x140629bc0
namespace ns_TESTopicInfo_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESTopicInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTopicInfo_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESTopicInfo_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESTopicInfo_scalar_deleting_dtor

// @f4 0x140629c20
namespace ns_TopicResultCallBack_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TopicResultCallBack_scalar_deleting_dtor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TopicResultCallBack_scalar_deleting_dtor

// @f4 0x140629d00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo

// @f4 0x140629d50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTScatterTableDefaultKVStorage_TESTopicInfo_2

// @f4 0x140629da0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTArray {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTArray(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSTArray

// @f4 0x140629df0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundOutput {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSoundOutput(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSoundOutput

// @f4 0x140629e40  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESActorBase {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESActorBase(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESActorBase

// @f4 0x140629e90  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TOPIC_INFO_QUESTSTAGEDATA {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TOPIC_INFO_QUESTSTAGEDATA(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x140629ee0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TOPIC_INFO_SCENEDATA {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TOPIC_INFO_SCENEDATA(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TOPIC_INFO_SCENEDATA

// @f4 0x140629f30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BGSLocalizedString {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BGSLocalizedString(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BGSLocalizedString

// @f4 0x140629f80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSFixedString {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSFixedString(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopicInfo_BSFixedString

// @f4 0x140629fd0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CHARISMA_CHALLENGE_DIFFICULTY {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CHARISMA_CHALLENGE_DIFFICULTY(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062a020  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CHARISMA_CHALLENGE_SUCCESS {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CHARISMA_CHALLENGE_SUCCESS(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062a2b0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BGSLocalizedString {
struct DataNode
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedStringCS_ctor_2(uint64_t* field, uint64_t value, const uint64_t* source);

void BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BGSLocalizedString(DataNode* apEntry, uint64_t apNext, const uint64_t* aKey, uint64_t aValue)
{
    if (apEntry)
    {
        apEntry->unknown000 = *aKey;
        BSFixedStringCS_ctor_2(&apEntry->unknown008, aValue, aKey);
        apEntry->unknown010 = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BGSLocalizedString

// @f4 0x14062a2f0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BSFixedString {
struct DataNode
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor_2(uint64_t* field, uint64_t value, const uint64_t* source);

void BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BSFixedString(DataNode* apEntry, uint64_t apNext, const uint64_t* aKey, uint64_t aValue)
{
    if (apEntry)
    {
        apEntry->unknown000 = *aKey;
        BSFixedString_ctor_2(&apEntry->unknown008, aValue, aKey);
        apEntry->unknown010 = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESTopicInfo_BSFixedString

// @f4 0x14062a370  shared/tesforms/world/TESObjectREFR_Events.h:100
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const TopicResultCallBack_vftable[];
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
}

struct FunctorRefBase {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct FunctorSmartPtr {
    FunctorRefBase* ptr;

    FunctorSmartPtr(FunctorRefBase* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~FunctorSmartPtr() {
        FunctorRefBase* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct FunctorObj {
    const void* vftable;
    uint32_t f_8;
    uint8_t pad_end[0x4];
};

// Allocates and initializes a script functor object and swaps it into the output smart pointer.
// src: PC_PDB_2019 0x14062a370
void REFREventCallbacks_ConcreteEventCallbackFactory_Create_TopicResultCallBack(void* self, FunctorSmartPtr* outPtr)
{
    (void)self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    FunctorObj* obj = static_cast<FunctorObj*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, false));
    if (obj) {
        obj->f_8 = 0;
        obj->vftable = TopicResultCallBack_vftable;
    } else {
        obj = 0;
    }
    FunctorSmartPtr tmp(reinterpret_cast<FunctorRefBase*>(obj));
    if (outPtr->ptr != tmp.ptr) {
        FunctorRefBase* old = outPtr->ptr;
        outPtr->ptr = tmp.ptr;
        tmp.ptr = old;
    }
}

// @f4 0x14062a400  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESTopicInfo_79_Create {
struct Result1;

struct Member38_Result1
{
	char data[0x10];
};

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	Member38_Result1 k38;
	unsigned __int64 u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESTopicInfo_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void TESCondition_ctor(void*);
void TESTopicInfo_InitializeData(Result1*);

Result1* ConcreteFormFactory_TESTopicInfo_79_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = TESTopicInfo_vftable;
	TESCondition_ctor(&r1->k38);
	r1->u48 = 0;
	TESTopicInfo_InitializeData(r1);
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_TESTopicInfo_79_Create

// @f4 0x14062a480  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_uint

// @f4 0x14062a4c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSTScatterTableDefaultKVStorage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSTScatterTableDefaultKVStorage

// @f4 0x14062a500  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSTArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSTArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSTArray

// @f4 0x14062a540  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundOutput {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSoundOutput(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSoundOutput

// @f4 0x14062a580  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESActorBase {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESActorBase(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESActorBase

// @f4 0x14062a5c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TOPIC_INFO_QUESTSTAGEDATA {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TOPIC_INFO_QUESTSTAGEDATA(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062a600  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TOPIC_INFO_SCENEDATA {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TOPIC_INFO_SCENEDATA(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TOPIC_INFO_SCENEDATA

// @f4 0x14062a640  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BGSLocalizedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BGSLocalizedString(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BGSLocalizedString

// @f4 0x14062a680  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSFixedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSFixedString(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESTopicInfo_BSFixedString

// @f4 0x14062a6c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CHARISMA_CHALLENGE_DIFFICULTY {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CHARISMA_CHALLENGE_DIFFICULTY(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062a700  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CHARISMA_CHALLENGE_SUCCESS {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CHARISMA_CHALLENGE_SUCCESS(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062a8f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_7 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopicInfo_7(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_7

// @f4 0x14062a950  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_8 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopicInfo_8(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_8

// @f4 0x14062a9b0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSTArray_TESTopicInfo_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSTArray_TESTopicInfo_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSTArray_TESTopicInfo_2

// @f4 0x14062aa10  bscore/BSTScatterTable.h:301
struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry* next;
};

struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2(BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Table* table, BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry* result = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BGSSoundOutput_TESTopicInfo_2_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// @f4 0x14062aa70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_TESActorBase_TESTopicInfo_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_TESActorBase_TESTopicInfo_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_TESActorBase_TESTopicInfo_2

// @f4 0x14062aad0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_9 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopicInfo_9(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_9

// @f4 0x14062ab80  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_10 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopicInfo_10(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_10

// @f4 0x14062abe0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSFixedString_TESTopicInfo_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSFixedString_TESTopicInfo_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESTopicInfo_BSFixedString_TESTopicInfo_2

// @f4 0x14062ac40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_11 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopicInfo_11(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_11

// @f4 0x14062aca0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_12 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopicInfo_12(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopicInfo_12

// @f4 0x14062ad00  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_TESTopicInfo_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x14062ada0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSTScatterTableHeapAllocator(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x14062ae40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSTArray {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSTArray(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSTArray

// @f4 0x14062aee0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundOutput {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSSoundOutput(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSSoundOutput

// @f4 0x14062af80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESActorBase {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESActorBase(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESActorBase

// @f4 0x14062b020  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_TOPIC_INFO_QUESTSTAGEDATA(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x14062b0c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA {
struct BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Entry {
    uint64_t key;
    uint64_t first;
    uint64_t second;
    BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Entry* next;
};

struct BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Entry* sentinel;
    uint64_t reserved2;
    BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Entry* entries;
};

struct TOPIC_INFO_SCENEDATA {
    uint64_t pScene;
    uint64_t second;
};

struct BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA(BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Table* table, const uint64_t* aKey, TOPIC_INFO_SCENEDATA* aValue)
{
    BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Hash hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Entry* result = 0;
    if (table->entries) {
        BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA_Entry* entry = &table->entries[(table->capacity - 1) & hash.value];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        aValue->pScene = result->first;
        aValue->second = result->second;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TOPIC_INFO_SCENEDATA

// @f4 0x14062b160  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BGSLocalizedString {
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
bool BSTScatterTableBase_GetAtImpl_TESTopicInfo_BGSLocalizedString(HashTable* table, uint64_t* aKey, void* aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BGSLocalizedString

// @f4 0x14062b200  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSFixedString {
struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSFixedString(HashTable* table, uint64_t* aKey, void* aValue)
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
        BSFixedString_operator_assign(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESTopicInfo_BSFixedString

// @f4 0x14062b2a0  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_CHARISMA_CHALLENGE_DIFFICULTY(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x14062b340  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_CHARISMA_CHALLENGE_SUCCESS(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x14062b3e0  shared/tesforms/world/TESObjectREFR_Events.h:104
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_TopicResultCallBack {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_TopicResultCallBack(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_TopicResultCallBack

// @f4 0x14062b3f0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESTopicInfo_79_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESTopicInfo;

const ENUM_FORM_ID kINFO = static_cast<ENUM_FORM_ID>(0x4F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESTopicInfo, kINFO>*)
{
    return kINFO;
}
}   // namespace ns_ConcreteFormFactory_TESTopicInfo_79_GetFormID

// @f4 0x14062b400  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESTopicInfo_79_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESTopicInfo_79_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESTopicInfo_79_GetFormName

// @f4 0x14062b410  shared/tesforms/character/TESTopicInfo.h:290
namespace ns_TESTopicInfo_GetInfoConditions {
struct TESTopicInfo {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    uint64_t pDataInfo;
    uint8_t unk38;
    void* GetInfoConditions();
};

void* TESTopicInfo::GetInfoConditions() {
    return &unk38;
}
}   // namespace ns_TESTopicInfo_GetInfoConditions

// @f4 0x14062b420  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint

// @f4 0x14062b480  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x14062b4e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray

// @f4 0x14062b540  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundOutput {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSSoundOutput(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSoundOutput

// @f4 0x14062b5a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESActorBase {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESActorBase(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESActorBase

// @f4 0x14062b600  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062b660  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_SCENEDATA {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_SCENEDATA(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_SCENEDATA

// @f4 0x14062b6b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString

// @f4 0x14062b710  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString {
// A slot in the probe table: two reserved words followed by a key pointer.
// A NULL key marks the slot as free.  src: reasoned name from the field layout
struct ProbeEntry {
    void* slot0;
    void* slot8;
    void* key;  // +0x10, NULL marks a free slot
};

// The probe table header.  src: reasoned name from the field layout
struct ProbeTable {
    uint32_t unk00;
    uint32_t mask;    // +4, index wrap mask
    uint32_t count;   // +8, live entry count
    uint32_t cursor;  // +0xc, last probed slot
};

// Finds the next free slot, records it as the cursor and decrements the count.
// BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString (name unknown)
ProbeEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString(ProbeTable* table, ProbeEntry* apTable)
{
    ProbeEntry* found = nullptr;
    uint32_t count = table->count;
    if (count != 0) {
        uint32_t mask = table->mask - 1;
        uint64_t index = table->cursor;
        do {
            // Wrap backwards through the table until a slot with a NULL key is found.
            uint32_t next = ((uint32_t)index - 1) & mask;
            index = next;
            table->cursor = (uint32_t)index;
            ProbeEntry* entry = &apTable[next];
            if (entry->key == nullptr) {
                found = entry;
            }
        } while (found == nullptr);
        table->count = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString

// @f4 0x14062b770  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062b7d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS {

struct ScatterTableState
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS(ScatterEntry* entries);
};

ScatterEntry* ScatterTableState::BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS(ScatterEntry* apTable)
{
    const uint32_t available = freeCount;
    ScatterEntry* result = 0;
    if (available != 0)
    {
        const uint32_t mask = capacity - 1;
        size_t hint = freeSlotHint;
        do
        {
            const uint32_t index = static_cast<uint32_t>(hint - 1) & mask;
            hint = index;
            ScatterEntry* candidate = &apTable[index];
            freeSlotHint = static_cast<uint32_t>(hint);
            if (!candidate->next)
                result = candidate;
        } while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062b830  shared/tesforms/world/TESObjectREFR_Events.h:108
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_TopicResultCallBack {
struct UnkObject {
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
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_TopicResultCallBack(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_TopicResultCallBack

// @f4 0x14062b840  bscore/BSTScatterTable.h:171
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TESTopicInfo(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}

// @f4 0x14062b860  shared/tesforms/character/TESTopicInfo.cpp:1811
namespace ns_TopicResultCallBack_GetType {
extern void* TopicResultCallBack_sCallbackTypeC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459db518.
void* TopicResultCallBack_GetType()
{
    return &TopicResultCallBack_sCallbackTypeC;
}
}   // namespace ns_TopicResultCallBack_GetType

// @f4 0x14062b870  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESTopicInfo_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESTopicInfo_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESTopicInfo_Hash

// @f4 0x14062bc00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSFixedStringCS_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSFixedStringCS_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_InitialReserve

// @f4 0x14062bdb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_uint

// @f4 0x14062bdc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTScatterTableHeapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTScatterTableHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x14062bdd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSTArray

// @f4 0x14062bde0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundOutput {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSSoundOutput()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSSoundOutput

// @f4 0x14062bdf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESActorBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESActorBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESActorBase

// @f4 0x14062be00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062be10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TOPIC_INFO_SCENEDATA

// @f4 0x14062be20  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BGSLocalizedString

// @f4 0x14062be30  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSFixedString {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSFixedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopicInfo_BSFixedString

// @f4 0x14062be40  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_DIFFICULTY {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_DIFFICULTY()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062be50  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062be60  shared/tesforms/character/TESQuest.h:366
struct Obj { char m_pad[1]; };
Obj* TESQuest_QConditionsConst(Obj* self) { return (Obj*)(self + 0x190); }

// @f4 0x14062be70  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_TESTopicInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_TESTopicInfo(void*);

void BSTHashMapBase_QContainsKey_TESTopicInfo(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_TESTopicInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_TESTopicInfo

// @f4 0x14062be80  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_TESTopicInfo {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_TESTopicInfo(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_TESTopicInfo

// @f4 0x14062bef0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_TESTopicInfo {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_TESTopicInfo(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_TESTopicInfo(const unsigned __int64& aKey) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	ScatterEntry* found = 0;
	if (m_entries)
	{
		ScatterEntry* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == aKey)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_TESTopicInfo

// @f4 0x14062c3a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_uint {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_3(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESTopicInfo_uint();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESTopicInfo_uint() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_3(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_uint

// @f4 0x14062c4b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x14062c5c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray

// @f4 0x14062c6d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSSoundOutput {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSSoundOutput();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSSoundOutput() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSoundOutput

// @f4 0x14062c7e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESActorBase {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESActorBase();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESActorBase() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESActorBase

// @f4 0x14062c8f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062ca00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* next;
};

struct Table_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* entries;
};

void BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* table, Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* source);

void BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA(Table_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* entries = (Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA

// @f4 0x14062cb10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString

// @f4 0x14062cc20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString

// @f4 0x14062cd30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062ce40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062cf50  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESTopicInfo_uint {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESTopicInfo_uint(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopicInfo_uint

// @f4 0x14062cfa0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BSTDefaultScatterTable {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESTopicInfo_BSTDefaultScatterTable(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BSTDefaultScatterTable

// @f4 0x14062cff0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BSTArray {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESTopicInfo_BSTArray(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BSTArray

// @f4 0x14062d040  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSSoundOutput {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSSoundOutput(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSSoundOutput

// @f4 0x14062d090  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESActorBase {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESActorBase(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESActorBase

// @f4 0x14062d0e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TOPIC_INFO_QUESTSTAGEDATA {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TOPIC_INFO_QUESTSTAGEDATA(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062d130  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TOPIC_INFO_SCENEDATA {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TOPIC_INFO_SCENEDATA(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TOPIC_INFO_SCENEDATA

// @f4 0x14062d180  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BGSLocalizedString {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESTopicInfo_BGSLocalizedString(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BGSLocalizedString

// @f4 0x14062d1d0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BSFixedString {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESTopicInfo_BSFixedString(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopicInfo_BSFixedString

// @f4 0x14062d220  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CHARISMA_CHALLENGE_DIFFICULTY {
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
void BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_CHARISMA_CHALLENGE_DIFFICULTY(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062d270  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CHARISMA_CHALLENGE_SUCCESS {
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
void BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_CHARISMA_CHALLENGE_SUCCESS(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062d2c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopicInfo(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo

// @f4 0x14062d2e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_2 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopicInfo_2(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_2

// @f4 0x14062d300  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_BSTArray {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopicInfo_BSTArray(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_BSTArray

// @f4 0x14062d320  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSSoundOutput {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSSoundOutput(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSSoundOutput

// @f4 0x14062d340  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESActorBase {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESActorBase(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESActorBase

// @f4 0x14062d360  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TOPIC_INFO_QUESTSTAGEDATA {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TOPIC_INFO_QUESTSTAGEDATA(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062d380  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TOPIC_INFO_SCENEDATA {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TOPIC_INFO_SCENEDATA(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TOPIC_INFO_SCENEDATA

// @f4 0x14062d3a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_BGSLocalizedString {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopicInfo_BGSLocalizedString(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_BGSLocalizedString

// @f4 0x14062d3c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_BSFixedString {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopicInfo_BSFixedString(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopicInfo_BSFixedString

// @f4 0x14062d3e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CHARISMA_CHALLENGE_DIFFICULTY {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_CHARISMA_CHALLENGE_DIFFICULTY(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062d400  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CHARISMA_CHALLENGE_SUCCESS {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_CHARISMA_CHALLENGE_SUCCESS(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062d420  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESTopicInfo_uint(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_uint

// @f4 0x14062d470  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSTScatterTableDefaultKVStorage {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSTScatterTableDefaultKVStorage(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_2(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSTScatterTableDefaultKVStorage

// @f4 0x14062d4c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSTArray {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSTArray(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSTArray(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSTArray

// @f4 0x14062d510  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundOutput {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSSoundOutput(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSSoundOutput(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSSoundOutput

// @f4 0x14062d560  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESActorBase {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESActorBase(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESActorBase(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESActorBase

// @f4 0x14062d5b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TOPIC_INFO_QUESTSTAGEDATA {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TOPIC_INFO_QUESTSTAGEDATA(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_QUESTSTAGEDATA(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TOPIC_INFO_QUESTSTAGEDATA

// @f4 0x14062d600  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TOPIC_INFO_SCENEDATA {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TOPIC_INFO_SCENEDATA(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TOPIC_INFO_SCENEDATA(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TOPIC_INFO_SCENEDATA

// @f4 0x14062d650  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BGSLocalizedString {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESTopicInfo_BGSLocalizedString(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BGSLocalizedString(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BGSLocalizedString

// @f4 0x14062d6a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSFixedString {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSFixedString(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESTopicInfo_BSFixedString(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopicInfo_BSFixedString

// @f4 0x14062d6f0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CHARISMA_CHALLENGE_DIFFICULTY {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CHARISMA_CHALLENGE_DIFFICULTY(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_DIFFICULTY(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CHARISMA_CHALLENGE_DIFFICULTY

// @f4 0x14062d740  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CHARISMA_CHALLENGE_SUCCESS {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_CHARISMA_CHALLENGE_SUCCESS(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_CHARISMA_CHALLENGE_SUCCESS(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CHARISMA_CHALLENGE_SUCCESS

// @f4 0x14062d840  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_3 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_3(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_3

// @f4 0x14062d990  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_4 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTScatterTableHeapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_4

// @f4 0x14062dae0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSTArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x14062dc30  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator {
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
    bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSSoundOutput(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSSoundOutput(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator

// @f4 0x14062dd80  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESActorBase(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESActorBase(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator

// @f4 0x14062ded0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TOPIC_INFO_QUESTSTAGEDATA(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator

// @f4 0x14062e020  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator

// @f4 0x14062e1c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BGSLocalizedString(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x14062e310  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopicInfo_BSFixedString(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x14062e460  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_DIFFICULTY(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_BSTScatterTableHeapAllocator

// @f4 0x14062e5b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CHARISMA_CHALLENGE_SUCCESS(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator

// @f4 0x14062e700  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESTopicInfo_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESTopicInfo_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_uint_BSTScatterTableHeapAllocator

// @f4 0x14062e790  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESTopicInfo_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTScatterTableHeapAllocator

// @f4 0x14062e820  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTArray_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTArray_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BSTArray_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESTopicInfo_BSTArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSTArray_uint_BSTScatterTableHeapAllocator

// @f4 0x14062e8b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundOutput(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BGSSoundOutput_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSoundOutput(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSSoundOutput_BSTScatterTableHeapAllocator

// @f4 0x14062e940  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESActorBase(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TESActorBase_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESActorBase(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TESActorBase_BSTScatterTableHeapAllocator

// @f4 0x14062e9d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TOPIC_INFO_QUESTSTAGEDATA(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_QUESTSTAGEDATA_BSTScatterTableHeapAllocator

// @f4 0x14062ea60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};


struct PointerKeyPolicy {};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_NoOpPreviousValueFunctor(ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                  const void* const& key, const TOPIC_INFO_SCENEDATA& value, PointerKeyPolicy& policy);
void BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA(ScatterTable* table);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator(ScatterTable* table, const void* const& aKey, const TOPIC_INFO_SCENEDATA& aValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, aKey, 0);
    const uint32_t hash = computedHash;
    PointerKeyPolicy policy;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_TOPIC_INFO_SCENEDATA_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, policy))
        BSTScatterTableBase_Rehash_TOPIC_INFO_SCENEDATA(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_TOPIC_INFO_SCENEDATA_BSTScatterTableHeapAllocator

// @f4 0x14062eaf0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BGSLocalizedString_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESTopicInfo_BGSLocalizedString(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x14062eb80  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_BSFixedString_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESTopicInfo_BSFixedString(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_BSFixedString_BSTScatterTableHeapAllocator

// @f4 0x14062ec10  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESTopicInfo {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESTopicInfo(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_DIFFICULTY_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_DIFFICULTY(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESTopicInfo

// @f4 0x14062eca0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator {
// Scatter table base: m_pTable is the entry array used by SetAt. // src: PDB 1.10.155
struct ScatterTableBase
{
	char m_pad0[0x20];
	void* m_pTable; // +0x20
};


extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* aiCRC, unsigned __int64 value, int initial);
extern "C" bool BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor(ScatterTableBase* pTableBase, void* pTable, unsigned int aiCRC, const void** aKey, int* aValue, NoOpPreviousValueFunctor* pPreviousValue);
extern "C" void BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS(ScatterTableBase* pTableBase);

// BSTScatterTableBase<TESTopicInfo const*, CHARISMA_CHALLENGE_SUCCESS>::SetAtImpl:
// hashes the key and inserts the entry, rehashing until the insert succeeds. // src: PDB 1.10.155
bool BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator(ScatterTableBase* pThis, const void** aKey, int* aValue)
{
	unsigned int aiCRC;
	BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)*aKey, 0);
	unsigned int crc = aiCRC;
	NoOpPreviousValueFunctor previousValue;
	bool result = BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor(pThis, pThis->m_pTable, crc, aKey, aValue, &previousValue);
	while (!result)
	{
		BSTScatterTableBase_Rehash_CHARISMA_CHALLENGE_SUCCESS(pThis);
		result = BSTScatterTableKernel_SetAt_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_NoOpPreviousValueFunctor(pThis, pThis->m_pTable, crc, aKey, aValue, &previousValue);
	}
	return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopicInfo_CHARISMA_CHALLENGE_SUCCESS_BSTScatterTableHeapAllocator

// @f4 0x14062ed60  shared/tesforms/world/TESObjectREFR_Events.h:115
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58* a_previous);
};

struct Owner58
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58* current;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_TopicResultCallBack(Owner58* a_this, Handler58* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}

// @f4 0x14062f5e0  shared/tesforms/character/TESTopicInfo.cpp:2184
namespace ns_PAFinder_VisitStringsImpl {
struct PAFinder
{
    char pad0[0x10];
    uint64_t* SearchNamesA_pBuffer;
    char pad18[8];
    uint32_t SearchNamesA_iSize;
    char pad24[4];
    void* rOutDisplayName;
    void* rOutFileName;
    int32_t BestMatch;
    uint8_t bFound;

    int PAFinder_VisitStringsImpl(const uint64_t* key, void* a, void* b);
};

void BSFixedStringCS_operator_assign(void* sink, void* value);
void BSFixedString_operator_assign(void* sink, void* value);

int PAFinder::PAFinder_VisitStringsImpl(const uint64_t* arPlayerName, void* arDisplayName, void* arFileName)
{
    for (int32_t i = SearchNamesA_iSize - 1; i > BestMatch; --i)
    {
        if (SearchNamesA_pBuffer[(uint32_t)i] == *arPlayerName)
        {
            BSFixedStringCS_operator_assign(rOutDisplayName, arDisplayName);
            BSFixedString_operator_assign(rOutFileName, arFileName);
            bFound = 1;
            BestMatch = i;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PAFinder_VisitStringsImpl

// @f4 0x1429d8860  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo

// @f4 0x1429d8890  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTopicInfo {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTopicInfo(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTopicInfo

// @f4 0x1429d88a0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429d88f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo

// @f4 0x1429d8900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo

// @f4 0x1429d8910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo

// @f4 0x1429d8920  shared/tesforms/character/TESTopicInfo.cpp:1816
namespace ns_init_TopicResultCallBack_sCallbackTypeC {
class BSFixedString;

extern BSFixedString TopicResultCallBack_sCallbackTypeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TopicResultCallBack_sCallbackTypeC();
extern int atexit_atonexit(void (*cleanup)());

void init_TopicResultCallBack_sCallbackTypeC()
{
    BSFixedString_ctor_char(&TopicResultCallBack_sCallbackTypeC, "TopicInfo");
    atexit_atonexit(atexit_TopicResultCallBack_sCallbackTypeC);
}
}   // namespace ns_init_TopicResultCallBack_sCallbackTypeC

// @f4 0x1429d8950  shared/tesforms/character/TESTopicInfo.cpp:77
namespace ns_init_AllForcedREFAliasMap {
extern uint8_t atexit_AllForcedREFAliasMap;
void* atexit_atonexit(void*);

void* init_AllForcedREFAliasMap(void) {
    return atexit_atonexit(&atexit_AllForcedREFAliasMap);
}
}   // namespace ns_init_AllForcedREFAliasMap

// @f4 0x1429d8960  shared/tesforms/character/TESTopicInfo.cpp:71
namespace ns_init_AllGreetDistanceMap {
extern uint8_t atexit_AllGreetDistanceMap;
void* atexit_atonexit(void*);

void* init_AllGreetDistanceMap(void) {
    return atexit_atonexit(&atexit_AllGreetDistanceMap);
}
}   // namespace ns_init_AllGreetDistanceMap

// @f4 0x1429d8970  shared/tesforms/character/TESTopicInfo.cpp:67
namespace ns_init_AllGroupSaidMap {
extern uint8_t atexit_AllGroupSaidMap;
void* atexit_atonexit(void*);

void* init_AllGroupSaidMap(void) {
    return atexit_atonexit(&atexit_AllGroupSaidMap);
}
}   // namespace ns_init_AllGroupSaidMap

// @f4 0x1429d8980  shared/tesforms/character/TESTopicInfo.cpp:76
namespace ns_init_AllOverrideFilenameMap {
extern uint8_t atexit_AllOverrideFilenameMap;
void* atexit_atonexit(void*);

void* init_AllOverrideFilenameMap(void) {
    return atexit_atonexit(&atexit_AllOverrideFilenameMap);
}
}   // namespace ns_init_AllOverrideFilenameMap

// @f4 0x1429d8990  shared/tesforms/character/TESTopicInfo.cpp:75
namespace ns_init_AllParentInfoGroupMap {
extern uint8_t atexit_AllParentInfoGroupMap;
void* atexit_atonexit(void*);

void* init_AllParentInfoGroupMap(void) {
    return atexit_atonexit(&atexit_AllParentInfoGroupMap);
}
}   // namespace ns_init_AllParentInfoGroupMap

// @f4 0x1429d89a0  shared/tesforms/character/TESTopicInfo.cpp:68
namespace ns_init_AllPromptMap {
extern uint8_t atexit_AllPromptMap;
void* atexit_atonexit(void*);

void* init_AllPromptMap(void) {
    return atexit_atonexit(&atexit_AllPromptMap);
}
}   // namespace ns_init_AllPromptMap

// @f4 0x1429d89b0  shared/tesforms/character/TESTopicInfo.cpp:72
namespace ns_init_AllQuestStageMap {
extern uint8_t atexit_AllQuestStageMap;
void* atexit_atonexit(void*);

void* init_AllQuestStageMap(void) {
    return atexit_atonexit(&atexit_AllQuestStageMap);
}
}   // namespace ns_init_AllQuestStageMap

// @f4 0x1429d89c0  shared/tesforms/character/TESTopicInfo.cpp:70
namespace ns_init_AllSceneListMap {
extern uint8_t atexit_AllSceneListMap;
void* atexit_atonexit(void*);

void* init_AllSceneListMap(void) {
    return atexit_atonexit(&atexit_AllSceneListMap);
}
}   // namespace ns_init_AllSceneListMap

// @f4 0x1429d89d0  shared/tesforms/character/TESTopicInfo.cpp:84
namespace ns_init_AllSoundOutput {
extern uint8_t atexit_AllSoundOutput;
void* atexit_atonexit(void*);

void* init_AllSoundOutput(void) {
    return atexit_atonexit(&atexit_AllSoundOutput);
}
}   // namespace ns_init_AllSoundOutput

// @f4 0x1429d89e0  shared/tesforms/character/TESTopicInfo.cpp:69
namespace ns_init_AllSpeakerMap {
extern uint8_t atexit_AllSpeakerMap;
void* atexit_atonexit(void*);

void* init_AllSpeakerMap(void) {
    return atexit_atonexit(&atexit_AllSpeakerMap);
}
}   // namespace ns_init_AllSpeakerMap

// @f4 0x1429d89f0  shared/tesforms/character/TESTopicInfo.cpp:78
namespace ns_init_AllSpeechChallengeMap {
extern uint8_t atexit_AllSpeechChallengeMap;
void* atexit_atonexit(void*);

void* init_AllSpeechChallengeMap(void) {
    return atexit_atonexit(&atexit_AllSpeechChallengeMap);
}
}   // namespace ns_init_AllSpeechChallengeMap

// @f4 0x1429d8a00  shared/tesforms/character/TESTopicInfo.cpp:73
namespace ns_init_AllSuccessChallengeMap {
extern uint8_t atexit_AllSuccessChallengeMap;
void* atexit_atonexit(void*);

void* init_AllSuccessChallengeMap(void) {
    return atexit_atonexit(&atexit_AllSuccessChallengeMap);
}
}   // namespace ns_init_AllSuccessChallengeMap

// @f4 0x1429d8a10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESTopicInfo {
extern float DEG_1_TESTopicInfo;
extern float real_41700000;
extern float DEG_15_TESTopicInfo;

void init_DEG_15_TESTopicInfo()
{
    DEG_15_TESTopicInfo = real_41700000 * DEG_1_TESTopicInfo;
}
}   // namespace ns_init_DEG_15_TESTopicInfo

// @f4 0x1429d8a30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESTopicInfo {
extern float DEG_TO_RAD_TESTopicInfo;
extern float DEG_1_TESTopicInfo;

void init_DEG_1_TESTopicInfo()
{
    DEG_1_TESTopicInfo = DEG_TO_RAD_TESTopicInfo;
}
}   // namespace ns_init_DEG_1_TESTopicInfo

// @f4 0x1429d8a50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESTopicInfo[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTopicInfo()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESTopicInfo, 0);
}

// @f4 0x1429d8a60  shared/tesforms/character/TESTopicInfo.cpp:80
namespace ns_init_InfoMapLock {
extern uint8_t InfoMapLock;
void* BSReadWriteLock_ctor(void*);

void* init_InfoMapLock(void) {
    return BSReadWriteLock_ctor(&InfoMapLock);
}
}   // namespace ns_init_InfoMapLock

// @f4 0x1429d8a70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTopicInfo {
extern float fHk2BSScaleSC_TESTopicInfo;
extern float fBS2HkScaleSC_TESTopicInfo;

float init_bhkConvert_fBS2HkScaleSC_TESTopicInfo()
{
    fBS2HkScaleSC_TESTopicInfo = 1.0f / fHk2BSScaleSC_TESTopicInfo;
    return 1.0f / fHk2BSScaleSC_TESTopicInfo;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTopicInfo

// @f4 0x1429d8a90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTopicInfo {
extern float DEG_15_TESTopicInfo;
extern float fMaxAngleToConsiderForwardC_TESTopicInfo;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTopicInfo()
{
    fMaxAngleToConsiderForwardC_TESTopicInfo = DEG_15_TESTopicInfo;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTopicInfo

// @f4 0x1429d8ab0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESTopicInfo {
extern float DEG_1_TESTopicInfo;
extern float fSmallAngleS_TESTopicInfo;

void init_Movement_Constants_fSmallAngleS_TESTopicInfo()
{
    fSmallAngleS_TESTopicInfo = DEG_1_TESTopicInfo;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESTopicInfo

// @f4 0x1429d8ad0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTopicInfo {
extern float DEG_1_TESTopicInfo;
extern float fSmallAngleSpeedS_TESTopicInfo;

void init_Movement_Constants_fSmallAngleSpeedS_TESTopicInfo()
{
    fSmallAngleSpeedS_TESTopicInfo = DEG_1_TESTopicInfo;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTopicInfo

// @f4 0x1429d8e50  shared/tesforms/character/TESTopicInfo.cpp:1817
namespace ns_init_sTopicInfoCallbackFactory {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_atonexit(void (*handler)());
void atexit_sTopicInfoCallbackFactory();

extern char TopicResultCallBack_sCallbackTypeC;
extern void* sTopicInfoCallbackFactory;
extern char sTopicInfoCallbackFactory_pType_0[0x50];
extern void* sTopicInfoCallbackFactory_pNext;
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sTopicInfoCallbackFactory()
{
    const char* name = BSFixedString_QString(&TopicResultCallBack_sCallbackTypeC);
    sTopicInfoCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack;
    sTopicInfoCallbackFactory_pNext = 0;
    strncpy_s(sTopicInfoCallbackFactory_pType_0, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sTopicInfoCallbackFactory);
    atexit_atonexit(atexit_sTopicInfoCallbackFactory);
}
}   // namespace ns_init_sTopicInfoCallbackFactory

// @f4 0x1429d8eb0  shared/tesforms/character/TESTopicInfo.cpp:87
namespace ns_init_sTopicInfoFactory {
extern unsigned char sTopicInfoFactory;   // shared table entry passed by address

void IFormFactory_RegisterFormFactory(unsigned char marker, const void* entry);
void atexit_atonexit(void* handler);
void atexit_sTopicInfoFactory();

// Reports the tagged marker with the table entry, then registers the local
// handler with the companion block.
void init_sTopicInfoFactory()
{
    IFormFactory_RegisterFormFactory(0x4F, &sTopicInfoFactory);
    atexit_atonexit(atexit_sTopicInfoFactory);
}
}   // namespace ns_init_sTopicInfoFactory

// @f4 0x1429d8ee0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTopicInfo {
extern float fBS2HkScaleSC_TESTopicInfo;
extern float vBS2HkScaleSC_TESTopicInfo;
extern float vBS2HkScaleSC_m128_f32_1_TESTopicInfo;
extern float vBS2HkScaleSC_m128_f32_2_TESTopicInfo;

void init_bhkConvert_vBS2HkScaleSC_TESTopicInfo()
{
	vBS2HkScaleSC_TESTopicInfo = fBS2HkScaleSC_TESTopicInfo;
	vBS2HkScaleSC_m128_f32_1_TESTopicInfo = fBS2HkScaleSC_TESTopicInfo;
	vBS2HkScaleSC_m128_f32_2_TESTopicInfo = fBS2HkScaleSC_TESTopicInfo;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTopicInfo

// @f4 0x1429d8f10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTopicInfo {
extern float fHk2BSScaleSC_TESTopicInfo;
extern float vHk2BSScaleSC_TESTopicInfo;
extern float vHk2BSScaleSC_m128_f32_1_TESTopicInfo;
extern float vHk2BSScaleSC_m128_f32_2_TESTopicInfo;

void init_bhkConvert_vHk2BSScaleSC_TESTopicInfo()
{
	vHk2BSScaleSC_TESTopicInfo = fHk2BSScaleSC_TESTopicInfo;
	vHk2BSScaleSC_m128_f32_1_TESTopicInfo = fHk2BSScaleSC_TESTopicInfo;
	vHk2BSScaleSC_m128_f32_2_TESTopicInfo = fHk2BSScaleSC_TESTopicInfo;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTopicInfo

// @f4 0x142b6fca0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopicInfo

// @f4 0x142b6fd00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopicInfo

// @f4 0x142b6fd10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopicInfo

// @f4 0x142b6fd20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopicInfo

// @f4 0x142b6fd30
namespace ns_atexit_TopicResultCallBack_sCallbackTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TopicResultCallBack_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void atexit_TopicResultCallBack_sCallbackTypeC() { BSFixedString_dtor(&TopicResultCallBack_sCallbackTypeC); }
}   // namespace ns_atexit_TopicResultCallBack_sCallbackTypeC

// @f4 0x142b6fd40
namespace ns_atexit_AllForcedREFAliasMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllForcedREFAliasMap_at_8;
void BSTScatterTableBase_dtor_TESTopicInfo_uint(void *object);

void atexit_AllForcedREFAliasMap() { BSTScatterTableBase_dtor_TESTopicInfo_uint(&AllForcedREFAliasMap_at_8); }
}   // namespace ns_atexit_AllForcedREFAliasMap

// @f4 0x142b6fd50
namespace ns_atexit_AllGreetDistanceMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllGreetDistanceMap_at_8;
void BSTScatterTableBase_dtor_TESTopicInfo_uint(void *object);

void atexit_AllGreetDistanceMap() { BSTScatterTableBase_dtor_TESTopicInfo_uint(&AllGreetDistanceMap_at_8); }
}   // namespace ns_atexit_AllGreetDistanceMap

// @f4 0x142b6fd60
namespace ns_atexit_AllGroupSaidMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllGroupSaidMap_at_8;
void BSTScatterTableBase_dtor_TESTopicInfo_BSTArray(void *object);

void atexit_AllGroupSaidMap() { BSTScatterTableBase_dtor_TESTopicInfo_BSTArray(&AllGroupSaidMap_at_8); }
}   // namespace ns_atexit_AllGroupSaidMap

// @f4 0x142b6fd70
namespace ns_atexit_AllOverrideFilenameMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllOverrideFilenameMap_at_8;
void BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString(void *object);

void atexit_AllOverrideFilenameMap() { BSTScatterTableBase_dtor_TESTopicInfo_BSFixedString(&AllOverrideFilenameMap_at_8); }
}   // namespace ns_atexit_AllOverrideFilenameMap

// @f4 0x142b6fd80
namespace ns_atexit_AllParentInfoGroupMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllParentInfoGroupMap_at_8;
void BSTScatterTableBase_dtor_TESTopicInfo_BSTScatterTableHeapAllocator(void *object);

void atexit_AllParentInfoGroupMap() { BSTScatterTableBase_dtor_TESTopicInfo_BSTScatterTableHeapAllocator(&AllParentInfoGroupMap_at_8); }
}   // namespace ns_atexit_AllParentInfoGroupMap

// @f4 0x142b6fd90
namespace ns_atexit_AllPromptMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllPromptMap_at_8;
void BSTScatterTableBase_dtor_TESTopicInfo_BGSLocalizedString(void *object);

void atexit_AllPromptMap() { BSTScatterTableBase_dtor_TESTopicInfo_BGSLocalizedString(&AllPromptMap_at_8); }
}   // namespace ns_atexit_AllPromptMap

// @f4 0x142b6fda0
namespace ns_atexit_AllQuestStageMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllQuestStageMap_at_8;
void BSTScatterTableBase_dtor_TOPIC_INFO_QUESTSTAGEDATA(void *object);

void atexit_AllQuestStageMap() { BSTScatterTableBase_dtor_TOPIC_INFO_QUESTSTAGEDATA(&AllQuestStageMap_at_8); }
}   // namespace ns_atexit_AllQuestStageMap

// @f4 0x142b6fdb0
namespace ns_atexit_AllSceneListMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllSceneListMap_at_8;
void BSTScatterTableBase_dtor_TOPIC_INFO_SCENEDATA(void *object);

void atexit_AllSceneListMap() { BSTScatterTableBase_dtor_TOPIC_INFO_SCENEDATA(&AllSceneListMap_at_8); }
}   // namespace ns_atexit_AllSceneListMap

// @f4 0x142b6fdc0
namespace ns_atexit_AllSoundOutput {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllSoundOutput_at_8;
void BSTScatterTableBase_dtor_BGSSoundOutput(void *object);

void atexit_AllSoundOutput() { BSTScatterTableBase_dtor_BGSSoundOutput(&AllSoundOutput_at_8); }
}   // namespace ns_atexit_AllSoundOutput

// @f4 0x142b6fdd0
namespace ns_atexit_AllSpeakerMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllSpeakerMap_at_8;
void BSTScatterTableBase_dtor_TESActorBase(void *object);

void atexit_AllSpeakerMap() { BSTScatterTableBase_dtor_TESActorBase(&AllSpeakerMap_at_8); }
}   // namespace ns_atexit_AllSpeakerMap

// @f4 0x142b6fde0
namespace ns_atexit_AllSpeechChallengeMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllSpeechChallengeMap_at_8;
void BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_DIFFICULTY(void *object);

void atexit_AllSpeechChallengeMap() { BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_DIFFICULTY(&AllSpeechChallengeMap_at_8); }
}   // namespace ns_atexit_AllSpeechChallengeMap

// @f4 0x142b6fdf0
namespace ns_atexit_AllSuccessChallengeMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllSuccessChallengeMap_at_8;
void BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_SUCCESS(void *object);

void atexit_AllSuccessChallengeMap() { BSTScatterTableBase_dtor_CHARISMA_CHALLENGE_SUCCESS(&AllSuccessChallengeMap_at_8); }
}   // namespace ns_atexit_AllSuccessChallengeMap

// @f4 0x142b70040
namespace ns_atexit_sTopicInfoCallbackFactory {
extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack[];
extern void* sTopicInfoCallbackFactory;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void atexit_sTopicInfoCallbackFactory()
{
    sTopicInfoCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TopicResultCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sTopicInfoCallbackFactory);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sTopicInfoCallbackFactory);
}
}   // namespace ns_atexit_sTopicInfoCallbackFactory
