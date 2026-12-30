// Functions of shared/tesforms/character/BGSScenePhase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <memory>
#include <string.h>
#include "BSSimpleList.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterTable.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "shared/ConditionCheckParams.h"
#include "shared/BSStorage.h"
#include "types/TESConditionItem.h"
#include "types/BGSScenePhase.h"
#include "types/BGSScene.h"
#include "types/BGSNumericIDIndex.h"

// @f4 0x14059ec90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScenePhase_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSScenePhase_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSScenePhase_lambda_3917b636_operator_call

// @f4 0x14059ece0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScenePhase_lambda_4b841932_operator_call {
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

bool BGSScenePhase_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSScenePhase_lambda_4b841932_operator_call

// @f4 0x14059ed30  shared/tesforms/character/BGSScenePhase.cpp:97
namespace ns_BGSScenePhase_ctor {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// A list of conditions.  src: PC_PDB_2019 0x14059ed30
class TESCondition {
public:
    TESCondition();

    TESConditionItem* head;
};

// A scene phase.  src: PC_PDB_2019 0x14059ed30
class BGSScenePhase {
public:
    BGSScenePhase();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    uint16_t iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ed30
BGSScenePhase::BGSScenePhase()
{
    MemoryContextScope scope(0x1);
    iPhaseFlags = 0;
    bScriptEndRun = false;
    bRunEnd = false;
    bActive = false;
}
}   // namespace ns_BGSScenePhase_ctor

// @f4 0x14059ed90  shared/tesforms/character/BGSScenePhase.cpp:115
namespace ns_BGSScenePhase_dtor {
struct BGSScenePhase {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void TESCondition_dtor(BGSScenePhase* obj);

void BGSScenePhase_dtor(BGSScenePhase* obj)
{
    TESCondition_dtor(reinterpret_cast<BGSScenePhase*>(reinterpret_cast<uintptr_t>(obj) + 8));
    TESCondition_dtor(obj);
}
}   // namespace ns_BGSScenePhase_dtor

// @f4 0x14059edc0  shared/tesforms/character/BGSScenePhase.cpp:119
namespace ns_BGSScenePhase_Load {
// Reads one scene phase from a plugin file: its start and completion conditions, flags and quest stages, until
// the phase's end marker.

// src: PC_PDB_2019 (enum name)
enum CHUNK_ID {
    kConditionChunk = 0x41445443,   // CTDA
    kFlagsChunk = 0x4D414E46,       // FNAM
    kPhaseEndChunk = 0x4D414E48,    // HNAM
    kQuestStagesChunk = 0x53514353, // SCQS
    kNextChunk = 0x5458454E         // NEXT
};

// A plugin file being loaded.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x140131730
    bool NextChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* data, uint32_t size);
};

// src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 0x14072aa30
    void Load(TESFile* apFile);

    TESConditionItem* head;  // 00  src: reasoned name
};

// src: PC_PDB_2019 (struct name)
struct SCENE_QUESTSTAGEDATA {
    // src: PC_PDB_2019 0x14058a540
    SCENE_QUESTSTAGEDATA();

    uint16_t startStage;     // 00  src: reasoned name
    uint16_t completeStage;  // 02  src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BGSScenePhase {
public:
    // src: PC_PDB_2019 0x14059edc0
    bool Load(TESFile* apFile);
    // src: PC_PDB_2019 0x14059f280
    void SetQuestStages(uint16_t aStartStage, uint16_t aCompleteStage);

    TESCondition startConditions;     // 00  src: reasoned name
    TESCondition completeConditions;  // 08  src: reasoned name
    uint16_t flags;                   // 10  src: reasoned name
};

