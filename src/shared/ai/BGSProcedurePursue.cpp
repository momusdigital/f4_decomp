// Functions of shared/ai/BGSProcedurePursue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "shared/BGSProcedureParamInfo.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/BSTDerivedCreator.h"
#include "BSFixedString.h"
#include "enums/BSContainer.h"

// @f4 0x1406f2120  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedurePursue_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406f2140  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedurePursue_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedurePursue_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406f2180  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedurePursue_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406f2190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePursue_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePursue_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePursue_lambda_3917b636_operator_call

// @f4 0x1406f21e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_4b841932_operator_call {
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
bool BGSProcedurePursue_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedurePursue_lambda_4b841932_operator_call

// @f4 0x1406f2230  shared/ai/BGSProcedurePursue.cpp:66
namespace ns_BGSProcedurePursue_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedurePursue@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedurePursue {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 4 for this class.
uint32_t BGSProcedurePursue::GetNumParamsExpected()
{
    return 4;
}
}   // namespace ns_BGSProcedurePursue_GetNumParamsExpected

// @f4 0x1406f2240  shared/ai/BGSProcedurePursue.cpp:85
namespace ns_BGSProcedurePursue_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class IProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureFollowExecState;

struct BGSProcedurePursue { void* pad[7]; IProcedureTreeExecState* BGSProcedurePursue_CreateExecState(); };
IProcedureTreeExecState* BGSProcedurePursue::BGSProcedurePursue_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureFollowExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedurePursue_CreateExecState

// @f4 0x1406f24b0  shared/ai/BGSProcedurePursue.cpp:182
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedurePursue_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}

// @f4 0x1406f25b0  shared/ai/BGSProcedurePursue.cpp:73
namespace ns_BGSProcedurePursue_InitSDM {
class BGSProcedurePursue;

class BSFixedString
{
public:
    const char* data;
};

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
BSFixedString* BSFixedString_operator_assign_2(BSFixedString* string, BSFixedString* source);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

inline uint32_t HashKey(const BSFixedString& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    return hash;
}


struct FactoryEntry
{
    BSFixedString key;
    void* factory;
    FactoryEntry* next;
};

template<class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        uint32_t allocatorFlags;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t freeHint;
        FactoryEntry* chainEnd;
        FactoryEntry localEntries[Buckets];
        FactoryEntry* entries;

        bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(FactoryEntry* table, uint32_t hash, const Key& key, void* const& factory,
                           bool& inserted);
        void BSTScatterTableBase_Rehash_IProcedure();

        __forceinline void Insert(const Key& key, void* const& factory)
        {
            const uint32_t hash = HashKey(key);
            bool inserted;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(entries, hash, key, factory, inserted))
                BSTScatterTableBase_Rehash_IProcedure();
        }
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

    void* vtable;
    FactoryMap factories;
};

template<class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    __forceinline AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        typename Manager::FactoryMap* map = &Manager::BSTSingletonImplicit_QInstance_IProcedure()->factories;
        map->Insert(key, factory);
    }
};

template<class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    __forceinline AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, Manager>(key)
    {
    }
};

typedef AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256> >
    PursueCreator;

extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
extern PursueCreator autoRegBGSProcedurePursue;
extern uint32_t S14_BGSProcedurePursue;

void atexit_BGSProcedurePursue_InitSDM_autoRegBGSProcedurePursue();
int atexit_atonexit(void (*function)());

void BGSProcedurePursue_InitSDM()
{
    {
        BSFixedString name;
        BSFixedString_operator_assign_2(&BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes, BSFixedString_ctor_char(&name, "Pursue"));
        BSFixedString_dtor(&name);
    }
    if (!(S14_BGSProcedurePursue & 1))
    {
        S14_BGSProcedurePursue |= 1;
        autoRegBGSProcedurePursue.AutoRegisterCreator::AutoRegisterCreator(BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes);
        atexit_atonexit(atexit_BGSProcedurePursue_InitSDM_autoRegBGSProcedurePursue);
    }
}
}   // namespace ns_BGSProcedurePursue_InitSDM

// @f4 0x1406f26f0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedurePursue_lambda_c30c72ca_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedurePursue_lambda_c30c72ca_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_c30c72ca_operator_call

// @f4 0x1406f2720  game/ai/AIProcess.h:1395
namespace ns_BGSProcedurePursue_lambda_3299a10c_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedurePursue_lambda_3299a10c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_3299a10c_operator_call

