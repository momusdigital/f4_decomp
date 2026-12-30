// Functions of shared/ai/BGSProcedureTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <type_traits>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "shared/BGSTypedItem.h"
#include "shared/FactoryCreator.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IProcedureTreeItem.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "shared/BSTArrayIterator.h"
#include "shared/IAIWorldLocation.h"
#include "AIProcess.h"
#include "fields/BGSProcedureTreeBranch.h"
#include "types/TESConditionItem.h"
#include "types/TESPackage.h"
#include "ActorPackage.h"
#include "Actor.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSStoryEvent.h"
#include "shared/IProcedure.h"
#include "types/BGSProcedureTreeProcedure.h"
#include "types/BGSPackageFlagOverrides.h"
#include "types/CustomActorPackageData.h"
#include "types/TaskQueueInterface.h"
#include "shared/Condition.h"
#include "enums/BSContainer.h"

// @f4 0x140705700  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureTree_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140705720  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureTree_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureTree_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140705760  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureTree_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140705770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureTree_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureTree_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureTree_lambda_3917b636_operator_call

// @f4 0x1407057c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTree_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};


extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureTree_lambda_4b841932_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureTree_lambda_4b841932_operator_call

// @f4 0x140705810  shared/ai/BGSProcedureTree.cpp:603
namespace ns_LoadProcedureTreeItem {
class L5810Loader;

// A string as the loader reads it (a pointer to pooled text).
struct L5810Name {
    void* data;
};

// An object made by a factory: slot 3 (vtable offset 0x18) loads it.
class IProcedureTreeItem {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load(L5810Loader* loader);  // 3
};

// A factory filed in the registry: slot 1 makes an object.
class L5810Factory {
public:
    virtual void Unk00();
    virtual IProcedureTreeItem* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct L5810Entry {
    const void* key;            // 00
    L5810Factory* factory;      // 08
    L5810Entry* next;           // 10
};

// The factory registry: a hash map of type names to factories.
struct L5810Registry {
    char unk00[0x0C];           // 00
    uint32_t capacity;          // 0C
    char unk10[0x08];           // 10
    L5810Entry* sentinel;       // 18
    char unk20[0x300];          // 20
    L5810Entry* entries;        // 320
};

int32_t TESFile_GetTESChunk(L5810Loader* loader);                  // the current chunk's type
void TESFile_GetChunkData_char(L5810Loader* loader, char* buffer);       // reads the chunk's text
void TESFile_NextChunk(L5810Loader* loader);                     // moves to the next chunk
void BSFixedString_ctor_char(L5810Name* name, const char* text);       // makes a pooled string
void BSFixedString_dtor(L5810Name* name);                         // destroys the string
L5810Registry* BSTSingletonImplicit_QInstance_IProcedureTreeItem();                              // the factory registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline L5810Entry* L5810Find(L5810Registry* registry, const L5810Name& key)
{
    L5810Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    L5810Entry* entries = registry->entries;
    if (entries) {
        L5810Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline IProcedureTreeItem* L5810Make(L5810Registry* registry, const L5810Name& name)
{
    IProcedureTreeItem* object = NULL;
    L5810Entry* entry = L5810Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (makes an object from its type name chunk; the real name is not known yet).
// When the current chunk is ANAM, reads the type name, makes the object through the registered factory and lets it
// load itself; returns it (or NULL).
IProcedureTreeItem* LoadProcedureTreeItem(L5810Loader* apFile)
{
    IProcedureTreeItem* object = NULL;
    if (TESFile_GetTESChunk(apFile) == 0x4D414E41) {
        char ctypeName[260];
        TESFile_GetChunkData_char(apFile, ctypeName);
        TESFile_NextChunk(apFile);
        L5810Name ctypeNameID;
        BSFixedString_ctor_char(&ctypeNameID, ctypeName);
        object = L5810Make(BSTSingletonImplicit_QInstance_IProcedureTreeItem(), ctypeNameID);
        if (object) {
            object->Load(apFile);
        }
        BSFixedString_dtor(&ctypeNameID);
    }
    return object;
}
}   // namespace ns_LoadProcedureTreeItem

// @f4 0x140705930  shared/ai/BGSProcedureTree.cpp:106
namespace ns_BGSProcedureTreeConditionalItem_Copy {
// The condition list a conditional procedure item carries.
class TESConditionItem;
struct TESCondition {
    TESConditionItem* pHead;  // 00

    void TESCondition_Copy(TESCondition* other);  // copies the other item's conditions
};

// src: RTTI .?AVBGSProcedureTreeConditionalItem@@; slot 1 of its vtable (inherited unchanged by derived items) copies
// another item's conditions. Its real name is not known yet.
class BGSProcedureTreeConditionalItem {
public:
    virtual void Copy(BGSProcedureTreeConditionalItem* other);  // vtable slot 1

    TESCondition conditions;  // 08
};

// Takes over the other item's conditions.
void BGSProcedureTreeConditionalItem::Copy(BGSProcedureTreeConditionalItem* apSource)
{
    conditions.TESCondition_Copy(&apSource->conditions);
}
}   // namespace ns_BGSProcedureTreeConditionalItem_Copy

// @f4 0x140705950  shared/ai/BGSProcedureTree.cpp:132
namespace ns_BGSProcedureTreeConditionalItem_InitItem {
struct BGSProcedureTreeConditionalItem;

struct BGSProcedureTreeConditionalItem
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TESCondition_InitItem(void*);

void BGSProcedureTreeConditionalItem_InitItem(BGSProcedureTreeConditionalItem* apArg1)
{
    TESCondition_InitItem(&apArg1->m8);
}
}   // namespace ns_BGSProcedureTreeConditionalItem_InitItem

// @f4 0x140705960  shared/ai/BGSProcedureTree.cpp:150
namespace ns_BGSProcedureTreeConditionalItem_Load {
// Loads a conditional item of a procedure tree from a plugin file: its conditions, then the file moves on to its
// next chunk.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.
class TESFile
{
public:
    void TESFile_NextChunk();   // moves to the next chunk (Skyrim SE counterpart: TESFile::NextChunk, skyrim_decomp)
};

// src: CommonLibF4 TESCondition.h
class TESConditionItem;
class TESCondition
{
public:
    void LoadCompact(TESFile* file);   // reads the conditions from the file

    TESConditionItem* head;
};

// src: RTTI (BGSProcedureTreeConditionalItem)
class BGSProcedureTreeConditionalItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    void Load(TESFile* file);

    TESCondition conditions;
};

void BGSProcedureTreeConditionalItem::Load(TESFile* apFile)
{
    conditions.LoadCompact(apFile);
    apFile->TESFile_NextChunk();
}
}   // namespace ns_BGSProcedureTreeConditionalItem_Load

// @f4 0x140705990  shared/ai/BGSProcedureTree.cpp:156
namespace ns_BGSProcedureTreeConditionalItem_CreateExecState {
class BGSProcedureTreeConditionalItem;
extern "C" void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern "C" void* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* self, void* arg);

extern "C" void BGSProcedureTreeConditionalItem_CreateExecState(void* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void* (__fastcall *Fn30)(void*);
    void* r = reinterpret_cast<Fn30>(vtable[6])(self);
    void* a = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
    void* obj = BSTFactoryManager_GetFactory_IProcedureTreeExecState(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn8)(void*);
        reinterpret_cast<Fn8>(vt[1])(obj);
    }
}
}   // namespace ns_BGSProcedureTreeConditionalItem_CreateExecState

// @f4 0x1407059d0  shared/ai/BGSProcedureTree.cpp:161
namespace ns_BGSProcedureTreeConditionalItem_ValidateExecState {
struct Value
{
    uint64_t unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Value* unknown028();
    virtual Value* unknown030();
};

bool BGSProcedureTreeConditionalItem_ValidateExecState(Object* object, Object* arState)
{
    Value* otherValue = arState->unknown028();
    Value* objectValue = object->unknown030();
    return objectValue->unknown000 == otherValue->unknown000;
}
}   // namespace ns_BGSProcedureTreeConditionalItem_ValidateExecState

// @f4 0x140705a10  shared/ai/BGSProcedureTree.cpp:168
namespace ns_BGSProcedureTreeProcedure_ctor {

struct BGSProcedureTreeProcedure
{
	void** pVtable;
	TESCondition Condition;
	unsigned __int64 pProcedure;
};
extern void* BGSProcedureTreeConditionalItem_vftable[];
void TESCondition_ctor(void* apThis);
extern void* BGSProcedureTreeProcedure_vftable[];

BGSProcedureTreeProcedure* BGSProcedureTreeProcedure_ctor(BGSProcedureTreeProcedure* apThis)
{
	apThis->pVtable = BGSProcedureTreeConditionalItem_vftable;
	TESCondition_ctor(&apThis->Condition);
	apThis->pVtable = BGSProcedureTreeProcedure_vftable;
	apThis->pProcedure = 0;
	return apThis;
}
}   // namespace ns_BGSProcedureTreeProcedure_ctor

// @f4 0x140705a50  shared/ai/BGSProcedureTree.cpp:172
namespace ns_BGSProcedureTreeProcedure_dtor {
extern "C" void* BGSProcedureTreeProcedure_vftable;
extern "C" void* BGSProcedureTreeConditionalItem_vftable;
extern "C" void* IProcedureTreeItem_vftable;
extern "C" void TESCondition_dtor(void* self);

struct BGSProcedureTreeProcedure {
    void* vtable;
    uint64_t Condition_pHead;
    IProcedure* pProcedure;
};

extern "C" void BGSProcedureTreeProcedure_dtor(BGSProcedureTreeProcedure* self)
{
    self->vtable = &BGSProcedureTreeProcedure_vftable;
    void* p = self->pProcedure;
    if (p != nullptr) {
        delete reinterpret_cast<IProcedure*>(p);
    }
    self->vtable = &BGSProcedureTreeConditionalItem_vftable;
    TESCondition_dtor(&self->Condition_pHead);
    self->vtable = &IProcedureTreeItem_vftable;
}
}   // namespace ns_BGSProcedureTreeProcedure_dtor

// @f4 0x140705aa0  shared/ai/BGSProcedureTree.cpp:177
namespace ns_BGSProcedureTreeProcedure_Copy {

class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void CopyFrom(const IProcedure* other);
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual void GetCombatProcedure();
    virtual void IsForceGreet();
    virtual void GetAllowPreferredSpeed();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual void SetParameterListToPointerMode();
    virtual const BSFixedString& GetTypeName() const;
};

class ProcedureItemCreator
{
public:
    virtual ~ProcedureItemCreator();
    virtual IProcedure* Create();
};

class ProcedureItemFactoryManager
{
public:
    ProcedureItemCreator* BSTFactoryManager_GetFactory_IProcedure(const BSFixedString& name);
};

ProcedureItemFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();


inline IProcedure* CreateProcedureItem(const BSFixedString& name)
{
    IProcedure* result = 0;
    ProcedureItemCreator* creator = BSTSingletonImplicit_QInstance_IProcedure()->BSTFactoryManager_GetFactory_IProcedure(name);
    if (creator)
        result = creator->Create();
    return result;
}

void TESCondition_Copy(TESCondition* list, const TESCondition* source, void* context);

class BGSProcedureTreeProcedure
{
public:
    const void* const* vtable;
    TESCondition children;
    IProcedure* item;

    void Copy(const BGSProcedureTreeProcedure* other, TESForm* context);
};

void BGSProcedureTreeProcedure::Copy(const BGSProcedureTreeProcedure* apCopy, TESForm* apOwner)
{
    TESCondition_Copy(&children, &apCopy->children, apOwner);
    if (apCopy) {
        item = apCopy->item ? CreateProcedureItem(apCopy->item->GetTypeName()) : 0;
        if (item)
            item->CopyFrom(apCopy->item);
    }
}
}   // namespace ns_BGSProcedureTreeProcedure_Copy

// @f4 0x140705b40  shared/ai/BGSProcedureTree.cpp:218
namespace ns_BGSProcedureTreeProcedure_Load {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor_char(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};


// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PNAM = 0x4D414E50,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(char* apBuffer);
    bool NextChunk();
};

// src: PC_PDB_2019
class TESCondition
{
public:
    void LoadCompact(TESFile* apFile);

    TESConditionItem* pHead;
};

// src: symbol map (IProcedure; vtable slots from the code)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void Load(TESFile* apFile);     // slot 4
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: PC_PDB_2019 (vtable slots from the code)
class BGSProcedureTreeConditionalItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    virtual void vt01();
    virtual void vt02();
    virtual void Load(TESFile* apFile);     // slot 3

    TESCondition Conditions;                // 08
};

// src: PC_PDB_2019
class BGSProcedureTreeProcedure : public BGSProcedureTreeConditionalItem
{
public:
    virtual void Load(TESFile* apFile);

    IProcedure* pProcedure;                 // 10
};

// src: PC_PDB_2019 0x140705b40
void BGSProcedureTreeProcedure::Load(TESFile* apFile)
{
    Conditions.LoadCompact(apFile);
    apFile->NextChunk();
    IProcedure* pNewProcedure = 0;
    if (apFile->GetTESChunk() == CHUNK_PNAM) {
        char ctypeName[260];
        apFile->GetChunkData(ctypeName);
        apFile->NextChunk();
        BSFixedString ctypeNameID;
        ctypeNameID.BSFixedString_ctor_char(ctypeName);
        pNewProcedure = CreateProcedure(ctypeNameID);
        if (pNewProcedure)
            pNewProcedure->Load(apFile);
        ctypeNameID.BSFixedString_dtor();
    }
    pProcedure = pNewProcedure;
}
}   // namespace ns_BGSProcedureTreeProcedure_Load

// @f4 0x140705c70  shared/ai/BGSProcedureTree.cpp:248
namespace ns_BGSProcedureTreeProcedure_InitItem {
extern "C" void TESCondition_InitItem(void* self);


extern "C" void BGSProcedureTreeProcedure_InitItem(BGSProcedureTreeProcedure* self, TESForm* apForm)
{
    TESCondition_InitItem(reinterpret_cast<uint8_t*>(self) + 8);
    void* p = self->pProcedure;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vt[5]);
        fn(p, apForm);
    }
}
}   // namespace ns_BGSProcedureTreeProcedure_InitItem

// @f4 0x140705cb0  shared/ai/BGSProcedureTree.cpp:267
class BGSProcedureTreeProcedure_Process_Handler
{
public:
    virtual void Unk00();
    virtual void Handle(void* value, void* item); // 0x08
};

struct BGSProcedureTreeProcedure_Process_Item
{
    uint8_t                 unk00[0x20];
    BGSProcedureTreeProcedure_Process_Handler* handler; // 0x20
};

