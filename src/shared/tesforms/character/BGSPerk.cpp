// Functions of shared/tesforms/character/BGSPerk in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <new>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "shared/TESCondition.h"
#include "fields/BGSPerk.h"
#include "types/TESObjectCELL.h"
#include "types/TESConditionItem.h"
#include "types/FORM.h"
#include "types/BSFixedStringCS.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/PERK_ENTRY_TYPE.h"

// @f4 0x14056f1c0  bsmain/BSModelDB.h:365
namespace ns_BGSPerk_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSPerk_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BGSPerk_lambda_3763db3e_ctor

// @f4 0x14056f1e0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSPerk_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSPerk_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14056f220  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSPerk_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14056f230  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPerk_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPerk_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPerk_lambda_3917b636_operator_call

// @f4 0x14056f280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerk_lambda_4b841932_operator_call {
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

bool BGSPerk_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPerk_lambda_4b841932_operator_call

// @f4 0x14056f2d0  shared/tesforms/character/BGSPerk.cpp:101
namespace ns_PerkAdded_RegisterSink {
struct Object;
struct Owner;
Owner* PerkAdded_QEventSource(Object* object);
void BSTEventSource_PerkAdded_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PerkAdded_RegisterSink(Object* apSink)
{
    BSTEventSource_PerkAdded_Event_RegisterSink(PerkAdded_QEventSource(apSink), apSink);
}
}   // namespace ns_PerkAdded_RegisterSink

// @f4 0x14056f300  shared/tesforms/character/BGSPerk.cpp:106
namespace ns_PerkAdded_UnregisterSink {
struct Object;
struct Owner;
Owner* PerkAdded_QEventSource(Object* object);
void BSTEventSource_PerkAdded_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PerkAdded_UnregisterSink(Object* apSink)
{
    BSTEventSource_PerkAdded_Event_UnregisterSink(PerkAdded_QEventSource(apSink), apSink);
}
}   // namespace ns_PerkAdded_UnregisterSink

// @f4 0x14056f330  shared/tesforms/character/BGSPerk.cpp:111
namespace ns_PerkAdded_NotifyOfAddedPerk {
class Actor;
class BGSPerk;
// The lookup key handed to the registry call.  src: reasoned name
struct Event {
    void* owner;    // +0x00
    void* value;    // +0x08
    uint8_t kind;   // +0x10
};

void* PerkAdded_QEventSource(void);
void BSTEventSource_PerkAdded_Event_Notify(void* registry, Event* key);

// Builds a lookup key and hands it to the registry.  src: reasoned name
void PerkAdded_NotifyOfAddedPerk(void* apAdder, void* apPerk, uint8_t uiRank)
{
    Event key;
    key.owner = apAdder;
    key.value = apPerk;
    key.kind = uiRank;
    BSTEventSource_PerkAdded_Event_Notify(PerkAdded_QEventSource(), &key);
}
}   // namespace ns_PerkAdded_NotifyOfAddedPerk

// @f4 0x14056f530  shared/tesforms/character/BGSPerk.cpp:237
// Does nothing (an empty override or callback).
void BGSPerkEntry_SetParent()
{
}

// @f4 0x14056f540  shared/tesforms/character/BGSPerk.cpp:244
namespace ns_BGSPerkEntry_GetID {
class BGSPerkEntry;

unsigned int BGSPerkEntry_GetID(const BGSPerkEntry*)
{
    return 0xffffu;
}
}   // namespace ns_BGSPerkEntry_GetID

// @f4 0x14056f550  shared/tesforms/character/BGSPerk.cpp:1391
namespace ns_QuestPerkEntryData_LoadFrom {
struct ScrapStreamer {
    uint64_t BufferA;
    uint64_t unk08;
    uint8_t* pLoc;
};

struct QuestPerkEntryData {
    uint64_t pQuest;
    uint8_t unk08;
    uint8_t unk09;
    void LoadFrom(ScrapStreamer* stream);
};

void QuestPerkEntryData::LoadFrom(ScrapStreamer* arStreamer)
{
    uint8_t* cursor = arStreamer->pLoc;
    QuestPerkEntryData* result = this;

    uint32_t uiid = 0;
    uint8_t* bytes = (uint8_t*)&uiid;

    bytes[0] = *cursor;
    cursor++;
    arStreamer->pLoc = cursor;

    bytes[1] = *cursor;
    cursor++;
    arStreamer->pLoc = cursor;

    bytes[2] = *cursor;
    cursor++;
    arStreamer->pLoc = cursor;

    bytes[3] = *cursor;

    uint8_t* next = cursor + 1;
    arStreamer->pLoc = next;

    result->unk08 = *next;
    arStreamer->pLoc++;

    uint8_t* after = arStreamer->pLoc;
    uint8_t byte9 = *after;
    result->unk09 = byte9;
    arStreamer->pLoc++;

    result->pQuest = uiid;
}
}   // namespace ns_QuestPerkEntryData_LoadFrom

// @f4 0x14056f5d0  shared/tesforms/character/BGSPerk.cpp:253
namespace ns_BGSQuestPerkEntry_ctor {
struct TESQuest;

class BGSPerkEntry
{
public:
    BGSPerkEntry() : rank(0), priority(0) {}
    virtual ~BGSPerkEntry();

    uint8_t rank;     // 0x08
    uint8_t priority; // 0x09
};

// Reasoned: a perk entry that sets a quest stage.
class BGSQuestPerkEntry : public BGSPerkEntry
{
public:
    BGSQuestPerkEntry();
    virtual ~BGSQuestPerkEntry();

    TESQuest* quest;  // 0x10
    uint16_t  stage;  // 0x18
};

BGSQuestPerkEntry::BGSQuestPerkEntry() : quest(NULL), stage(0)
{
}
}   // namespace ns_BGSQuestPerkEntry_ctor

// @f4 0x14056f600  shared/tesforms/character/BGSPerk.cpp:263
namespace ns_BGSQuestPerkEntry_InitItem {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union QuestPerkEntryData
{
    void* pQuest;
    unsigned int id;
};

struct BGSQuestPerkEntry
{
    char unk00[0x10];
    QuestPerkEntryData Data;
};

// The game's own type descriptors: TESForm (the source type) and TESQuest (the target).
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char TESQuest_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void BGSQuestPerkEntry_InitItem(BGSQuestPerkEntry* a_self, TESForm* apOwner)
{
    if (a_self->Data.pQuest != nullptr) {
        unsigned int id = a_self->Data.id;
        TESFile* file = apOwner->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->Data.pQuest = RTDynamicCast(TESForm_GetFormByNumericID(id), 0,
                                               TESForm_RTTI_Type_Descriptor,
                                               TESQuest_RTTI_Type_Descriptor, 0);
        if (a_self->Data.pQuest == nullptr) {
            apOwner->vt1c8();
        }
    }
}
}   // namespace ns_BGSQuestPerkEntry_InitItem

// @f4 0x14056f690  shared/tesforms/character/BGSPerk.cpp:291
namespace ns_BGSQuestPerkEntry_Load {
// Scrap buffer holding one record chunk while it is parsed.
struct ChunkBuffer
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    uint8_t* data;      // 0x10: read cursor
    uint16_t id;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *data++;
    }
};

ChunkBuffer* BSStreamer_ScrapAllocator_Allocate(ChunkBuffer* self) throw();
void BSStreamer_ScrapAllocator_Free(ChunkBuffer* self) throw();

class TESFile
{
public:
    uint32_t GetTESChunk() throw();                       // current chunk type
    bool NextChunk() throw();                           // next chunk
    bool GetChunkData(void* buffer, uint32_t size) throw(); // read chunk data

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

class TESQuest;

class BGSQuestPerkEntry     // src: RTTI (owner of virtual slot 7)
{
public:
    bool Load(TESFile* file);

    char pad00[0x10];
    TESQuest* quest;        // 0x10: form ID until resolved
    uint8_t stage;          // 0x18
    uint8_t pad19;          // 0x19
};

bool BGSQuestPerkEntry::Load(TESFile* apFile)
{
    uint32_t type = apFile->GetTESChunk();
    while (type) {
        switch (type) {
        case 'ATAD': {
            ChunkBuffer buffer;
            buffer.count = apFile->chunkSize;
            BSStreamer_ScrapAllocator_Allocate(&buffer);
            buffer.data = static_cast<uint8_t*>(buffer.ptr);
            buffer.id = apFile->id;
            if (apFile->GetChunkData(buffer.ptr, buffer.count)) {
                uint32_t questID = 0;
                buffer.Read(&questID);
                buffer.Read(&stage);
                buffer.Read(&pad19);
                quest = reinterpret_cast<TESQuest*>(static_cast<uint64_t>(questID));
            }
            BSStreamer_ScrapAllocator_Free(&buffer);
            break;
        }
        case 'FKRP':
            return true;
        }
        if (!apFile->NextChunk())
            break;
        type = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSQuestPerkEntry_Load

// @f4 0x14056f7b0  shared/tesforms/character/BGSPerk.cpp:321
namespace ns_BGSQuestPerkEntry_ApplyPerkEntry {
struct Quest;
struct ObjectiveState;
struct BGSQuestPerkEntry
{
    void* dispatch;
    const char* text;
    Quest* Data_pQuest;
    uint16_t Data_uiQuestStage;
};

struct QuestUpdate
{
    uint32_t actorHandle;
    BGSQuestPerkEntry* objective;
};

struct Actor
{
    unsigned char referenceAndActorState[0x220];
    ObjectiveState* objectives;
};

bool TESQuest_EnsureQuestStarted(Quest* quest, bool* changed, bool activate);
void TESQuest_SetStage(Quest* quest, uint16_t objectiveIndex);
uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(ObjectiveState** objectives, const QuestUpdate* update);

void BGSQuestPerkEntry_ApplyPerkEntry(BGSQuestPerkEntry* objective, Actor* apActor)
{
    Quest* quest = objective->Data_pQuest;
    if (quest)
    {
        bool changed = false;
        if (TESQuest_EnsureQuestStarted(quest, &changed, true))
        {
            TESQuest_SetStage(objective->Data_pQuest, objective->Data_uiQuestStage);
            uint32_t handle;
            QuestUpdate update = { *Actor_GetActorHandle(apActor, &handle), objective };
            BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(&apActor->objectives, &update);
        }
    }
}
}   // namespace ns_BGSQuestPerkEntry_ApplyPerkEntry

// @f4 0x14056f830  shared/tesforms/character/BGSPerk.cpp:336
namespace ns_BGSQuestPerkEntry_RemovePerkEntry {
class Actor;
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(void* self, void* out, uint32_t value);

struct BGSQuestPerkEntry {
    uint8_t unk00[0x220];
};

extern "C" void BGSQuestPerkEntry_RemovePerkEntry(BGSQuestPerkEntry* self, Actor* apActor)
{
    void* out;
    uint32_t value = *static_cast<uint32_t*>(Actor_GetActorHandle(apActor, &out));
    struct {
        uint32_t value;
        uint32_t pad04;
        void* ptr;
    } local;
    local.value = value;
    local.ptr = self;
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(reinterpret_cast<uint8_t*>(apActor) + 0x220, &local, value);
}
}   // namespace ns_BGSQuestPerkEntry_RemovePerkEntry

// @f4 0x14056f8b0  shared/tesforms/character/BGSPerk.cpp:353
namespace ns_BGSAbilityPerkEntry_InitItem {
class TESFile;

// The engine form the reference is resolved against. Only GetFile, the static compile-index
// fixup and the vtable slot at +0x1c8 are used; the placeholders above it only advance the table.
struct TESForm
{
    virtual void vt000();
    virtual void vt008();
    virtual void vt010();
    virtual void vt018();
    virtual void vt020();
    virtual void vt028();
    virtual void vt030();
    virtual void vt038();
    virtual void vt040();
    virtual void vt048();
    virtual void vt050();
    virtual void vt058();
    virtual void vt060();
    virtual void vt068();
    virtual void vt070();
    virtual void vt078();
    virtual void vt080();
    virtual void vt088();
    virtual void vt090();
    virtual void vt098();
    virtual void vt0a0();
    virtual void vt0a8();
    virtual void vt0b0();
    virtual void vt0b8();
    virtual void vt0c0();
    virtual void vt0c8();
    virtual void vt0d0();
    virtual void vt0d8();
    virtual void vt0e0();
    virtual void vt0e8();
    virtual void vt0f0();
    virtual void vt0f8();
    virtual void vt100();
    virtual void vt108();
    virtual void vt110();
    virtual void vt118();
    virtual void vt120();
    virtual void vt128();
    virtual void vt130();
    virtual void vt138();
    virtual void vt140();
    virtual void vt148();
    virtual void vt150();
    virtual void vt158();
    virtual void vt160();
    virtual void vt168();
    virtual void vt170();
    virtual void vt178();
    virtual void vt180();
    virtual void vt188();
    virtual void vt190();
    virtual void vt198();
    virtual void vt1a0();
    virtual void vt1a8();
    virtual void vt1b0();
    virtual void vt1b8();
    virtual void vt1c0();
    virtual void vt1c8();

    TESFile* GetFile(int a_index);
    static void AddCompileIndex(unsigned int& a_id, TESFile* a_file);
};

// The slot holds a compiled-form id until it is resolved, and the object afterwards.
union CompiledRef
{
    void* item;
    unsigned int id;
};

struct BGSAbilityPerkEntry
{
    char unk00[0x10];
    CompiledRef ref;
};

// The game's own type descriptors: TESForm (the source type) and SpellItem (the target).
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
extern "C" const unsigned char SpellItem_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);
extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int a_id);

// Resolves the holder's compiled reference; if it does not resolve, the form fixes it up.
void BGSAbilityPerkEntry_InitItem(BGSAbilityPerkEntry* a_self, TESForm* apOwner)
{
    if (a_self->ref.item != nullptr) {
        unsigned int id = a_self->ref.id;
        TESFile* file = apOwner->GetFile(-1);
        TESForm::AddCompileIndex(id, file);
        a_self->ref.item = RTDynamicCast(TESForm_GetFormByNumericID(id), 0,
                                               TESForm_RTTI_Type_Descriptor,
                                               SpellItem_RTTI_Type_Descriptor, 0);
        if (a_self->ref.item == nullptr) {
            apOwner->vt1c8();
        }
    }
}
}   // namespace ns_BGSAbilityPerkEntry_InitItem

// @f4 0x14056f940  shared/tesforms/character/BGSPerk.cpp:383
namespace ns_BGSAbilityPerkEntry_Load {
// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_DATA = 0x41544144,
    CHUNK_PRKF = 0x464b5250
};


// The thread-safe file map of a plugin file: a BSTHashMap<unsigned int, TESFile*>.  src: PC_PDB_2019 (48 bytes)
struct Unknown_FileMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
};