// @f4 0x1406f2740  shared/ai/BGSProcedurePursue.cpp:234
namespace ns_UnitTestBGSProcedurePursue {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedurePursue

// @f4 0x1406f2800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePursue_lambda_60bb6460_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePursue_lambda_60bb6460_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePursue_lambda_60bb6460_operator_call

// @f4 0x1406f2880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePursue_lambda_38e8263d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePursue_lambda_38e8263d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePursue_lambda_38e8263d_operator_call

// @f4 0x1406f2930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_36e75037_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedurePursue_lambda_36e75037_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePursue_lambda_36e75037_operator_call

// @f4 0x1406f2950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_36e75037_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedurePursue_lambda_36e75037_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePursue_lambda_36e75037_helper_func_cdecl

// @f4 0x1406f29a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_a94a8536_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedurePursue_lambda_a94a8536_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedurePursue_lambda_a94a8536_operator_call

// @f4 0x1406f29f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_a94a8536_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePursue_lambda_a94a8536_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedurePursue_lambda_a94a8536_helper_func_cdecl

// @f4 0x1406f2a70  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePursue_lambda_ed03cadd_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedurePursue_lambda_ed03cadd_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_ed03cadd_operator_call

// @f4 0x1406f2ab0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedurePursue_lambda_6da1504d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedurePursue_lambda_6da1504d_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_6da1504d_operator_call

// @f4 0x1406f2af0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePursue_lambda_d7893c45_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedurePursue_lambda_d7893c45_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_d7893c45_operator_call

// @f4 0x1406f2b20  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedurePursue {
class BGSProcedurePursue;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedurePursue, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedurePursue, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedurePursue

// @f4 0x1406f2b70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedurePursue {
class BSFixedString;

extern const void* AutoRegisterFactory_vftable_BGSProcedurePursue[];

// IBSTCreator<IProcedure>: the creator interface the factory manager stores.
struct ProcedureCreator
{
    const void* const* vtable;
};

struct CreatorMap
{
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const BSFixedString& name, ProcedureCreator* const& creator);
};

struct CreateFactoryManager
{
    uint64_t unk00;
    CreatorMap creators;
};

CreateFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePursue, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// src: RTTI (vtable ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@VBGSProcedurePursue@@VIProcedure@@@@...)
struct PursueAutoRegisterFactory : ProcedureCreator
{
    PursueAutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedurePursue(const BSFixedString& name);
};

// Constructor: sets the vtable and registers this creator with the factory manager under its name.
PursueAutoRegisterFactory* PursueAutoRegisterFactory::AutoRegisterFactory_ctor_BGSProcedurePursue(const BSFixedString& aIdentifier)
{
    vtable = AutoRegisterFactory_vftable_BGSProcedurePursue;
    ProcedureCreator* creator = this;
    BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(aIdentifier, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedurePursue

// @f4 0x1406f2bc0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePursueParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_ctor

// @f4 0x1406f2c20
namespace ns_BGSProcedurePursue_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePursue)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedurePursue : public BGSProcedureBase
{
public:
    BGSProcedurePursue();
};

BGSProcedurePursue::BGSProcedurePursue()
{
}
}   // namespace ns_BGSProcedurePursue_ctor

// @f4 0x1406f2cc0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePursue {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePursue(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePursue

// @f4 0x1406f2d10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePursue {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePursue(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePursue

// @f4 0x1406f2d60
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedurePursueParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedurePursueParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedurePursueParamTypes

// @f4 0x1406f2dc0

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedurePursue, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePursue_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1406f2e10
namespace ns_BGSProcedurePursue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedurePursue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedurePursue_scalar_deleting_dtor

// @f4 0x1406f2f10  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedurePursue_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406f2f30  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedurePursueParamTypes {
extern const BGSProcedureParamInfo kProcedurePursueParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedurePursueParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedurePursueParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedurePursueParamTypes

// @f4 0x1406f2f50  shared/ai/BGSProcedure.h:342
extern const BGSProcedureParamInfo kProcedurePursueParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedurePursueParamTypes(const void*, uint32_t index)
{
    return kProcedurePursueParamTypes_2[index].name;
}