// src: PC_PDB_2019 0x14059edc0
bool BGSScenePhase::Load(TESFile* apFile)
{
    uint32_t conditionSet = 0;
    bool result = true;
    bool done = false;
    while (!done && result) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case kPhaseEndChunk:
            done = true;
            break;
        case 0:
            result = false;
            break;
        case kConditionChunk:
            if (conditionSet) {
                completeConditions.Load(apFile);
            } else {
                startConditions.Load(apFile);
            }
            break;
        case kFlagsChunk:
            apFile->GetChunkData(&flags, 2);
            break;
        case kQuestStagesChunk: {
            SCENE_QUESTSTAGEDATA kdata;
            apFile->GetChunkData(&kdata, 4);
            SetQuestStages(kdata.startStage, kdata.completeStage);
            break;
        }
        case kNextChunk:
            if (!conditionSet) {
                conditionSet = 1;
            }
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSScenePhase_Load

// @f4 0x14059eec0  shared/tesforms/character/BGSScenePhase.cpp:195
struct Owner;

struct Link {
    void TESCondition_InitItem(Owner* owner);

    void* target;
};

struct Owner {
    uint8_t unk00[0x30];
    struct Registration** registrations;
    uint64_t capacity;
    uint32_t count;
    uint8_t unk44[0xb0 - 0x44];
    void* active;
};

struct Registration {
    __forceinline bool IsPersistent() const {
        return (flags & 1) != 0;
    }
    __forceinline bool IsRegistered() const {
        return ((flags >> 2) & 1) != 0;
    }

    void BGSScenePhase_InitItem(Owner* owner);

    Link first;
    Link second;
    uint16_t flags;
};

// Detaches the registration from owner.
void Registration::BGSScenePhase_InitItem(Owner* owner) {
    first.TESCondition_InitItem(owner);
    second.TESCondition_InitItem(owner);
    if (!IsPersistent() || owner->active) {
        if (IsRegistered()) {
            uint32_t count = owner->count;
            int32_t index = -1;
            for (uint32_t i = 0; i < count; ++i) {
                if (index != -1) {
                    break;
                }
                if (owner->registrations[i] == this) {
                    index = i;
                }
            }
            flags &= 0xfffb;
        }
    }
}

// @f4 0x14059ef50  shared/tesforms/character/BGSScenePhase.cpp:219
namespace ns_BGSScenePhase_ClearData {
extern "C" void TESCondition_ClearAllConditionItems(void* self);
extern "C" void BGSScenePhase_SetQuestStages(void* self, uint16_t a, uint16_t b);
extern "C" uint16_t TESQuestStage_usInvalidStageIndexC;

struct BGSScenePhase {
    uint64_t StartConditions;
    uint64_t CompletionConditions;
    uint16_t iPhaseFlags;
};

extern "C" void BGSScenePhase_ClearData(BGSScenePhase* self)
{
    TESCondition_ClearAllConditionItems(self);
    TESCondition_ClearAllConditionItems(&self->CompletionConditions);
    self->iPhaseFlags = 0;
    uint16_t v = TESQuestStage_usInvalidStageIndexC;
    BGSScenePhase_SetQuestStages(self, v, v);
}
}   // namespace ns_BGSScenePhase_ClearData

// @f4 0x14059ef90  shared/tesforms/character/BGSScenePhase.cpp:272
namespace ns_BGSScenePhase_Copy {

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA() throw();

    uint16_t stage;     // 0x00
    uint16_t idx;       // 0x02
};


namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, unsigned __int64 data, uint32_t seed);
}

class BGSScenePhase;

struct Entry
{
    BGSScenePhase* key;                 // 0x00
    SCENE_QUESTSTAGEDATA value;         // 0x08
    char pad0c[4];
    Entry* next;              // 0x10
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    Entry* sentinel;          // 0x10
    uint64_t pad18;
    Entry* entries;           // 0x20
};

extern Table AllQuestStageDataMap_at_8_BGSScenePhase;

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, BGSScenePhase* const& key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline SCENE_QUESTSTAGEDATA GetQuestStageData(BGSScenePhase* apPhase)
{
    SCENE_QUESTSTAGEDATA data;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)apPhase, 0);
    Entry* found = Find(&AllQuestStageDataMap_at_8_BGSScenePhase, AllQuestStageDataMap_at_8_BGSScenePhase.entries, hash, apPhase);
    if (found)
        return found->value;
    return data;
}

class BGSScenePhase
{
public:
    void Copy(BGSScenePhase* apCopy);
    void SetQuestStages(uint16_t a, uint16_t b);

    TESCondition StartConditions;           // 0x00
    TESCondition CompletionConditions;      // 0x08
    uint16_t iPhaseFlags;                   // 0x10
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

// src: PC_PDB_2019 0x14059ef90
void BGSScenePhase::Copy(BGSScenePhase* apCopy)
{
    StartConditions.Copy(&apCopy->StartConditions, 0);
    CompletionConditions.Copy(&apCopy->CompletionConditions, 0);
    iPhaseFlags = apCopy->iPhaseFlags;

    SCENE_QUESTSTAGEDATA stages = GetQuestStageData(apCopy);
    SetQuestStages(stages.stage, stages.idx);
}
}   // namespace ns_BGSScenePhase_Copy

// @f4 0x14059f1d0  shared/tesforms/character/BGSScenePhase.cpp:232
namespace ns_BGSScenePhase_GetQuestStages {
// Hash map at 0x143714c10: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char AllQuestStageDataMap_uiSize[]; // unsigned int capacity (power of two)
extern unsigned char AllQuestStageDataMap_pTerminator[]; // Entry* end-of-chain sentinel
extern unsigned char AllQuestStageDataMap_pTable[]; // Entry* bucket array
void SCENE_QUESTSTAGEDATA_ctor(int* outDefault);
void BSCRC32_GenerateCRC_uint64(int* outHash, __int64 key, int seed);

struct Entry {
    __int64 key;        // +0x00
    unsigned int value; // +0x08
    int pad;            // +0x0C
    Entry* next;        // +0x10
};
struct It { Entry* e; Entry* end; };

inline It Find(__int64 key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)AllQuestStageDataMap_pTable;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)AllQuestStageDataMap_uiSize - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)AllQuestStageDataMap_pTerminator;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

int BGSScenePhase_GetQuestStages(__int64 form, unsigned short* outLow, unsigned short* arusEndStage)
{
    __int64 key = form; // Q14: copying the parameter frees its home slot for the locals below
    int hash;
    int defaultValue;
    SCENE_QUESTSTAGEDATA_ctor(&defaultValue);
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);

    It it = Find(key, hash);
    unsigned int value = it.e ? it.e->value : defaultValue;

    *outLow = (unsigned short)value;
    *arusEndStage = (unsigned short)(value >> 16);
    return value >> 16;
}
}   // namespace ns_BGSScenePhase_GetQuestStages