// The plugin file being read.  src: PC_PDB_2019 TESFile, f4decomp_symbols.json (TESFile methods)
class BSFile;
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    Unknown_FileMap ThreadSafeFileMap;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

class SpellItem;

// A perk entry.  src: PC_PDB_2019 BGSPerkEntry
class BGSPerkEntry {
public:
    virtual bool Load(TESFile* apFile);

    uint8_t cRank;
    uint8_t cPriority;
};

// A perk entry that grants an ability.  src: PC_PDB_2019 BGSAbilityPerkEntry
class BGSAbilityPerkEntry : public BGSPerkEntry {
public:
    virtual bool Load(TESFile* apFile);

    SpellItem* pAbility;
};

// Reads the entry's chunks up to the end-of-entry marker: the ability's form ID, resolved later.
// src: PC_PDB_2019 0x14056f940
bool BGSAbilityPerkEntry::Load(TESFile* apFile)
{
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_DATA: {
            if (apFile->m_actualChunkSize != 4) {
                return false;
            }
            uint32_t iabilityID = 0;
            apFile->GetChunkData(&iabilityID, 4);
            pAbility = reinterpret_cast<SpellItem*>(static_cast<uintptr_t>(iabilityID));
            break;
        }
        case CHUNK_PRKF:
            return true;
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace ns_BGSAbilityPerkEntry_Load

// @f4 0x14056f9f0  shared/tesforms/character/BGSPerk.cpp:419
namespace ns_BGSAbilityPerkEntry_ApplyPerkEntry {
struct BGSAbilityPerkEntry;
struct Actor;
struct Object3;

struct BGSAbilityPerkEntry
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Actor
{
    uint8_t pad0[0x220];
    unsigned char m220; // +0x220
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj20
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(void*, void*, int);
Object3* Actor_GetActorHandle(void*, void*);
void Actor_AddSpell(void*, void*);

void BGSAbilityPerkEntry_ApplyPerkEntry(BGSAbilityPerkEntry* apArg1, Actor* apActor)
{
    __int64 tmp;
    StackObj20 tmp2;
    if (apArg1->m10 != 0)
    {
        Actor_AddSpell(apActor, apArg1->m10);
        int value = (Actor_GetActorHandle(apActor, &tmp))->m0;
        tmp2.m8 = apArg1;
        tmp2.m0 = value;
        BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(&apActor->m220, &tmp2, value);
    }
}
}   // namespace ns_BGSAbilityPerkEntry_ApplyPerkEntry

// @f4 0x14056fa50  shared/tesforms/character/BGSPerk.cpp:430
namespace ns_BGSAbilityPerkEntry_RemovePerkEntry {
// src: PC_PDB_2019 0x14056fa50

class Actor;
class SpellItem;
class BGSAbilityPerkEntry;

void Actor_RemoveSpell(Actor* apActor, SpellItem* apSpell);
uint32_t* Actor_GetActorHandle(Actor* apActor, uint32_t* apOut);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(void* apSource, void* apEvent);

struct PerkEntryUpdatedEvent {
    uint32_t handle;
    BGSAbilityPerkEntry* entry;
};

class BGSAbilityPerkEntry {
public:
    virtual void RemovePerkEntry(Actor* apActor);

    char pad_08[8];
    SpellItem* pAbility; // +0x10
};

void BGSAbilityPerkEntry::RemovePerkEntry(Actor* apActor) {
    if (pAbility) {
        Actor_RemoveSpell(apActor, pAbility);
        uint32_t tmp;
        PerkEntryUpdatedEvent evt;
        evt.handle = *Actor_GetActorHandle(apActor, &tmp);
        evt.entry = this;
        BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(reinterpret_cast<char*>(apActor) + 0x220, &evt);
    }
}
}   // namespace ns_BGSAbilityPerkEntry_RemovePerkEntry

// @f4 0x14056fae0  shared/tesforms/character/BGSPerk.cpp:453
namespace ns_BGSEntryPointPerkEntry_dtor {
extern void* BGSEntryPointPerkEntry_vftable[];
extern void* BGSPerkEntry_vftable[];
void BGSEntryPointPerkEntry_ClearData(void* apThis);

void BGSEntryPointPerkEntry_dtor(void** apThis)
{
	*apThis = BGSEntryPointPerkEntry_vftable;
	BGSEntryPointPerkEntry_ClearData(apThis);
	*apThis = BGSPerkEntry_vftable;
}
}   // namespace ns_BGSEntryPointPerkEntry_dtor

// @f4 0x14056fe60  shared/tesforms/character/BGSPerk.cpp:582
namespace ns_BGSEntryPointPerkEntry_ClearData {
// src: PC_PDB_2019 0x14056fe60
// BGSEntryPointPerkEntry::ClearData  --  virtual function slot 5
class TESConditionItem;
struct TESCondition {
    TESConditionItem* unused;
    ~TESCondition();
};

class MemoryManager {
    friend class BGSEntryPointPerkEntry;
public:
    void Deallocate(void* block, bool release);
protected:
    static void UpdateInitState(char* context, unsigned int* state);
};

struct BGSEntryPointFunctionData {
    virtual ~BGSEntryPointFunctionData();
};

struct EntryPointPerkEntryData {
    unsigned char bytes[8];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class BGSPerk;
class BGSEntryPointPerkEntry {
public:
    virtual void ClearData();
private:
    char base[8];
    EntryPointPerkEntryData Data;
    BGSEntryPointFunctionData* pFunctionData;
    TESCondition* pConditionsArray;
    BGSPerk* pParent;
};

void BGSEntryPointPerkEntry::ClearData()
{
    if (pConditionsArray) {
        TESCondition* conditions = pConditionsArray;
        char* block = reinterpret_cast<char*>(conditions) - 8;
        int count = *reinterpret_cast<int*>(block);
        TESCondition* item = conditions + count;
        while (--count >= 0)
            (--item)->~TESCondition();

        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    if (pFunctionData)
        delete pFunctionData;

    Data.bytes[0] = 0;
    Data.bytes[1] = 0;
    Data.bytes[2] = 0;
    pConditionsArray = nullptr;
    pFunctionData = nullptr;
}
}   // namespace ns_BGSEntryPointPerkEntry_ClearData

// @f4 0x14056ff20  shared/tesforms/character/BGSPerk.cpp:596
namespace ns_BGSEntryPointPerkEntry_InitItem {
class TESForm;
// A perk-entry effect object.  src: reasoned name
class BGSEntryPointFunctionData
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00
    virtual void Unused1();                     // 0x08
    virtual void Apply(void* pArg);             // 0x10
    virtual void Unused3();                     // 0x18
    virtual BGSEntryPointFunctionData* Clone(bool bFlag);          // 0x20
};

// One per-entry data item.  src: reasoned name
class TESConditionItem;
struct TESCondition
{
    TESConditionItem* pHead;  // 0x00
};

// The perk entry point.  src: RTTI owner (BGSEntryPointPerkEntry)
class BGSEntryPointPerkEntry
{
public:
    virtual void Unused0();      // 0x00
    virtual bool ShouldRun();    // 0x08

    uint8_t m_auUnk008[0x0a];    // 0x08
    uint8_t m_uiCount;           // 0x12
    uint8_t m_auUnk013[0x05];    // 0x13
    BGSEntryPointFunctionData* m_pEffect;           // 0x18
    TESCondition* m_pData;          // 0x20
};

// Applies the per-entry data and runs the effect.  src: reasoned name
extern "C" void TESCondition_InitItem(TESCondition* pData, void* pArg);

// Runs the perk entry point.  src: reasoned name
void BGSEntryPointPerkEntry_InitItem(BGSEntryPointPerkEntry* pThis, TESForm* apOwner)
{
    for (uint32_t i = 0; i < pThis->m_uiCount; ++i)
        TESCondition_InitItem(&pThis->m_pData[i], apOwner);
    if (pThis->m_pEffect != NULL)
    {
        BGSEntryPointFunctionData* pNew = pThis->m_pEffect->Clone(pThis->ShouldRun());
        if (pNew != NULL)
        {
            if (pThis->m_pEffect != NULL)
                pThis->m_pEffect->DeleteThis(1);
            pThis->m_pEffect = pNew;
        }
        pThis->m_pEffect->Apply(apOwner);
    }
}
}   // namespace ns_BGSEntryPointPerkEntry_InitItem

// @f4 0x140570230  shared/tesforms/character/BGSPerk.cpp:726
namespace ns_BGSEntryPointPerkEntry_SetParent {
// Sets the entry's perk, and the perk of its function data when it has one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSPerk)
class BGSPerk;

// src: RTTI (BGSEntryPointFunctionData)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    void SetParentPerk(BGSPerk* perk);   // sets the data's perk
};

// src: RTTI (BGSPerkEntry)
class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();

    unsigned char unknown008[0x10];
};

// src: RTTI (BGSEntryPointPerkEntry); the function data and perk fields are named in our own words
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    void SetParent(BGSPerk* newPerk);

    BGSEntryPointFunctionData* functionData;   // 018
    unsigned char unknown020[0x8];
    BGSPerk* perk;                             // 028
};

void BGSEntryPointPerkEntry::SetParent(BGSPerk* apParent)
{
    perk = apParent;
    if (functionData)
        functionData->SetParentPerk(apParent);
}
}   // namespace ns_BGSEntryPointPerkEntry_SetParent

// @f4 0x140570250  shared/tesforms/character/BGSPerk.cpp:736
namespace ns_BGSEntryPointPerkEntry_GetID {
// The ID of the entry's function data, or 0xFFFF without function data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSPerk)
class BGSPerk;

// src: RTTI (BGSEntryPointFunctionData)
class BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionData();
    uint16_t GetID() const;   // the data's ID
};

// src: RTTI (BGSPerkEntry)
class BGSPerkEntry
{
public:
    virtual ~BGSPerkEntry();

    unsigned char unknown008[0x10];
};

// src: RTTI (BGSEntryPointPerkEntry); the function data and perk fields are named in our own words
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    uint16_t GetID() const;

    BGSEntryPointFunctionData* functionData;   // 018
    unsigned char unknown020[0x8];
    BGSPerk* perk;                             // 028
};

uint16_t BGSEntryPointPerkEntry::GetID() const
{
    if (functionData)
        return functionData->GetID();
    return 0xFFFF;
}
}   // namespace ns_BGSEntryPointPerkEntry_GetID

// @f4 0x140570270  shared/tesforms/character/BGSPerk.cpp:769
namespace ns_BGSEntryPointPerkEntry_SetConditionParams {
struct BGSEntryPointPerkEntry
{
    unsigned __int64 field00, field08;
    unsigned char Data_cEntryPoint;
};

extern void BGSEntryPoint_SetConditionParams(int index, void* context, void* const* values);

void BGSEntryPointPerkEntry_SetConditionParams(BGSEntryPointPerkEntry* record, void* arParams, void* const* apFilterForms)
{
    BGSEntryPoint_SetConditionParams(record->Data_cEntryPoint, arParams, apFilterForms);
}
}   // namespace ns_BGSEntryPointPerkEntry_SetConditionParams

// @f4 0x140570280  shared/tesforms/character/BGSPerk.cpp:745
namespace ns_BGSEntryPointPerkEntry_ApplyPerkEntry {
struct Actor
{
    char pad000[0x220];
    char list[0x10];                // 0x220
};

class BGSEntryPointFunctionData
{
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void InitItem();
    virtual void Apply(Actor* context, void* entry);    // 0x18
};

struct ListItem
{
    uint32_t value;
    void* entry;
};

// src: RTTI (BGSEntryPointPerkEntry, virtual slot 11)
class BGSEntryPointPerkEntry
{
public:
    virtual void CheckConditionFilters();
    virtual void GetFunction();
    virtual BGSEntryPointFunctionData* GetEffect();                       // 0x10
    virtual void Unk18();
    virtual void GetType();
    virtual void ClearData();
    virtual void InitItem();
    virtual void Load();
    virtual void SetConditionParams();
    virtual void SetParent();
    virtual void GetID();
    virtual void Unk58();
    void ApplyPerkEntry(Actor* context);
};

void Actor_AddPerkEntry(Actor* context, void* entry);
uint32_t* Actor_GetActorHandle(Actor* context, uint32_t* out);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(void* list, ListItem* item);

void BGSEntryPointPerkEntry::ApplyPerkEntry(Actor* apActor)
{
    Actor_AddPerkEntry(apActor, this);
    uint32_t tmp;
    ListItem item;
    item.value = *Actor_GetActorHandle(apActor, &tmp);
    item.entry = this;
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(apActor->list, &item);
    BGSEntryPointFunctionData* effect = GetEffect();
    if (effect)
        effect->Apply(apActor, this);
}
}   // namespace ns_BGSEntryPointPerkEntry_ApplyPerkEntry

// @f4 0x140570300  shared/tesforms/character/BGSPerk.cpp:758
namespace ns_BGSEntryPointPerkEntry_RemovePerkEntry {
// The handle templates the actor API returns.  src: RTTI (specialisations)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t m_uHandle;
};


class Actor;
class BGSEntryPointPerkEntry;

namespace PerkValueEvents {

// The event sent when a perk entry changes.  src: reasoned name
struct PerkEntryUpdatedEvent {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > actor;   // +0x00
    BGSEntryPointPerkEntry* entry;                                  // +0x08
};

}

// The event source that delivers the event.  src: RTTI (template argument)
template <class T>
class BSTEventSource {
public:
    void Notify(const T& aEvent);
};

// The actor (only the two members this function touches).  src: reasoned name
class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();

    uint8_t m_pad000[0x220];
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> m_perkEntryUpdatedEventSource;   // +0x220
};

// The actor-side half of the removal.  src: traced callee
extern "C" void Actor_RemovePerkEntry(Actor* apActor, BGSEntryPointPerkEntry* pEntry);

// A perk entry at one of the entry points.  src: PC_PDB_2019 0x140570300
class BGSEntryPointPerkEntry {
public:
    virtual void RemovePerkEntry(Actor* apActor);
};