// Reasoned: a visitor: passes its value (0x10) and the item to the item's handler.
struct BGSProcedureTreeProcedure_Process_Visitor
{
    void BGSProcedureTreeProcedure_Process(BGSProcedureTreeProcedure_Process_Item* const* item);

    uint8_t unk00[0x10];
    void*   value; // 0x10
};

void BGSProcedureTreeProcedure_Process_Visitor::BGSProcedureTreeProcedure_Process(BGSProcedureTreeProcedure_Process_Item* const* item)
{
    (*item)->handler->Handle(value, (void*)item);
}

// @f4 0x140705cd0  shared/ai/BGSProcedureTree.cpp:256
namespace ns_BGSProcedureTreeProcedure_Validate {
// BGSProcedureTreeProcedure_Validate: calls virtual function 6 of the object held at +0x10.
// src: reasoned (name unknown)
class IProcedure {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();  // 30
};

struct BGSProcedureTreeProcedure {
    uint64_t unk00;  // 00
    uint64_t Condition;  // 08
    IProcedure* inner;  // 10

    void BGSProcedureTreeProcedure_Validate();
};

void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_Validate()
{
    inner->Validate();
}
}   // namespace ns_BGSProcedureTreeProcedure_Validate

// @f4 0x140705cf0  shared/ai/BGSProcedureTree.cpp:262
namespace ns_BGSProcedureTreeProcedure_ValidateExecState {
// BGSProcedureTreeProcedure_ValidateExecState: calls virtual function 7 of the object held at +0x10.
// src: reasoned (name unknown)
class IProcedure {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();  // 38
};

struct BGSProcedureTreeProcedure {
    uint64_t unk00;  // 00
    uint64_t Condition;  // 08
    IProcedure* inner;  // 10

    void BGSProcedureTreeProcedure_ValidateExecState();
};

void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_ValidateExecState()
{
    inner->ValidateExecState();
}
}   // namespace ns_BGSProcedureTreeProcedure_ValidateExecState

// @f4 0x140705d10  shared/ai/BGSProcedureTree.cpp:274
namespace ns_BGSProcedureTreeProcedure_SetParameterListToPointerMode {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct IProcedure {
    virtual void Unknown00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual void GetCombatProcedure();
    virtual void IsForceGreet();
    virtual void GetAllowPreferredSpeed();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xf0
};

// An object with an optional part at +0x10.  src: reasoned name
struct BGSProcedureTreeProcedure {
    char unknown000[0x10];
    IProcedure* part;

    void BGSProcedureTreeProcedure_SetParameterListToPointerMode(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_SetParameterListToPointerMode(Arg* aPackageDataList)
{
    if (part)
        part->Handle(aPackageDataList);
}
}   // namespace ns_BGSProcedureTreeProcedure_SetParameterListToPointerMode

// @f4 0x140705d30  shared/ai/BGSProcedureTree.cpp:280
namespace ns_BGSProcedureTreeProcedure_CreateExecState {
// BGSProcedureTreeProcedure_CreateExecState: calls virtual function 8 of the object held at +0x10.
// src: reasoned (name unknown)
class IProcedure {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();  // 40
};

struct BGSProcedureTreeProcedure {
    uint64_t unk00;  // 00
    uint64_t Condition;  // 08
    IProcedure* inner;  // 10

    void BGSProcedureTreeProcedure_CreateExecState();
};

void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_CreateExecState()
{
    inner->CreateExecState();
}
}   // namespace ns_BGSProcedureTreeProcedure_CreateExecState

// @f4 0x140705d50  shared/ai/BGSProcedureTree.cpp:327
namespace ns_BGSProcedureTreeProcedure_GetCanSucceed {
// Answers a yes/no question.  src: reasoned name
struct IProcedure {
    virtual void Unknown00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual bool Check() = 0;  // vtable +0xa8
};

// An object with an optional part at +0x10.  src: reasoned name
struct BGSProcedureTreeProcedure {
    char unknown000[0x10];
    IProcedure* part;

    bool BGSProcedureTreeProcedure_GetCanSucceed() const;
};

// True when there is a part and it says yes.
bool BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_GetCanSucceed() const
{
    return part && part->Check();
}
}   // namespace ns_BGSProcedureTreeProcedure_GetCanSucceed

// @f4 0x140705d80  shared/ai/BGSProcedureTree.cpp:333
namespace ns_BGSProcedureTreeProcedure_GetAllowPreferredSpeed {
// Answers a yes/no question.  src: reasoned name
struct IProcedure {
    virtual void Unknown00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual void GetCombatProcedure();
    virtual void IsForceGreet();
    virtual bool Check() = 0;  // vtable +0xd8
};

// An object with an optional part at +0x10.  src: reasoned name
struct BGSProcedureTreeProcedure {
    char unknown000[0x10];
    IProcedure* part;

    bool BGSProcedureTreeProcedure_GetAllowPreferredSpeed() const;
};

// True when there is a part and it says yes.
bool BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_GetAllowPreferredSpeed() const
{
    return part && part->Check();
}
}   // namespace ns_BGSProcedureTreeProcedure_GetAllowPreferredSpeed

// @f4 0x140705db0  shared/ai/BGSProcedureTree.cpp:339
struct VTable {
    void (*fn00)(void*, void*);
    void (*fn08)(void*, void*);
    void (*fn10)(void*, void*);
};

struct Obj {
    VTable* vtable;
};

extern "C" void BGSProcedureTreeProcedure_ReceiveVisitor(Obj* self, Obj* other)
{
    VTable* vt = other->vtable;
    vt->fn00(other, self);
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (p != nullptr) {
        VTable* vt2 = other->vtable;
        vt2->fn10(other, p);
    }
    VTable* vt3 = other->vtable;
    vt3->fn08(other, self);
}

// @f4 0x140705e00  shared/ai/BGSProcedureTree.cpp:288
namespace ns_BGSProcedureTreeProcedure_GetFlagOverrides {
// BGSProcedureTreeProcedure_GetFlagOverrides: calls virtual function 28 of the object held at +0x10.
// src: reasoned (name unknown)
class IProcedure {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual void GetCombatProcedure();
    virtual void IsForceGreet();
    virtual void GetAllowPreferredSpeed();
    virtual void GetFlagOverrides();  // E0
};

struct BGSProcedureTreeProcedure {
    uint64_t unk00;  // 00
    uint64_t Condition;  // 08
    IProcedure* inner;  // 10

    void BGSProcedureTreeProcedure_GetFlagOverrides();
};

void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_GetFlagOverrides()
{
    inner->GetFlagOverrides();
}
}   // namespace ns_BGSProcedureTreeProcedure_GetFlagOverrides

// @f4 0x140705e20  shared/ai/BGSProcedureTree.cpp:293
namespace ns_BGSProcedureTreeProcedure_SetFlagOverrides {
// BGSProcedureTreeProcedure_SetFlagOverrides: calls virtual function 29 of the object held at +0x10.
// src: reasoned (name unknown)
class IProcedure {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual void GetCombatProcedure();
    virtual void IsForceGreet();
    virtual void GetAllowPreferredSpeed();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();  // E8
};

struct BGSProcedureTreeProcedure {
    uint64_t unk00;  // 00
    uint64_t Condition;  // 08
    IProcedure* inner;  // 10

    void BGSProcedureTreeProcedure_SetFlagOverrides();
};

void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_SetFlagOverrides()
{
    inner->SetFlagOverrides();
}
}   // namespace ns_BGSProcedureTreeProcedure_SetFlagOverrides

// @f4 0x140705e40  shared/ai/BGSProcedureTree.cpp:298
namespace ns_BGSProcedureTreeProcedure_GetSuccessCompletesPackage {
// Answers a yes/no question.  src: reasoned name
struct IProcedure {
    virtual void Unknown00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual bool Check() = 0;  // vtable +0xb0
};

// An object with an optional part at +0x10.  src: reasoned name
struct BGSProcedureTreeProcedure {
    char unknown000[0x10];
    IProcedure* part;

    bool BGSProcedureTreeProcedure_GetSuccessCompletesPackage() const;
};

// True when there is a part and it says yes.
bool BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_GetSuccessCompletesPackage() const
{
    return part && part->Check();
}
}   // namespace ns_BGSProcedureTreeProcedure_GetSuccessCompletesPackage

// @f4 0x140705e70  shared/ai/BGSProcedureTree.cpp:305
namespace ns_BGSProcedureTreeProcedure_GetCombatProcedure {
// Answers a yes/no question.  src: reasoned name
struct IProcedure {
    virtual void Unknown00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual void GetNumParamsExpected();
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual bool Check() = 0;  // vtable +0xc8
};

// An object with an optional part at +0x10.  src: reasoned name
struct BGSProcedureTreeProcedure {
    char unknown000[0x10];
    IProcedure* part;

    bool BGSProcedureTreeProcedure_GetCombatProcedure() const;
};

// True when there is a part and it says yes.
bool BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_GetCombatProcedure() const
{
    return part && part->Check();
}
}   // namespace ns_BGSProcedureTreeProcedure_GetCombatProcedure

// @f4 0x140705ea0  shared/ai/BGSProcedureTree.cpp:320
namespace ns_BGSProcedureTreeProcedure_SetProcedure {

class BGSProcedureTreeProcedure
{
public:
    void BGSProcedureTreeProcedure_SetProcedure(IProcedure* object);

    char pad00[0x10];
    IProcedure* object;    // 0x10
};

// Replaces the owned object, deleting the old one.
void BGSProcedureTreeProcedure::BGSProcedureTreeProcedure_SetProcedure(IProcedure* apProcedure)
{
    delete object;
    object = apProcedure;
}
}   // namespace ns_BGSProcedureTreeProcedure_SetProcedure

// @f4 0x140705fd0  shared/ai/BGSProcedureTree.cpp:372
namespace ns_BGSProcedureTreeBranch_Copy {

namespace BSCRC32 {
void GenerateCRC(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

class BSFixedString {
public:
    const char* data;
};


extern __declspec(thread) unsigned etMemContextS;

extern void TESCondition_Copy(TESCondition* self, const TESCondition* apCopy, TESForm* apOwner);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, void* arFunctor, unsigned auiAllocSize, unsigned auiNewAllocSize, unsigned auiElemSize);

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct BranchFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class IProcedureTreeItem;

struct ItemCreator {
    virtual void v0();
    virtual IProcedureTreeItem* Create();
};

struct ItemEntry {
    const char* key;
    ItemCreator* value;
    ItemEntry* next;
};

struct ItemFactory {
    char pad0[0xc];
    unsigned capacity;
    char pad10[8];
    ItemEntry* sentinel;
    ItemEntry local[32];
    ItemEntry* entries;

    __forceinline ItemEntry* Find(const BSFixedString& name)
    {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)name.data, 0);
        ItemEntry* found = 0;
        if (entries) {
            ItemEntry* e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == name.data) {
                        found = e;
                        break;
                    }
                    e = e->next;
                    if (!e)
                        break;
                } while (e != sentinel);
            }
        }
        return found;
    }
};
extern ItemFactory& BSTSingletonImplicit_QInstance_IProcedureTreeItem();

struct MemoryContext {
    unsigned prev;
    explicit MemoryContext(unsigned n) : prev(etMemContextS) { etMemContextS = n; }
    void restore() const { etMemContextS = prev; }
};

struct BranchData {
    BranchData() : a(0), b(0), c(0) {}
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
    unsigned __int64 a;
    unsigned b;
    unsigned char c;
};

class IProcedureTreeItem {
public:
    virtual void v0();
    virtual void Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner);
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual const BSFixedString& GetName() const;
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual void GetCanSucceed();
    virtual void GetAllowPreferredSpeed();
    virtual void ReceiveVisitor();
    virtual const BranchData* GetData() const;
    virtual void SetData(BranchData* apData);
    virtual bool HasData() const;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    char conditions[8];
};

class ItemArray {
public:
    IProcedureTreeItem** Data() const { return static_cast<IProcedureTreeItem**>(allocator.data); }

    __forceinline void Reserve(unsigned auiCount)
    {
        unsigned uiNeeded = base.size + auiCount;
        if (uiNeeded > allocator.capacity) {
            BranchFunctor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &allocator;
            BSTArrayBase_SetAllocSize(&base, &functor, allocator.capacity, uiNeeded, 8);
        }
    }

    __forceinline void Push(IProcedureTreeItem* apItem)
    {
        unsigned capacity = allocator.capacity;
        BranchFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (&Data()[index]) IProcedureTreeItem*(apItem);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual void Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner);

    ItemArray ChildrenA;
    unsigned uiFlags;
};

// src: PC_PDB_2019 0x140705fd0
void BGSProcedureTreeBranch::Copy(const IProcedureTreeItem* apCopy, TESForm* apOwner)
{
    const BGSProcedureTreeBranch* pCopy = static_cast<const BGSProcedureTreeBranch*>(apCopy);
    TESCondition_Copy(reinterpret_cast<TESCondition*>(conditions), reinterpret_cast<const TESCondition*>(pCopy->conditions), apOwner);
    uiFlags = pCopy->uiFlags;
    unsigned uiCount = pCopy->ChildrenA.base.size;
    ItemArray* pChildren = &ChildrenA;
    pChildren->Reserve(uiCount);
    for (unsigned i = 0; i < uiCount; ++i) {
        const BSFixedString& name = pCopy->ChildrenA.Data()[i]->GetName();
        IProcedureTreeItem* pNew = 0;
        ItemEntry* it = BSTSingletonImplicit_QInstance_IProcedureTreeItem().Find(name);
        if (it && it->value)
            pNew = it->value->Create();
        pChildren->Push(pNew);
        IProcedureTreeItem* pItem = pChildren->Data()[i];
        pItem->Copy(pCopy->ChildrenA.Data()[i], apOwner);
    }
    if (HasData()) {
        BranchData* pData = 0;
        if (pCopy->GetData()) {
            MemoryContext context(0x70);
            pData = new BranchData;
            *pData = *pCopy->GetData();
            context.restore();
        }
        SetData(pData);
    }
}
}   // namespace ns_BGSProcedureTreeBranch_Copy

// @f4 0x140706260  shared/ai/BGSProcedureTree.cpp:462
namespace ns_BGSProcedureTreeBranch_Load {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The id of a record chunk.  src: PC_PDB_2019 0x140706260 (callee TESFile::GetTESChunk)
enum CHUNK_ID {
    CHUNK_ID_PRCB = 0x42435250
};

// A plugin file being read.  src: PC_PDB_2019 0x140706260 (callee names)
class TESFile {
public:
    bool NextChunk();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};


// A list of conditions.  src: PC_PDB_2019 0x140706260 (callee TESCondition::LoadCompact)
class TESCondition {
public:
    void LoadCompact(TESFile* apFile);