// @f4 0x14059f280  shared/tesforms/character/BGSScenePhase.cpp:248
namespace ns_BGSScenePhase_SetQuestStages {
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
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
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

class BGSScenePhase;

// src: PC_PDB_2019
struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();

    uint16_t usBeginStage;      // 00
    uint16_t usEndStage;        // 02
};

typedef BSTScatterTableTraits<const BGSScenePhase*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BGSScenePhase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSScenePhase*, SCENE_QUESTSTAGEDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestStageDataTraits;

extern BSTScatterTable<QuestStageDataTraits> AllQuestStageDataMap_at_8_BGSScenePhase;     // scene phase -> begin/end quest stages
extern const uint16_t TESQuestStage_usInvalidStageIndexC;    // the "no quest stage" value (0xffff)

// src: PC_PDB_2019
class BGSScenePhase
{
public:
    void SetQuestStages(uint16_t ausBeginStage, uint16_t ausEndStage);
};

// src: PC_PDB_2019 0x14059f280
void BGSScenePhase::SetQuestStages(uint16_t ausBeginStage, uint16_t ausEndStage)
{
    if (ausBeginStage == TESQuestStage_usInvalidStageIndexC && ausEndStage == TESQuestStage_usInvalidStageIndexC) {
        AllQuestStageDataMap_at_8_BGSScenePhase.Remove(this);
    } else {
        SCENE_QUESTSTAGEDATA kstageData;
        kstageData.usBeginStage = ausBeginStage;
        kstageData.usEndStage = ausEndStage;
        AllQuestStageDataMap_at_8_BGSScenePhase.SetAt(this, kstageData);
    }
}
}   // namespace ns_BGSScenePhase_SetQuestStages

// @f4 0x14059f600  shared/tesforms/character/BGSScenePhase.cpp:349
namespace ns_BGSScenePhase_EndPhase {
// Forward declarations


// BGSScene — pParentQuest at offset 0xa8
class TESQuest;

// Callee declarations
char __fastcall BGSScenePhase_RunEndScript(BGSScenePhase*, BGSScene*, unsigned int);
void __fastcall ConditionCheckParams_ctor_TESForm(ConditionCheckParams*, void*, void*, void*);
char __fastcall TESCondition_IsTrue_ConditionCheckParams(TESCondition*, ConditionCheckParams*);

// pPlayer singleton pointer
extern void* pPlayer_2;

// BGSScenePhase::EndPhase // src: PDB 1.10.155
char __fastcall BGSScenePhase_EndPhase(
    BGSScenePhase* thisPtr,
    BGSScene* apParent,
    unsigned int auiPhaseIndex,
    bool abActionsDone)
{
    void* pParentQuest;
    ConditionCheckParams conditionParams;

    if (thisPtr->bActive)
    {
        if (apParent != nullptr)
            pParentQuest = apParent->pParentQuest;
        else
            pParentQuest = nullptr;
        ConditionCheckParams_ctor_TESForm(&conditionParams, pPlayer_2, nullptr, pParentQuest);
        if (thisPtr->CompletionConditions.pHead != nullptr)
        {
            if (TESCondition_IsTrue_ConditionCheckParams(&thisPtr->CompletionConditions, &conditionParams))
                goto LABEL_9;
            if (thisPtr->CompletionConditions.pHead != nullptr)
                goto LABEL_13;
        }
        if (!abActionsDone)
            goto LABEL_13;
    LABEL_9:
        if (thisPtr->bScriptEndRun)
        {
        LABEL_13:
            if (thisPtr->bRunEnd)
            {
                thisPtr->bActive = 0;
                thisPtr->bScriptEndRun = 0;
                thisPtr->bRunEnd = false;
                return 1;
            }
            return 0;
        }
        BGSScenePhase_RunEndScript(thisPtr, apParent, auiPhaseIndex);
        return 0;
    }
    return 0;
}
}   // namespace ns_BGSScenePhase_EndPhase

// @f4 0x14059f6e0  shared/tesforms/character/BGSScenePhase.cpp:403
namespace ns_BGSScenePhase_ScriptCallback {
extern void *TESForm_GetFormByNumericID(uint32_t formID);
// src: reasoned — marks the indexed entry of an enabled form list.
void MarkIndexedFormListEntry(uint32_t auiSceneId, uint32_t auiPhaseID) {
  uint8_t *form = static_cast<uint8_t *>(TESForm_GetFormByNumericID(auiSceneId));
  if (form && (form[0x28] & 1) &&
      *reinterpret_cast<const uint32_t *>(form + 0x40) > auiPhaseID) {
    void **entries = *reinterpret_cast<void ***>(form + 0x30);
    uint8_t *entry = static_cast<uint8_t *>(entries[auiPhaseID]);
    if (entry)
      entry[0x14] = 1;
  }
}
}   // namespace ns_BGSScenePhase_ScriptCallback