// @f4 0x1406f2f70  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedurePursueParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedurePursueParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedurePursueParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406f2f90  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedurePursueParamTypes {
struct IPackageDataTypeCheck {
  virtual void Unknown00();
  virtual void GetTypeName();
};

struct Entry {
  IPackageDataTypeCheck *object;
  uint64_t first;
  uint64_t second;
};

extern Entry kProcedurePursueParamTypes_0_pTypeCheck[];

void BGSProcedureTyped_QExpectedParamTypeName_kProcedurePursueParamTypes(void *, uint32_t iparamIndex) {
  kProcedurePursueParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedurePursueParamTypes

// @f4 0x1406f2fb0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePursueParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_QType

// @f4 0x1406f2fc0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePursueParamTypes_QTypeS

// @f4 0x142a5e460  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue

// @f4 0x142a5e490  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePursue()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5e4a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue

// @f4 0x142a5e4b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue

// @f4 0x142a5e4c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue

// @f4 0x142a5e4d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue

// @f4 0x142a5e4e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue

// @f4 0x142a5e500  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue

// @f4 0x142a5e520  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue

// @f4 0x142a5e540  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue

// @f4 0x142a5e560  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue

// @f4 0x142a5e580  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureFollowExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureFollowExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue

// @f4 0x142a5e5a0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void* string);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue();
int atexit_atonexit(void (*callback)());

// src: REASONED; Initializes the fixed string and registers its release.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue() {
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue);
}

// @f4 0x142a5e5c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142a5e5e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue

// @f4 0x142a5e600  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142a5e620  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue

// @f4 0x142a5e640  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue

// @f4 0x142a5e660  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue

// @f4 0x142a5e680  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142a5e6a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue

// @f4 0x142a5e6c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedurePursue {
extern float DEG_1_BGSProcedurePursue;
extern float real_41700000;
extern float DEG_15_BGSProcedurePursue;

void init_DEG_15_BGSProcedurePursue()
{
	DEG_15_BGSProcedurePursue = real_41700000 * DEG_1_BGSProcedurePursue;
}
}   // namespace ns_init_DEG_15_BGSProcedurePursue

// @f4 0x142a5e6e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedurePursue {
extern float DEG_TO_RAD_BGSProcedurePursue;
extern float DEG_1_BGSProcedurePursue;

void init_DEG_1_BGSProcedurePursue()
{
    DEG_1_BGSProcedurePursue = DEG_TO_RAD_BGSProcedurePursue;
}
}   // namespace ns_init_DEG_1_BGSProcedurePursue

// @f4 0x142a5e700  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedurePursue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePursue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedurePursue, 0);
}

// @f4 0x142a5e710  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePursue {
extern const float real_3f800000;
extern float       fHk2BSScaleSC_BGSProcedurePursue;
extern float       fBS2HkScaleSC_BGSProcedurePursue;