    TESConditionItem* pHead;
};


// src: PC_PDB_2019 0x140706260 (callee name)
IProcedureTreeItem* LoadProcedureTreeItem(TESFile* apFile);

// The engine's dynamic array.  src: PC_PDB_2019 0x140706260 (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// A procedure tree item with conditions.  src: PC_PDB_2019 0x140706260 (base class)
class BGSProcedureTreeConditionalItem {
public:
    virtual ~BGSProcedureTreeConditionalItem();

    TESCondition Conditions;
};

// A procedure tree item with children.  src: PC_PDB_2019 0x140706260
class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual void Load(TESFile* apFile);

    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> ChildrenA;
    uint32_t uiFlags;
};

// The PRCB chunk: how many children follow and the branch flags.
struct Unknown_Data {
    uint32_t uiCount;
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140706260
void BGSProcedureTreeBranch::Load(TESFile* apFile)
{
    Conditions.LoadCompact(apFile);
    apFile->NextChunk();
    if (apFile->GetTESChunk() == CHUNK_ID_PRCB) {
        Unknown_Data dataStruct = {};
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        uiFlags = dataStruct.uiFlags;
        for (uint32_t i = 0; i < dataStruct.uiCount; ++i) {
            IProcedureTreeItem* pItem = LoadProcedureTreeItem(apFile);
            if (pItem) {
                ChildrenA.Add(pItem);
            }
        }
    }
}
}   // namespace ns_BGSProcedureTreeBranch_Load

// @f4 0x140706370  shared/ai/BGSProcedureTree.cpp:488
namespace ns_BGSProcedureTreeBranch_InitItem {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void TESCondition_InitItem(uint64_t);

void BGSProcedureTreeBranch_InitItem(int64_t self,uint64_t apForm)

{

  int64_t *childrenA_pBuffer;

  int64_t index;

  uint64_t value3;

  TESCondition_InitItem((uint64_t)(self + 8));

  if (((fields::BGSProcedureTreeBranch *)self)->ChildrenA_iSize != 0) {

    value3 = (uint64_t)((fields::BGSProcedureTreeBranch *)self)->ChildrenA_iSize;

    index = 0;

    do {

      childrenA_pBuffer = *(int64_t **)(index + *(int64_t *)&((fields::BGSProcedureTreeBranch *)self)->ChildrenA_pBuffer);

      (*reinterpret_cast<const StoredCallback1*>((*childrenA_pBuffer + 0x10)))((uint64_t)(childrenA_pBuffer), (uint64_t)(apForm));

      index = index + 8;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}
}   // namespace ns_BGSProcedureTreeBranch_InitItem

// @f4 0x1407063e0  shared/ai/BGSProcedureTree.cpp:498
namespace ns_BGSProcedureTreeBranch_SetParameterListToPointerMode {
struct IProcedureTreeItem
{
    virtual void unknown000() = 0;
    virtual void Copy() = 0;
    virtual void InitItem() = 0;
    virtual void Load() = 0;
    virtual void Process() = 0;
    virtual void SetParameterListToPointerMode(void* value, uint8_t flag) = 0;
};

struct BGSProcedureTreeBranch
{
    uint8_t unknown000[0x10];
    IProcedureTreeItem** ChildrenA_pBuffer;
    uint8_t Load[0x8];
    uint32_t ChildrenA_iSize;
};

void BGSProcedureTreeBranch_SetParameterListToPointerMode(BGSProcedureTreeBranch* object, void* aPackageDataList, bool bmode)
{
    uint32_t count = object->ChildrenA_iSize;
    if (count == 0)
        return;
    uint64_t index = 0;
    uint64_t remaining = count;
    do
    {
        IProcedureTreeItem* entry = object->ChildrenA_pBuffer[index];
        entry->SetParameterListToPointerMode(aPackageDataList, bmode);
        ++index;
    } while (--remaining != 0);
}
}   // namespace ns_BGSProcedureTreeBranch_SetParameterListToPointerMode

// @f4 0x140706450  shared/ai/BGSProcedureTree.cpp:536
namespace ns_BGSProcedureTreeBranch_GetCanSucceed {
class IProcedureTreeItem
{
public:
    virtual void unknown000();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual bool GetCanSucceed();
};

struct BGSProcedureTreeBranch
{
    uint8_t unknown000[0x10];
    IProcedureTreeItem** ChildrenA_pBuffer;
    uint8_t Load[0x8];
    uint32_t ChildrenA_iSize;
};

void BGSProcedureTreeBranch_GetCanSucceed(const BGSProcedureTreeBranch* container)
{
    uint32_t count = container->ChildrenA_iSize;
    bool done = false;
    for (uint32_t index = 0; index < count && !done; ++index)
        done = container->ChildrenA_pBuffer[index]->GetCanSucceed();
}
}   // namespace ns_BGSProcedureTreeBranch_GetCanSucceed

// @f4 0x1407064b0  shared/ai/BGSProcedureTree.cpp:508
namespace ns_BGSProcedureTreeBranch_ValidateExecState {
// addr: 0x1407064b0
// src: public symbol name, PC_PDB_2019 0x1407064b0

template <class T>
class LocalBSTArray {
public:
    T& operator[](uint32_t auiIndex) const { return data[auiIndex]; }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// Type key of a procedure tree item or exec state; two keys are equal when they hold the same pointer.
class ProcedureTreeTypeKey {
public:
    bool operator==(const ProcedureTreeTypeKey& arKey) const { return pData == arKey.pData; }

    void* pData;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual const ProcedureTreeTypeKey& GetType() const;
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState {
public:
    virtual uint32_t GetCurrentChildIndex() const = 0;

    IProcedureTreeExecState* pChildState;
    uint32_t uiCurrentChild;
};

class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual const ProcedureTreeTypeKey& GetExecStateType() const = 0;
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual bool ValidateExecState(const IProcedureTreeExecState& arState) const;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    TESConditionItem* pConditionsUnknown08;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    bool BGSProcedureTreeBranch_ValidateExecState(const IProcedureTreeExecState& arState) const;

    LocalBSTArray<IProcedureTreeItem*> ChildrenA;
    uint32_t uiFlags;
};

bool BGSProcedureTreeBranch::BGSProcedureTreeBranch_ValidateExecState(const IProcedureTreeExecState& arState) const {
    bool bSameType = GetExecStateType() == arState.GetType();
    if (bSameType) {
        const BGSProcedureTreeOneChildExecState& rState = static_cast<const BGSProcedureTreeOneChildExecState&>(arState);
        IProcedureTreeExecState* pChildState = rState.pChildState;
        const uint32_t uiChild = rState.GetCurrentChildIndex();
        if (ChildrenA.size != 0 && uiChild >= ChildrenA.size) {
            return false;
        }
        if (pChildState) {
            return ChildrenA[uiChild]->ValidateExecState(*pChildState);
        }
        bSameType = true;
    }
    return bSameType;
}
}   // namespace ns_BGSProcedureTreeBranch_ValidateExecState

// @f4 0x140706560  shared/ai/BGSProcedureTree.cpp:549
struct BehaviorGroup;
struct BehaviorVisitor;
struct BehaviorNode;

struct BehaviorNodeDispatch
{
    std::aligned_storage<0x68, 8>::type nodeMethods;
    void (*visit)(BehaviorNode* node, BehaviorVisitor* visitor);
};

struct BehaviorNode
{
    const BehaviorNodeDispatch* dispatch;
};

struct BehaviorVisitorDispatch
{
    void (*enterGroup)(BehaviorVisitor* visitor, BehaviorGroup* group);
    void (*leaveGroup)(BehaviorVisitor* visitor, BehaviorGroup* group);
    void (*visitNode)(BehaviorVisitor* visitor, BehaviorNode* node);
    bool (*shouldStop)(BehaviorVisitor* visitor);
};

struct BehaviorVisitor
{
    const BehaviorVisitorDispatch* dispatch;
};

struct BehaviorGroup : BehaviorNode
{
    void* groupState;
    BehaviorNode** children;
    size_t capacity;
    uint32_t childCount;

    void BGSProcedureTreeBranch_ReceiveVisitor(BehaviorVisitor* visitor);
};

void BehaviorGroup::BGSProcedureTreeBranch_ReceiveVisitor(BehaviorVisitor* visitor)
{
    visitor->dispatch->enterGroup(visitor, this);
    const uint32_t count = childCount;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (visitor->dispatch->shouldStop(visitor))
            break;

        BehaviorNode* child = children[index];
        child->dispatch->visit(child, visitor);
    }
    visitor->dispatch->leaveGroup(visitor, this);
}

// @f4 0x140706600  shared/ai/BGSProcedureTree.cpp:635
namespace ns_BGSProcedureTreeOneChildExecState_SetChildState {
struct Context
{
    void* first;                // 0x00
    char pad08[0x18 - 0x8];
    void* second;               // 0x18
};

struct DetachInfo
{
    void* first;
    void* second;
};

class IProcedureTreeExecState;

class Registry
{
public:
    virtual void Unk00();
    virtual void Create();
    virtual void Remove(IProcedureTreeExecState* listener);     // 0x10
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void Detach(DetachInfo* info);       // 0x08
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* GetKey();                                // 0x28
};

void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
Registry* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* manager, void* key);

struct BGSProcedureTreeOneChildExecState
{
    void BGSProcedureTreeOneChildExecState_SetChildState(IProcedureTreeExecState* listener, Context** context);

    void* vtable;                       // 0x00
    IProcedureTreeExecState* listener;       // 0x08
};

// Replaces the listener: the old one is detached with the context's info and removed from its registry.
void BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_SetChildState(IProcedureTreeExecState* apChildState, Context** arContext)
{
    if (listener == apChildState)
        return;
    if (listener)
    {
        Context* source = *arContext;
        DetachInfo cleanUpContext = { source->first, source->second };
        listener->Detach(&cleanUpContext);
        IProcedureTreeExecState* old = listener;
        if (old)
        {
            Registry* registry = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), old->GetKey());
            if (registry)
                registry->Remove(old);
        }
    }
    listener = apChildState;
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_SetChildState

// @f4 0x1407066a0  shared/ai/BGSProcedureTree.cpp:653
namespace ns_BGSProcedureTreeOneChildExecState_SaveGame {
uint64_t BGSSaveGameBuffer_SaveString(uint64_t, uint64_t, uint32_t);
class IProcedureTreeExecState {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t QType() = 0;
};
uint64_t BSFixedString_QString(uint64_t);
class DispatchInterface_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t SaveGame(uint64_t, uint64_t) = 0;
};

extern unsigned char str_empty[];

uint64_t BGSProcedureTreeOneChildExecState_SaveGame(uint64_t self, uint64_t apSaveGameBuffer, uint64_t apCustomData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
        const uint64_t callResult1 = reinterpret_cast<IProcedureTreeExecState*>(value1)->QType();
        const uint64_t callResult2 = BSFixedString_QString(callResult1);
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, callResult2, 0);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        return reinterpret_cast<DispatchInterface_59*>(value6)->SaveGame(apSaveGameBuffer, apCustomData);
    }
    return BGSSaveGameBuffer_SaveString(apSaveGameBuffer, reinterpret_cast<uintptr_t>(str_empty), 0);
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_SaveGame

// @f4 0x140706820  shared/ai/BGSProcedureTree.cpp:683
namespace ns_BGSProcedureTreeOneChildExecState_InitLoadGame {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct IProcedureTreeExecState {
    virtual void Unknown00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0x8.  src: reasoned name
struct BGSProcedureTreeOneChildExecState {
    char unknown000[0x8];
    IProcedureTreeExecState* part;

    void BGSProcedureTreeOneChildExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_InitLoadGame(Arg* apLoadGameBuffer)
{
    if (part)
        part->Handle(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_InitLoadGame

// @f4 0x140706840  shared/ai/BGSProcedureTree.cpp:695
namespace ns_BGSProcedureTreeSequence_Process {
// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};


// stand-in: the parameters a procedure tree is processed with
struct BGSProcessParams
{
    Actor* pActor;                      // 00
    uint8_t pad08[0x10 - 0x08];
    void* pTarget;                      // 10
    ActorPackage* pActorPackage;        // 18
    uint8_t pad20[0x31 - 0x20];
    bool bReevaluate;                   // 31
};

// stand-in: what a condition is evaluated on
struct ConditionCheckParams
{
    // src: symbol map (ConditionCheckParams::ConditionCheckParams); out of line
    ConditionCheckParams* ConditionCheckParams_ctor_TESCondition();
    void InitFromForm(const TESForm* apForm);

    Actor* pSubject;                    // 00
    uint8_t pad08[0x20 - 0x08];
    Actor* pActor;                       // 20
    void* pTarget;                      // 28
    uint8_t pad30[0x70 - 0x30];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};

class BGSProcessContext;

// src: symbol map (BGSProcedureCleanUpContext)
struct BGSProcedureCleanUpContext
{
    Actor* pActor;                      // 00
    ActorPackage* pActorPackage;        // 08
};

// src: symbol map (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext& arContext);       // slot 1
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    // src: reasoned name (slot 5, the registered type name of the exec state)
    virtual const BSFixedString& GetTypeName() const;
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    // src: reasoned name (slot 9, the index of the child being run)
    virtual uint32_t GetCurrentChildIndex() const;
};

// src: symbol map (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* apChildState, BGSProcessContext& arContext);

    IProcedureTreeExecState* pChildState;   // 08
};

// src: symbol map (BGSProcedureTreeSequenceExecState)
class BGSProcedureTreeSequenceExecState : public BGSProcedureTreeOneChildExecState
{
public:
    uint32_t uiIndex;                       // 10
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage) {}

    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void vi01();
    virtual void vi02();
    virtual void vi03();
    virtual void Process(BGSProcessContext& arContext) const;          // slot 4
    virtual void vi05();
    virtual void vi06();
    virtual IProcedureTreeExecState* CreateExecState() const;          // slot 7
    // src: reasoned name (slot 8, whether the item succeeding completes the package)
    virtual bool GetSuccessCompletesPackage() const;
    virtual void vi09();
    // src: reasoned name (slot 10, whether the item can run in this context)
    virtual bool CanProcess(BGSProcessContext& arContext) const;

    TESCondition Conditions;                // 08
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*> Children; // 10
    uint32_t uiFlags;                       // 28
};

// src: symbol map (`anonymous namespace'::ApplyFlagOverrides)
void ApplyFlagOverrides(BGSProcessContext& arContext, const IProcedureTreeItem* apItem);

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;              // slot 1
    virtual void Destroy(T* apObject) const;    // slot 2
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    const Creator* GetFactory(const Key& key);
};


// src: symbol map (BGSProcedureTreeExecStateFactory)
class BGSProcedureTreeExecStateFactory
{
public:
    typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> Factory;