// Removes the entry from the actor and tells the perk-value listeners.
void BGSEntryPointPerkEntry::RemovePerkEntry(Actor* apActor)
{
    Actor_RemovePerkEntry(apActor, this);

    PerkValueEvents::PerkEntryUpdatedEvent event;
    event.actor = apActor->GetActorHandle();
    event.entry = this;
    apActor->m_perkEntryUpdatedEventSource.Notify(event);
}
}   // namespace ns_BGSEntryPointPerkEntry_RemovePerkEntry

// @f4 0x140570360  shared/tesforms/character/BGSPerk.cpp:1400
struct Reader
{
    uint64_t unk00;
    uint64_t unk08;
    unsigned char* cursor;
};

struct PackedResult
{
    uint64_t packed;
    unsigned char tail;
};

union Acc
{
    uint32_t value;
    unsigned char bytes[4];
};

void PerkRankData_LoadFrom(PackedResult* out, Reader* reader)
{
    Acc acc;
    acc.value = 0;
    acc.bytes[0] = *reader->cursor++;
    acc.bytes[1] = *reader->cursor++;
    acc.bytes[2] = *reader->cursor++;
    acc.bytes[3] = *reader->cursor++;
    out->tail = *reader->cursor++;
    out->packed = acc.value;
}

// @f4 0x1405703d0  shared/tesforms/character/BGSPerk.cpp:173
namespace ns_PerkRankData_operator_eq {
struct Key
{
    uint64_t unknown000;
    uint8_t unknown008;
};

bool PerkRankData_operator_eq(const Key* left, const Key* arCompare)
{
    uint64_t value = arCompare->unknown000;
    if (left->unknown000 == value && left->unknown008 == arCompare->unknown008)
        return true;
    return false;
}
}   // namespace ns_PerkRankData_operator_eq

// @f4 0x1405704c0  shared/tesforms/character/BGSPerk.cpp:790
namespace ns_BGSPerk_dtor {
// Base class subobject vtable fields of BGSPerk.  src: PDB 1.10.155
extern const unsigned char BGSPerk_vftable_TESForm[]; // BGSPerk vftable for TESForm
extern const unsigned char BGSPerk_vftable_TESFullName[]; // BGSPerk vftable for TESFullName
extern const unsigned char BGSPerk_vftable_TESDescription[]; // BGSPerk vftable for TESDescription
extern const unsigned char BGSPerk_vftable_TESIcon[]; // BGSPerk vftable for TESIcon
extern const unsigned char BaseFormComponent_vftable[]; // BaseFormComponent vftable


struct TESForm
{
    void* vftable;
    unsigned char formData[0x18];
};

struct TESFullName
{
    void* vftable;
    BSFixedString strFullName;
};

struct TESDescription
{
    void* vftable;
    unsigned char description[0x10];
};

struct TESTexture
{
    void* vftable;
    unsigned char texture[0x10];
};

struct TESIcon : TESTexture
{
};


// BGSPerk, laid out as the PDB records it.  src: PDB 1.10.155
class BGSSoundDescriptorForm;
class BGSPerk
{
public:
    TESForm form;
    TESFullName fullName;
    TESDescription description;
    TESIcon icon;
    TESCondition perkConditions;
    BSTArrayHeapAllocator perkEntries;
    BSTArrayBase entryCount;
    BGSPerk* pNextPerk;
    BGSSoundDescriptorForm* pSound;
    BSFixedString swfFile;
};

void TESForm_dtor(void* form);
void TESTexture_dtor(void* texture);
void BGSPerk_ClearData(void* perk);
void TESCondition_dtor(void* condition);
void BSTArrayBase_dtor(void* arrayBase);
void BSTArrayHeapAllocator_Deallocate(void* allocator);
void BSTArrayHeapAllocator_dtor(void* allocator);
void BSFixedStringCS_dtor(void* fixedString);

// BGSPerk::~BGSPerk  src: PDB 1.10.155
void BGSPerk_dtor(BGSPerk* perk)
{
    perk->form.vftable = (void*)BGSPerk_vftable_TESForm;
    perk->fullName.vftable = (void*)BGSPerk_vftable_TESFullName;
    perk->description.vftable = (void*)BGSPerk_vftable_TESDescription;
    perk->icon.vftable = (void*)BGSPerk_vftable_TESIcon;
    BGSPerk_ClearData(perk);
    BSFixedStringCS_dtor(&perk->swfFile);
    if (perk->perkEntries.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&perk->perkEntries);
        perk->entryCount.size = 0;
    }
    BSTArrayBase_dtor(&perk->entryCount);
    BSTArrayHeapAllocator_dtor(&perk->perkEntries);
    TESCondition_dtor(&perk->perkConditions);
    TESTexture_dtor(&perk->icon);
    perk->description.vftable = (void*)BaseFormComponent_vftable;
    BSFixedStringCS_dtor(&perk->fullName.strFullName);
    perk->fullName.vftable = (void*)BaseFormComponent_vftable;
    TESForm_dtor(perk);
}
}   // namespace ns_BGSPerk_dtor

// @f4 0x140570580  shared/tesforms/character/BGSPerk.cpp:496
extern uint8_t theMainStatusHandler;
void* MainStatus_RegisterForStageEvents(void*);

void* BGSPerk_Init(void) {
    return MainStatus_RegisterForStageEvents(&theMainStatusHandler);
}

// @f4 0x1405705a0  shared/tesforms/character/BGSPerk.cpp:506
namespace ns_BGSPerk_Kill {
struct TESObjectREFR; // src: PDB 1.10.155

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int handle;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount; // 0x08
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject; // 0x20
};

extern "C" BSPointerHandle *__fastcall TESObjectREFR_GetHandle(TESObjectREFR *a_refr, BSPointerHandle *a_handle);
extern "C" void __fastcall BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(BSPointerHandle *a_handle);

extern TESObjectREFR *spTempConditionsRefG; // src: PDB 1.10.155 spTempConditionsRefG.m_pObject

// BGSPerk::Kill  // src: PDB 1.10.155
void __fastcall BGSPerk_Kill()
{
    if (spTempConditionsRefG != nullptr)
    {
        {
            BSPointerHandle handle;
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(TESObjectREFR_GetHandle(spTempConditionsRefG, &handle));
        }

        if (spTempConditionsRefG != nullptr)
        {
            BSHandleRefObject *ref = &spTempConditionsRefG->handleRefObject;
            spTempConditionsRefG = nullptr;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_BGSPerk_Kill

// @f4 0x140570610  shared/tesforms/character/BGSPerk.cpp:1409
namespace ns_BGSPerk_ValidatePerkChains {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

// src: PC_PDB_2019 (TESForm: its flags at 0x10, form ID at 0x14, form type at 0x1a)
class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char cTESForm[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSPerk: the next perk of its chain at 0x80)
class BGSPerk : public TESForm
{
public:
    static void ValidatePerkChains();

    char cPerkData[0x80 - sizeof(TESForm)];
    BGSPerk* pNextPerk;   // 0x80
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68, so the perks at 0x950)
class TESDataHandler
{
public:
    char cData00[0x950];
    BSTArray<BGSPerk*> kPerks;   // 0x950
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS

// Checks the rank chain of every perk: a valid chain leads back round to the perk itself. A chain that runs out
// (after at least one link) or is longer than 100 links is cut at the perk.
// src: PC_PDB_2019 0x140570610
void BGSPerk::ValidatePerkChains()
{
    const BSTArray<BGSPerk*>& kPerks = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kPerks;
    for (BSTArray<BGSPerk*>::const_iterator it = kPerks.begin(), itEnd = kPerks.end(); it != itEnd; ++it)
    {
        BGSPerk* pPerk = *it;
        if (!pPerk || pPerk->IsDeleted())
            continue;
        BGSPerk* pNext = pPerk->pNextPerk;
        unsigned int uiLength = 0;
        while (pNext && pNext != pPerk && uiLength < 100)
        {
            pNext = pNext->pNextPerk;
            ++uiLength;
        }
        if (uiLength >= 100 || (!pNext && uiLength))
            pPerk->pNextPerk = 0;
    }
}
}   // namespace ns_BGSPerk_ValidatePerkChains

// @f4 0x1405706b0  shared/tesforms/character/BGSPerk.cpp:796
// Sets a perk form's data to its defaults: one rank, playable, no next perk and no sound.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSSoundDescriptorForm;

struct PerkData
{
    bool trait;
    int8_t level;
    int8_t numRanks;
    bool playable;
    bool hidden;
};

// src: RTTI (BGSPerk)
class BGSPerk
{
public:
    void InitializeData();

    unsigned char unknown000[0x58];
    PerkData data;
    unsigned char unknown05D[0x23];
    BGSPerk* nextPerk;
    BGSSoundDescriptorForm* sound;
};

void BGSPerk::InitializeData()
{
    data.trait = false;
    data.level = 0;
    data.numRanks = 1;
    data.playable = true;
    data.hidden = false;
    nextPerk = 0;
    sound = 0;
}

// @f4 0x1405706e0  shared/tesforms/character/BGSPerk.cpp:812
namespace ns_BGSPerk_ClearData {
class NiObject {
public:
    virtual void CheckConditionFilters();
    virtual void GetFunction();
    virtual void GetRTTI();
    virtual void DeleteThis(uint32_t flags);
};

struct NiPointer {
    NiObject* object;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

struct ConditionItem {
    NiPointer item;
};



extern "C" void TESCondition_ClearAllConditionItems(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
extern "C" void BSFixedStringCS_ctor_char(char*, const char*);
extern "C" void BSFixedStringCS_operator_assign(void*, void*);
extern "C" void atexit_BSFixedStringCS_QEmptyString_empty();
extern "C" int atexit(void (*callback)());

extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern char BSFixedStringCS_QEmptyString_empty[];
extern char str_empty[];

struct BGSPerk {
    uint8_t pad[0x60];
    TESCondition PerkConditions;
    Array<ConditionItem> PerkEntries;
    uint8_t pad2[0x10];
    BSFixedStringCS SWFFile;

    void BGSPerk_ClearData();
};

void BGSPerk::BGSPerk_ClearData()
{
    Array<ConditionItem>& arr = PerkEntries;
    ConditionItem* it = arr.begin();
    ConditionItem* last = arr.end();
    for (; it != last; ++it) {
        if (it->item.object)
            it->item.object->DeleteThis(1);
    }
    if (arr.data) {
        BSTArrayHeapAllocator_Deallocate(&arr);
        arr.size = 0;
    }
    TESCondition_ClearAllConditionItems(&PerkConditions);
    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        BSFixedStringCS_ctor_char(BSFixedStringCS_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    BSFixedStringCS_operator_assign(&SWFFile, BSFixedStringCS_QEmptyString_empty);
}
}   // namespace ns_BGSPerk_ClearData

// @f4 0x1405707c0  shared/tesforms/character/BGSPerk.cpp:920
namespace ns_BGSPerk_InitItemImpl {
struct BGSPerk;
struct Object2;
struct BGSPerkEntry;

struct BGSPerk
{
    uint8_t pad0[0x10];
    unsigned int iFormFlags; // +0x10
    uint8_t pad14[0x4c];
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    void* PerkEntries_pBuffer; // +0x68
    uint8_t pad70[0x8];
    int PerkEntries_iSize; // +0x78
    uint8_t pad7c[0x4];
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
};

struct Object2
{
    BGSPerkEntry* m0; // +0x0
};

struct BGSPerkEntry
{
    virtual void CheckConditionFilters();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void vf3();
    virtual void GetType();
    virtual void ClearData();
    virtual void* InitItem(BGSPerk*);
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSPerk_RTTI_Type_Descriptor[];
extern unsigned char BGSSoundDescriptorForm_RTTI_Type_Descriptor[];
void* TESForm_GetFormByNumericID(int);
void* TESForm_GetFile(BGSPerk*, int);
void* TESForm_SetInitialized(BGSPerk*, unsigned char);
void* TESForm_AddCompileIndex(void*, void*);
void* TESCondition_InitItem(void*, BGSPerk*);
void* RTDynamicCast(void*, int, void*, void*, int);

void BGSPerk_InitItemImpl(BGSPerk* apThis)
{
    int tmp;
    if ((((uint8_t)(apThis->iFormFlags >> 3) & 1)) == 0)
    {
        TESCondition_InitItem(&apThis->m60, apThis);
        void* value2;
        if (apThis->PerkEntries_iSize == 0)
        {
            value2 = 0;
        }
        else
        {
            value2 = apThis->PerkEntries_pBuffer;
        }
        void* value4;
        if (apThis->PerkEntries_iSize == 0)
        {
            value4 = 0;
        }
        else
        {
            value4 = (uint8_t*)apThis->PerkEntries_pBuffer + ((unsigned __int64)(unsigned int)apThis->PerkEntries_iSize) * 8;
        }
        Object2* value7 = (Object2*)value2;
        if (value2 != value4)
        {
            Object2* cur = (Object2*)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    cur->m0->InitItem(apThis);
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
            } while (((void*)(cur)) != value4);
            value7 = cur;
        }
        tmp = apThis->m80;
        if (apThis->m80 != 0)
        {
            void* result3 = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(&tmp, result3);
            void* result5 = TESForm_GetFormByNumericID(tmp);
            void* result6 = RTDynamicCast(result5, 0, TESForm_RTTI_Type_Descriptor, BGSPerk_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m80) = result6;
        }
        tmp = apThis->m88;
        if (apThis->m88 != 0)
        {
            void* result7 = TESForm_GetFile(apThis, -1);
            TESForm_AddCompileIndex(&tmp, result7);
            void* result9 = TESForm_GetFormByNumericID(tmp);
            void* result10 = RTDynamicCast(result9, 0, TESForm_RTTI_Type_Descriptor, BGSSoundDescriptorForm_RTTI_Type_Descriptor, 0);
            (*(void**)&apThis->m88) = result10;
        }
        TESForm_SetInitialized(apThis, 1);
    }
}
}   // namespace ns_BGSPerk_InitItemImpl

// @f4 0x140570900  shared/tesforms/character/BGSPerk.cpp:960
namespace ns_BGSPerk_Load {
// Loads a form record from the plugin file: reads every chunk (bounds, name,
// description, icon, colour data, perk-style entries, conditions).

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* data;
};

class TESForm
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};


class TESFullName
{
public:
    virtual void Unk00();
    uint64_t strFullName;
};

class TESDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class TESTexture
{
public:
    virtual void Unk00();
    uint64_t TextureName;
};

struct PerkData
{
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
    uint8_t bHidden;
};

class BGSPerkEntry
{
public:
    virtual void CheckConditionFilters(); virtual void GetFunction(); virtual void GetFunctionData(); virtual void V03();
    virtual void GetType(); virtual void ClearData(); virtual void InitItem();
    virtual bool Load(TESFile* file);    // +0x38

    uint8_t cRank;                // +0x08
    uint8_t cPriority;            // +0x09
};

class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESTexture
{
public:
    bool BGSPerk_Load(TESFile* file);

    PerkData data;              // +0x58
    uint8_t   unk5d[3];
    uint8_t   conditions[0x20];  // +0x60
    uint64_t  pNextPerk;            // +0x80
    uint64_t  pSound;           // +0x88
    uint64_t  SWFFile;         // +0x90
};

struct Bytes3
{
    uint8_t v[3];
};

struct Bytes4
{
    uint8_t v[4];
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(BGSPerk* form, TESFile* file);
void    TESForm_SetInitialized(BGSPerk* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(TESDescription* description, TESFile* file);
void    TESForm_LoadVMData(BGSPerk* form, TESFile* file);
void    TESCondition_Load(void* conditions, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
BGSPerkEntry* BGSPerkEntry_CreatePerkEntryOfType(uint8_t type, BGSPerk* owner);
void    BGSPerk_AddPerkEntry(BGSPerk* form, BGSPerkEntry* entry);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(TESTexture* icon, TESFile* file);
void    BSFixedStringCS_operator_shl(uint64_t* name, const char* text);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSPerk* form, TESFile* file);

bool BGSPerk::BGSPerk_Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x5f)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 0x44414d56:
            TESForm_LoadVMData(this, apFile);
            break;
        case 0x43534544:
            TESDescription_LoadDescriptionData(this, apFile);
            break;
        case 0x41544144:
            {
                uint32_t size = apFile->chunkSize;
                if (size != 5) {
                if (size == 3) {
                    Bytes3 value;
                    value.v[0] = 0;
                    value.v[1] = 0;
                    value.v[2] = 1;
                    TESFile_GetChunkData_uint(apFile, &value, size);
                    data.a = value.v[0];
                    data.b = value.v[1];
                    data.c = value.v[2];
                } else if (size == 4) {
                    Bytes4 value;
                    value.v[0] = 0;
                    value.v[1] = 0;
                    value.v[2] = 1;
                    value.v[3] = 1;
                    TESFile_GetChunkData_uint(apFile, &value, size);
                    data.a = value.v[0];
                    data.b = value.v[1];
                    data.c = value.v[2];
                    data.d = value.v[3];
                } else {
                    return false;
                }
                } else {
                    TESFile_GetChunkData_uint(apFile, &data, 5);
                }
            }
            break;
        case 0x41445443:
            TESCondition_Load(conditions, apFile);
            break;
        case 0x44494445:
            {
                ContextSave context(0x62);
                AutoScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* cfile = buffer.data;
                TESFile_GetChunkData_uint(apFile, cfile, apFile->chunkSize);
                SetFormEditorID(cfile);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 0x444e424f:
            LoadBounds(apFile);
            break;
        case 0x454b5250:
            {
                if (apFile->chunkSize != 3)
                    return false;
                Bytes3 value;
                TESFile_GetChunkData_uint(apFile, &value, 3);
                BGSPerkEntry* entry = BGSPerkEntry_CreatePerkEntryOfType(value.v[0], this);
                if (!entry)
                    return false;
                entry->cRank = value.v[1];
                entry->cPriority = value.v[2];
                if (!entry->Load(apFile))
                    return false;
                BGSPerk_AddPerkEntry(this, entry);
            }
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 0x4c4c5546:
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 0x4e4f4349:
            TESTexture_LoadTextureChunk(this, apFile);
            break;
        case 0x4d414e46:
            {
                char cfile[0x104];
                TESFile_GetChunkData_uint(apFile, cfile, 0x104);
                BSFixedStringCS_operator_shl(&SWFFile, cfile);
            }
            break;
        case 0x4d414e4e:
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(apFile, &value, 4);
                pNextPerk = value;
            }
            break;
        case 0x4d414e53:
            {
                uint32_t value;
                TESFile_GetChunkData_uint(apFile, &value, 4);
                pSound = value;
            }
            break;
        case 0x4e525450:
            LoadPattern(apFile);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_BGSPerk_Load

// @f4 0x140570d60  shared/tesforms/character/BGSPerk.cpp:1084
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSPerk_AddPerkEntry {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140570d60 (BGSPerk::AddPerkEntry, BGSPerk::PerkEntryRankSortFunction, layouts)
// src: PDB 1.10.155 (class, member, virtual method and template names)

class Actor;
class BGSObjectInstance;
class BGSSoundDescriptorForm;
class BGSPerk;
class TESConditionItem;
class TESFile;
struct ConditionCheckParams;
enum PERK_ENTRY_TYPE;

// src: PDB 1.10.155 (class BGSPerkEntry, size 0x10)
class BGSPerkEntry
{
public:
    BGSPerkEntry();

    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance** apFilterForms, ConditionCheckParams& arConditionParams);
    virtual unsigned char GetFunction();
    virtual void* GetFunctionData();
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const = 0;
    virtual void ClearData();
    virtual void InitItem(TESForm* apOwner);
    virtual bool Load(TESFile* apFile);
    virtual void SetConditionParams(ConditionCheckParams& arParams, BGSObjectInstance** apFilterForms);
    virtual void SetParent(BGSPerk* apPerk);
    virtual unsigned short GetID() const;
    virtual void ApplyPerkEntry(Actor* apActor) = 0;
    virtual void RemovePerkEntry(Actor* apActor) = 0;

    unsigned char cRank;      // 08
    unsigned char cPriority;  // 09
};

// src: PDB 1.10.155 (class BGSPerk, size 0x98; PerkEntries at 0x68)
class BGSPerk : public TESForm
{
public:
    bool AddPerkEntry(BGSPerkEntry* apPerkEntry);
    // src: PC_PDB_2019 0x140570fa0
    static int PerkEntryRankSortFunction(BGSPerkEntry* apPerkEntry1, BGSPerkEntry* apPerkEntry2);

    void* pFullNameVftable;                                      // 20 (TESFullName)
    BSFixedString FullName;                                      // 28
    void* pDescriptionVftable;                                   // 30 (TESDescription)
    uint64_t unk38;                                              // 38
    uint64_t unk40;                                              // 40
    void* pIconVftable;                                          // 48 (TESIcon)
    BSFixedString IconTextureName;                               // 50
    bool bTrait;                                                 // 58 (PerkData)
    unsigned char cLevel;                                        // 59
    unsigned char cNumRanks;                                     // 5A
    bool bPlayable;                                              // 5B
    bool bHidden;                                                // 5C
    TESConditionItem* pPerkConditionsHead;                       // 60 (TESCondition)
    BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator> PerkEntries;  // 68
    BGSPerk* pNextPerk;                                          // 80
    BGSSoundDescriptorForm* pSound;                              // 88
    BSFixedString SWFFile;                                       // 90 (BSFixedStringCS)
};

// src: PDB 1.10.155 (BSTArray utility templates, defined in header so interprocedural analysis sees arValue is read-only)
template <class T, class TCompare, class TAllocator, class TKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TKey& arValue, TCompare& arFunctor, bool& abFound)
{
    abFound = false;
    unsigned int uiSize = arArray.size;
    if (uiSize == 0)
        return 0;

    int iLow = 0;
    int iHigh = static_cast<int>(uiSize) - 1;
    int iFound = -1;
    while (iLow <= iHigh && iFound == -1) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, static_cast<const T*>(arArray.QBuffer())[iMid]);
        if (iCmp > 0)
            iLow = iMid + 1;
        else if (iCmp < 0)
            iHigh = iMid - 1;
        else {
            iFound = iMid;
            abFound = true;
        }
    }
    return static_cast<unsigned int>(iFound != -1 ? iFound : iLow);
}

template <class T, class TCompare, class TAllocator, class TKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TKey& arValue, TCompare& arFunctor)
{
    bool bFound = false;
    return FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
}

template <class T, class TAllocator, class TKey>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TKey& arValue)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = 0; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i) {
        if (static_cast<const T*>(arArray.QBuffer())[i] == arValue)
            uiFound = i;
    }
    return uiFound;
}