// @f4 0x14059f720  shared/tesforms/character/BGSScenePhase.cpp:298
namespace ns_BGSScenePhase_CheckStartConditions {
class BGSScenePhase;
extern "C" void* pPlayer_2;
extern "C" void ConditionCheckParams_ctor_TESForm(void* self, void* a2, void* a3, void* a4);
extern "C" void TESCondition_IsTrue_ConditionCheckParams(void* self, void* a2);

extern "C" void BGSScenePhase_CheckStartConditions(void* self, BGSScene* apParent)
{
    void* r9;
    if (apParent != nullptr) {
        r9 = apParent->pParentQuest;
    } else {
        r9 = nullptr;
    }
    uint8_t conditionParams[0x70];
    ConditionCheckParams_ctor_TESForm(conditionParams, pPlayer_2, nullptr, r9);
    TESCondition_IsTrue_ConditionCheckParams(self, conditionParams);
}
}   // namespace ns_BGSScenePhase_CheckStartConditions

// @f4 0x14059f770  shared/tesforms/character/BGSScenePhase.cpp:416
namespace ns_BGSScenePhase_LoadGame {
struct BGSScenePhase;

struct Member12_Object
{
	char data[0x1];
};

struct Member13_Object
{
	char data[0x1];
};

struct Member14_Object
{
	char data[0x8];
};

struct BGSScenePhase
{
	char pad00[0x12];
	Member12_Object k12;
	Member13_Object k13;
	Member14_Object k14;
    void LoadGame(unsigned __int64 auiArg1);
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSScenePhase::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k14, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k13, 1, 1);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k12, 1, 1);
}
}   // namespace ns_BGSScenePhase_LoadGame

// @f4 0x14059f7d0  shared/tesforms/character/BGSScenePhase.cpp:424
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSScenePhase_SaveGame(Src* src, Dst* dst)
{
    uint32_t idx = dst->size;
    uint8_t b0 = src->unk14;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b0;
    dst->size = idx;

    uint8_t b1 = src->unk13;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b1;
    dst->size = idx;

    uint8_t b2 = src->unk12;
    ++idx;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    dst->data[dst->size] = b2;
    dst->size = idx;
}

// @f4 0x14059f880  shared/tesforms/character/BGSScenePhase.cpp:432
// Reasoned: clears three state bytes (0x12-0x14).
struct BGSScenePhase_Revert_Object
{
    void BGSScenePhase_Revert();