    static void DestroySafe(IProcedureTreeExecState* apState)
    {
        if (apState) {
            const IBSTCreator<IProcedureTreeExecState>* pCreator = BSTSingletonImplicit<Factory>::QInstance().GetFactory(apState->GetTypeName());
            if (pCreator)
                pCreator->Destroy(apState);
        }
    }
};

// src: PC_PDB_2019 (BGSProcedureTreeSequence)
class BGSProcedureTreeSequence : public BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x140706840
void BGSProcedureTreeSequence::Process(BGSProcessContext& arContext) const
{
    const uint32_t uiCount = Children.size;
    BGSProcedureTreeSequenceExecState& rExecState = static_cast<BGSProcedureTreeSequenceExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    IProcedureTreeItem* pChild = 0;
    ActorPackage* pPackage = pActor->pCurrentProcess->GetActorPackageThatIsRunning();
    TESPackage* pPackageForm = pPackage ? pPackage->pPackage : 0;
    if (rExecState.pChildState && !arContext.rParams.bReevaluate) {
        pChild = Children[rExecState.GetCurrentChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        conditionParams.ConditionCheckParams_ctor_TESCondition();
        conditionParams.pSubject = pActor;
        conditionParams.InitFromForm(arContext.rParams.pActorPackage->pPackage);
        conditionParams.pTarget = arContext.rParams.pTarget;
        conditionParams.pActor = arContext.rParams.pActor;
        uint32_t uiRemaining = uiCount;
        uint32_t uiIndex = rExecState.GetCurrentChildIndex();
        while (uiRemaining) {
            IProcedureTreeItem* pItem = Children[uiIndex];
            if (pItem->CanProcess(arContext) && pItem->Conditions.IsTrue(conditionParams)) {
                pChild = pItem;
                rExecState.uiIndex = uiIndex;
                break;
            }
            if (rExecState.pChildState) {
                BGSProcedureCleanUpContext cleanUpContext;
                cleanUpContext.pActor = arContext.rParams.pActor;
                cleanUpContext.pActorPackage = arContext.rParams.pActorPackage;
                rExecState.pChildState->CleanUp(cleanUpContext);
                BGSProcedureTreeExecStateFactory::DestroySafe(rExecState.pChildState);
                rExecState.pChildState = 0;
            }
            ++uiIndex;
            --uiRemaining;
            if (uiIndex >= uiCount) {
                if (!(uiFlags & 1))
                    break;
                uiIndex = 0;
            }
        }
    }

    bool bReset = false;
    if (pChild) {
        bool bApplyOverrides = arContext.rParams.bReevaluate;
        if (!rExecState.pChildState) {
            rExecState.SetChildState(pChild->CreateExecState(), arContext);
            bApplyOverrides = true;
        }
        if (bApplyOverrides)
            ApplyFlagOverrides(arContext, pChild);
        IProcedureTreeExecState& rChildState = *rExecState.pChildState;
        BGSProcessContext childContext(arContext.rParams, rChildState, pChild->GetSuccessCompletesPackage());
        pChild->Process(childContext);
        ActorPackage* pNewPackage = arContext.rParams.pActor->pCurrentProcess->GetActorPackageThatIsRunning();
        TESPackage* pNewPackageForm = pNewPackage ? pNewPackage->pPackage : 0;
        if (pNewPackage != pPackage || pNewPackageForm != pPackageForm)
            return;
        if (!childContext.bNodeDone)
            return;
        uint32_t uiNext = rExecState.GetCurrentChildIndex() + 1;
        const bool bHasNext = uiNext < uiCount;
        if (!bHasNext) {
            bReset = (uiFlags & 1) != 0;
            uiNext = 0;
        }
        if (bHasNext || bReset) {
            arContext.rParams.pActor->pCurrentProcess->SetSandboxLocation(0);
            rExecState.SetChildState(0, arContext);
            rExecState.uiIndex = uiNext;
        } else
            arContext.SetNodeSucceeded();
    } else {
        rExecState.SetChildState(0, arContext);
        if (!(uiFlags & 1))
            arContext.SetNodeFailed();
        bReset = true;
    }
    if (bReset)
        rExecState.uiIndex = 0;
}
}   // namespace ns_BGSProcedureTreeSequence_Process

// @f4 0x140706b40  shared/ai/BGSProcedureTree.cpp:868
namespace ns_BGSProcedureTreeSequenceExecState_SaveGame {
extern "C" void BGSProcedureTreeOneChildExecState_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newSize);

struct BGSSaveFormBuffer {
    uint64_t unk00;
    uint64_t Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct BGSProcedureTreeSequenceExecState {
    uint64_t unk00;
    uint64_t pChildState;
    uint32_t iNodeIndex;
};

extern "C" void BGSProcedureTreeSequenceExecState_SaveGame(BGSProcedureTreeSequenceExecState* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSProcedureTreeOneChildExecState_SaveGame(self);
    uint32_t value = self->iNodeIndex;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t pos = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = reinterpret_cast<uint8_t*>(apSaveGameBuffer->Buffer);
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_BGSProcedureTreeSequenceExecState_SaveGame

// @f4 0x140706ba0  shared/ai/BGSProcedureTree.cpp:876
namespace ns_BGSProcedureTreeSequenceExecState_LoadGame {
// Loads a sequence procedure state from a save: its base state, then the index of its active child.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadGameBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState
{
public:
    void BGSProcedureTreeOneChildExecState_LoadGame(BGSLoadGameBuffer* buffer);   // the base class's own LoadGame

    unsigned char unknown000[0x10];
};

// src: RTTI (BGSProcedureTreeSequenceExecState)
class BGSProcedureTreeSequenceExecState : public BGSProcedureTreeOneChildExecState
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

    uint32_t activeChildIndex;
};

void BGSProcedureTreeSequenceExecState::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&activeChildIndex, sizeof(activeChildIndex), sizeof(activeChildIndex));
}
}   // namespace ns_BGSProcedureTreeSequenceExecState_LoadGame

// @f4 0x140706be0  shared/ai/BGSProcedureTree.cpp:884
namespace ns_BGSProcedureTreeSequenceExecState_InitLoadGame {
class IProcedureTreeExecState;
struct BGSProcedureTreeSequenceExecState
{
    uint64_t unk00;
    IProcedureTreeExecState* pChildState;
};

struct BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern "C" void BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualMethod(void* rdx);

extern "C" void BGSProcedureTreeSequenceExecState_InitLoadGame(BGSProcedureTreeSequenceExecState* rcx)
{
    void* obj = rcx->pChildState;

    if (obj != nullptr)
    {
        BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable* vtable = (BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace ns_BGSProcedureTreeSequenceExecState_InitLoadGame

// @f4 0x140706c00  shared/ai/BGSProcedureTree.cpp:892
namespace ns_BGSProcedureTreeStacked_Process {
class TESPackage;
class BGSProcessContext;

class ActorPackage
{
public:
    void* owner;
    TESPackage* package;
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
};

class Actor
{
public:
    uint8_t referenceData[0x300];
    AIProcess* currentProcess;
};

class BGSProcedure
{
public:
    void* owner;
    TESForm* form;
};

class TESQuest;
class BGSProcessParams
{
public:
    Actor* actor;
    TESQuest* package;
    void* target;
    BGSProcedure* procedure;
    void* procedureData;
    void* reserved;
    bool succeeded;
    bool reevaluate;
};

class TESObjectREFR;
struct ConditionCheckParams
{
    void InitFromForm(const TESForm* form);

    void* actionRef;
    TESObjectREFR* targetRef;
    TESQuest* quest;
    BGSStoryEvent* form;
    Actor* subject;
    void* target;
    void* extraData[6];
    uint32_t flags;
    bool ignoreConditions;
};

void ConditionCheckParams_ctor_TESCondition(ConditionCheckParams* params);

class TESConditionItem;
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& params) const;

    TESConditionItem* head;
};

class IProcedureTreeExecState
{
public:
    virtual void Reserved00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual uint32_t GetChildIndex() const;
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* childState, BGSProcessContext& context);

    IProcedureTreeExecState* childState;
    uint32_t childIndex;
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& params, IProcedureTreeExecState& execState, bool successCompletesPackage)
        : rParams(params), rExecState(execState), bNodeDone(false), bNodeSucceeded(false),
          bSuccessCompletesPackage(successCompletesPackage)
    {
    }

    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* context);

class BGSProcedureTreeNode
{
public:
    virtual void Reserved00();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process(BGSProcessContext& context) const;
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual void GetCombatProcedure();
    virtual bool CanRun(BGSProcessContext& context) const;

    TESCondition conditions;
};

void ApplyFlagOverrides(BGSProcessContext& context, const BGSProcedureTreeNode* child);

struct ProcedureTreeChildren : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSProcedureTreeNode* operator[](uint32_t index) const
    {
        return static_cast<BGSProcedureTreeNode**>(data)[index];
    }
};

class BGSProcedureTreeStacked : public BGSProcedureTreeNode
{
    // src: PC_PDB_2019 0x140706c00
    virtual void Process(BGSProcessContext& arContext) const;

    ProcedureTreeChildren children;
    uint32_t flags;
};

// Runs the first child whose conditions pass (or keeps running the current one), and finishes this node
// when the child finishes without the actor's running package changing.
void BGSProcedureTreeStacked::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeOneChildExecState& execState =
        static_cast<BGSProcedureTreeOneChildExecState&>(arContext.rExecState);
    AIProcess* process = arContext.rParams.actor->currentProcess;
    const uint32_t childCount = children.size;
    const BGSProcedureTreeNode* child = 0;
    ActorPackage* startPackage = process->GetActorPackageThatIsRunning();
    TESPackage* startPackageForm = startPackage ? startPackage->package : 0;
    if (execState.childState && !arContext.rParams.reevaluate) {
        child = children[execState.GetChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        ConditionCheckParams_ctor_TESCondition(&conditionParams);
        conditionParams.actionRef = arContext.rParams.actor;
        conditionParams.InitFromForm(arContext.rParams.procedure->form);
        conditionParams.subject = arContext.rParams.actor;
        conditionParams.target = arContext.rParams.target;
        const uint32_t previousIndex = execState.GetChildIndex();
        for (uint32_t index = 0; index < childCount && !child; ++index) {
            const BGSProcedureTreeNode* branch = children[index];
            if (branch && branch->CanRun(arContext) && branch->conditions.IsTrue(conditionParams)) {
                child = branch;
                execState.childIndex = index;
            }
        }
        if (execState.childState && (previousIndex != execState.GetChildIndex() || !child))
            execState.SetChildState(0, arContext);
    }

    if (child) {
        bool applyOverrides = arContext.rParams.reevaluate;
        if (!execState.childState) {
            execState.SetChildState(child->CreateExecState(), arContext);
            applyOverrides = true;
        }
        if (applyOverrides)
            ApplyFlagOverrides(arContext, child);
        IProcedureTreeExecState& childState = *execState.childState;
        BGSProcessContext childContext(arContext.rParams, childState, child->GetSuccessCompletesPackage());
        child->Process(childContext);
        ActorPackage* endPackage = arContext.rParams.actor->currentProcess->GetActorPackageThatIsRunning();
        TESPackage* endPackageForm = endPackage ? endPackage->package : 0;
        if (endPackage == startPackage && endPackageForm == startPackageForm && childContext.bNodeDone) {
            if (flags & 1) {
                execState.SetChildState(0, arContext);
                execState.childIndex = 0;
            } else {
                BGSProcessContext_SetNodeSucceeded(&arContext);
            }
        }
    } else {
        execState.SetChildState(0, arContext);
        if (!(flags & 1))
            arContext.SetNodeFailed();
    }
}
}   // namespace ns_BGSProcedureTreeStacked_Process

// @f4 0x140706e80  shared/ai/BGSProcedureTree.cpp:1026
namespace ns_BGSProcedureTreeStackedExecState_SaveGame {
struct BGSSaveFormBuffer
{
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);

class BGSProcedureTreeStackedExecState
{
public:
    virtual void v0();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame(BGSSaveFormBuffer* writer);

    void BGSProcedureTreeOneChildExecState_SaveGame(BGSSaveFormBuffer* writer);

    char pad08[8];
    uint32_t value10;
};

void BGSProcedureTreeStackedExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSProcedureTreeOneChildExecState_SaveGame(apSaveGameBuffer);
    uint32_t value = value10;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(uint32_t*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_BGSProcedureTreeStackedExecState_SaveGame

// @f4 0x140706ee0  shared/ai/BGSProcedureTree.cpp:1034
namespace ns_BGSProcedureTreeStackedExecState_LoadGame {
extern "C" void BGSProcedureTreeOneChildExecState_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void BGSProcedureTreeStackedExecState_LoadGame(void* self, void* apLoadGameBuffer)
{
    BGSProcedureTreeOneChildExecState_LoadGame(self);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
}
}   // namespace ns_BGSProcedureTreeStackedExecState_LoadGame

// @f4 0x140706f20  shared/ai/BGSProcedureTree.cpp:1042
namespace ns_BGSProcedureTreeStackedExecState_InitLoadGame {
class IProcedureTreeExecState;
struct BGSProcedureTreeStackedExecState
{
    uint64_t unk00;
    IProcedureTreeExecState* pChildState;
};

struct BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern "C" void BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualMethod(void* rdx);

extern "C" void BGSProcedureTreeStackedExecState_InitLoadGame(BGSProcedureTreeStackedExecState* rcx)
{
    void* obj = rcx->pChildState;

    if (obj != nullptr)
    {
        BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable* vtable = (BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace ns_BGSProcedureTreeStackedExecState_InitLoadGame

// @f4 0x140706f40  shared/ai/BGSProcedureTree.cpp:1050
namespace ns_BGSProcedureTreeSimultaneous_Process {
class BGSProcessContext;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase::InsertUninitialized (not declared in the shared header yet).  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* pAllocator;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    // Inserts a copy of the item before the index.
    bool InsertAt(uint32_t auiIndex, const T& arItem)
    {
        HeapAllocatorFunctor kFunctor;
        kFunctor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        kFunctor.pAllocator = this;
        bool bResult = BSTArrayBase_InsertUninitialized(this, reinterpret_cast<const BSTArrayBase::IAllocatorFunctor&>(kFunctor), this->data, this->capacity, auiIndex, sizeof(T));
        kFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (bResult) {
            new (&static_cast<T*>(this->data)[auiIndex]) T(arItem);
        }
        return bResult;
    }

    // Index of the first item equal to the given one, or -1.
    template <class Key>
    uint32_t Find(const Key& arKey) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == arKey) {
                uiFound = i;
            }
        }
        return uiFound;
    }

    // Drops all items but keeps the block.
    void Clear()
    {
        if (this->data) {
            this->size = 0;
        }
    }

    // Removes the item at the index, keeping the order of the rest.
    void RemoveAt(uint32_t auiIndex)
    {
        if (this->size == 1) {
            Clear();
        } else {
            MoveItems(this->data, auiIndex, auiIndex + 1, this->size - auiIndex - 1, sizeof(T));
            --this->size;
        }
    }
};

template <class T>
struct ArrayQuickSortFunctor
{
    static int Compare(const T& arA, const T& arB)
    {
        if (arA > arB) {
            return 1;
        }
        if (arB > arA) {
            return -1;
        }
        return 0;
    }
};

// Index of the item in a sorted array, or of the first greater one when it is not there.
template <class T, class Functor, class Allocator>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiFound = 0xFFFFFFFF;
    if (!arArray.size) {
        uiFound = 0;
    } else {
        int32_t iLow = 0;
        int32_t iHigh = arArray.size - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int iCompare = Functor::Compare(arItem, arArray[iMid]);
            if (iCompare < 0) {
                iHigh = iMid - 1;
            } else if (iCompare == 0) {
                uiFound = iMid;
            } else {
                iLow = iMid + 1;
            }
        }
        if (uiFound == 0xFFFFFFFF) {
            uiFound = iLow;
        }
    }
    return uiFound;
}

// Inserts the item into a sorted array and returns its index.
template <class T, class Allocator>
uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted<T, ArrayQuickSortFunctor<T> >(arArray, arItem);
    if (uiIndex != 0xFFFFFFFF) {
        arArray.InsertAt(uiIndex, arItem);
    }
    return uiIndex;
}