template <class T, class TCompare, class TAllocator, class TKey>
unsigned int AddSorted(BSTArray<T, TAllocator>& arArray, const TKey& arValue, TCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiIndex != static_cast<unsigned int>(-1)) {
        BSTArrayAllocatorFunctor<TAllocator> allocator(&arArray);
        if (arArray.InsertUninitialized(allocator, arArray.QBuffer(), arArray.QAllocSize(), uiIndex, sizeof(T))) {
            T* pSlot = &static_cast<T*>(arArray.QBuffer())[uiIndex];
            if (pSlot)
                new (pSlot) T(arValue);
        }
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x140570d60
bool BGSPerk::AddPerkEntry(BGSPerkEntry* apPerkEntry)
{
    if (apPerkEntry && Find(PerkEntries, apPerkEntry) == static_cast<unsigned int>(-1)) {
        AddSorted(PerkEntries, apPerkEntry, PerkEntryRankSortFunction);
        apPerkEntry->SetParent(this);
        return true;
    }
    return false;
}
}   // namespace ns_BGSPerk_AddPerkEntry
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140570e60  shared/tesforms/character/BGSPerk.cpp:1126
namespace ns_BGSPerk_RemovePerkEntry {
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(uint32_t auiNumArgs, void** apArgs);  // slot 0 (names as in the Skyrim layout)
    virtual uint8_t GetFunction();
    virtual void* GetFunctionData();
    virtual ~BGSPerkEntry();                                                  // slot 3

    unsigned char cRank;      // 0x08
    unsigned char cPriority;  // 0x09
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }

    template <class U>
    uint32_t Find(const U& arItem)
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }
};

template <class T, class Allocator, class U>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const U& arItem)
{
    uint32_t uiIndex = arArray.Find(arItem);
    if (uiIndex != (uint32_t)-1)
        arArray.RemoveFast(uiIndex);
    return uiIndex != (uint32_t)-1;
}

class BGSPerk
{
public:
    void RemovePerkEntry(BGSPerkEntry* apPerkEntry);

    char pad00[0x68];
    BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator> PerkEntries;  // 0x68
};

// src: PC_PDB_2019 0x140570e60
void BGSPerk::RemovePerkEntry(BGSPerkEntry* apPerkEntry)
{
    RemoveFirstEqual(PerkEntries, apPerkEntry);
    delete apPerkEntry;
}
}   // namespace ns_BGSPerk_RemovePerkEntry

// @f4 0x140570ea0  shared/tesforms/character/BGSPerk.cpp:1181
namespace ns_BGSPerk_GetIsPlayable {
extern uint64_t pPlayer_2;
uint64_t TESConditionItem_IsTrue_TESObjectREFR(uint64_t, uint64_t, uint64_t);

// The callers read the result from al. The original compiler left it there by itself; Clang has to be told.
#ifdef __clang__
#define F4_RESULT char
#define F4_RETURN(value) return value
char BGSPerk_GetIsPlayable(int64_t) __asm__("?BGSPerk_GetIsPlayable@ns_BGSPerk_GetIsPlayable@@YAX_J@Z");
#else
#define F4_RESULT void
#define F4_RETURN(value) return
#endif
F4_RESULT BGSPerk_GetIsPlayable(int64_t self)

{
  char value1;
  uint64_t *value2;

  value1 = *(char *)&((fields::BGSPerk *)self)->Data_bPlayable;
  if (value1 != '\0') {
    value2 = *(uint64_t * *)&((fields::BGSPerk *)self)->PerkConditions_pHead;
    do {
      if (value2 == (uint64_t *)0x0) {
        F4_RETURN(value1);
      }
      if (*(short *)(value2 + 3) == 0x46) {
        value1 = (char)(TESConditionItem_IsTrue_TESObjectREFR((uint64_t)(value2),(uint64_t)(pPlayer_2),(uint64_t)(0)));
      }
      value2 = (uint64_t *)*value2;
    } while (value1 != '\0');
  }
  F4_RETURN(value1);
}
#undef F4_RESULT
#undef F4_RETURN
}   // namespace ns_BGSPerk_GetIsPlayable

// @f4 0x140570fa0  shared/tesforms/character/BGSPerk.cpp:1142
struct CompareItem {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20();
    uint8_t priority;
    uint8_t subPriority;
};

int BGSPerk_PerkEntryRankSortFunction(CompareItem* a, CompareItem* b)
{
    if (a->priority < b->priority)
        return -1;
    if (a->priority > b->priority)
        return 1;
    if (a->subPriority > b->subPriority)
        return -1;
    if (a->subPriority < b->subPriority)
        return 1;
    int va = a->unk20();
    int vb = b->unk20();
    if (va < vb)
        return -1;
    va = a->unk20();
    vb = b->unk20();
    return va > vb ? 1 : 0;
}

// @f4 0x140571050  shared/tesforms/character/BGSPerk.cpp:1164
namespace ns_BGSPerk_PerkEntryPrioritySortFunction {
struct BGSPerkEntry
{
    unsigned char unknown[8];
    unsigned char index, priority;
};

int BGSPerk_PerkEntryPrioritySortFunction(BGSPerkEntry* apPerkEntry1, BGSPerkEntry* apPerkEntry2)
{
    if (apPerkEntry1->priority > apPerkEntry2->priority) return -1;
    if (apPerkEntry1->priority < apPerkEntry2->priority) return 1;
    if (apPerkEntry1->index < apPerkEntry2->index) return -1;
    return apPerkEntry1->index > apPerkEntry2->index;
}
}   // namespace ns_BGSPerk_PerkEntryPrioritySortFunction

// @f4 0x140571090  shared/tesforms/character/BGSPerk.cpp:1210
namespace ns_BGSPerk_ApplyPerk {

class BGSPerk;

namespace PerkAdded
{
    struct Event
    {
        Actor* pActor;
        BGSPerk* pPerk;
        unsigned char cRank;
    };
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

extern "C" BSTEventSource<PerkAdded::Event>* PerkAdded_QEventSource();

class BGSPerkEntry
{
public:
    virtual void CheckConditionFilters();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void vf18();
    virtual void GetType();
    virtual void ClearData();
    virtual void InitItem();
    virtual void Load();
    virtual void SetConditionParams();
    virtual void SetParent();
    virtual void GetID();
    virtual void ApplyPerkEntry(Actor* apActor);
    virtual void RemovePerkEntry(Actor* apActor);