    uint8_t unk00[0x12];
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

void BGSScenePhase_Revert_Object::BGSScenePhase_Revert()
{
    unk13 = 0;
    unk14 = 0;
    unk12 = 0;
}

// @f4 0x14059f8a0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSScenePhase_lambda_c5a9fa57_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14059f8d0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSScenePhase_lambda_c5a9fa57_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14059f910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScenePhase_lambda_6f7afdf1_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSScenePhase_lambda_6f7afdf1_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSScenePhase_lambda_6f7afdf1_operator_call

// @f4 0x14059f990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSScenePhase_lambda_ed24befc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSScenePhase_lambda_ed24befc_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSScenePhase_lambda_ed24befc_operator_call

// @f4 0x14059fa20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScenePhase_lambda_35707c0f_operator_call {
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

bool BGSScenePhase_lambda_35707c0f_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSScenePhase_lambda_35707c0f_operator_call

// @f4 0x14059fa70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScenePhase_lambda_35707c0f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScenePhase_lambda_35707c0f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSScenePhase_lambda_35707c0f_helper_func_cdecl

// @f4 0x14059faf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScenePhase_lambda_0980ae06_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSScenePhase_lambda_0980ae06_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSScenePhase_lambda_0980ae06_operator_call

// @f4 0x14059fb10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSScenePhase_lambda_0980ae06_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSScenePhase_lambda_0980ae06_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSScenePhase_lambda_0980ae06_helper_func_cdecl

// @f4 0x14059fb60  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSScenePhase: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSScenePhase(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14059fb80  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSScenePhase_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSScenePhase_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSScenePhase_BSIntToType

// @f4 0x14059fba0  bscore/BSTScatterTable.h:606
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
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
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

// @f4 0x14059fc70  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSScenePhase {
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
bool BSTScatterTableKernel_GetAt_BGSScenePhase(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSScenePhase

// @f4 0x14059fce0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSScenePhase {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSScenePhase(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSScenePhase

// @f4 0x14059fda0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor {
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScenePhase(HashTable* table, HashEntry* entries);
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
bool BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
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
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScenePhase(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor

// @f4 0x14059ff10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSScenePhase(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSScenePhase(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableKernel

// @f4 0x1405a00b0  shared/tesforms/world/TESObjectREFR_Events.h:92
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_ScenePhaseResultsCallBack {
extern "C" void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack;
extern "C" void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* self);

struct Cls {
    void* vtable;
    char name[0x50];
    void* unk58;
};

extern "C" Cls* REFREventCallbacks_ConcreteEventCallbackFactory_ctor_ScenePhaseResultsCallBack(Cls* self, const char* apType)
{
    self->unk58 = nullptr;
    self->vtable = &REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack;
    strncpy_s(self->name, 0x50, apType, 0x4F);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_ScenePhaseResultsCallBack

// @f4 0x1405a0180  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSScenePhase {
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

void BSTScatterTableKernel_NoOpFunctor_BGSScenePhase(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSScenePhase(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSScenePhase(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSScenePhase

// @f4 0x1405a0280  shared/tesforms/world/TESObjectREFR_Events.h:96
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_ScenePhaseResultsCallBack {
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor_ScenePhaseResultsCallBack(void** apThis)
{
	*apThis = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_ScenePhaseResultsCallBack

// @f4 0x1405a02e0  shared/tesforms/character/BGSScenePhase.cpp:43
namespace ns_ScenePhaseResultsCallBack_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct Res {
    uint8_t unk00[0x28];
    uint8_t flags;
    uint8_t unk29[0x07];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t count;
};

extern "C" void ScenePhaseResultsCallBack_operator_call(Obj* self)
{
    uint32_t index = self->unk14;
    Res* res = static_cast<Res*>(TESForm_GetFormByNumericID(self->unk10));
    if (res != nullptr && (res->flags & 1) != 0 && res->count > index) {
        void** items = static_cast<void**>(res->unk30);
        uint8_t* item = static_cast<uint8_t*>(items[index]);
        if (item != nullptr) {
            item[0x14] = 1;
        }
    }
}
}   // namespace ns_ScenePhaseResultsCallBack_operator_call

// @f4 0x1405a0320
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSScenePhase(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1405a0370
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_ScenePhaseResultsCallBack {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfScenePhaseResultsCallBack; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfScenePhaseResultsCallBack(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack;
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
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_ScenePhaseResultsCallBack

// @f4 0x1405a03e0
namespace ns_ScenePhaseResultsCallBack_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ScenePhaseResultsCallBack_scalar_deleting_dtor(void* object, uint32_t flags)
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
}   // namespace ns_ScenePhaseResultsCallBack_scalar_deleting_dtor

// @f4 0x1405a0450  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScenePhase {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSScenePhase(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSScenePhase

// @f4 0x1405a04c0  shared/tesforms/world/TESObjectREFR_Events.h:100
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_ScenePhaseResultsCallBack {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace REFREventCallbacks
{
class IEventCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IEventCallback();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

class IEventCallbackFactory
{
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory
{
public:
    virtual void Create(BSTSmartPointer<IEventCallback>& apNewObj) const;
};

template <class T>
void ConcreteEventCallbackFactory<T>::Create(BSTSmartPointer<IEventCallback>& apNewObj) const
{
    apNewObj = new T();
}
}

namespace
{
class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
{
public:
    ScenePhaseResultsCallBack() : uiUnk10(0), uiUnk14(0) {}
    virtual ~ScenePhaseResultsCallBack();
    unsigned int uiUnk10;
    unsigned int uiUnk14;
};
}

// src: PC_PDB_2019 0x1405a04c0
template class REFREventCallbacks::ConcreteEventCallbackFactory<ScenePhaseResultsCallBack>;
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_ScenePhaseResultsCallBack

// @f4 0x1405a0560  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScenePhase {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSScenePhase(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSScenePhase

// @f4 0x1405a05c0  bscore/BSTScatterTable.h:301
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSScenePhase_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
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

// @f4 0x1405a0620  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSScenePhase(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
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

// @f4 0x1405a06c0  shared/tesforms/world/TESObjectREFR_Events.h:104
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_ScenePhaseResultsCallBack {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_ScenePhaseResultsCallBack(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_ScenePhaseResultsCallBack

// @f4 0x1405a06d0  bscore/BSTScatterTable.h:236
struct ScatterSlot {
    void* key;
    void* value;
    void* link;
};

struct ScatterState {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t hint;
};

// src: reasoned name; masked probe of scatter-table slots beside BSTScatterTable::Grow at 0x1405a0900.
ScatterSlot* FindFreeScatterSlot(ScatterState* state, ScatterSlot* slots) {
    ScatterSlot* result = nullptr;
    if (state->count == 0) {
        return result;
    }
    uint32_t mask = state->capacity - 1;
    size_t hint = state->hint;
    do {
        uint32_t index = uint32_t(hint - 1) & mask;
        hint = index;
        ScatterSlot* slot = &slots[index];
        state->hint = uint32_t(hint);
        if (slot->link == nullptr) {
            result = slot;
        }
    } while (result == nullptr);
    --state->count;
    return result;
}

// @f4 0x1405a0730  shared/tesforms/world/TESObjectREFR_Events.h:108
struct ObjectWithPointer58 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *pointer58;
};

void *REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_ScenePhaseResultsCallBack(ObjectWithPointer58 *object) { return object->pointer58; }

// @f4 0x1405a0740  shared/tesforms/character/BGSScenePhase.cpp:63
namespace ns_ScenePhaseResultsCallBack_GetType {
extern void* ScenePhaseResultsCallBack_sCallbackTypeC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459daae0.
void* ScenePhaseResultsCallBack_GetType()
{
    return &ScenePhaseResultsCallBack_sCallbackTypeC;
}
}   // namespace ns_ScenePhaseResultsCallBack_GetType

// @f4 0x1405a0750  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSScenePhase_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSScenePhase_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSScenePhase_Hash

// @f4 0x1405a07e0  shared/tesforms/character/BGSScenePhase.cpp:66
namespace ns_ScenePhaseResultsCallBack_Load {


// Scene-phase result callback state. // src: PDB 1.10.155
struct ScenePhaseResultsCallBack
{
    char pad0[0x10];
    unsigned int uiSceneFormID;
    unsigned int uiPhaseID;
    char Load(BSStorage* apStorage);
};

extern "C" {
    char REFREventCallbacks_IEventCallback_Load(ScenePhaseResultsCallBack* apThis, BSStorage* apStorage);
    unsigned int BGSNumericIDIndex_GetNumericID(BGSNumericIDIndex* apIndex);
}

// `anonymous namespace'::ScenePhaseResultsCallBack::Load  // src: PDB 1.10.155
char ScenePhaseResultsCallBack::Load(BSStorage* akStorage)
{
    char loaded = REFREventCallbacks_IEventCallback_Load(this, akStorage);

    BGSNumericIDIndex formIDIndex;
    formIDIndex.cData1 = 0;
    formIDIndex.cData2 = 0;
    formIDIndex.cData3 = 0;

    bool ok = loaded != 0 && akStorage->Read(3, (unsigned char*)&formIDIndex) == 0;
    uiSceneFormID = BGSNumericIDIndex_GetNumericID(&formIDIndex);
    unsigned int phaseID;
    if (!ok || akStorage->Read(4, (unsigned char*)&phaseID) != 0)
        return 0;
    uiPhaseID = phaseID;

    return 1;
}
}   // namespace ns_ScenePhaseResultsCallBack_Load

// @f4 0x1405a0880  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScenePhase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSScenePhase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSScenePhase

// @f4 0x1405a0890  shared/tesforms/character/BGSScenePhase.h:109
namespace ns_BGSScenePhase_QCompletionConditions {
struct BGSScenePhase {
    uint64_t StartConditions;
    uint8_t unk08;
    void* QCompletionConditions();
};

void* BGSScenePhase::QCompletionConditions() {
    return &unk08;
}
}   // namespace ns_BGSScenePhase_QCompletionConditions

// @f4 0x1405a08a0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSScenePhase_SCENE_QUESTSTAGEDATA_QKey(void* self) { return self; }

// @f4 0x1405a08b0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSScenePhase(void* self) { return self; }

// @f4 0x1405a08c0  shared/tesforms/character/BGSScenePhase.h:108
// Returns the object itself.
void* BGSScenePhase_QStartConditions(void* self) { return self; }

// @f4 0x1405a08d0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSScenePhase;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714c38.
void* BSTScatterTableKernel_QTerminatorAddr_BGSScenePhase()
{
    return &BSTScatterTableKernel_deadbeef_BGSScenePhase;
}

// @f4 0x1405a08e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSScenePhase {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSScenePhase(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSScenePhase

// @f4 0x1405a08f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSScenePhase {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSScenePhase(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSScenePhase

// @f4 0x1405a0900  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSScenePhase {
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

// src: reasoned
struct ActorCombatTargetMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag> ActorCombatTargetScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(
    ActorCombatTargetScatterTable* table,
    ActorCombatTargetScatterTable::Entry* entries,
    uint32_t hash,
    ActorCombatTargetScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorCombatTargetMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSScenePhase

// @f4 0x1405a0a10  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSScenePhase {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BGSScenePhase(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSScenePhase(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSScenePhase(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSScenePhase

// @f4 0x1405a0a60  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSScenePhase {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSScenePhase(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSScenePhase(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSScenePhase(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSScenePhase

// @f4 0x1405a0a80  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSScenePhase {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSScenePhase(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSScenePhase(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSScenePhase(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSScenePhase

// @f4 0x1405a0ad0  shared/tesforms/character/BGSScenePhase.cpp:48
namespace ns_ScenePhaseResultsCallBack_Save {
// ScenePhaseResultsCallBack_Save: saves the object: its base part, then the 3-byte index of the form ID at +0x10, then the 32-bit
// value at +0x14. Returns false on the first failed write.
// src: reasoned (name unknown; the shape of a save into a storage stream)

// A form ID as a 3-byte index into the save's form-ID table.
struct FormIndex {
    FormIndex() { bytes[0] = 0; bytes[1] = 0; bytes[2] = 0; }

    uint8_t bytes[3];  // 00

    void BGSNumericIDIndex_SetNumericID(uint32_t a_formID);  // sets it from a form ID
};

struct StreamBuffer {
    uint64_t Capacity;   // 00
    uint64_t Buffer;   // 08
    uint8_t* pHead;  // 10
};

class BSStorage {
public:
    virtual void    Unk00();
    virtual void    GetSize();
    virtual void    GetPosition();
    virtual void    Seek();
    virtual void    Read();
    virtual int32_t Write(uint32_t a_size, const void* a_data);  // 28

    int32_t BSStorage_PrepareStreamBuffer(uint32_t a_size);  // makes room for a_size bytes in the buffer

    template <class T>
    int32_t WriteValue(const T& a_value)
    {
        if (UseStreamBuffer && buffer) {
            int32_t result = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (result != 0) {
                return result;
            }
            StreamBuffer* buf = buffer;
            *reinterpret_cast<T*>(buf->pHead) = a_value;
            buf->pHead += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &a_value);
    }

    uint64_t                 unk08;   // 08
    StreamBuffer* buffer;  // 10
    bool                     UseStreamBuffer;  // 18
};

class Base {
public:
    bool REFREventCallbacks_IEventCallback_Save(BSStorage* a_storage);  // saves the base part
};

class ScenePhaseResultsCallBack : public Base {
public:
    bool ScenePhaseResultsCallBack_Save(BSStorage& a_storage);

    uint64_t unk00;   // 00
    uint64_t unk08;   // 08
    uint32_t uiSceneFormID;  // 10
    uint32_t uiPhaseID;   // 14
};

bool ScenePhaseResultsCallBack::ScenePhaseResultsCallBack_Save(BSStorage& arkStorage)
{
    bool saved = REFREventCallbacks_IEventCallback_Save(&arkStorage);
    FormIndex formIDIndex;
    formIDIndex.BGSNumericIDIndex_SetNumericID(uiSceneFormID);
    if (saved && arkStorage.Write(3, &formIDIndex) == 0) {
        uint32_t v = uiPhaseID;
        if (arkStorage.WriteValue(v) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ScenePhaseResultsCallBack_Save

// @f4 0x1405a0be0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSScenePhase(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSScenePhase(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator

// @f4 0x1405a0d30  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSScenePhase(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScenePhase_SCENE_QUESTSTAGEDATA_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSScenePhase(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSScenePhase_SCENE_QUESTSTAGEDATA_BSTScatterTableHeapAllocator

// @f4 0x1405a0de0  shared/tesforms/world/TESObjectREFR_Events.h:115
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

void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_ScenePhaseResultsCallBack(Owner58* a_this, Handler58* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}

// @f4 0x1429d5430  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScenePhase {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScenePhase();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScenePhase() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScenePhase);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScenePhase

// @f4 0x1429d5460  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSScenePhase(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d5470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase

// @f4 0x1429d5480  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase

// @f4 0x1429d5490  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScenePhase;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScenePhase(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScenePhase);
}

// @f4 0x1429d54a0  shared/tesforms/character/BGSScenePhase.cpp:85
namespace ns_init_ScenePhaseResultsCallBack_sCallbackTypeC {
class BSFixedString;

extern BSFixedString ScenePhaseResultsCallBack_sCallbackTypeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScenePhaseResultsCallBack_sCallbackTypeC();
extern int atexit_atonexit(void (*cleanup)());

void init_ScenePhaseResultsCallBack_sCallbackTypeC()
{
    BSFixedString_ctor_char(&ScenePhaseResultsCallBack_sCallbackTypeC, "ScenePhaseResults");
    atexit_atonexit(atexit_ScenePhaseResultsCallBack_sCallbackTypeC);
}
}   // namespace ns_init_ScenePhaseResultsCallBack_sCallbackTypeC

// @f4 0x1429d54d0  shared/tesforms/character/BGSScenePhase.cpp:92
namespace ns_init_ScenePhaseInternal_AllQuestStageDataMap {
extern uint8_t atexit_ScenePhaseInternal_AllQuestStageDataMap;
void* atexit_atonexit(void*);

void* init_ScenePhaseInternal_AllQuestStageDataMap(void) {
    return atexit_atonexit(&atexit_ScenePhaseInternal_AllQuestStageDataMap);
}
}   // namespace ns_init_ScenePhaseInternal_AllQuestStageDataMap

// @f4 0x1429d54e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSScenePhase {
extern float DEG_1_BGSScenePhase;
extern float real_41700000;
extern float DEG_15_BGSScenePhase;

void init_DEG_15_BGSScenePhase()
{
	DEG_15_BGSScenePhase = real_41700000 * DEG_1_BGSScenePhase;
}
}   // namespace ns_init_DEG_15_BGSScenePhase

// @f4 0x1429d5500  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSScenePhase {
extern float DEG_TO_RAD_BGSScenePhase;
extern float DEG_1_BGSScenePhase;

void init_DEG_1_BGSScenePhase()
{
    DEG_1_BGSScenePhase = DEG_TO_RAD_BGSScenePhase;
}
}   // namespace ns_init_DEG_1_BGSScenePhase

// @f4 0x1429d5520  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSScenePhase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSScenePhase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSScenePhase, 0);
}

// @f4 0x1429d5530  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScenePhase {
extern float fHk2BSScaleSC_BGSScenePhase;
extern float fBS2HkScaleSC_BGSScenePhase;

float init_bhkConvert_fBS2HkScaleSC_BGSScenePhase()
{
    fBS2HkScaleSC_BGSScenePhase = 1.0f / fHk2BSScaleSC_BGSScenePhase;
    return 1.0f / fHk2BSScaleSC_BGSScenePhase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScenePhase

// @f4 0x1429d5550  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScenePhase {
extern float DEG_15_BGSScenePhase;
extern float fMaxAngleToConsiderForwardC_BGSScenePhase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScenePhase()
{
    fMaxAngleToConsiderForwardC_BGSScenePhase = DEG_15_BGSScenePhase;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScenePhase

// @f4 0x1429d5570  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSScenePhase {
extern float DEG_1_BGSScenePhase;
extern float fSmallAngleS_BGSScenePhase;

void init_Movement_Constants_fSmallAngleS_BGSScenePhase()
{
    fSmallAngleS_BGSScenePhase = DEG_1_BGSScenePhase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSScenePhase

// @f4 0x1429d5590  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScenePhase {
extern float DEG_1_BGSScenePhase;
extern float fSmallAngleSpeedS_BGSScenePhase;

void init_Movement_Constants_fSmallAngleSpeedS_BGSScenePhase()
{
    fSmallAngleSpeedS_BGSScenePhase = DEG_1_BGSScenePhase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScenePhase

// @f4 0x1429d55b0  shared/tesforms/character/BGSScenePhase.cpp:86
namespace ns_init_sScenPhaseResultsCallbackFactory {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_atonexit(void (*handler)());
void atexit_sScenPhaseResultsCallbackFactory();

extern char ScenePhaseResultsCallBack_sCallbackTypeC;
extern void* sScenPhaseResultsCallbackFactory;
extern char sScenPhaseResultsCallbackFactory_pType_0[0x50];
extern void* sScenPhaseResultsCallbackFactory_pNext;
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sScenPhaseResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&ScenePhaseResultsCallBack_sCallbackTypeC);
    sScenPhaseResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack;
    sScenPhaseResultsCallbackFactory_pNext = 0;
    strncpy_s(sScenPhaseResultsCallbackFactory_pType_0, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sScenPhaseResultsCallbackFactory);
    atexit_atonexit(atexit_sScenPhaseResultsCallbackFactory);
}
}   // namespace ns_init_sScenPhaseResultsCallbackFactory

// @f4 0x1429d5610  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSScenePhase {
extern float fBS2HkScaleSC_BGSScenePhase;
extern float vBS2HkScaleSC_BGSScenePhase;
extern float vBS2HkScaleSC_m128_f32_1_BGSScenePhase;
extern float vBS2HkScaleSC_m128_f32_2_BGSScenePhase;

void init_bhkConvert_vBS2HkScaleSC_BGSScenePhase()
{
	vBS2HkScaleSC_BGSScenePhase = fBS2HkScaleSC_BGSScenePhase;
	vBS2HkScaleSC_m128_f32_1_BGSScenePhase = fBS2HkScaleSC_BGSScenePhase;
	vBS2HkScaleSC_m128_f32_2_BGSScenePhase = fBS2HkScaleSC_BGSScenePhase;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSScenePhase

// @f4 0x1429d5640  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScenePhase {
extern float fHk2BSScaleSC_BGSScenePhase;
extern float vHk2BSScaleSC_BGSScenePhase;
extern float vHk2BSScaleSC_m128_f32_1_BGSScenePhase;
extern float vHk2BSScaleSC_m128_f32_2_BGSScenePhase;

void init_bhkConvert_vHk2BSScaleSC_BGSScenePhase()
{
	vHk2BSScaleSC_BGSScenePhase = fHk2BSScaleSC_BGSScenePhase;
	vHk2BSScaleSC_m128_f32_1_BGSScenePhase = fHk2BSScaleSC_BGSScenePhase;
	vHk2BSScaleSC_m128_f32_2_BGSScenePhase = fHk2BSScaleSC_BGSScenePhase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScenePhase

// @f4 0x142b6e020
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6e080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSScenePhase

// @f4 0x142b6e090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSScenePhase

// @f4 0x142b6e0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScenePhase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScenePhase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSScenePhase

// @f4 0x142b6e0b0
namespace ns_atexit_ScenePhaseResultsCallBack_sCallbackTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScenePhaseResultsCallBack_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void atexit_ScenePhaseResultsCallBack_sCallbackTypeC() { BSFixedString_dtor(&ScenePhaseResultsCallBack_sCallbackTypeC); }
}   // namespace ns_atexit_ScenePhaseResultsCallBack_sCallbackTypeC

// @f4 0x142b6e0c0
namespace ns_atexit_ScenePhaseInternal_AllQuestStageDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllQuestStageDataMap_at_8_BGSScenePhase;
void BSTScatterTableBase_dtor_BGSScenePhase(void *object);

void atexit_ScenePhaseInternal_AllQuestStageDataMap() { BSTScatterTableBase_dtor_BGSScenePhase(&AllQuestStageDataMap_at_8_BGSScenePhase); }
}   // namespace ns_atexit_ScenePhaseInternal_AllQuestStageDataMap

// @f4 0x142b6e0d0
namespace ns_atexit_sScenPhaseResultsCallbackFactory {
extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack[];
extern void* sScenPhaseResultsCallbackFactory;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void atexit_sScenPhaseResultsCallbackFactory()
{
    sScenPhaseResultsCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_ScenePhaseResultsCallBack;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sScenPhaseResultsCallbackFactory);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sScenPhaseResultsCallbackFactory);
}
}   // namespace ns_atexit_sScenPhaseResultsCallbackFactory