class Actor
{
public:
    char pad000[0x300];
    AIProcess* currentProcess;  // 300
};

// What a procedure tree evaluates its conditions with.
struct ConditionCheckParams
{
    ConditionCheckParams();
    void InitFromForm(const TESForm* apForm);

    Actor* pActionRef;     // 00
    char pad08[0x18];
    Actor* pActor;         // 20
    void* pRunningPackageData;           // 28
    char pad30[0x70 - 0x30];
};

class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};

// The data a package run shares with every procedure in its tree.
class TESQuest;
struct BGSProcessParams
{
    Actor* pActor;               // 00
    TESQuest* pQuest;                 // 08
    void* PackageData;                 // 10
    ActorPackage* rActorPackage; // 18
    char pad20[0x10];
    bool bPackageDone;                  // 30
    bool bEvaluateConditions;                  // 31
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams* apData, IProcedureTreeExecState* apExecState, bool abUnk12) :
        pData(apData), pExecState(apExecState), bNodeComplete(false), bNodeSucceeded(false), bUnk12(abUnk12)
    {
    }

    void SetNodeSucceeded();

    BGSProcessParams* pData;          // 00
    IProcedureTreeExecState* pExecState;  // 08
    bool bNodeComplete;                   // 10
    bool bNodeSucceeded;                  // 11
    bool bUnk12;                          // 12
};

class TESFile;

class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load(TESFile* apFile);
    virtual void Process(BGSProcessContext& arContext) const;
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool GetSuccessCompletesPackage() const;  // passed to the child context
    virtual void GetCombatProcedure();
    virtual bool Validate(BGSProcessContext& arContext) const;

    TESCondition kConditions;  // 08
};

class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> children;  // 10
    bool IsFlagSet(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint32_t uiFlags;                                               // 28
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    // One running child: its index in the tree and its state.
    struct ChildInfo
    {
        bool operator==(uint32_t auiChildIndex) const { return uiChildIndex == auiChildIndex; }
        bool operator>(const ChildInfo& arOther) const { return uiChildIndex > arOther.uiChildIndex; }

        uint32_t uiChildIndex;
        IProcedureTreeExecState* pExecState;
    };

    BSTArray<ChildInfo, BSTArrayHeapAllocator> kChildren;  // 08
};

// Applies the child's package flag overrides to the running package (calls ActorPackage::ApplyFlagOverrides).
void ApplyFlagOverrides(BGSProcessContext& arContext, const IProcedureTreeItem* apChild);

class BGSProcedureTreeSimultaneous : public BGSProcedureTreeBranch
{
public:
    virtual void Process(BGSProcessContext& arContext) const;

    BGSPackageFlagOverrides* pFlagOverrides;  // 30
    bool bRequireAllChildrenToComplete;       // 38
};

// src: PC_PDB_2019 0x140706f40
void BGSProcedureTreeSimultaneous::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeSimultaneousExecState* pExecState = static_cast<BGSProcedureTreeSimultaneousExecState*>(arContext.pExecState);
    AIProcess* pProcess = arContext.pData->pActor->currentProcess;
    ActorPackage* pRunningPackage = pProcess->GetActorPackageThatIsRunning();
    TESPackage* pRunningTESPackage = pRunningPackage ? pRunningPackage->pPackage : 0;

    // Start the children whose conditions now pass and drop the ones whose conditions fail.
    if (!pExecState->kChildren.size || arContext.pData->bEvaluateConditions) {
        ConditionCheckParams conditionParams;
        conditionParams.pActionRef = arContext.pData->pActor;
        conditionParams.InitFromForm(arContext.pData->rActorPackage->pPackage);
        conditionParams.pActor = arContext.pData->pActor;
        conditionParams.pRunningPackageData = arContext.pData->PackageData;
        const uint32_t uiChildCount = children.size;
        for (uint32_t i = 0; i < uiChildCount; ++i) {
            IProcedureTreeItem* pChild = children[i];
            uint32_t uiInfoIndex = pExecState->kChildren.Find(i);
            if (pChild->Validate(arContext) && pChild->kConditions.IsTrue(conditionParams)) {
                if (uiInfoIndex >= pExecState->kChildren.size) {
                    BGSProcedureTreeSimultaneousExecState::ChildInfo info;
                    info.uiChildIndex = i;
                    info.pExecState = pChild->CreateExecState();
                    SortedInsert(pExecState->kChildren, info);
                }
            } else if (uiInfoIndex < pExecState->kChildren.size) {
                pExecState->kChildren.RemoveAt(uiInfoIndex);
            }
        }
    }

    // Run the started children until enough of them complete or the package changes.
    int32_t iRemaining = pExecState->kChildren.size;
    if (!IsFlagSet(1)) {
        iRemaining = iRemaining > 0;
    }
    const bool bApplyOverrides = arContext.pData->bEvaluateConditions;
    for (BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::iterator it = pExecState->kChildren.begin(), itEnd = pExecState->kChildren.end(); it != itEnd; ++it) {
        BGSProcedureTreeSimultaneousExecState::ChildInfo info = *it;
        IProcedureTreeItem* pChild = children[info.uiChildIndex];
        BGSProcessContext childContext(arContext.pData, info.pExecState, pChild->GetSuccessCompletesPackage());
        if (bApplyOverrides) {
            ApplyFlagOverrides(arContext, pChild);
        }
        pChild->Process(childContext);
        if (childContext.bNodeComplete) {
            --iRemaining;
        }
        ActorPackage* pPackage = arContext.pData->pActor->currentProcess->GetActorPackageThatIsRunning();
        TESPackage* pTESPackage = pPackage ? pPackage->pPackage : 0;
        if (pPackage != pRunningPackage || pTESPackage != pRunningTESPackage) {
            break;
        }
        if (iRemaining <= 0) {
            break;
        }
    }
    if (iRemaining <= 0) {
        arContext.SetNodeSucceeded();
    }
}
}   // namespace ns_BGSProcedureTreeSimultaneous_Process

// @f4 0x1407072d0  shared/ai/BGSProcedureTree.cpp:1169
namespace ns_BGSProcedureTreeSimultaneous_SetFlagOverrides {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

class BGSPackageFlagOverrides;
struct BGSProcedureTreeSimultaneous
{
    uint64_t unk00[6];
    void* pFlagOverrides;
};

extern "C" void BGSProcedureTreeSimultaneous_SetFlagOverrides(BGSProcedureTreeSimultaneous* self, BGSPackageFlagOverrides* apOverrides)
{
    void* oldPtr = self->pFlagOverrides;
    if (oldPtr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldPtr, false);
    }
    self->pFlagOverrides = apOverrides;
}
}   // namespace ns_BGSProcedureTreeSimultaneous_SetFlagOverrides

// @f4 0x140707350  shared/ai/BGSProcedureTree.cpp:1215
namespace ns_BGSProcedureTreeSimultaneous_Load {
void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
enum CHUNK_ID
{
    CHUNK_PFO2 = 0x324F4650,
    CHUNK_PFOR = 0x524F4650,
};

// src: PC_PDB_2019
class TESFile
{
public:
    CHUNK_ID GetTESChunk();
};

// src: PC_PDB_2019
class BGSPackageFlagOverrides
{
public:
    BGSPackageFlagOverrides()
        : uiSetFlags(0), uiClearFlags(0), sSetInterruptFlags(0), sClearInterruptFlags(0), cPreferredSpeed(0)
    {
    }

    void Load(TESFile* apFile);
    void Load_DEPRECATED(TESFile* apFile);

    uint32_t uiSetFlags;                // 00
    uint32_t uiClearFlags;              // 04
    uint16_t sSetInterruptFlags;        // 08
    uint16_t sClearInterruptFlags;      // 0a
    uint8_t cPreferredSpeed;            // 0c
};

// src: PC_PDB_2019
class BGSProcedureTreeBranch
{
public:
    virtual ~BGSProcedureTreeBranch();
    virtual void Load(TESFile* apFile);

    uint8_t pad08[0x30 - 0x08];
};

// src: PC_PDB_2019
class BGSProcedureTreeSimultaneous : public BGSProcedureTreeBranch
{
public:
    virtual void Load(TESFile* apFile);

    BGSPackageFlagOverrides* pFlagOverrides;    // 30
    bool bRequireAllChildrenToComplete;         // 38
};

// src: PC_PDB_2019 0x140707350
void BGSProcedureTreeSimultaneous::Load(TESFile* apFile)
{
    FormTypeScope scope(0x70);
    BGSProcedureTreeBranch::Load(apFile);
    const CHUNK_ID chunk = apFile->GetTESChunk();
    if (chunk == CHUNK_PFO2) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load(apFile);
    } else if (chunk == CHUNK_PFOR) {
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageFlagOverrides), 0, false);
        pFlagOverrides = pMemory ? new (pMemory) BGSPackageFlagOverrides : 0;
        pFlagOverrides->Load_DEPRECATED(apFile);
    }
    scope.Restore();
}
}   // namespace ns_BGSProcedureTreeSimultaneous_Load

// @f4 0x140707490  shared/ai/BGSProcedureTree.cpp:1176
namespace ns_BGSProcedureTreeSimultaneous_ValidateExecState {
// BGSProcedureTreeSimultaneous::ValidateExecState  // src: PDB 1.10.155

struct IProcedureTreeExecState;  // src: PDB 1.10.155

struct ProcedureChildInfo  // src: PDB 1.10.155 (BGSProcedureTreeSimultaneousExecState::ChildInfo)
{
    unsigned int iIndex;                  // +0
    IProcedureTreeExecState* pExecState;  // +8
};

struct IProcedureTreeExecState  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual const BSFixedString* QType() const = 0;  // slot 5, +0x28
    virtual void vtbl6() = 0;

    ProcedureChildInfo* children;  // +8
    char pad0[8];                  // +0x10
    unsigned int childCount;       // +0x18
};

struct IProcedureTreeItem  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual void vtbl6() = 0;
    virtual void vtbl7() = 0;
    virtual void vtbl8() = 0;
    virtual void vtbl9() = 0;
    virtual void vtbl10() = 0;
    virtual void vtbl11() = 0;
    virtual void vtbl12() = 0;
    virtual void vtbl13() = 0;
    virtual void vtbl14() = 0;
    virtual void vtbl15() = 0;
    virtual void vtbl16() = 0;
    virtual bool ValidateExecState(const IProcedureTreeExecState* state) = 0;  // slot 17, +0x88
};

struct BGSProcedureTreeSimultaneous  // src: PDB 1.10.155
{
    virtual void vtbl0() = 0;
    virtual void vtbl1() = 0;
    virtual void vtbl2() = 0;
    virtual void vtbl3() = 0;
    virtual void vtbl4() = 0;
    virtual void vtbl5() = 0;
    virtual const BSFixedString* QType() = 0;  // slot 6, +0x30

    char pad0[8];                  // +8
    IProcedureTreeItem** children; // +0x10
    char pad1[8];                  // +0x18
    unsigned int childCount;       // +0x20

    bool ValidateExecState(const IProcedureTreeExecState& arState);  // src: PDB 1.10.155
};

bool BGSProcedureTreeSimultaneous::ValidateExecState(const IProcedureTreeExecState& arState)
{
    const BSFixedString* stateType = arState.QType();
    bool valid = QType()->pData == stateType->pData;
    if (valid)
    {
        unsigned int count = arState.childCount;
        unsigned int index = 0;
        if (count != 0)
        {
            do
            {
                if (!valid)
                    break;
                const ProcedureChildInfo* info = &arState.children[index];
                IProcedureTreeExecState* childState = info->pExecState;
                if (childState != nullptr)
                {
                    unsigned int childIndex = info->iIndex;
                    valid = childIndex < childCount;
                    if (valid)
                        valid = children[childIndex]->ValidateExecState(childState);
                }
                ++index;
            } while (index < count);
        }
    }
    return valid;
}
}   // namespace ns_BGSProcedureTreeSimultaneous_ValidateExecState

// @f4 0x140707540  shared/ai/BGSProcedureTree.cpp:1235
namespace ns_BGSProcedureTreeSimultaneous_GetCanSucceed {
class IProcedureTreeItem
{
public:
    virtual void Unknown00();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Unknown04();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual bool Process();     // slot 11
};

class BGSProcedureTreeSimultaneous
{
public:
    virtual void Unknown00();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual bool GetCanSucceed();   // slot 11

    uint8_t pad08[8];
    IProcedureTreeItem** children;     // 0x10
    uint32_t pad18[2];
    uint32_t count;                 // 0x20
};

bool BGSProcedureTreeSimultaneous::GetCanSucceed()
{
    bool result = false;
    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i)
    {
        if (result)
            break;
        result = children[i]->Process();
    }
    return result;
}
}   // namespace ns_BGSProcedureTreeSimultaneous_GetCanSucceed