    unsigned char cRank;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSPerk : public TESForm
{
public:
    void ApplyPerk(Actor* apActor, unsigned char acOldRank, unsigned char acNewRank);

    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t TextureName_pData;
    uint64_t kData;
    TESConditionItem* pPerkConditions;
    BSTArray<BGSPerkEntry*> PerkEntries;
};

// src: PC_PDB_2019 0x140571090
void BGSPerk::ApplyPerk(Actor* apActor, unsigned char acOldRank, unsigned char acNewRank)
{
    for (BSTArray<BGSPerkEntry*>::iterator it = PerkEntries.begin(), itEnd = PerkEntries.end(); it != itEnd; ++it)
    {
        BGSPerkEntry* pEntry = *it;
        if (pEntry)
        {
            unsigned int uiEntryRank = static_cast<unsigned int>(pEntry->cRank) + 1;
            if (uiEntryRank == acOldRank)
                pEntry->RemovePerkEntry(apActor);
            else if (uiEntryRank == acNewRank)
                pEntry->ApplyPerkEntry(apActor);
        }
    }

    apActor->ResetCachedValuesForPerk();

    PerkAdded::Event kEvent;
    kEvent.pActor = apActor;
    kEvent.pPerk = this;
    kEvent.cRank = acNewRank;
    PerkAdded_QEventSource()->Notify(kEvent);
}
}   // namespace ns_BGSPerk_ApplyPerk

// @f4 0x140571190  shared/tesforms/character/BGSPerk.cpp:1240
namespace ns_BGSPerk_RemovePerk {
class Actor;
struct BGSPerkEntry
{
    virtual ~BGSPerkEntry();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void Unk03();
    virtual void GetType();
    virtual void ClearData();
    virtual void InitItem();
    virtual void Load();
    virtual void SetConditionParams();
    virtual void SetParent();
    virtual void GetID();
    virtual void ApplyPerkEntry();
    virtual void RemovePerkEntry(void* arg);
};

struct ChildArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSPerkEntry** begin()
    {
        BGSPerkEntry** first = 0;
        if (size)
            first = static_cast<BGSPerkEntry**>(data);
        return first;
    }

    BGSPerkEntry** end()
    {
        BGSPerkEntry** last = 0;
        if (size)
            last = static_cast<BGSPerkEntry**>(data) + size;
        return last;
    }
};

struct BGSPerk
{
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t TextureName;
    uint64_t unk58;
    uint64_t PerkConditions;
    ChildArray children;

    void BGSPerk_RemovePerk(Actor* arg);
};

// Passes the argument to every child in the array (slot 12), skipping empty entries.
void BGSPerk::BGSPerk_RemovePerk(Actor* apActor)
{
    for (BGSPerkEntry* child : children) {
        if (child)
            child->RemovePerkEntry(apActor);
    }
}
}   // namespace ns_BGSPerk_RemovePerk

// @f4 0x1405711f0  shared/tesforms/character/BGSPerk.cpp:1249
namespace ns_BGSPerk_AddPerkEntryPoints {

class BGSPerkEntry {
public:
    virtual ~BGSPerkEntry();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void Slot3();
    virtual int GetType();
    virtual void ClearData();
    virtual void InitItem();
    virtual void Load();
    virtual void SetConditionParams();
    virtual void SetParent();
    virtual void GetID();
    virtual void ApplyToActor(Actor* apActor);
    uint8_t cRank;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator ibegin() { iterator it = { begin() }; return it; }
    iterator iend() { iterator it = { end() }; return it; }
    T* begin() { T* p = 0; if (size) p = (T*)data; return p; }
    T* end() { T* p = 0; if (size) p = (T*)data + size; return p; }
};

class TESConditionItem;
class BGSPerk {
public:
    void AddPerkEntryPoints(Actor* apActor, unsigned char acRank);
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t u30;
    uint64_t u38;
    uint64_t u40;
    uint64_t u48;
    uint64_t u50;
    uint64_t Data;
    TESConditionItem* PerkConditions;
    BSTArray<BGSPerkEntry*> PerkEntries;
};

// src: PC_PDB_2019 0x1405711f0
void BGSPerk::AddPerkEntryPoints(Actor* apActor, unsigned char acRank)
{
    for (BSTArray<BGSPerkEntry*>::iterator it = PerkEntries.ibegin(), end = PerkEntries.iend(); it != end; ++it) {
        BGSPerkEntry* entry = *it;
        if (entry && entry->cRank + 1 == acRank && entry->GetType() == 2)
            entry->ApplyToActor(apActor);
    }
}
}   // namespace ns_BGSPerk_AddPerkEntryPoints

// @f4 0x140571690  shared/tesforms/character/BGSPerk.cpp:1360
namespace ns_BGSPerk_GetSPECIALForPerk {
// src: PC_PDB_2019 0x140571690

struct ActorValueInfo;

struct TESConditionItem
{
    TESConditionItem* next;              // 0x00
    char pad0[0x18 - 0x08];
    unsigned short comparisonType;       // 0x18
    char pad1[0x20 - 0x1a];
    ActorValueInfo* value;               // 0x20
    char pad2[0x30 - 0x28];
    unsigned char comparisonOp;          // 0x30

    float GetComparisonValue() const;
};

struct BGSPerk
{
    char pad0[0x60];
    TESConditionItem* conditions;        // 0x60

    void GetSPECIALForPerk(ActorValueInfo*& arSPECIALInfo, unsigned int& aSPECIALValue) const;
};

void BGSPerk::GetSPECIALForPerk(ActorValueInfo*& arSPECIALInfo, unsigned int& aSPECIALValue) const
{
    TESConditionItem* item = conditions;
    arSPECIALInfo = 0;
    aSPECIALValue = 0;

    if (!item)
        return;

    for (; item; item = item->next)
    {
        if (arSPECIALInfo)
            break;

        unsigned short type = item->comparisonType;
        if (type == 0x1ee || type == 0x115)
        {
            arSPECIALInfo = item->value;

            unsigned char op = item->comparisonOp;
            op = (unsigned char)((op >> 5) - 2);
            if (op > 1)
                aSPECIALValue = 0;
            else
                aSPECIALValue = (unsigned int)(long long)item->GetComparisonValue();
        }
    }
}
}   // namespace ns_BGSPerk_GetSPECIALForPerk

// @f4 0x140571740  shared/tesforms/character/BGSPerk.cpp:121
uint32_t BGSPerk_FindPerkInRanksVisitor_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value2 != value1)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
            return 0;
        }
        return 1;
    }
    return 1;
}

// @f4 0x140571770  shared/tesforms/character/BGSPerk.cpp:139
namespace ns_BGSPerk_AddPerkVisitor_operator_call {
struct Manager;

extern Manager* TaskQueueInterface_pInstance;

struct Owner {
    uint8_t unk00[0x5a];
    uint8_t maxLevel;
};

struct Source {
    void* unk00;
    void* target;
    Owner* owner;
    uint8_t level;
    bool changed;
};

struct Record {
    Owner* owner;
    uint8_t level;
};

void TaskQueueInterface_QueueApplyPerk(Manager* manager, void* target, Owner* owner, uint8_t oldLevel, uint8_t newLevel);

// Moves the record to the source's level when it belongs to the same owner and the level is allowed.
uint32_t BGSPerk_AddPerkVisitor_operator_call(Source* source, Record* apPerkRankData)
{
    if (apPerkRankData && apPerkRankData->owner == source->owner && apPerkRankData->level != source->level &&
        source->level <= source->owner->maxLevel) {
        TaskQueueInterface_QueueApplyPerk(TaskQueueInterface_pInstance, source->target, source->owner, apPerkRankData->level, source->level);
        apPerkRankData->level = source->level;
        source->changed = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSPerk_AddPerkVisitor_operator_call

// @f4 0x1405717f0  shared/tesforms/character/BGSPerk.cpp:161
namespace ns_BGSPerk_ApplyPerksVisitor_operator_call {
uint64_t TaskQueueInterface_QueueApplyPerk(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

extern uint64_t TaskQueueInterface_pInstance;

uint32_t BGSPerk_ApplyPerksVisitor_operator_call(uint64_t arg1, uint64_t apPerkRankData)
{
    if (apPerkRankData == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apPerkRankData);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(apPerkRankData + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value4 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueApplyPerk(value4, value3, value1, 0, static_cast<uint8_t>(static_cast<uint32_t>(value2)));
    return BSContainer::Continue;
}
}   // namespace ns_BGSPerk_ApplyPerksVisitor_operator_call

// @f4 0x140571830  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSPerk_lambda_750c1e7b_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140571860  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSPerk_lambda_750c1e7b_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSPerk_lambda_750c1e7b_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSPerk_lambda_750c1e7b_helper_func_cdecl

// @f4 0x140571890  shared/tesforms/character/BGSPerk.cpp:94
namespace ns_PerkAdded_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S2_BGSPerk;
extern LocalBSTEventSource evtSource_BGSPerk;
void atexit_PerkAdded_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S2_BGSPerk & 1)) {
        S2_BGSPerk |= 1;
        evtSource_BGSPerk.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_PerkAdded_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSPerk;
}
}   // namespace ns_PerkAdded_QEventSource

// @f4 0x1405719c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPerk_lambda_7e127bf0_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPerk_lambda_7e127bf0_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPerk_lambda_7e127bf0_operator_call

// @f4 0x140571a40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPerk_lambda_1e33c37c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSPerk_lambda_1e33c37c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSPerk_lambda_1e33c37c_operator_call

// @f4 0x140571ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPerk_lambda_483b3411_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPerk_lambda_483b3411_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPerk_lambda_483b3411_operator_call

// @f4 0x140571b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerk_lambda_1d3acd34_operator_call {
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

bool BGSPerk_lambda_1d3acd34_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPerk_lambda_1d3acd34_operator_call

// @f4 0x140571bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerk_lambda_1d3acd34_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPerk_lambda_1d3acd34_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSPerk_lambda_1d3acd34_helper_func_cdecl

// @f4 0x140571c40  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSPerk_lambda_41a1a380_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140571c60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerk_lambda_41a1a380_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSPerk_lambda_41a1a380_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPerk_lambda_41a1a380_helper_func_cdecl

// @f4 0x140571c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerk_lambda_c4dbb8ce_operator_call {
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

bool BGSPerk_lambda_c4dbb8ce_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPerk_lambda_c4dbb8ce_operator_call

// @f4 0x140571ce0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPerk_lambda_c4dbb8ce_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPerk_lambda_c4dbb8ce_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSPerk_lambda_c4dbb8ce_helper_func_cdecl

// @f4 0x140571d40  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSPerkEntry_BSTArrayHeapAllocator {
struct Object;
struct Object2;
struct BGSPerkEntry;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    BGSPerkEntry* m0; // +0x0
};

struct BGSPerkEntry
{
    virtual void CheckConditionFilters();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void vf3(int);
};

void BSTArrayHeapAllocator_Deallocate(Object*);

void ClearArray_BGSPerkEntry_BSTArrayHeapAllocator(Object* arArray, unsigned char abFreeMemory)
{
    void* value;
    if (arArray->m10 == 0)
    {
        value = 0;
    }
    else
    {
        value = arArray->m0;
    }
    void* value3;
    if (arArray->m10 == 0)
    {
        value3 = 0;
    }
    else
    {
        value3 = (uint8_t*)arArray->m0 + ((unsigned __int64)(unsigned int)arArray->m10) * 8;
    }
    Object2* value5 = (Object2*)value;
    if (value != value3)
    {
        Object2* cur = (Object2*)value;
        do
        {
            if (cur->m0 != 0)
            {
                cur->m0->vf3(1);
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != value3);
        value5 = cur;
    }
    if (arArray->m0 != 0)
    {
        if (abFreeMemory != 0)
        {
            BSTArrayHeapAllocator_Deallocate(arArray);
        }
        arArray->m10 = 0;
    }
}
}   // namespace ns_ClearArray_BGSPerkEntry_BSTArrayHeapAllocator

// @f4 0x140571e60  bscore/bstarrayalg.h:197
namespace ns_Find_PerkAdded_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PerkAdded_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PerkAdded_Event_ArrayEqualFunctor

// @f4 0x140571eb0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PerkAdded_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PerkAdded_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PerkAdded_Event

// @f4 0x140571f00  bscore/bstarrayalg.h:197
namespace ns_Find_PerkValueEvents_PerkEntryUpdatedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PerkValueEvents_PerkEntryUpdatedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PerkValueEvents_PerkEntryUpdatedEvent_ArrayEqualFunctor

// @f4 0x140571f50  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent

// @f4 0x140571fa0  bscore/bstarrayalg.h:197
namespace ns_Find_BGSPerkEntry {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSPerkEntry(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSPerkEntry

// @f4 0x140571ff0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t unknown0c;
    uint32_t count;

    uint32_t Find_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry(void* const& value) const;
};

uint32_t PointerArray::Find_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry(void* const& arValue) const
{
    const uint32_t notFound = uint32_t(-1);
    uint32_t found = notFound;
    uint32_t index = 0;
    const uint32_t length = count;
    if (length)
    {
        do
        {
            if (found != notFound)
                break;
            if (entries[index] == arValue)
                found = index;
            ++index;
        } while (index < length);
    }
    return found;
}
}   // namespace ns_Find_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry

// @f4 0x140572040  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BGSPerkEntry {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct LocalBSTArray {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_BGSPerkEntry(const LocalBSTArray& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSPerkEntry

// @f4 0x1405720e0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BGSPerkEntry_int_bool {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1405720e0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSPerkEntry_int_bool

// @f4 0x140572180  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSPerkEntry_ArrayElementDeleter {
// src: PC_PDB_2019 0x140572180

class BGSPerkEntry
{
public:
    virtual void CheckConditionFilters();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void DeleteThis(uint32_t auiFlags);
};

struct PerkEntryAllocator
{
    BGSPerkEntry** data;     // +0x00
    uint32_t capacity;       // +0x08
};

struct PerkEntryArray : PerkEntryAllocator
{
    uint32_t size;           // +0x10

    BGSPerkEntry** begin()
    {
        BGSPerkEntry** first = 0;
        if (size)
            first = data;
        return first;
    }

    BGSPerkEntry** end()
    {
        BGSPerkEntry** last = 0;
        if (size)
            last = data + size;
        return last;
    }