// Static initialiser: a constant divided by a setting's value.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedurePursue()
{
    fBS2HkScaleSC_BGSProcedurePursue = real_3f800000 / fHk2BSScaleSC_BGSProcedurePursue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePursue

// @f4 0x142a5e730  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePursue {
extern float DEG_15_BGSProcedurePursue;
extern float fMaxAngleToConsiderForwardC_BGSProcedurePursue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePursue()
{
    fMaxAngleToConsiderForwardC_BGSProcedurePursue = DEG_15_BGSProcedurePursue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePursue

// @f4 0x142a5e750  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue {
extern float DEG_15_BGSProcedurePursue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue = DEG_15_BGSProcedurePursue;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue

// @f4 0x142a5e770  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePursue {
extern float DEG_1_BGSProcedurePursue;
extern float fSmallAngleS_BGSProcedurePursue;

void init_Movement_Constants_fSmallAngleS_BGSProcedurePursue()
{
    fSmallAngleS_BGSProcedurePursue = DEG_1_BGSProcedurePursue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePursue

// @f4 0x142a5e790  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSProcedurePursue;
extern float fSmallAngleSpeedS_BGSProcedurePursue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePursue()
{
    fSmallAngleSpeedS_BGSProcedurePursue = DEG_1_BGSProcedurePursue;
}

// @f4 0x142a5e7b0  shared/ai/BGSProcedurePursue.cpp:57
namespace ns_init_kProcedurePursueParamTypes {
extern void* kProcedurePursueParamTypes_0_pTypeCheck;
extern void* kProcedurePursueParamTypes_1_pTypeCheck;
extern void* kProcedurePursueParamTypes_2_pTypeCheck;
extern void* kProcedurePursueParamTypes_3_pTypeCheck;
extern void* pTypeCheckTarget;
extern void* pTypeCheckLocation;
extern void* pTypeCheckBool;

void* init_kProcedurePursueParamTypes()
{
    kProcedurePursueParamTypes_0_pTypeCheck = pTypeCheckTarget;
    kProcedurePursueParamTypes_1_pTypeCheck = pTypeCheckLocation;
    kProcedurePursueParamTypes_2_pTypeCheck = pTypeCheckLocation;
    kProcedurePursueParamTypes_3_pTypeCheck = pTypeCheckBool;
    return pTypeCheckBool;
}
}   // namespace ns_init_kProcedurePursueParamTypes

// @f4 0x142a5e7f0  shared/ai/BGSProcedurePursue.cpp:53
namespace ns_init_pTypeCheckBool {
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* pTypeCheckBool;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

void* init_pTypeCheckBool()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    pTypeCheckBool = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_pTypeCheckBool

// @f4 0x142a5e840  shared/ai/BGSProcedurePursue.cpp:52
namespace ns_init_pTypeCheckLocation {
extern int BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataRef[];
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
extern void* pTypeCheckLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef();

void* init_pTypeCheckLocation()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataRef = BGSPackageDataTypeCheck_vftable_BGSPackageDataRef;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef);
    }
    pTypeCheckLocation = &BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
}
}   // namespace ns_init_pTypeCheckLocation

// @f4 0x142a5e890  shared/ai/BGSProcedurePursue.cpp:51
namespace ns_init_pTypeCheckTarget {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* pTypeCheckTarget;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void* init_pTypeCheckTarget()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    pTypeCheckTarget = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    return &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_pTypeCheckTarget

// @f4 0x142a5e8e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePursue {
extern float fBS2HkScaleSC_BGSProcedurePursue;
extern float vBS2HkScaleSC_BGSProcedurePursue;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedurePursue;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedurePursue;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedurePursue()
{
	vBS2HkScaleSC_BGSProcedurePursue = fBS2HkScaleSC_BGSProcedurePursue;
	vBS2HkScaleSC_m128_f32_1_BGSProcedurePursue = fBS2HkScaleSC_BGSProcedurePursue;
	vBS2HkScaleSC_m128_f32_2_BGSProcedurePursue = fBS2HkScaleSC_BGSProcedurePursue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePursue

// @f4 0x142a5e910  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePursue {
extern float fHk2BSScaleSC_BGSProcedurePursue;
extern float vHk2BSScaleSC_BGSProcedurePursue;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedurePursue;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedurePursue;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedurePursue()
{
	vHk2BSScaleSC_BGSProcedurePursue = fHk2BSScaleSC_BGSProcedurePursue;
	vHk2BSScaleSC_m128_f32_1_BGSProcedurePursue = fHk2BSScaleSC_BGSProcedurePursue;
	vHk2BSScaleSC_m128_f32_2_BGSProcedurePursue = fHk2BSScaleSC_BGSProcedurePursue;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePursue

// @f4 0x142bbb3a0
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

// @f4 0x142bbb400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue

// @f4 0x142bbb410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue

// @f4 0x142bbb420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue

// @f4 0x142bbb430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue

// @f4 0x142bbb440
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePursue

// @f4 0x142bbb450
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSProcedurePursue

// @f4 0x142bbb460
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSProcedurePursue

// @f4 0x142bbb470
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSProcedurePursue

// @f4 0x142bbb480
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }

// @f4 0x142bbb490
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFollowExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue

// @f4 0x142bbb4a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue

// @f4 0x142bbb4b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142bbb4c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue

// @f4 0x142bbb4d0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142bbb4e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue

// @f4 0x142bbb4f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue

// @f4 0x142bbb500
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue

// @f4 0x142bbb510
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142bbb520
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue

// @f4 0x142bbb530
namespace ns_atexit_BGSProcedurePursue_InitSDM_autoRegBGSProcedurePursue {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedurePursue;

void atexit_BGSProcedurePursue_InitSDM_autoRegBGSProcedurePursue()
{
    autoRegBGSProcedurePursue = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedurePursue_InitSDM_autoRegBGSProcedurePursue