// @f4 0x1407075a0  shared/ai/BGSProcedureTree.cpp:1288
namespace ns_BGSProcedureTreeSimultaneousExecState_ChildInfo_SaveGame {
extern const char str_empty[];

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct ChildInfo {
    uint32_t value;
    uint8_t unk04[4];
    void* object;
    void SaveGame(BGSSaveFormBuffer* buffer, CustomActorPackageData* arg);
};

struct IProcedureTreeExecState {
    virtual void unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* QType();
    virtual void SaveGame(BGSSaveFormBuffer* buffer, void* arg);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t capacity);
void BGSSaveGameBuffer_SaveString(BGSSaveFormBuffer* buffer, const void* data, uint32_t size);
void* BSFixedString_QString(void* something);

void ChildInfo::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    uint32_t value = this->value;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;

    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);

    *(uint32_t*)(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;

    IProcedureTreeExecState* object = (IProcedureTreeExecState*)this->object;
    if (object)
    {
        void* something = object->QType();
        void* result = BSFixedString_QString(something);
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, result, 0);
        object = (IProcedureTreeExecState*)this->object;
        object->SaveGame(apSaveGameBuffer, apCustomData);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, str_empty, 0);
    }
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_ChildInfo_SaveGame

// @f4 0x140707780  shared/ai/BGSProcedureTree.cpp:1332
namespace ns_BGSProcedureTreeSimultaneousExecState_SaveGame {
struct FixedString;
struct ProcedureSaveContext;
struct ProcedureState;
struct BGSSaveFormBuffer;

struct ProcedureDispatch
{
    void (*stateOperations[5])();
    const FixedString* (*getTypeName)(ProcedureState*);
    void (*save)(ProcedureState*, BGSSaveFormBuffer*, ProcedureSaveContext*);
};

struct ProcedureState
{
    ProcedureDispatch* dispatch;
};

struct ChildState
{
    uint32_t procedureIndex;
    ProcedureState* state;
};

struct ChildStates
{
    ChildState* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct BGSProcedureTreeSimultaneousExecState
{
    const void* dispatch;
    ChildStates children;
};

void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveFormBuffer* buffer, uint32_t value);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t minimumCapacity);
void BGSSaveGameBuffer_SaveString(BGSSaveFormBuffer* buffer, const char* text, uint32_t flags);
const char* BSFixedString_QString(const FixedString* text);

struct BGSSaveFormBuffer
{
    void* context;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

    void WriteIndex(uint32_t index)
    {
        uint32_t nextPosition = iBufferPosition + sizeof(index);
        if (nextPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, nextPosition);
        memcpy(Buffer + iBufferPosition, &index, sizeof(index));
        iBufferPosition = nextPosition;
    }
};

void BGSProcedureTreeSimultaneousExecState_SaveGame(BGSProcedureTreeSimultaneousExecState* state, BGSSaveFormBuffer* apSaveGameBuffer,
                   ProcedureSaveContext* apCustomData)
{
    ChildStates* children = &state->children;
    size_t offset = 0;
    const uint32_t count = children ? state->children.count : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
    if (count) {
        size_t remaining = count;
        do {
            ChildState* child = reinterpret_cast<ChildState*>(
                reinterpret_cast<char*>(children->entries) + offset);
            apSaveGameBuffer->WriteIndex(child->procedureIndex);
            if (ProcedureState* procedure = child->state) {
                BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(procedure->dispatch->getTypeName(procedure)), 0);
                child->state->dispatch->save(child->state, apSaveGameBuffer, apCustomData);
            } else {
                BGSSaveGameBuffer_SaveString(apSaveGameBuffer, "", 0);
            }
            offset += sizeof(*child);
        } while (--remaining);
    }
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_SaveGame

// @f4 0x140707870  shared/ai/BGSProcedureTree.cpp:1341
namespace ns_BGSProcedureTreeSimultaneousExecState_LoadGame {
class BGSLoadFormBuffer;
class CustomActorPackageData;
struct Entry {
    uint8_t unk00[0x10];
};

struct BGSProcedureTreeSimultaneousExecState {
    uint8_t unk00[8];
    Entry* ChildInfoA_pBuffer;
};

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BSTArray_SetSize_BGSProcedureTreeSimultaneousExecState(Entry** array, uint32_t count);
void BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(Entry* entry, void* stream, void* context);

void BGSProcedureTreeSimultaneousExecState_LoadGame(BGSProcedureTreeSimultaneousExecState* owner, BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_BGSProcedureTreeSimultaneousExecState(&owner->ChildInfoA_pBuffer, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Entry* entry = &owner->ChildInfoA_pBuffer[i];
        BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(entry, apLoadGameBuffer, apCustomData);
    }
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_LoadGame

// @f4 0x1407078f0  shared/ai/BGSProcedureTree.cpp:1350
namespace ns_BGSProcedureTreeSimultaneousExecState_InitLoadGame {
// The virtual interface of a running procedure.  src: reasoned name
struct ProcedureTreeExecStateVtable {
    void* unused00[8];                          // +0x00..+0x3f
    void (*run)(void* self, void* argument);    // +0x40 (slot 8)
};

// A running child procedure.  src: reasoned name
struct IProcedureTreeExecState {
    ProcedureTreeExecStateVtable* vtable;  // +0x00
};

// One child entry of a simultaneous tree (0x10 bytes).  src: reasoned name
struct ChildInfo {
    void* pad00;                     // +0x00
    IProcedureTreeExecState* state;  // +0x08
};

// The exec state's child array: data at +0, capacity at +8, count at +0x10.
// src: RTTI (?Clear@BGSProcedureTreeSimultaneousExecState_ChildInfoArray)
struct ChildInfoArray {
    ChildInfo* data;    // +0x00
    uint32_t capacity;  // +0x08
    uint32_t pad0c;     // +0x0c
    uint32_t size;      // +0x10

    // First child, or null when the array is empty.  src: reasoned name
    ChildInfo* begin() const { return size == 0 ? 0 : data; }

    // One past the last child, or null when the array is empty.
    // src: reasoned name
    ChildInfo* end() const { return size == 0 ? 0 : data + size; }
};

// A running simultaneous tree.  src: RTTI
// (BGSProcedureTreeSimultaneousExecState, virtual function slot 8)
struct BGSProcedureTreeSimultaneousExecState {
    char pad00[8];            // +0x000
    ChildInfoArray children;  // +0x008
};

// Runs every valid child once.  src: reasoned name
void RunChildren(BGSProcedureTreeSimultaneousExecState* self, void* apLoadGameBuffer)
{
    ChildInfo* first = self->children.begin();
    ChildInfo* last = self->children.end();

    for (ChildInfo* child = first; child != last; ++child) {
        if (child->state != NULL)
            child->state->vtable->run(child->state, apLoadGameBuffer);
    }
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_InitLoadGame

// @f4 0x140707960  shared/ai/BGSProcedureTree.cpp:1429
namespace ns_BGSProcedureTreeRandom_Process {
// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};


// stand-in: the parameters a procedure tree is processed with
struct BGSProcessParams
{
    Actor* pActor;                      // 00
    uint8_t pad08[0x10 - 0x08];
    void* pTarget;                      // 10
    ActorPackage* pActorPackage;        // 18
    uint8_t pad20[0x31 - 0x20];
    bool bReevaluate;                   // 31
};

// stand-in: what a condition is evaluated on
struct ConditionCheckParams
{
    // src: symbol map (ConditionCheckParams::ConditionCheckParams); out of line
    ConditionCheckParams* ConditionCheckParams_ctor_TESCondition();
    void InitFromForm(const TESForm* apForm);

    Actor* pSubject;                    // 00
    uint8_t pad08[0x20 - 0x08];
    Actor* pActor;                       // 20
    void* pTarget;                      // 28
    uint8_t pad30[0x70 - 0x30];
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;
};

class BGSProcessContext;

// src: symbol map (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    // src: reasoned name (slot 9, the index of the child being run)
    virtual uint32_t GetCurrentChildIndex() const;
};

// src: symbol map (BGSProcedureTreeOneChildExecState)
class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    void SetChildState(IProcedureTreeExecState* apChildState, BGSProcessContext& arContext);

    IProcedureTreeExecState* pChildState;   // 08
};

// src: symbol map (BGSProcedureTreeRandomExecState)
class BGSProcedureTreeRandomExecState : public BGSProcedureTreeOneChildExecState
{
public:
    void CreateNewPermutation();

    uint32_t uiIndex;                       // 10
    BSTArray<uint32_t> Permutation;         // 18
};

// src: PC_PDB_2019 (BGSProcessContext)
class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false), bSuccessCompletesPackage(abSuccessCompletesPackage) {}

    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void vi01();
    virtual void vi02();
    virtual void vi03();
    virtual void Process(BGSProcessContext& arContext) const;          // slot 4
    virtual void vi05();
    virtual void vi06();
    virtual IProcedureTreeExecState* CreateExecState() const;          // slot 7
    // src: reasoned name (slot 8, whether the item succeeding completes the package)
    virtual bool GetSuccessCompletesPackage() const;
    virtual void vi09();
    // src: reasoned name (slot 10, whether the item can run in this context)
    virtual bool CanProcess(BGSProcessContext& arContext) const;

    TESCondition Conditions;                // 08
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    BSTArray<IProcedureTreeItem*> Children; // 10
    uint32_t uiFlags;                       // 28
};

// src: symbol map (`anonymous namespace'::ApplyFlagOverrides)
void ApplyFlagOverrides(BGSProcessContext& arContext, const IProcedureTreeItem* apItem);

// src: PC_PDB_2019 (BGSProcedureTreeRandom)
class BGSProcedureTreeRandom : public BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>
{
public:
    virtual void Process(BGSProcessContext& arContext) const;

    bool bTryEachBeforeRepeating;           // 30
};

// src: PC_PDB_2019 0x140707960
void BGSProcedureTreeRandom::Process(BGSProcessContext& arContext) const
{
    BGSProcedureTreeRandomExecState& rExecState = static_cast<BGSProcedureTreeRandomExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    IProcedureTreeExecState* pChildState = rExecState.pChildState;
    bool bAdvanced = false;
    ActorPackage* pPackage = pActor->pCurrentProcess->GetActorPackageThatIsRunning();
    TESPackage* pPackageForm = pPackage ? pPackage->pPackage : 0;
    IProcedureTreeItem* pChild;
    if (pChildState && !arContext.rParams.bReevaluate) {
        pChild = Children[rExecState.GetCurrentChildIndex()];
    } else {
        ConditionCheckParams conditionParams;
        conditionParams.ConditionCheckParams_ctor_TESCondition();
        conditionParams.pSubject = pActor;
        conditionParams.InitFromForm(arContext.rParams.pActorPackage->pPackage);
        conditionParams.pActor = arContext.rParams.pActor;
        conditionParams.pTarget = arContext.rParams.pTarget;
        pChild = 0;
        while (rExecState.uiIndex < rExecState.Permutation.size) {
            IProcedureTreeItem* pItem = Children[rExecState.GetCurrentChildIndex()];
            if (pItem->CanProcess(arContext) && pItem->Conditions.IsTrue(conditionParams)) {
                pChild = pItem;
                break;
            }
            ++rExecState.uiIndex;
            bAdvanced = true;
        }
        if (bAdvanced) {
            rExecState.SetChildState(0, arContext);
            pChildState = 0;
        }
    }

    const bool bFailed = pChild == 0;
    bool bDone = false;
    if (pChild) {
        bool bApplyOverrides = arContext.rParams.bReevaluate;
        if (!pChildState) {
            pChildState = pChild->CreateExecState();
            rExecState.SetChildState(pChildState, arContext);
            bApplyOverrides = true;
        }
        if (bApplyOverrides)
            ApplyFlagOverrides(arContext, pChild);
        BGSProcessContext childContext(arContext.rParams, *pChildState, pChild->GetSuccessCompletesPackage());
        pChild->Process(childContext);
        ActorPackage* pNewPackage = arContext.rParams.pActor->pCurrentProcess->GetActorPackageThatIsRunning();
        TESPackage* pNewPackageForm = pNewPackage ? pNewPackage->pPackage : 0;
        if (pNewPackage != pPackage || pNewPackageForm != pPackageForm)
            return;
        if (childContext.bNodeDone) {
            if (uiFlags & 1) {
                arContext.rParams.pActor->pCurrentProcess->SetSandboxLocation(0);
                rExecState.SetChildState(0, arContext);
                if (bTryEachBeforeRepeating)
                    ++rExecState.uiIndex;
                else
                    rExecState.CreateNewPermutation();
            } else {
                bDone = true;
            }
        }
    }
    if (rExecState.uiIndex >= rExecState.Permutation.size || bFailed || bDone) {
        if (uiFlags & 1)
            rExecState.CreateNewPermutation();
        if (bFailed)
            arContext.SetNodeFailed();
        else
            arContext.SetNodeSucceeded();
    }
}
}   // namespace ns_BGSProcedureTreeRandom_Process

// @f4 0x140707be0  shared/ai/BGSProcedureTree.cpp:1416
namespace ns_BGSProcedureTreeRandom_CreateExecState {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};
template <class T> inline void SwapElements(BSTArray<T>& arA, unsigned int a, unsigned int b) { T tmp = arA[a]; arA[a] = arA[b]; arA[b] = tmp; }
typedef BSTArray<unsigned int> UIntArray;

bool BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(UIntArray* apArray, unsigned int auiSize);

class ProcedureTreeRandomExecState : public IProcedureTreeExecState {
public:
    uint8_t unk08[0x10 - 0x08];
    unsigned int uiCurrent;
    UIntArray kOrder;
};

class IBSTCreatorExecState {
public:
    virtual ~IBSTCreatorExecState();
    virtual ProcedureTreeRandomExecState* CreateObject();
};

void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
IBSTCreatorExecState* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* apManager, const BSFixedString& arName);

namespace BSRandom {
    int Int(int aiMin, int aiMax);
}

class BGSProcedureTreeRandom {
public:
    virtual ~BGSProcedureTreeRandom();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual const BSFixedString& GetExecStateType() const;
    virtual IProcedureTreeExecState* CreateExecState() const;

    uint8_t unk08[0x20 - 0x08];
    unsigned int uiChildCount;
    uint8_t unk24[0x30 - 0x24];
    bool bTryEachBeforeRepeating;
};

// src: PC_PDB_2019 0x140707be0
IProcedureTreeExecState* BGSProcedureTreeRandom::CreateExecState() const
{
    const BSFixedString& kType = GetExecStateType();
    ProcedureTreeRandomExecState* pState = nullptr;
    IBSTCreatorExecState* pCreator = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), kType);
    if (pCreator) {
        pState = pCreator->CreateObject();
    }

    BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(&pState->kOrder, uiChildCount);
    pState->uiCurrent = 0;
    const unsigned int uiSize = pState->kOrder.size;
    for (unsigned int i = 0; i < uiSize; ++i) {
        pState->kOrder[i] = i;
    }
    for (unsigned int i = uiSize - 1; i > 0; --i) {
        const unsigned int j = static_cast<unsigned int>(BSRandom::Int(0, i));
        SwapElements(pState->kOrder, i, j);
    }
    return pState;
}
}   // namespace ns_BGSProcedureTreeRandom_CreateExecState