    int BSTArray_ForEach_BGSPerkEntry_ArrayElementDeleter(void* arFunctor);
};

// Deletes every perk entry held by the array.
int PerkEntryArray::BSTArray_ForEach_BGSPerkEntry_ArrayElementDeleter(void* functor)
{
    BGSPerkEntry** it = begin();
    BGSPerkEntry** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->DeleteThis(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSPerkEntry_ArrayElementDeleter

// @f4 0x1405721e0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ApplyPerkEntryPointsVisitor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


enum PERK_ENTRY_TYPE
{
    kPerkEntryQuest = 0,
    kPerkEntryAbility = 1,
    kPerkEntryEntryPoint = 2
};

// One effect of a perk rank: a quest stage, an ability or an entry point.
class BGSPerkEntry
{
public:
    virtual bool CheckConditionFilters(uint32_t auiArgCount, void** appArgs) = 0;
    virtual uint8_t GetFunction() = 0;
    virtual void* GetFunctionData() = 0;
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() = 0;
    // The next six slots are not called here; their names are provisional and only their positions matter.
    virtual void ReleaseReferences();
    virtual void InitItem();
    virtual void SaveEntry();
    virtual void LoadEntry();
    virtual void PostLoad();
    virtual void RemovePerkEntry(Actor* apOwner);
    virtual void ApplyPerkEntry(Actor* apOwner);

    uint8_t cRank;
    uint8_t cPriority;
};

namespace
{
    // Applies the entry points of one perk rank to an actor.
    struct ApplyPerkEntryPointsVisitor
    {
        BSContainer::ForEachResult operator()(BGSPerkEntry* apEntry)
        {
            if (apEntry && apEntry->cRank + 1 == cRank && apEntry->GetType() == kPerkEntryEntryPoint)
            {
                apEntry->ApplyPerkEntry(pOwner);
            }
            return BSContainer::kContinue;
        }

        Actor* pOwner;
        uint8_t cRank;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_ApplyPerkEntryPointsVisitor(Functor& arFunctor) const;
};

// src: PC_PDB_2019 0x1405721e0
// BSTArray<BGSPerkEntry*>::ForEach<ApplyPerkEntryPointsVisitor>: calls the functor for each element until it stops.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>::BSTArray_ForEach_ApplyPerkEntryPointsVisitor<ApplyPerkEntryPointsVisitor>(
    ApplyPerkEntryPointsVisitor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSPerkEntry* const& rpEntry : *this)
    {
        eResult = arFunctor(rpEntry);
        if (eResult != BSContainer::kContinue)
        {
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_ApplyPerkEntryPointsVisitor

// @f4 0x140572270  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_ApplyPerkVisitor {
class Listener2 {
public:
    virtual void v00(void* a);
    virtual void v01(void* a);
    virtual void v02(void* a);
    virtual void v03(void* a);
    virtual void v04(void* a);
    virtual void v05(void* a);
    virtual void v06(void* a);
    virtual void v07(void* a);
    virtual void v08(void* a);
    virtual void v09(void* a);
    virtual void v10(void* a);
    virtual void v11(void* a);
    virtual void v12(void* a);
    virtual void v13(void* a);
};

struct Event {
    void* data;
    uint8_t kind;
    uint8_t other;
};

class ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Listener2** begin() const { return empty() ? 0 : static_cast<Listener2**>(data); }
    Listener2** end() const { return empty() ? 0 : static_cast<Listener2**>(data) + size; }
};

class Dispatcher {
public:
    int Dispatch(Event* ev);

    ListenerArray listeners;
};

int Dispatcher::Dispatch(Event* functor)
{
    for (Listener2* l : listeners) {
        if (l) {
            uint32_t k = (uint32_t)*((uint8_t*)l + 8) + 1;
            if (k == functor->kind) {
                (*(void (**)(Listener2*, void*))(*(uint8_t**)l + 0x60))(l, functor->data);
            } else if (k == functor->other) {
                (*(void (**)(Listener2*, void*))(*(uint8_t**)l + 0x58))(l, functor->data);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_ApplyPerkVisitor

// @f4 0x1405722f0  bscore/BSTArray.h:676
class Item
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030(void* value);
};

class ItemList
{
public:
    uint32_t BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_InitItemsPerkVisitor(void* const& target);

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_InitItemsPerkVisitor(void* const& target)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        Item* item = *begin;
        if (item)
            item->unknown030(target);
    }
    return 1;
}

// @f4 0x140572350  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_RemovePerkVisitor {
struct BGSPerkEntry {
    virtual ~BGSPerkEntry();
    virtual void GetFunction();
    virtual void GetFunctionData();
    virtual void Unk03();
    virtual void GetType();
    virtual void ClearData();
    virtual void InitItem();
    virtual void Load();
    virtual void SetConditionParams();
    virtual void SetParent();
    virtual void GetID();
    virtual void ApplyPerkEntry();
    virtual void RemovePerkEntry(void* value);
};

struct TargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSPerkEntry** begin()
    {
        BGSPerkEntry** first = 0;
        if (size)
            first = static_cast<BGSPerkEntry**>(data);
        return first;
    }
    BGSPerkEntry** end()
    {
        BGSPerkEntry** last = 0;
        if (size)
            last = static_cast<BGSPerkEntry**>(data) + size;
        return last;
    }
};

// Passes the value to every target in the array.
int BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_RemovePerkVisitor(TargetArray& targets, void* const& functor)
{
    for (BGSPerkEntry* target : targets) {
        if (target)
            target->RemovePerkEntry(functor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ForEach_RemovePerkVisitor

// @f4 0x1405723b0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_545ed3d3 {
class BGSPerk : public TESForm
{
public:
    bool IsDeletedFlagSet() const { return (static_cast<uint8_t>(iFormFlags >> 5) & 1) != 0; }

    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t TextureName_pData;
    uint64_t unk58;
    uint64_t PerkConditions_pHead;
    uint64_t PerkEntries_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    BGSPerk* pNextPerk;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct TESDataHandlerHeader
{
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
    void* pObjectList;
};

struct PerkCycleCheckLambda
{
    const uint32_t* pMaxDepth;

    bool operator()(TESForm* apForm) const
    {
        BGSPerk* pPerk = static_cast<BGSPerk*>(apForm);
        if (pPerk && !pPerk->IsDeletedFlagSet())
        {
            BGSPerk* pCur = pPerk->pNextPerk;
            uint32_t uiDepth = 0;
            while (pCur && pCur != pPerk && uiDepth < *pMaxDepth)
            {
                pCur = pCur->pNextPerk;
                ++uiDepth;
            }
            if (uiDepth >= *pMaxDepth || (!pCur && uiDepth != 0))
            {
                pPerk->pNextPerk = 0;
            }
        }
        return true;
    }
};

class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, const PerkCycleCheckLambda& arFunc);

    TESDataHandlerHeader kHeader;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1405723b0
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const PerkCycleCheckLambda& arFunc)
{
    BSTArray<TESForm*>& rArray = pFormArrayA[static_cast<int32_t>(aeType)];
    BSTArray<TESForm*>::iterator it = rArray.begin();
    BSTArray<TESForm*>::iterator itEnd = rArray.end();
    for (; it != itEnd; ++it)
    {
        if (!arFunc(*it))
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_545ed3d3

// @f4 0x140572450  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_QuestPerkEntryData {
// A temporary buffer of a given size, allocated and freed by the two routines.
struct ScratchBuffer {
    ScratchBuffer(uint32_t bytes) throw() : size(bytes) { BSStreamer_ScrapAllocator_Allocate(); }
    ~ScratchBuffer() throw() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate() throw();
    void BSStreamer_ScrapAllocator_Free() throw();

    uint8_t* data;
    uint32_t size;
};

// A temporary buffer together with the position reading has reached in it.
struct ChunkReader : ScratchBuffer {
    ChunkReader(uint32_t bytes, const uint16_t& fileVersion) throw() : ScratchBuffer(bytes), cursor(data), version(fileVersion)
    {
    }

    // Copies the next bytes of the buffer into the value.
    template <class Type>
    void Read(Type& value) throw()
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (uint32_t i = 0; i < sizeof(Type); ++i) {
            bytes[i] = *cursor++;
        }
    }

    const uint8_t* cursor;
    uint16_t version;
};

// What the chunk holds: a form (stored as its id until it is resolved) and a 16-bit value.
class TESQuest;
struct QuestPerkEntryData {
    void* pQuest;
    uint16_t uiQuestStage;
};

struct TESFile {
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size) throw();
    bool TESFile_GetChunkDataStructStream_QuestPerkEntryData(QuestPerkEntryData* data);

    uint64_t unk00;
    uint64_t pThreadSafeParent;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk30;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// Reads the current chunk into a temporary buffer and takes the form id and the 16-bit value from it. Returns whether
// the chunk could be read.
bool TESFile::TESFile_GetChunkDataStructStream_QuestPerkEntryData(QuestPerkEntryData* aStruct)
{
    ChunkReader buffer(m_actualChunkSize, m_currentform_sFormVersion);
    bool read = TESFile_GetChunkData_uint(buffer.data, buffer.size);
    if (read) {
        uint32_t formID = 0;
        buffer.Read(formID);
        buffer.Read(aStruct->uiQuestStage);
        aStruct->pQuest = reinterpret_cast<void*>(static_cast<uintptr_t>(formID));
    }
    return read;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_QuestPerkEntryData

// @f4 0x140572530  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PerkAdded_Event_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_PerkAdded_Event_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PerkAdded_Event_ArrayEqualFunctor

// @f4 0x140572590  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PerkAdded_Event {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_PerkAdded_Event(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PerkAdded_Event

// @f4 0x1405725f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PerkValueEvents_PerkEntryUpdatedEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_PerkValueEvents_PerkEntryUpdatedEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_PerkValueEvents_PerkEntryUpdatedEvent_ArrayEqualFunctor

// @f4 0x140572650  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool IsInArray_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent(void* const& value) const;
};

bool PointerArray::IsInArray_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent(void* const& arValue) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == arValue)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent

// @f4 0x1405726b0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSPerkEntry {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSPerkEntry(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSPerkEntry

// @f4 0x140572750  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSPerkEntry_BSTArrayHeapAllocator_BGSPerkEntry

// @f4 0x1405727f0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BGSPerkEntry {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_BGSPerkEntry(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_BGSPerkEntry(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_BGSPerkEntry(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BGSPerkEntry

// @f4 0x140572840  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ExtraInstanceData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ExtraInstanceData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ExtraInstanceData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ExtraInstanceData_ctor

// @f4 0x140572870  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140572890  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_ctor

// @f4 0x1405728b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ctor

// @f4 0x140572940  bscore/bstevent.h:126
namespace ns_BSTEventSource_PerkAdded_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkAdded_Event_ctor

// @f4 0x1405729b0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSPerk_95_ctor {
class BGSPerk;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<BGSPerk, 95>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(95, this);
}
}   // namespace ns_ConcreteFormFactory_BGSPerk_95_ctor

// @f4 0x140572a90
namespace ns_BSScrapArray_ExtraInstanceData_dtor {
extern "C" {
void BSScrapArrayAllocator_Deallocate(void* self);
void BSTArrayBase_dtor(uint32_t* self);
}

struct ExtraInstanceData {
    virtual void Destroy(uint32_t flag) = 0;
    uint64_t pNext;
    uint64_t f10;
    uint64_t pBase;
    uint64_t spData;
};

struct Container {
    uint64_t f00;
    ExtraInstanceData* elements;
    uint64_t f10;
    uint32_t count;
};

// BSScrapArray_ExtraInstanceData_dtor: destroy the elements, then release the array block.
void BSScrapArray_ExtraInstanceData_dtor(Container* self)
{
    ExtraInstanceData* p = self->elements;
    if (p) {
        uint32_t c = self->count;
        if (c) {
            uint64_t n = c;
            do {
                p->Destroy(0);
                ++p;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSScrapArray_ExtraInstanceData_dtor

// @f4 0x140572af0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkAdded_EventPtrArray::BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140572b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_dtor {
struct BGSPerkEntry;  // BGSPerkEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSPerkEntryPtrArray::BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140572b70  bscore/BSTArray.inl:155
namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_dtor {
struct ExtraInstanceData
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x20];
};

struct Object
{
    uint8_t unknown000[0x8];
    ExtraInstanceData* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_ExtraInstanceData_BSScrapArrayAllocator_dtor(Object* object)
{
    ExtraInstanceData* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_dtor

// @f4 0x140572c30
namespace ns_BSTEventSource_PerkAdded_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkAdded_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkAdded_Event_dtor

// @f4 0x140572cd0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSPerk_95_dtor {
class BGSPerk;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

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
ConcreteFormFactory<BGSPerk, 95>::~ConcreteFormFactory()
{
    UnregisterFormFactory(95);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSPerk_95_dtor

// @f4 0x140572e30  bscore/bstarrayalg.h:114
struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018(int value) = 0;
};

int BSContainer_ArrayElementDeleter_BGSPerkEntry_operator_call(void* context, Interface* target)
{
    if (target != NULL)
    {
        target->unknown018(1);
    }
    return 1;
}

// @f4 0x140572e90  shared/tesforms/character/BGSPerk.cpp:897
class Node
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t GetType();                 // 0x20
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Attach(void* value);          // 0x58

    uint8_t depth;              // 0x08
};

// Visit callback: attaches the value to direct children (one level deeper) of type 2.
struct AttachVisitor
{
    uint32_t ApplyPerkEntryPointsVisitor_operator_call(Node* node);

    void* value;                // 0x00
    uint8_t depth;              // 0x08
};

uint32_t AttachVisitor::ApplyPerkEntryPointsVisitor_operator_call(Node* node)
{
    if (node && node->depth + 1 == depth && node->GetType() == 2)
        node->Attach(value);
    return 1;
}

// @f4 0x140572ee0  shared/tesforms/character/BGSPerk.cpp:849
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);

uint64_t ApplyPerkVisitor_operator_call(uint64_t *argument1,int64_t *argument2)

{

  if (argument2 != (int64_t *)0x0) {

    if (*(uint8_t *)(argument2 + 1) + 1 == (uint32_t)*(uint8_t *)(argument1 + 1)) {

      (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x60)))((uint64_t)(argument2), (uint64_t)(*argument1));

      return 1;

    }

    if (*(uint8_t *)(argument2 + 1) + 1 == (uint32_t)*(uint8_t *)((int64_t)argument1 + 9)) {

      (*reinterpret_cast<const StoredCallback2*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*argument1));

    }

  }

  return 1;

}

// @f4 0x140572f30  shared/tesforms/character/BGSPerk.cpp:827
namespace ns_InitItemsPerkVisitor_operator_call {
struct BGSPerkEntry
{
    virtual void CheckConditionFilters() = 0;
    virtual void GetFunction() = 0;
    virtual void GetFunctionData() = 0;
    virtual void unknown018() = 0;
    virtual void GetType() = 0;
    virtual void ClearData() = 0;
    virtual void InitItem(uint64_t value) = 0;
};

struct Source
{
    uint64_t unknown000;
};

uint32_t InitItemsPerkVisitor_operator_call(Source* source, BGSPerkEntry* apPerkEntry)
{
    if (apPerkEntry != NULL)
    {
        apPerkEntry->InitItem(source->unknown000);
    }
    return BSContainer::Continue;
}
}   // namespace ns_InitItemsPerkVisitor_operator_call

// @f4 0x140572f60  shared/tesforms/character/BGSPerk.cpp:877
namespace ns_RemovePerkVisitor_operator_call {
struct BGSPerkEntry
{
    virtual void CheckConditionFilters() = 0;
    virtual void GetFunction() = 0;
    virtual void GetFunctionData() = 0;
    virtual void unknown018() = 0;
    virtual void GetType() = 0;
    virtual void ClearData() = 0;
    virtual void InitItem() = 0;
    virtual void Load() = 0;
    virtual void SetConditionParams() = 0;
    virtual void SetParent() = 0;
    virtual void GetID() = 0;
    virtual void ApplyPerkEntry() = 0;
    virtual void RemovePerkEntry(void* value) = 0;
};

struct Owner
{
    void* unknown000;
};

int RemovePerkVisitor_operator_call(Owner* owner, BGSPerkEntry* apPerkEntry)
{
    if (apPerkEntry != NULL)
    {
        apPerkEntry->RemovePerkEntry(owner->unknown000);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RemovePerkVisitor_operator_call

// @f4 0x140572fb0
namespace ns_TESCondition_vector_deleting_dtor {
struct StringEntry;
struct TESCondition
{
    StringEntry* pHead;

    void* TESCondition_vector_deleting_dtor(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESCondition_dtor(TESCondition* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeStringStorage(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

void* TESCondition::TESCondition_vector_deleting_dtor(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        TESCondition* end = this + count;
        while (--count >= 0)
        {
            TESCondition_dtor(--end);
        }
        if (flags & 1)
        {
            FreeStringStorage(header);
        }
        return header;
    }

    TESCondition_dtor(this);
    if (flags & 1)
    {
        FreeStringStorage(this);
    }
    return this;
}
}   // namespace ns_TESCondition_vector_deleting_dtor

// @f4 0x140573090
namespace ns_ConcreteFormFactory_BGSPerk_95_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSPerk_95_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSPerk; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSPerk(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSPerk_95_vftable;
    IFormFactory_UnregisterFormFactory(95);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSPerk_95_scalar_deleting_dtor

// @f4 0x140573100
namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_scalar_deleting_dtor {
// ConcreteObjectFormFactory_BGSPerk_95_39_0_scalar_deleting_dtor: virtual slot 0 of ?$ConcreteObjectFormFactory@VBGSPerk@@$0FP@$0CH@$0A@ (src: RTTI).
// The stored vftable belongs to ?$ConcreteFormFactory@VBGSPerk@@$0FP@@ (src: RTTI).

extern "C" {
    void IFormFactory_UnregisterFormFactory(unsigned char a);
    void IFormFactory_dtor(void* self);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char ConcreteFormFactory_BGSPerk_95_vftable;

struct ConcreteFormFactoryBase {
    void* vftable;
};

ConcreteFormFactoryBase* ConcreteObjectFormFactory_BGSPerk_95_39_0_scalar_deleting_dtor(ConcreteFormFactoryBase* self, int flags)
{
    self->vftable = (void*)&ConcreteFormFactory_BGSPerk_95_vftable;
    IFormFactory_UnregisterFormFactory(0x5f);
    IFormFactory_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_scalar_deleting_dtor

// @f4 0x140573170
namespace ns_BGSAbilityPerkEntry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSPerkEntry_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSAbilityPerkEntry_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSPerkEntry_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSAbilityPerkEntry_scalar_deleting_dtor

// @f4 0x1405731c0
namespace ns_BGSEntryPointPerkEntry_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSEntryPointPerkEntry_vftable[];
    extern char BGSPerkEntry_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSEntryPointPerkEntry_ClearData(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSEntryPointPerkEntry_scalar_deleting_dtor {
    void* vptr;

    BGSEntryPointPerkEntry_scalar_deleting_dtor(int flag);
};

BGSEntryPointPerkEntry_scalar_deleting_dtor::BGSEntryPointPerkEntry_scalar_deleting_dtor(int flag)
{
    vptr = BGSEntryPointPerkEntry_vftable;
    BGSEntryPointPerkEntry_ClearData(this);
    vptr = BGSPerkEntry_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BGSEntryPointPerkEntry_scalar_deleting_dtor

// @f4 0x140573230
namespace ns_BGSPerk_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPerk_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPerk_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSPerk_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPerk_scalar_deleting_dtor

// @f4 0x140573290
namespace ns_BGSPerkEntry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSPerkEntry_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPerkEntry_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSPerkEntry_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSPerkEntry_scalar_deleting_dtor

// @f4 0x1405732e0
namespace ns_BGSQuestPerkEntry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSPerkEntry_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSQuestPerkEntry_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSPerkEntry_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSQuestPerkEntry_scalar_deleting_dtor

// @f4 0x140573330
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_MainStatus_StageEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* MainStatusHandler_scalar_deleting_dtor_BGSPerk(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_MainStatus_StageEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x140573380  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_Add

// @f4 0x1405733e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PerkEntryUpdatedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PerkEntryUpdatedEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PerkEntryUpdatedEvent

// @f4 0x140573440  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PerkAdded {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkAdded_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkAdded_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PerkAdded

// @f4 0x140573480  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PerkEntryUpdatedEvent {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PerkEntryUpdatedEvent

// @f4 0x1405734c0  shared/tesforms/character/BGSPerk.h:116
namespace ns_BGSPerkEntry_CheckConditionFilters {
class BGSPerkEntry;

bool BGSPerkEntry_CheckConditionFilters(const BGSPerkEntry*)
{
    return false;
}
}   // namespace ns_BGSPerkEntry_CheckConditionFilters

// @f4 0x1405734d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkAdded_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140573500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PerkEntryUpdatedEvent {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PerkEntryUpdatedEvent

// @f4 0x140573530  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Clear {
struct BGSPerkEntry;  // BGSPerkEntry

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSPerkEntryPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Clear

// @f4 0x140573560  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_Clear {
struct ExtraInstanceData
{
    virtual ~ExtraInstanceData();
    char pad08[0x20];
};

struct Container
{
    char pad00[8];
    ExtraInstanceData* data;          // 0x08
    char pad10[8];
    uint32_t size;                    // 0x18

    void BSTArray_ExtraInstanceData_BSScrapArrayAllocator_Clear(bool freeMemory);
};

void BSScrapArrayAllocator_Deallocate(Container* self);

void Container::BSTArray_ExtraInstanceData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    ExtraInstanceData* p = data;
    if (p)
    {
        uint32_t n = size;
        if (n)
        {
            uint64_t k = n;
            ExtraInstanceData* e = p;
            do { e->~ExtraInstanceData(); ++e; --k; } while (k);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
}
}   // namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_Clear

// @f4 0x1405735d0  shared/tesforms/character/BGSPerk.h:125
// Does nothing (an empty override or callback).
void BGSPerkEntry_ClearData()
{
}

// @f4 0x1405735e0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ConstructDefaultItems {
// ExtraInstanceData (40 bytes)
struct ExtraInstanceData {
    // ExtraInstanceData::ExtraInstanceData  // src: modding community (Buffout 4 PDB)
    void ExtraInstanceData_ctor_ExtraDataObjects();

    uint8_t bytes[40];
};
class ScrapHeap;

// BSTArray<ExtraInstanceData, BSScrapArrayAllocator>
struct ExtraInstanceDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void ExtraInstanceDataArrayScrap::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    ExtraInstanceData* item = &static_cast<ExtraInstanceData*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->ExtraInstanceData_ctor_ExtraDataObjects();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x140573630  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSPerk_95_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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


// BGSPerk: a form class (0x98 bytes).
class BGSPerk {
public:
    // BGSPerk::BGSPerk  // src: modding community (Buffout 4 PDB)
    TESForm* BGSPerk_ctor();
};

// ConcreteFormFactory<BGSPerk, 95>: makes the forms of type 95.
class BGSPerkFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new BGSPerk.
TESForm* BGSPerkFormFactory::Create()
{
    void* memory = GetMemoryManager().Allocate(0x98, 0, false);  // sizeof(BGSPerk)
    if (memory) {
        return static_cast<BGSPerk*>(memory)->BGSPerk_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSPerk_95_Create

// @f4 0x140573680  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PerkAdded {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PerkAdded()
{
}
}   // namespace ns_BSTArray_DestructItems_PerkAdded

// @f4 0x140573690  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PerkValueEvents()
{
}

// @f4 0x1405736a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405736b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_DestructItems {
struct ExtraInstanceData
{
    virtual void unk00(int flags) = 0;

    uint64_t pNext;
    uint64_t unk10;
    uint64_t pBase;
    uint64_t spData;
};

struct Owner
{
    void* field00;
    ExtraInstanceData* elements;
};

void BSTArray_ExtraInstanceData_BSScrapArrayAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    ExtraInstanceData* element = (ExtraInstanceData*)((char*)owner->elements + (uint64_t)aiStartIndex * 40);
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_DestructItems

// @f4 0x140573730  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSPerk_95_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSPerk;

const ENUM_FORM_ID kPERK = static_cast<ENUM_FORM_ID>(0x5F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSPerk, kPERK>*)
{
    return kPERK;
}
}   // namespace ns_ConcreteFormFactory_BGSPerk_95_GetFormID

// @f4 0x140573740  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSPerk_95_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSPerk_95_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSPerk_95_GetFormName

// @f4 0x140573750  shared/tesforms/character/BGSPerk.h:296
namespace ns_BGSEntryPointPerkEntry_GetFunction {
struct BGSEntryPointPerkEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t Data_cEntryPoint;
    uint8_t Data_cFunction;
};

unsigned int BGSEntryPointPerkEntry_GetFunction(BGSEntryPointPerkEntry* self) {
    return self->Data_cFunction;
}
}   // namespace ns_BGSEntryPointPerkEntry_GetFunction

// @f4 0x140573760  shared/tesforms/character/BGSPerk.h:117
namespace ns_BGSPerkEntry_GetFunction {
class BGSPerkEntry;

bool BGSPerkEntry_GetFunction(const BGSPerkEntry*)
{
    return false;
}
}   // namespace ns_BGSPerkEntry_GetFunction

// @f4 0x140573770  shared/tesforms/character/BGSPerk.h:297
namespace ns_BGSEntryPointPerkEntry_GetFunctionData {
class BGSEntryPointFunctionData;
struct BGSEntryPointPerkEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BGSEntryPointFunctionData* pFunctionData;
};

void* BGSEntryPointPerkEntry_GetFunctionData(BGSEntryPointPerkEntry* self) {
    return self->pFunctionData;
}
}   // namespace ns_BGSEntryPointPerkEntry_GetFunctionData

// @f4 0x140573780  shared/tesforms/character/BGSPerk.h:118
class BGSPerkEntry;

int BGSPerkEntry_GetFunctionData(const BGSPerkEntry*)
{
    return 0;
}

// @f4 0x140573790  shared/tesforms/character/BGSPerk.h:457
namespace ns_BGSPerk_GetLevel {
class TESFileArray;
struct BGSPerk {
  void *unk00;
  TESFileArray* SourceFiles;
  void *unk10;
  void *unk18;
  void *unk20;
  void *strFullName;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *TextureName;
  uint8_t Data_bTrait;
  uint8_t Data_cLevel;
    int GetLevel() const;
};

int BGSPerk::GetLevel() const { return Data_cLevel; }
}   // namespace ns_BGSPerk_GetLevel

// @f4 0x1405737a0  shared/tesforms/character/BGSPerk.h:453
namespace ns_BGSPerk_GetNumRanks {
struct BGSPerk {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t TextureName;
    uint16_t unk58;
    uint8_t Data_cNumRanks;
    unsigned int GetNumRanks();
};

unsigned int BGSPerk::GetNumRanks() {
    return Data_cNumRanks;
}
}   // namespace ns_BGSPerk_GetNumRanks

// @f4 0x1405737b0  shared/formcomponents/TESForm.h:235
int ConcreteObjectFormFactory_BGSPerk_95_39_0_GetObjectCategory(void* self)
{
    return 0;
}

// @f4 0x1405737c0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSPerk_95_39_0_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_GetObjectName

// @f4 0x1405737d0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSPerk;

const OBJECT_TYPE kBGSPerkObjectType = static_cast<OBJECT_TYPE>(39);
typedef ConcreteObjectFormFactory<
    BGSPerk, static_cast<ENUM_FORM_ID>(0x5F),
    kBGSPerkObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSPerkObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSPerkObjectFactory*)
{
    return kBGSPerkObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPerk_95_39_0_GetObjectType

// @f4 0x1405737e0  shared/tesforms/character/BGSPerk.h:143
namespace ns_BGSPerkEntry_GetPriority {
struct BGSPerkEntry {
    uint64_t unk00;
    uint8_t cRank;
    uint8_t cPriority;
    unsigned int GetPriority();
};

unsigned int BGSPerkEntry::GetPriority() {
    return cPriority;
}
}   // namespace ns_BGSPerkEntry_GetPriority

// @f4 0x1405737f0  shared/tesforms/character/BGSPerk.h:142
namespace ns_BGSPerkEntry_GetRank {
struct BGSPerkEntry {
    uint64_t unk00;
    uint8_t cRank;
    unsigned int GetRank();
};

unsigned int BGSPerkEntry::GetRank() {
    return cRank;
}
}   // namespace ns_BGSPerkEntry_GetRank

// @f4 0x140573800  shared/tesforms/character/BGSPerk.h:242
// src: RTTI .?AVBGSAbilityPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSAbilityPerkEntry {
public:
    virtual uint32_t GetType();  // vtable slot 4
};

// Returns the constant 1 for this class.
uint32_t BGSAbilityPerkEntry::GetType()
{
    return 1;
}

// @f4 0x140573810  shared/tesforms/character/BGSPerk.h:294
// src: RTTI .?AVBGSEntryPointPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSEntryPointPerkEntry {
public:
    virtual uint32_t GetType();  // vtable slot 4
};

// Returns the constant 2 for this class.
uint32_t BGSEntryPointPerkEntry::GetType()
{
    return 2;
}

// @f4 0x140573820  shared/tesforms/character/BGSPerk.h:201
namespace ns_BGSQuestPerkEntry_GetType {
class BGSQuestPerkEntry;

int BGSQuestPerkEntry_GetType(const BGSQuestPerkEntry*)
{
    return PERK_ENTRY_TYPE_QUEST;
}
}   // namespace ns_BGSQuestPerkEntry_GetType

// @f4 0x140573830  shared/tesforms/character/BGSPerk.h:126
namespace ns_BGSPerkEntry_InitItem {
// src: RTTI .?AVBGSPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPerkEntry {
public:
    virtual void InitItem();  // vtable slot 6
    virtual bool Load();  // vtable slot 7
};

// Does nothing in this class.
void BGSPerkEntry::InitItem()
{
}
}   // namespace ns_BGSPerkEntry_InitItem

// @f4 0x140573840  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Insert

// @f4 0x1405738b0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_InsertUninitialized {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

uint64_t BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_InsertUninitialized(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 8);
    return callResult1;
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1405738f0  shared/tesforms/character/BGSPerk.h:133
namespace ns_BGSPerkEntry_Load {
// src: RTTI .?AVBGSPerkEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPerkEntry {
public:
    virtual void InitItem();  // vtable slot 6
    virtual bool Load();  // vtable slot 7
};

// Always answers true for this class.
bool BGSPerkEntry::Load()
{
    return true;
}
}   // namespace ns_BGSPerkEntry_Load

// @f4 0x140573900  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkPerkAdded_Event;  // BSTEventSink<PerkAdded::Event>

// BSTArray<BSTEventSink<PerkAdded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkAdded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkAdded_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPerkAdded_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140573930  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PerkEntryUpdatedEvent {
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent;  // BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkValueEvents_PerkEntryUpdatedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPerkValueEvents_PerkEntryUpdatedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PerkEntryUpdatedEvent

// @f4 0x140573960  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_MoveItems {
struct BGSPerkEntry;  // BGSPerkEntry

// BSTArray<BGSPerkEntry*, BSTArrayHeapAllocator>
struct BGSPerkEntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSPerkEntryPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSPerkEntry*));
}
}   // namespace ns_BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_MoveItems

// @f4 0x140573990  bscore/bstevent.h:207
namespace ns_BSTEventSource_PerkAdded_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PerkAdded_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PerkAdded_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkAdded_Event_Notify

// @f4 0x140573c90  bscore/bstevent.h:207
namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_Notify

// @f4 0x140573f90  shared/tesforms/character/BGSPerk.cpp:78
namespace ns_MainStatusHandler_ProcessEvent_BGSPerk {
void BGSPerk_ValidatePerkChains(void* object, const uint32_t& value);

int MainStatusHandler_ProcessEvent_BGSPerk(void* object, const uint32_t& arEvt)
{
    if (arEvt == 2)
        BGSPerk_ValidatePerkChains(object, arEvt);
    return Continue;
}
}   // namespace ns_MainStatusHandler_ProcessEvent_BGSPerk

// @f4 0x140573fe0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PerkAdded_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PerkAdded_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkAdded_Event_RegisterSink

// @f4 0x140574190  bscore/BSTArray.inl:1040
void BSTArray_BGSPerkEntry_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1405741f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140574250  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_PerkEntryUpdatedEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1405742b0  shared/tesforms/character/BGSPerk.h:134
// Does nothing (an empty override or callback).
void BGSPerkEntry_SetConditionParams()
{
}

// @f4 0x1405742c0  shared/tesforms/character/BGSPerk.h:464
namespace ns_BGSPerk_SetNextPerk {
struct BGSPerk {
    char m_pad_0x0[0x80];
    void* pNextPerk;
    void SetNextPerk(BGSPerk* v);
};

void BGSPerk::SetNextPerk(BGSPerk* apPerk) { pNextPerk = apPerk; }
}   // namespace ns_BGSPerk_SetNextPerk

// @f4 0x1405742d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_SetSize {
// An element of the array; 40 bytes, with a virtual destroy function at offset 0.
struct ExtraInstanceData // src: PDB 1.10.155
{
    virtual void Destroy(unsigned int flags) = 0; // src: reasoned
    unsigned char unused[32];
};


// Layout: allocator at 0, count at 0x18. // src: PDB 1.10.155
template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    bool SetSize(unsigned int aiNewSize);
};

bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* self, unsigned int count, unsigned int itemSize);
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* self, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
void BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ConstructDefaultItems(BSTArray<ExtraInstanceData, BSScrapArrayAllocator>* self, unsigned int index, unsigned int count);
void BSTArray_ExtraInstanceData_BSScrapArrayAllocator_DestructItems(BSTArray<ExtraInstanceData, BSScrapArrayAllocator>* self, unsigned int index, unsigned int count);

// Change the number of elements, growing or shrinking the backing block as needed.
bool BSTArray<ExtraInstanceData, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize) // src: PC_PDB_2019 0x1405742d0
{
    bool result = true;

    if (aiNewSize == 0)
    {
        char* pBuffer = static_cast<char*>(this->data);
        if (pBuffer != nullptr)
        {
            unsigned int iSize = this->size;
            if (iSize != 0)
            {
                for (uint64_t i = iSize; i != 0; --i)
                {
                    reinterpret_cast<ExtraInstanceData*>(pBuffer)->Destroy(0);
                    pBuffer += sizeof(ExtraInstanceData);
                }
            }
            this->size = 0;
        }
    }
    else
    {
        unsigned int iSize = this->size;
        if (aiNewSize == iSize)
        {
            result = true;
        }
        else
        {
            unsigned int uiAllocSize = this->capacity;
            if (aiNewSize > uiAllocSize)
            {
                bool allocated;
                if (uiAllocSize == 0)
                    allocated = BSScrapArrayAllocator_Allocate(this, aiNewSize, uiAllocSize + sizeof(ExtraInstanceData));
                else
                    allocated = BSScrapArrayAllocator_Reallocate(this, aiNewSize, iSize, 0, 0, sizeof(ExtraInstanceData));

                result = allocated;
                if (allocated)
                {
                    BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ConstructDefaultItems(this, this->size, aiNewSize - this->size);
                }
            }
            else if (aiNewSize < iSize)
            {
                BSTArray_ExtraInstanceData_BSScrapArrayAllocator_DestructItems(this, aiNewSize, iSize - aiNewSize);
            }
            else
            {
                BSTArray_ExtraInstanceData_BSScrapArrayAllocator_ConstructDefaultItems(this, this->size, aiNewSize - this->size);
            }
        }
    }

    if (result)
        this->size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_ExtraInstanceData_BSScrapArrayAllocator_SetSize

// @f4 0x1405743c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PerkAdded_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_PerkAdded_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_PerkAdded_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_PerkAdded_Event_UnregisterSink

// @f4 0x1429d3ff0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPerk {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPerk();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPerk() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPerk);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPerk

// @f4 0x1429d4020  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSPerk()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d4030  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk

// @f4 0x1429d4040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk

// @f4 0x1429d4050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk

// @f4 0x1429d4060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPerk {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPerk;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPerk(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPerk);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPerk

// @f4 0x1429d4070  shared/tesforms/character/BGSPerk.cpp:490
namespace ns_init_ConditionLock {
extern int ConditionLock_uiLockCount;

void init_ConditionLock()
{
    ConditionLock_uiLockCount = 0;
}
}   // namespace ns_init_ConditionLock

// @f4 0x1429d4080  bscore/bscoremath.h:47
extern float DEG_1_BGSPerk;
extern float real_41700000;
extern float DEG_15_BGSPerk;

void init_DEG_15_BGSPerk()
{
	DEG_15_BGSPerk = real_41700000 * DEG_1_BGSPerk;
}

// @f4 0x1429d40a0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSPerk {
extern float DEG_TO_RAD_BGSPerk;
extern float DEG_1_BGSPerk;

void init_DEG_1_BGSPerk()
{
    DEG_1_BGSPerk = DEG_TO_RAD_BGSPerk;
}
}   // namespace ns_init_DEG_1_BGSPerk

// @f4 0x1429d40c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSPerk[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPerk()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPerk, 0);
}

// @f4 0x1429d40d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSPerk {
extern float fHk2BSScaleSC_BGSPerk;
extern float fBS2HkScaleSC_BGSPerk;

float init_bhkConvert_fBS2HkScaleSC_BGSPerk()
{
    fBS2HkScaleSC_BGSPerk = 1.0f / fHk2BSScaleSC_BGSPerk;
    return 1.0f / fHk2BSScaleSC_BGSPerk;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSPerk

// @f4 0x1429d40f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPerk {
extern float DEG_15_BGSPerk;
extern float fMaxAngleToConsiderForwardC_BGSPerk;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPerk()
{
    fMaxAngleToConsiderForwardC_BGSPerk = DEG_15_BGSPerk;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPerk

// @f4 0x1429d4110  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSPerk {
extern float DEG_1_BGSPerk;
extern float fSmallAngleS_BGSPerk;

void init_Movement_Constants_fSmallAngleS_BGSPerk()
{
    fSmallAngleS_BGSPerk = DEG_1_BGSPerk;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSPerk

// @f4 0x1429d4130  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSPerk {
extern float DEG_1_BGSPerk;
extern float fSmallAngleSpeedS_BGSPerk;

void init_Movement_Constants_fSmallAngleSpeedS_BGSPerk()
{
    fSmallAngleSpeedS_BGSPerk = DEG_1_BGSPerk;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSPerk

// @f4 0x1429d4150  shared/tesforms/character/BGSPerk.cpp:53
namespace ns_init_sPerkFactory {
extern void* sPerkFactory;
extern void* ConcreteObjectFormFactory_BGSPerk_95_39_0_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sPerkFactory();
int atexit_atonexit(void (*apFunc)());

void init_sPerkFactory()
{
	IFormFactory_RegisterFormFactory(0x5f, &sPerkFactory);
	sPerkFactory = ConcreteObjectFormFactory_BGSPerk_95_39_0_vftable;
	atexit_atonexit(atexit_sPerkFactory);
}
}   // namespace ns_init_sPerkFactory

// @f4 0x1429d4180  shared/tesforms/character/BGSPerk.cpp:491
extern uint8_t atexit_spTempConditionsRefG;
void* atexit_atonexit(void*);

void* init_spTempConditionsRefG(void) {
    return atexit_atonexit(&atexit_spTempConditionsRefG);
}

// @f4 0x1429d4190  shared/tesforms/character/BGSPerk.cpp:86
namespace ns_init_theMainStatusHandler {
void atexit_theMainStatusHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object theMainStatusHandler is statically initialised with the `anonymous namespace'::MainStatusHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MainStatusHandler object.
int RegisterExitDestructor_MainStatusHandler()
{
    return atexit_atonexit(atexit_theMainStatusHandler);
}
}   // namespace ns_init_theMainStatusHandler

// @f4 0x1429d41a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSPerk {
extern float fBS2HkScaleSC_BGSPerk;
extern float vBS2HkScaleSC_BGSPerk;
extern float vBS2HkScaleSC_m128_f32_1_BGSPerk;
extern float vBS2HkScaleSC_m128_f32_2_BGSPerk;

void init_bhkConvert_vBS2HkScaleSC_BGSPerk()
{
	vBS2HkScaleSC_BGSPerk = fBS2HkScaleSC_BGSPerk;
	vBS2HkScaleSC_m128_f32_1_BGSPerk = fBS2HkScaleSC_BGSPerk;
	vBS2HkScaleSC_m128_f32_2_BGSPerk = fBS2HkScaleSC_BGSPerk;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSPerk

// @f4 0x1429d41d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSPerk {
extern float fHk2BSScaleSC_BGSPerk;
extern float vHk2BSScaleSC_BGSPerk;
extern float vHk2BSScaleSC_m128_f32_1_BGSPerk;
extern float vHk2BSScaleSC_m128_f32_2_BGSPerk;

void init_bhkConvert_vHk2BSScaleSC_BGSPerk()
{
	vHk2BSScaleSC_BGSPerk = fHk2BSScaleSC_BGSPerk;
	vHk2BSScaleSC_m128_f32_1_BGSPerk = fHk2BSScaleSC_BGSPerk;
	vHk2BSScaleSC_m128_f32_2_BGSPerk = fHk2BSScaleSC_BGSPerk;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSPerk

// @f4 0x142b6d590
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

// @f4 0x142b6d5f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPerk

// @f4 0x142b6d600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPerk

// @f4 0x142b6d610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPerk

// @f4 0x142b6d620
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPerk()
{
}

// @f4 0x142b6d630
namespace ns_atexit_PerkAdded_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PerkAdded(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_BGSPerk;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_BGSPerk;
extern ElementArray evtSource_pSinksA_pBuffer_BGSPerk;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PerkAdded(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PerkAdded_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_BGSPerk);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_BGSPerk);
    DestroyArray(&evtSource_pSinksA_pBuffer_BGSPerk);
}
}   // namespace ns_atexit_PerkAdded_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b6d750
namespace ns_atexit_spTempConditionsRefG {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> spTempConditionsRefG;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_spTempConditionsRefG()
{
    spTempConditionsRefG.~NiPointer<ReferenceObject>();
}
}   // namespace ns_atexit_spTempConditionsRefG

// @f4 0x142b6d780
namespace ns_atexit_BGSPerk_BuildDescriptionString_strGreyOutTagEnd {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strGreyOutTagEnd;
void BSFixedString_dtor(void *object);

void atexit_BGSPerk_BuildDescriptionString_strGreyOutTagEnd() { BSFixedString_dtor(&strGreyOutTagEnd); }
}   // namespace ns_atexit_BGSPerk_BuildDescriptionString_strGreyOutTagEnd

// @f4 0x142b6d790
namespace ns_atexit_BGSPerk_BuildDescriptionString_strGreyOutTagStart {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strGreyOutTagStart;
void BSFixedString_dtor(void *object);

void atexit_BGSPerk_BuildDescriptionString_strGreyOutTagStart() { BSFixedString_dtor(&strGreyOutTagStart); }
}   // namespace ns_atexit_BGSPerk_BuildDescriptionString_strGreyOutTagStart

// @f4 0x142b6d7a0
namespace ns_atexit_theMainStatusHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern void* theMainStatusHandler;

void atexit_theMainStatusHandler()
{
    theMainStatusHandler = &BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_theMainStatusHandler