// @f4 0x140707cc0  shared/ai/BGSProcedureTree.cpp:1361
namespace ns_BGSProcedureTreeRandomExecState_CreateNewPermutation {
uint32_t BSRandom_Int_2(void *rng, uint32_t n) throw();

template <class T> inline void std_swap(T& a, T& b) { T t = a; a = b; b = t; }
struct IndexArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    uint32_t& operator[](uint32_t i) { return ((uint32_t*)data)[i]; }
};

struct BGSProcedureTreeRandomExecState {
    char pad[0x10];
    uint32_t iPermutationArrayIndex;      // 0x10
    char pad14[4];
    IndexArray order;        // 0x18
    void BGSProcedureTreeRandomExecState_CreateNewPermutation();
};

void BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState_CreateNewPermutation() {
    iPermutationArrayIndex = 0;
    uint32_t count = order.size;
    for (uint32_t i = 0; i < count; ++i)
        order[i] = i;
    for (uint32_t n = count - 1; n > 0; --n) {
        uint32_t j = BSRandom_Int_2(0, n);
        uint32_t* p = &order[n];
        uint32_t tmp = *p;
        *p = order[j];
        order[j] = tmp;
    }
}
}   // namespace ns_BGSProcedureTreeRandomExecState_CreateNewPermutation

// @f4 0x140707d50  shared/ai/BGSProcedureTree.cpp:1385
namespace ns_BGSProcedureTreeRandomExecState_SaveGame {
struct BGSSaveFormBuffer;
struct BGSProcedureTreeRandomExecState;
struct Object3;

struct BGSSaveFormBuffer
{
    uint8_t pad0[0x8];
    void* Buffer_pBuffer; // +0x8
    unsigned int iBufferSize; // +0x10
    int iBufferPosition; // +0x14
};

struct BGSProcedureTreeRandomExecState
{
    uint8_t pad0[0x10];
    unsigned int iPermutationArrayIndex; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    int iPermutationA_iSize; // +0x28
};

struct Object3
{
    void* m0; // +0x0
};

void* BGSProcedureTreeOneChildExecState_SaveGame(void*, void*);
void* BGSSaveGameBuffer_SaveVariableSizedValue(void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void BGSProcedureTreeRandomExecState_SaveGame(BGSProcedureTreeRandomExecState* apThis, BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSProcedureTreeOneChildExecState_SaveGame(apThis, apSaveGameBuffer);
    int value5 = apSaveGameBuffer->iBufferPosition + 4;
    int value6 = apThis->iPermutationArrayIndex;
    if (((unsigned int)(apSaveGameBuffer->iBufferPosition + 4)) > apSaveGameBuffer->iBufferSize)
    {
        int value2 = apSaveGameBuffer->iBufferPosition + 4;
        int iPermutationArrayIndex2 = apThis->iPermutationArrayIndex;
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition + 4);
        value5 = value2;
        value6 = iPermutationArrayIndex2;
    }
    (*(int*)((uint8_t*)apSaveGameBuffer->Buffer_pBuffer + ((unsigned int)apSaveGameBuffer->iBufferPosition))) = value6;
    apSaveGameBuffer->iBufferPosition = value5;
    int value9;
    if (&apThis->m18 != 0)
    {
        value9 = apThis->iPermutationA_iSize;
    }
    else
    {
        value9 = 0;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, value9);
    unsigned __int64 value19 = (unsigned __int64)apThis;
    int value20 = value9;
    __int64 value21 = 0;
    if (value9 != 0)
    {
        unsigned __int64 cur = (unsigned int)value9;
        __int64 cur2 = 0;
        int value17;
        int value18;
        do
        {
            Object3* sub = (Object3*)&apThis->m18;
            value17 = apSaveGameBuffer->iBufferPosition + 4;
            value18 = (*(int*)((uint8_t*)sub->m0 + cur2));
            if (((unsigned int)(apSaveGameBuffer->iBufferPosition + 4)) > apSaveGameBuffer->iBufferSize)
            {
                int value14 = apSaveGameBuffer->iBufferPosition + 4;
                int value15 = (*(int*)((uint8_t*)sub->m0 + cur2));
                BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition + 4);
                value17 = value14;
                value18 = value15;
            }
            (*(int*)((uint8_t*)apSaveGameBuffer->Buffer_pBuffer + ((unsigned int)apSaveGameBuffer->iBufferPosition))) = value18;
            apSaveGameBuffer->iBufferPosition = value17;
            cur = cur - 1;
            cur2 = cur2 + 4;
        } while ((cur) != 0);
        value19 = cur;
        value20 = value17;
        value21 = cur2;
    }
}
}   // namespace ns_BGSProcedureTreeRandomExecState_SaveGame

// @f4 0x140707e20  shared/ai/BGSProcedureTree.cpp:1397
namespace ns_BGSProcedureTreeRandomExecState_LoadGame {
struct BGSProcedureTreeRandomExecState {
    uint8_t unk00[0x10];
    uint32_t iPermutationArrayIndex;
    uint32_t* iPermutationA_pBuffer;
};

void BGSProcedureTreeOneChildExecState_LoadGame(BGSProcedureTreeRandomExecState* owner);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* destination, uint32_t size, uint32_t count);
void BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(uint32_t** array, uint32_t count);

void BGSProcedureTreeRandomExecState_LoadGame(BGSProcedureTreeRandomExecState* owner, void* apLoadGameBuffer)
{
    BGSProcedureTreeOneChildExecState_LoadGame(owner);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &owner->iPermutationArrayIndex, 4, 4);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_unsigned_int_BSTArrayHeapAllocator_SetSize(&owner->iPermutationA_pBuffer, count);
    for (uint32_t i = 0; i < count; i++)
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &owner->iPermutationA_pBuffer[i], 4, 4);
}
}   // namespace ns_BGSProcedureTreeRandomExecState_LoadGame

// @f4 0x140707ec0  shared/ai/BGSProcedureTree.cpp:1409
namespace ns_BGSProcedureTreeRandomExecState_InitLoadGame {
class IProcedureTreeExecState;
struct BGSProcedureTreeRandomExecState
{
    uint64_t unk00;
    IProcedureTreeExecState* pChildState;
};

struct BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};


extern "C" void BGSProcedureTreeRandomExecState_InitLoadGame(BGSProcedureTreeRandomExecState* rcx)
{
    void* obj = rcx->pChildState;

    if (obj != nullptr)
    {
        BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable* vtable = (BGSProcedureTreeSequenceExecState_InitLoadGame_VirtualTable*)*(void**)obj;
        void* method_ptr = vtable->unk40;
        ((void (*)(void*))method_ptr)(obj);
    }
}
}   // namespace ns_BGSProcedureTreeRandomExecState_InitLoadGame

// @f4 0x140707ee0  game/ai/AIProcess.h:1380
void* BGSProcedureTree_lambda_0cd2f973_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140707ef0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureTree_lambda_0cd2f973_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureTree_lambda_0cd2f973_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTree_lambda_0cd2f973_operator_call

// @f4 0x140707f20  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureTree_lambda_9874e6aa_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureTree_lambda_9874e6aa_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTree_lambda_9874e6aa_operator_call

// @f4 0x140707f40  shared/ai/BGSProcedureTree.cpp:60
namespace ns_ApplyFlagOverrides {
// src: PC_PDB_2019 0x140707f40

struct Actor;
struct ActorPackage;
struct BGSPackageFlagOverrides;
struct HandleManager;

struct BGSPackageFlagOverrides
{
    uint32_t iPackageFlagsOverrideToTrue;
    uint8_t flags;
};

struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct IProcedureTreeItem
{
    virtual void unk000();
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual bool GetCombatProcedure();
    virtual void Validate();
    virtual void GetCanSucceed();
    virtual bool GetAllowPreferredSpeed();
    virtual void ReceiveVisitor();
    virtual BGSPackageFlagOverrides* GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual bool CanHaveFlagOverrides();
};

struct ActorPackage
{
    uint64_t unk00;
    TESPackage* pPackage;
    uint64_t pData;
    uint64_t unk18;
    uint32_t fPackageStartTime;
    uint32_t flags;
};


struct HandleManager
{
    uint32_t unk00;
};


struct Actor
{
    virtual void unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk028();
    virtual void unk030();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unk260();
    virtual void unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unk380();
    virtual void unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unk458();
    virtual void unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unk508();
    virtual void unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands(int arg);
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject refObj;
    uint8_t unk30[0x104];
    uint32_t unk134;
    uint8_t unknown138[0x1c8];
    AIProcess* aiProcess;
};

struct SmartPointer
{
    Actor* actor;
};

struct Inner
{
    Actor* actor;
    uint64_t unk08;
    uint64_t unk10;
    ActorPackage* package;
};

struct Holder
{
    Inner* inner;
};

extern HandleManager hPlayer_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern float real_42c80000;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void ActorPackage_ApplyFlagOverrides(ActorPackage* package, BGSPackageFlagOverrides* overrides);
int TESPackage_QInterruptOverrideType(void* obj);
void AIProcess_CalculateIgnoreCombatState(AIProcess* ai, Actor* actor, void* package);
bool Actor_IsInActiveCombat(Actor* actor);
void AIProcess_SetActorsAnimation(AIProcess* ai, Actor* actor, int anim, bool flag);
bool __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(HandleManager* manager, SmartPointer* out);
uint64_t Actor_GetActorHandle(Actor* actor, uint32_t* out);
void TaskQueueInterface_QueueAddFollower(TaskQueueInterface* queue, uint32_t* first, uint64_t second, float scale);
bool Actor_IsFollowing_2(Actor* actor, Actor* other);
void AIProcess_SetFollowTarget(AIProcess* ai, uint32_t* value);

void ApplyFlagOverrides(Holder* holder, IProcedureTreeItem* package)
{
    Inner* inner = holder->inner;
    ActorPackage* actorPackage = inner->package;
    Actor* actor = inner->actor;
    AIProcess* aiProcess = actor->aiProcess;

    ActorPackage_ApplyFlagOverrides(actorPackage, package->GetFlagOverrides());

    if (aiProcess)
    {
        if (TESPackage_QInterruptOverrideType(actorPackage->pPackage) == 4)
        {
            if (package->CanHaveFlagOverrides() && !package->GetCombatProcedure())
                actorPackage->flags |= 0x100000;
        }

        AIProcess_CalculateIgnoreCombatState(aiProcess, actor, 0);

        if (!Actor_IsInActiveCombat(actor))
        {
            if (((uint8_t)(actorPackage->flags >> 13) & 1) && package->GetAllowPreferredSpeed())
                AIProcess_SetActorsAnimation(aiProcess, actor, 0x41, true);
            if (((uint8_t)(actorPackage->flags >> 21) & 1) && (actor->unk134 & 0xe) == 6)
                actor->DrawWeaponMagicHands(0);
        }

        SmartPointer spPlayer;
        spPlayer.actor = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&hPlayer_2, &spPlayer);
        Actor* followed = spPlayer.actor;

        if ((uint8_t)(actorPackage->flags >> 4) & 1)
        {
            uint32_t handle1 = hPlayer_2.unk00;
            TaskQueueInterface* queue = TaskQueueInterface_pInstance;
            uint32_t handle2;
            uint64_t returned = Actor_GetActorHandle(actor, &handle2);
            TaskQueueInterface_QueueAddFollower(queue, &handle1, returned, real_42c80000);
            uint32_t value = hPlayer_2.unk00;
            AIProcess_SetFollowTarget(aiProcess, &value);
        }
        else if (package->GetFlagOverrides() && (package->GetFlagOverrides()->flags & 0x10))
        {
            if (Actor_IsFollowing_2(actor, followed))
            {
                uint32_t value = BSUntypedPointerHandle_21_5_hNull;
                AIProcess_SetFollowTarget(aiProcess, &value);
            }
        }

        if (followed)
        {
            NiRefObject* ref = &followed->refObj;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_ApplyFlagOverrides

// @f4 0x140708100  shared/ai/BGSProcedureTree.cpp:1570
namespace ns_UnitTestBGSProcedureTreeFactory {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
extern const BSFixedString BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
extern const BSFixedString BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
extern const BSFixedString BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// src: PC_PDB_2019 0x140708100
void UnitTestBGSProcedureTreeFactory()
{
    IProcedureTreeItem* pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    delete pItem;
    pItem = CreateProcedureTreeItem(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    delete pItem;
}
}   // namespace ns_UnitTestBGSProcedureTreeFactory

// @f4 0x1407083f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureTree_lambda_5f1b2852_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedureTree_lambda_5f1b2852_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedureTree_lambda_5f1b2852_operator_call

// @f4 0x140708470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureTree_lambda_345dd3f5_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureTree_lambda_345dd3f5_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureTree_lambda_345dd3f5_operator_call

// @f4 0x140708500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTree_lambda_79f84ad8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureTree_lambda_79f84ad8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureTree_lambda_79f84ad8_operator_call

// @f4 0x140708520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTree_lambda_79f84ad8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureTree_lambda_79f84ad8_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureTree_lambda_79f84ad8_helper_func_cdecl

// @f4 0x140708570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTree_lambda_f476a6e2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureTree_lambda_f476a6e2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureTree_lambda_f476a6e2_operator_call

// @f4 0x1407085c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureTree_lambda_f476a6e2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureTree_lambda_f476a6e2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureTree_lambda_f476a6e2_helper_func_cdecl

// @f4 0x140708660  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureTree_lambda_9eba01d5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureTree_lambda_9eba01d5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTree_lambda_9eba01d5_operator_call

// @f4 0x1407086a0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureTree_lambda_1e0fe45d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureTree_lambda_1e0fe45d_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTree_lambda_1e0fe45d_operator_call

// @f4 0x1407086e0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureTree_lambda_2d1a45b4_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureTree_lambda_2d1a45b4_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureTree_lambda_2d1a45b4_operator_call

// @f4 0x140708710  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_IProcedureTreeItem_BSTArrayHeapAllocator {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_IProcedureTreeItem_BSTArrayHeapAllocator(PointerArray* arArray, uint32_t auiNumToAdd)
{
    uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_IProcedureTreeItem_BSTArrayHeapAllocator

// @f4 0x140708820  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140708870  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BGSProcedureTree {

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140708870
template unsigned int FindFirstGreaterEqualSorted<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace ns_FindFirstGreaterEqualSorted_BGSProcedureTree

// @f4 0x1407088f0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BGSProcedureTreeSimultaneousExecState_ChildInfo_ArrayQuickSortFunctor_bool {
class BGSProcedureTreeSimultaneousExecState
{
public:
    struct ChildInfo
    {
        bool operator>(const ChildInfo& arOther) const { return iIndex > arOther.iIndex; }
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x1407088f0
template <>
unsigned int FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray, const BGSProcedureTreeSimultaneousExecState::ChildInfo& arKey, const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSProcedureTreeSimultaneousExecState_ChildInfo_ArrayQuickSortFunctor_bool

// @f4 0x140708990  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureTree {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureTree(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureTree

// @f4 0x140708a10  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BGSProcedureTreeSimultaneousExecState_ChildInfo_ArrayQuickSortFunctor {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_BGSProcedureTreeSimultaneousExecState(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_BGSProcedureTreeSimultaneousExecState(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_BGSProcedureTreeSimultaneousExecState(SortedArray* arArray, const ArrayEntry& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_BGSProcedureTreeSimultaneousExecState(arArray, arValue);
    if (index != -1)
        BSTArray_Insert_BGSProcedureTreeSimultaneousExecState(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BGSProcedureTreeSimultaneousExecState_ChildInfo_ArrayQuickSortFunctor

// @f4 0x140708a50  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_BGSProcedureTreeSimultaneousExecState {
class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned iIndex;
        IProcedureTreeExecState* pExecState;
        bool operator>(const ChildInfo& other) const { return iIndex > other.iIndex; }
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert_BGSProcedureTreeSimultaneousExecState(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140708a50
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert_BGSProcedureTreeSimultaneousExecState(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>&, const BGSProcedureTreeSimultaneousExecState::ChildInfo&);
}   // namespace ns_SortedInsert_BGSProcedureTreeSimultaneousExecState

// @f4 0x140708af0
namespace ns_BGSTypedItem_ctor {
struct ProcedureDispatch;

extern const ProcedureDispatch BGSProcedureTreeConditionalItem_vftable;
extern const ProcedureDispatch BGSTypedItem_vftable;

TESCondition* TESCondition_ctor(TESCondition* conditions);

struct TypedProcedureItem {
    const ProcedureDispatch* dispatch;
    TESCondition conditions;

    TypedProcedureItem* BGSTypedItem_ctor();
};

TypedProcedureItem* TypedProcedureItem::BGSTypedItem_ctor()
{
    dispatch = &BGSProcedureTreeConditionalItem_vftable;
    TESCondition_ctor(&conditions);
    dispatch = &BGSTypedItem_vftable;
    return this;
}
}   // namespace ns_BGSTypedItem_ctor

// @f4 0x140708b50
namespace ns_BGSTypedItem_dtor {
// Object with the vtable pointer at 0 and a stored member at 0x8.
struct ImplObject {
    void* vtable;
    char storage_0008;
};

extern char BGSProcedureTreeConditionalItem_vftable;
extern char IProcedureTreeItem_vftable;
void TESCondition_dtor(void* storage);

// Destroys the stored member, then leaves the object with the base vtable.
void BGSTypedItem_dtor(ImplObject* object) {
    object->vtable = &BGSProcedureTreeConditionalItem_vftable;
    TESCondition_dtor(&object->storage_0008);
    object->vtable = &IProcedureTreeItem_vftable;
}
}   // namespace ns_BGSTypedItem_dtor

// @f4 0x140708c50
extern const void* const BGSProcedureTreeConditionalItem_vftable[];
void TESCondition_dtor(void* subobject);
extern const void* const IProcedureTreeItem_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSTypedItemOfBGSProcedureTreeProcedure; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSTypedItemOfBGSProcedureTreeProcedure(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSProcedureTreeConditionalItem_vftable;
    TESCondition_dtor(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = IProcedureTreeItem_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140708cc0
namespace ns_BGSProcedureTreeProcedure_scalar_deleting_dtor {
struct BGSProcedureTreeProcedure;
struct IProcedure;

struct BGSProcedureTreeProcedure
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    IProcedure* pProcedure; // +0x10
};

struct IProcedure
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeItem_vftable[];
extern unsigned char BGSProcedureTreeConditionalItem_vftable[];
extern unsigned char BGSProcedureTreeProcedure_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTreeProcedure_scalar_deleting_dtor(BGSProcedureTreeProcedure* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureTreeProcedure_vftable;
    if (apArg1->pProcedure != 0)
    {
        apArg1->pProcedure->vf0(1);
    }
    apArg1->m0 = BGSProcedureTreeConditionalItem_vftable;
    TESCondition_dtor(&apArg1->m8);
    apArg1->m0 = IProcedureTreeItem_vftable;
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
}   // namespace ns_BGSProcedureTreeProcedure_scalar_deleting_dtor

// @f4 0x140708d50  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_Add_BGSProcedureTree(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x140708db0  shared/ai/BGSProcedureTree.h:117


bool BGSProcedureTreeProcedure::CanHaveFlagOverrides() const
{
    return true;
}


// @f4 0x140708dc0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureTreeSimultaneousExecState {
struct Entry
{
    uint32_t first;
    uint8_t unknown004[4];
    uint64_t second;
};

struct Container
{
    Entry* entries;
};

void BSTArray_ConstructDefaultItems_BGSProcedureTreeSimultaneousExecState(Container* container, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &container->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != nullptr)
        {
            entry->first = 0;
            entry->second = 0;
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSProcedureTreeSimultaneousExecState

// @f4 0x140708df0  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedureTreeItem_32_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IProcedureTreeItem();
FactoryCreator* BSTFactoryManager_GetFactory_IProcedureTreeItem(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IProcedureTreeItem(BSTSingletonImplicit_QInstance_IProcedureTreeItem(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedureTreeItem_32_Create

// @f4 0x140708e40  bscore/BSTScatterTable.h:301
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureTree_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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

// @f4 0x140708ea0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IProcedureTreeItem {
// A node of the bucket chains: a 64-bit key, a 64-bit value, and the next node.
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

// The table the lookup runs on.  The fields are the ones the listing reaches.
struct HashTable
{
    uint8_t unk00[4];
    uint32_t count;      // +0x04
    uint8_t unk08[8];
    HashNode* end;       // +0x10
    uint8_t unk18[0x300];
    HashNode* data;      // +0x318
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_IProcedureTreeItem(HashTable* table, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashNode* found = 0;
    HashNode* data = table->data;
    if (data)
    {
        size_t mask = table->count - 1;
        HashNode* entry = &data[hash & mask];
        if (entry && entry->next)
        {
            uint64_t want = *aKey;
            do
            {
                if (entry->key == want)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IProcedureTreeItem

// @f4 0x140708f40  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IProcedureTreeItem {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x300];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IProcedureTreeItem

// @f4 0x140708ff0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_BGSProcedureTreeSimultaneousExecState {
// BSTArray_Insert_BGSProcedureTreeSimultaneousExecState: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ChildInfo {
    void* first;
    void* pExecState;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_BGSProcedureTreeSimultaneousExecState(ElementArray* array, uint32_t aiIndex, const ChildInfo& aValue)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, capacity, aiIndex, sizeof(ChildInfo));
    if (inserted) {
        ChildInfo* slot = static_cast<ChildInfo*>(array->allocator.data) + aiIndex;
        if (slot)
            *slot = aValue;
    }
    return inserted;
}
}   // namespace ns_BSTArray_Insert_BGSProcedureTreeSimultaneousExecState

// @f4 0x140709070  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSProcedureTreeSimultaneousExecState {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BGSProcedureTreeSimultaneousExecState(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BGSProcedureTreeSimultaneousExecState(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSProcedureTreeSimultaneousExecState

// @f4 0x1407090b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSProcedureTreeSimultaneousExecState {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BGSProcedureTreeSimultaneousExecState::ChildInfo) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSProcedureTreeSimultaneousExecState

// @f4 0x140709190  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureTreeProcedure {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

class BGSProcedureTreeProcedure;
class BGSProcedureTreeConditionalItem;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureTreeProcedure

// @f4 0x1407091a0  shared/ai/BGSProcessContext.h:267
namespace ns_BGSProcessContext_QVisitor {
struct BGSProcessParams
{
    uint8_t unk00[0x20];
    void* value; // 0x20
};

struct BGSProcessContext
{
    void* BGSProcessContext_QVisitor() const;

    BGSProcessParams* rParams; // 0x00
};

// Returns the inner object's value.
void* BGSProcessContext::BGSProcessContext_QVisitor() const
{
    return rParams->value;
}
}   // namespace ns_BGSProcessContext_QVisitor

// @f4 0x1407091b0  shared/ai/BGSProcessContext.h:182
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BGSProcessParams_QVisitor(UnkObject* self) {
    return self->unk20;
}

// @f4 0x1407091c0  bscore/BSTArray.inl:1040
void BSTArray_Remove_BGSProcedureTreeSimultaneousExecState(void* storage, uint32_t first, uint32_t count)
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
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x140709220  bscore/BSTArray.inl:451
namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_IProcedureTreeItem_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1407092a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSProcedureTreeSimultaneousExecState {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// A 16-byte element that starts out empty.
struct Item {
    Item() : kind(0), value(0) {}

    uint32_t kind;
    void* value;
};

// An array of the elements, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTArray_SetSize_BGSProcedureTreeSimultaneousExecState(uint32_t newSize);

    Item* items() { return static_cast<Item*>(data); }

    // Gives up all elements; the storage is kept.
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    // Grows the storage to hold at least count elements.
    bool Grow(uint32_t count)
    {
        if (capacity == 0) {
            return BSTArrayHeapAllocator_Allocate(this, count, sizeof(Item));
        }
        return BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(Item));
    }

    // Builds count empty elements starting at an index.
    void Construct(uint32_t index, uint32_t count)
    {
        Item* item = &items()[index];
        for (uint32_t i = 0; i < count; ++i) {
            new (item) Item;
            ++item;
        }
    }
};

// Sets the number of elements, growing the storage when needed and building the new elements empty.  Returns false
// when the storage could not grow.
bool ItemArray::BSTArray_SetSize_BGSProcedureTreeSimultaneousExecState(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        Clear();
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        result = Grow(aiNewSize);
        if (result) {
            Construct(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        Construct(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BGSProcedureTreeSimultaneousExecState

// @f4 0x142a60420  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTree {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTree();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTree() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTree);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTree

// @f4 0x142a60450  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureTree()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a60460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree

// @f4 0x142a60470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree

// @f4 0x142a60480  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree

// @f4 0x142a60490  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree

// @f4 0x142a604a0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree

// @f4 0x142a604c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree

// @f4 0x142a604e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree

// @f4 0x142a60500  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2

// @f4 0x142a60520  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree

// @f4 0x142a60540  shared/ai/BGSTypedItem.h:57
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_2();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_2()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_2);
}

// @f4 0x142a60560  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree

// @f4 0x142a60580  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree

// @f4 0x142a605a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree

// @f4 0x142a605c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2 {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2

// @f4 0x142a605e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree

// @f4 0x142a60600  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureTree {
extern float DEG_1_BGSProcedureTree;
extern float DEG_15_BGSProcedureTree;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedureTree()
{
    DEG_15_BGSProcedureTree = DEG_1_BGSProcedureTree * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedureTree

// @f4 0x142a60620  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureTree {
extern float DEG_TO_RAD_BGSProcedureTree;
extern float DEG_1_BGSProcedureTree;

void init_DEG_1_BGSProcedureTree()
{
    DEG_1_BGSProcedureTree = DEG_TO_RAD_BGSProcedureTree;
}
}   // namespace ns_init_DEG_1_BGSProcedureTree

// @f4 0x142a60640  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureTree[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureTree()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureTree, 0);
}

// @f4 0x142a60650  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureTree {
extern float fHk2BSScaleSC_BGSProcedureTree;
extern float fBS2HkScaleSC_BGSProcedureTree;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedureTree()
{
    fBS2HkScaleSC_BGSProcedureTree = 1.0f / fHk2BSScaleSC_BGSProcedureTree;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureTree

// @f4 0x142a60670  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureTree {
extern float DEG_15_BGSProcedureTree;
extern float fMaxAngleToConsiderForwardC_BGSProcedureTree;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureTree()
{
    fMaxAngleToConsiderForwardC_BGSProcedureTree = DEG_15_BGSProcedureTree;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureTree

// @f4 0x142a60690  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTree {
extern float DEG_15_BGSProcedureTree;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTree;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTree()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTree = DEG_15_BGSProcedureTree;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureTree

// @f4 0x142a606b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureTree {
extern float DEG_1_BGSProcedureTree;
extern float fSmallAngleS_BGSProcedureTree;

void init_Movement_Constants_fSmallAngleS_BGSProcedureTree()
{
    fSmallAngleS_BGSProcedureTree = DEG_1_BGSProcedureTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureTree

// @f4 0x142a606d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureTree {
extern float DEG_1_BGSProcedureTree;
extern float fSmallAngleSpeedS_BGSProcedureTree;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureTree()
{
    fSmallAngleSpeedS_BGSProcedureTree = DEG_1_BGSProcedureTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureTree

// @f4 0x142a606f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureTree {
extern float fBS2HkScaleSC_BGSProcedureTree;
extern float vBS2HkScaleSC_BGSProcedureTree;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureTree;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureTree;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedureTree()
{
    vBS2HkScaleSC_BGSProcedureTree = fBS2HkScaleSC_BGSProcedureTree;
    vBS2HkScaleSC_m128_f32_1_BGSProcedureTree = fBS2HkScaleSC_BGSProcedureTree;
    vBS2HkScaleSC_m128_f32_2_BGSProcedureTree = fBS2HkScaleSC_BGSProcedureTree;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureTree

// @f4 0x142a60720  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureTree {
extern float fHk2BSScaleSC_BGSProcedureTree;
extern float vHk2BSScaleSC_BGSProcedureTree;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureTree;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureTree;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedureTree()
{
    vHk2BSScaleSC_BGSProcedureTree = fHk2BSScaleSC_BGSProcedureTree;
    vHk2BSScaleSC_m128_f32_1_BGSProcedureTree = fHk2BSScaleSC_BGSProcedureTree;
    vHk2BSScaleSC_m128_f32_2_BGSProcedureTree = fHk2BSScaleSC_BGSProcedureTree;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureTree

// @f4 0x142bbbd90
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureTree()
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

// @f4 0x142bbbdf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureTree

// @f4 0x142bbbe00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureTree

// @f4 0x142bbbe10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureTree

// @f4 0x142bbbe20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureTree

// @f4 0x142bbbe30
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureTree

// @f4 0x142bbbe40
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureTree

// @f4 0x142bbbe50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureTree

// @f4 0x142bbbe60
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_2

// @f4 0x142bbbe70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureTree

// @f4 0x142bbbe80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_2

// @f4 0x142bbbe90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureTree

// @f4 0x142bbbea0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureTree

// @f4 0x142bbbeb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureTree

// @f4 0x142bbbec0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_2

// @f4 0x142bbbed0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureTree
