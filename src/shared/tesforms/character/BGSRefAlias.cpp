// Functions of shared/tesforms/character/BGSRefAlias in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BucketNode.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/MapEntry.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/KeyObject.h"
#include "shared/ScatterTableEntry.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "shared/TESCondition.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/ScatterEntry.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSMessage.h"
#include "types/TESFaction.h"
#include "types/QueuedPromoteQuestTask.h"
#include "enums/BSContainer.h"

// @f4 0x140579de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRefAlias_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_3917b636_operator_call

// @f4 0x140579e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_4b841932_operator_call {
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

bool BGSRefAlias_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_4b841932_operator_call

// @f4 0x140579e80  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSRefAlias_lambda_3606ad33_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140579eb0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSRefAlias_lambda_3606ad33_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140579ee0  shared/tesforms/character/BGSRefAlias.cpp:93
namespace ns_BGSRefAlias_ctor {
class BSFixedString {
public:
    BSFixedString(const char* string);

    const char* data;
};

class BGSBaseAlias {
public:
    __forceinline BGSBaseAlias() : name(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    struct Data {
        __forceinline Data() : owner(0), aliasID(0xffffffff), flags(0), fillType(0) {}

        void* owner;
        uint32_t aliasID;
        uint32_t flags;
        uint16_t fillType;
    } data;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    __forceinline BGSRefAlias() {}
    virtual ~BGSRefAlias();

    BGSRefAlias* BGSRefAlias_ctor();

    struct Data {
        __forceinline Data() : unk00(0), unk08(0), unk10(0) {}

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    } refData;
    struct Tail {
        __forceinline Tail() : value(0) {}

        uint64_t value;
    } tail;
};

// Constructs the reference alias in place.
BGSRefAlias* BGSRefAlias::BGSRefAlias_ctor() {
    this->BGSRefAlias::BGSRefAlias();
    return this;
}
}   // namespace ns_BGSRefAlias_ctor

// @f4 0x140579f40  shared/tesforms/character/BGSRefAlias.cpp:121
namespace ns_BGSRefAlias_ctor_TESQuest_uint {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class TESQuest;

// What every quest alias has.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID) : name(0), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : name(name), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// A pointer that starts empty.  src: reasoned
template <class T>
struct EmptyPointer {
    EmptyPointer() : object(0) {}

    T* object;
};

// A quest alias that holds a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRefAlias : public BGSBaseAlias {
public:
    BGSRefAlias(TESQuest* quest, uint32_t aliasID);

    ~BGSRefAlias();
    EmptyPointer<void> fillData0;
    EmptyPointer<void> fillData1;
    EmptyPointer<void> fillData2;
    EmptyPointer<void> conditions;
};

// src: modding community (Buffout 4 PDB)
BGSRefAlias::BGSRefAlias(TESQuest* apQuest, uint32_t aiID) : BGSBaseAlias(apQuest, aiID)
{
}
}   // namespace ns_BGSRefAlias_ctor_TESQuest_uint

// @f4 0x140579fb0  shared/tesforms/character/BGSRefAlias.cpp:149
namespace ns_BGSRefAlias_ctor_BSFixedString {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class TESQuest;

// What every quest alias has.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID) : name(0), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : name(name), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// A pointer that starts empty.  src: reasoned
template <class T>
struct EmptyPointer {
    EmptyPointer() : object(0) {}

    T* object;
};

// A quest alias that holds a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRefAlias : public BGSBaseAlias {
public:
    BGSRefAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name);

    ~BGSRefAlias();
    EmptyPointer<void> fillData0;
    EmptyPointer<void> fillData1;
    EmptyPointer<void> fillData2;
    EmptyPointer<void> conditions;
};

// src: modding community (Buffout 4 PDB)
BGSRefAlias::BGSRefAlias(TESQuest* apQuest, uint32_t aiID, BSFixedString& aName) : BGSBaseAlias(apQuest, aiID, aName)
{
}
}   // namespace ns_BGSRefAlias_ctor_BSFixedString

// @f4 0x14057aaf0  shared/tesforms/character/BGSRefAlias.cpp:232
namespace ns_BGSRefAlias_KillSDM {

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
    uint64_t m_arrayPart;
};

struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* manager, int* state);
void MemoryManager_Deallocate(LocalMemoryManager* manager, void* memory, bool aligned);  // src: symbol map (MemoryManager::Deallocate)

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_SpellItem(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_TESPackage(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSMessage(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSVoiceType(void* key, void* value);
void BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray(HashTable* table, void* unused, bool freeEntries);

extern HashTable BGSBaseAlias_AllForceIntoMap_at_8;
extern HashTable BGSBaseAlias_AllLinkedExternalMap_at_8;
extern HashTable BGSRefAlias_AllContainersMap_at_8;
extern HashTable BGSRefAlias_AllSpellArraysMap_at_8;
extern HashTable BGSRefAlias_AllFactionArraysMap_at_8;
extern HashTable BGSRefAlias_AllPackageArraysMap_at_8;
extern HashTable BGSRefAlias_AllKeywordDataMap_at_8;
extern HashTable BGSRefAlias_AllDisplayNamesMap_at_8;
extern HashTable BGSRefAlias_AllOverridePacksMap_at_8;
extern HashTable BGSRefAlias_AllLinkedAliasAMap_at_8;
extern HashTable AllDeathItemMap_at_8;
extern HashTable AllForcedVoiceMap_at_8;

template <void (*DestroyEntry)(void*, void*)>
__forceinline void Clear(HashTable* table)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                DestroyEntry(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        table->capacity = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->unk0c = table->capacity;
}

// Empties every lookup table of the set and frees their entry arrays.
void BGSRefAlias_KillSDM()
{
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer>(&BGSRefAlias_AllContainersMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_SpellItem>(&BGSRefAlias_AllSpellArraysMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction>(&BGSRefAlias_AllFactionArraysMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_TESPackage>(&BGSRefAlias_AllPackageArraysMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm>(&BGSRefAlias_AllKeywordDataMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSMessage>(&BGSRefAlias_AllDisplayNamesMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection>(&BGSRefAlias_AllOverridePacksMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword>(&BGSRefAlias_AllLinkedAliasAMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint>(&BGSBaseAlias_AllForceIntoMap_at_8);
    uint32_t unused;
    BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray(&BGSBaseAlias_AllLinkedExternalMap_at_8, &unused, true);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem>(&AllDeathItemMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSVoiceType>(&AllForcedVoiceMap_at_8);
}
}   // namespace ns_BGSRefAlias_KillSDM

// @f4 0x14057b8d0  shared/tesforms/character/BGSRefAlias.cpp:426
namespace ns_BGSRefAlias_GetLinkedRef {
class TESQuest;
class BGSRefAlias;

template <uint32_t IndexBits, uint32_t GenerationBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(uint32_t auiBits) : H(auiBits) {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint32_t uiAliasID;
};

struct LinkedRefArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    int32_t FindKeyword(const BGSKeyword* const& arKeyword) const
    {
        int32_t iResult = -1;
        for (uint32_t i = 0; i < size && iResult == -1; ++i)
        {
            if (arKeyword == static_cast<LinkedRefEntry*>(data)[i].pKeyword)
                iResult = static_cast<int32_t>(i);
        }
        return iResult;
    }
};

struct AliasLinkedRefNode
{
    const BGSRefAlias* pKey;
    LinkedRefArray* pValue;
    AliasLinkedRefNode* pNext;
};

struct AliasLinkedRefMap
{
    uint32_t uiReserved00;
    uint32_t uiReserved04;
    uint32_t uiReserved08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasLinkedRefNode* pTerminator;
    uint64_t uiReserved20;
    AliasLinkedRefNode* pEntries;

    static size_t CalcHash(const BGSRefAlias* const& arKey)
    {
        return static_cast<size_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arKey) >> 3));
    }

    AliasLinkedRefNode* FindEntry(const BGSRefAlias* const& arKey) const
    {
        if (!pEntries)
            return 0;

        AliasLinkedRefNode* pEntry = &pEntries[CalcHash(arKey) & static_cast<size_t>(uiCapacity - 1)];
        AliasLinkedRefNode* pResult = 0;
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->pKey == arKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry != 0 && pEntry != pTerminator);
        }
        return pResult;
    }

    bool GetAt(const BGSRefAlias* const& arKey, LinkedRefArray*& arValue) const
    {
        AliasLinkedRefNode* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arValue = pEntry->pValue;
            return true;
        }
        return false;
    }
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(uint32_t auiAliasID) const;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    const char* pAliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    uint64_t uiFillTypeAndPad;
    uint64_t uiFillData0;
    uint64_t uiFillData1;
    uint64_t uiFillData2;
    TESCondition* pConditions;

    ObjectRefHandle GetLinkedRef(BGSKeyword* apKeyword) const;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern AliasLinkedRefMap BGSRefAlias_AllLinkedAliasAMap;

// src: PC_PDB_2019 0x14057b8d0
ObjectRefHandle BGSRefAlias::GetLinkedRef(BGSKeyword* apKeyword) const
{
    ObjectRefHandle hResult(BSUntypedPointerHandle_21_5_hNull);
    LinkedRefArray* pLinkedRefs = 0;
    if (BGSRefAlias_AllLinkedAliasAMap.GetAt(this, pLinkedRefs) && pLinkedRefs)
    {
        int32_t iFoundIndex = pLinkedRefs->FindKeyword(apKeyword);
        if (iFoundIndex != -1)
        {
            const LinkedRefEntry* pEntries = static_cast<const LinkedRefEntry*>(pLinkedRefs->data);
            TESQuest* pQuest = pOwningQuest;
            hResult = pQuest->GetAliasedRef(pEntries[static_cast<uint32_t>(iFoundIndex)].uiAliasID);
        }
    }
    return hResult;
}
}   // namespace ns_BGSRefAlias_GetLinkedRef

// @f4 0x14057d2f0  shared/tesforms/character/BGSRefAlias.cpp:898
namespace ns_BGSRefAlias_InitItem {
class TESForm;
class TESQuest;
class BGSRefAlias;
struct BoundFormMethods {
    void *baseOperations[0x2e];
    bool (*IsBoundObject)(const TESForm *);
};
class TESFileArray;
class TESForm {
  public:
    enum Type { Enchantment = 0x18, Package = 0x52 };
    virtual ~TESForm();
    const TESFileArray* sourceFiles;
    unsigned flags, formID;
    bool isInitialized() const { return ((flags >> 3) & 1) != 0; }
    unsigned short changeFlags;
    unsigned char formType;
    bool isBoundObject() const {
        return (*reinterpret_cast<BoundFormMethods *const *>(this))->IsBoundObject(this);
    }
};
class TESQuest : public TESForm {};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {
  public:
    char actorData[0x70 - sizeof(TESForm)];
    unsigned actorFlags;
    bool isUnique() const { return ((actorFlags >> 5) & 1) != 0; }
};
class TESPackage : public TESForm {
  public:
    char packageData[0x70 - sizeof(TESForm)];
    TESQuest *ownerQuest;
    unsigned resolvedOwnerID();
};
class SpellItem : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};

struct TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool TESContainer_ContainerCanHoldType(unsigned);
inline unsigned TESPackage::resolvedOwnerID() {
    unsigned ownerID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(ownerQuest));
    TESForm_AddCompileIndex(ownerID, TESForm_GetFile(this, -1));
    return ownerID;
}
extern void TESCondition_InitItem(TESCondition *, TESQuest *);

template <class T> static inline void resolve(T *&value, TESForm *context, unsigned &id) {
    id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(value));
    if (id && context) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(context, -1));
        value = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
    }
}
struct AliasComponent {
    void **vtable;
    void link(TESQuest *quest) {
        typedef void (*Link)(AliasComponent *, TESQuest *);
        reinterpret_cast<Link>(vtable[4])(this, quest);
    }
};
extern void BGSOverridePackCollection_ValidateDataForQuest(AliasComponent *, TESQuest *);
struct KeywordEntry {
    BGSKeyword *keyword;
    void *data;
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &at(unsigned index) const { return static_cast<T *>(data)[index]; }
};
template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
        void assign(BGSRefAlias *source, T data, Entry *link) {
            key = source;
            value = data;
            next = link;
        }
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    unsigned bucketMask() const { return capacity - 1; }
    Entry *bucketFromHash(unsigned hash, unsigned mask) const {
        return entries + (static_cast<size_t>(hash) & mask);
    }
    Entry *bucket(BGSRefAlias *key) const {
        unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        return entries + (static_cast<size_t>(hash) & (capacity - 1));
    }
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        Entry *entry = bucket(key);
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
        do {
            if (entry->key == key) {
                entry->value = value;
                return true;
            }
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern void BSTScatterTableBase_Rehash_BGSMessage(AliasMap<BGSMessage *> *);
extern AliasMap<BGSMessage *> BGSRefAlias_AllDisplayNamesMap_at_8;
extern AliasMap<AliasComponent *> BGSRefAlias_AllKeywordDataMap_at_8, BGSRefAlias_AllContainersMap_at_8, BGSRefAlias_AllOverridePacksMap_at_8;
extern AliasMap<AliasArray<KeywordEntry> *> BGSRefAlias_AllLinkedAliasAMap_at_8;
extern AliasMap<AliasArray<SpellItem *> *> BGSRefAlias_AllSpellArraysMap_at_8;
extern AliasMap<AliasArray<TESFaction *> *> BGSRefAlias_AllFactionArraysMap_at_8;
extern AliasMap<AliasArray<TESPackage *> *> BGSRefAlias_AllPackageArraysMap_at_8;
extern AliasMap<TESLevItem *> AllDeathItemMap_at_8;
extern AliasMap<BGSVoiceType *> AllForcedVoiceMap_at_8;
extern void BGSRefAlias_SetDeathItem(BGSRefAlias *, TESLevItem *);
extern void BGSRefAlias_SetForcedVoiceType(BGSRefAlias *, BGSVoiceType *);

class BGSRefAlias {
  public:
    virtual ~BGSRefAlias();
    virtual bool Load();
    // src: RTTI BGSRefAlias and BGSRefCollectionAlias, public BGSBaseAlias virtual slot 2.
    virtual void InitItem(TESQuest *quest);
    virtual const void *QType() const;
    virtual TESQuest *QExternalQuest() const;
    const char *aliasName;
    TESQuest *owningQuest;
    unsigned aliasID, flags;
    enum FillType { FromAlias = 2, Created = 4, External = 5, UniqueActor = 6 };
    unsigned short fillType;
    struct CreatedData {
        TESBoundObject *object;
        unsigned level;
    };
    union FillData {
        struct {
            uintptr_t alias;
            BGSLocationRefType *type;
        } fromAlias;
        CreatedData created;
        TESNPC *actor;
        TESQuest *quest;
        uintptr_t raw[3];
    } fill;
    TESCondition *conditions;
    CreatedData *created() { return fillType == Created ? &fill.created : 0; }
};
void BGSRefAlias::InitItem(TESQuest *apOwner) {
    if (conditions)
        TESCondition_InitItem(conditions, apOwner);
    unsigned uitempint = 0;
    if (fillType == FromAlias && fill.fromAlias.type)
        resolve(fill.fromAlias.type, apOwner, uitempint);
    if (fillType == Created && fill.created.object)
        resolve(fill.created.object, apOwner, uitempint);
    if (fillType == Created && fill.created.object &&
        (!fill.created.object->isBoundObject() ||
         (fillType == Created ? fill.created.object : 0)->formType == TESForm::Enchantment))
        created()->object = 0;
    if (fillType == Created) {
        CreatedData &creation = *created();
        if (creation.level != ~0u && static_cast<int>(creation.level) < 0 && creation.object &&
            !TESContainer_ContainerCanHoldType(creation.object->formType))
            created()->object = 0;
    }
    if (fillType == UniqueActor && fill.actor)
        resolve(fill.actor, apOwner, uitempint);
    if (fillType == UniqueActor && fill.actor && !fill.actor->isUnique())
        fill.actor = 0;
    if (QExternalQuest()) {
        TESQuest **external = fillType == External ? &fill.quest : 0;
        resolve(*external, apOwner, uitempint);
    }
    BGSMessage *message = BGSRefAlias_AllDisplayNamesMap_at_8.get(this);
    resolve(message, apOwner, uitempint);
    AliasMap<BGSMessage *> &messages = BGSRefAlias_AllDisplayNamesMap_at_8;
    typedef AliasMap<BGSMessage *>::Entry Entry;
    if (message) {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(this) >> 3);

        for (;;) {
            if (messages.entries) {
                const unsigned mask = messages.capacity - 1;
                Entry *entry = messages.bucketFromHash(hash, messages.bucketMask());
                if (!entry->next) {
                    entry->assign(this, message, messages.sentinel);
                    --messages.freeCount;
                    break;
                }
                if (messages.updateExisting(entry, this, message))
                    break;
                Entry *slot = 0;
                if (!messages.freeCount) {
                    goto growMessageMap;
                }
                do {
                    --messages.freeIndex;
                    messages.freeIndex &= mask;
                    if (!messages.entries[messages.freeIndex].next)
                        slot = messages.entries + messages.freeIndex;
                } while (!slot);
                --messages.freeCount;
                Entry *home = messages.bucket(entry->key);
                if (entry == home) {
                    slot->assign(this, message, entry->next);
                    entry->next = slot;
                } else {
                    while (home->next != entry)
                        home = home->next;
                    memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
                    home->next = slot;
                    entry->next = messages.sentinel;
                    entry->key = this;
                    entry->value = message;
                }

                break;
            }
        growMessageMap:
            BSTScatterTableBase_Rehash_BGSMessage(&messages);
        }
    } else if (messages.entries) {

        Entry *entry = messages.bucket(this);
        if (entry->next) {
            Entry *previous = 0;
            do {
                if (entry->key == this) {
                    Entry *next = entry->next;
                    if (next == messages.sentinel) {
                        if (previous)
                            previous->next = messages.sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++messages.freeCount;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != messages.sentinel);
        }
    }
    AliasComponent *first = BGSRefAlias_AllKeywordDataMap_at_8.get(this);
    AliasComponent *second = BGSRefAlias_AllContainersMap_at_8.get(this);
    AliasComponent *third = BGSRefAlias_AllOverridePacksMap_at_8.get(this);
    AliasArray<KeywordEntry> *keywords = BGSRefAlias_AllLinkedAliasAMap_at_8.get(this);
    AliasArray<SpellItem *> *spells = BGSRefAlias_AllSpellArraysMap_at_8.get(this);
    AliasArray<TESFaction *> *factions = BGSRefAlias_AllFactionArraysMap_at_8.get(this);
    AliasArray<TESPackage *> *packages = BGSRefAlias_AllPackageArraysMap_at_8.get(this);
    if (first)
        first->link(apOwner);
    if (second)
        second->link(apOwner);
    if (third) {
        third->link(apOwner);
        BGSOverridePackCollection_ValidateDataForQuest(third, apOwner);
    }
    if (keywords) {
        unsigned count = keywords->size;
        for (unsigned index = 0; index < count; ++index) {
            uitempint = 0;
            KeywordEntry &entry = keywords->at(index);
            uitempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(entry.keyword));
            if (uitempint && apOwner) {
                TESForm_AddCompileIndex(uitempint, TESForm_GetFile(apOwner, -1));
                entry.keyword = dynamic_cast<BGSKeyword *>(TESForm_GetFormByNumericID(uitempint));
                if (!entry.keyword) {
                    if (keywords->size == 1) {
                        if (keywords->data)
                            keywords->size = 0;
                    } else {
                        keywords->MoveItems(keywords->data, index, index + 1, keywords->size - index - 1,
                                            sizeof(KeywordEntry));
                        --keywords->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (spells) {
        unsigned count = spells->size;
        for (unsigned index = 0; index < count; ++index) {
            SpellItem *item = spells->at(index);
            if (item) {
                resolve(item, apOwner, uitempint);
                if (item)
                    spells->at(index) = item;
                else {
                    if (spells->size == 1) {
                        if (spells->data)
                            spells->size = 0;
                    } else {
                        spells->MoveItems(spells->data, index, index + 1, spells->size - index - 1,
                                          sizeof(SpellItem *));
                        --spells->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (factions) {
        unsigned count = factions->size;
        for (unsigned index = 0; index < count; ++index) {
            TESFaction *item = factions->at(index);
            if (item) {
                resolve(item, apOwner, uitempint);
                if (item)
                    factions->at(index) = item;
                else {
                    if (factions->size == 1) {
                        if (factions->data)
                            factions->size = 0;
                    } else {
                        factions->MoveItems(factions->data, index, index + 1, factions->size - index - 1,
                                            sizeof(TESFaction *));
                        --factions->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (packages) {
        unsigned count = packages->size;
        for (unsigned index = 0; index < count; ++index) {
            unsigned itempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(packages->at(index)));
            if (!itempint)
                continue;
            TESForm_AddCompileIndex(itempint, TESForm_GetFile(apOwner, -1));
            TESForm *form = TESForm_GetFormByNumericID(itempint);
            TESPackage *package =
                form && form->formType == TESForm::Package ? static_cast<TESPackage *>(form) : 0;
            bool valid = true;
            if (package && package->ownerQuest && package->ownerQuest != apOwner) {
                if (package->isInitialized())
                    valid = false;
                else if (package->resolvedOwnerID() != apOwner->formID)
                    valid = false;
            }
            valid = package && valid;
            if (valid)
                packages->at(index) = package;
            else {
                if (packages->size == 1) {
                    if (packages->data)
                        packages->size = 0;
                } else {
                    packages->MoveItems(packages->data, index, index + 1, packages->size - index - 1,
                                        sizeof(TESPackage *));
                    --packages->size;
                }
                --index;
                --count;
            }
        }
    }
    TESLevItem *item = AllDeathItemMap_at_8.get(this);
    if (item) {
        resolve(item, apOwner, uitempint);
        BGSRefAlias_SetDeathItem(this, item);
    }
    BGSVoiceType *voice = AllForcedVoiceMap_at_8.get(this);
    if (voice) {
        resolve(voice, apOwner, uitempint);
        BGSRefAlias_SetForcedVoiceType(this, voice);
    }
}
}   // namespace ns_BGSRefAlias_InitItem

// @f4 0x14057e010  shared/tesforms/character/BGSRefAlias.cpp:1192
namespace ns_BGSRefAlias_GetDeathItem {
struct Entry
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry* sentinel;        // 0x10
    uint64_t pad18;
    Entry* entries;         // 0x20
};

extern Table AllDeathItemMap_at_8;

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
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

inline bool Get(Table* table, const uint64_t& key, void*& out)
{
    uint32_t hash = (uint32_t)(key >> 3);
    Entry* found = Find(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

void* BGSRefAlias_GetDeathItem(uint64_t key)
{
    void* value = 0;
    Get(&AllDeathItemMap_at_8, key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_GetDeathItem

// @f4 0x14057e080  shared/tesforms/character/BGSRefAlias.cpp:1209
namespace ns_BGSRefAlias_GetForcedVoiceType {
class BGSRefAlias;
struct PointerMapEntry
{
    const void* key;
    void* value;
    PointerMapEntry* next;
};

struct PointerMap
{
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeOffset;
    uint32_t pad14;
    PointerMapEntry* sentinel;
    void* allocator;
    PointerMapEntry* entries;

    PointerMapEntry* Find(const void* key) const
    {
        PointerMapEntry* result = 0;
        if (entries) {
            PointerMapEntry* e = &entries[static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Get(const void* const& key, void*& out) const
    {
        PointerMapEntry* result = Find(key);
        bool found = result != 0;
        if (found) {
            out = result->value;
        }
        return found;
    }
};

extern PointerMap AllForcedVoiceMap;

// Looks up the value stored for a pointer key in the global map.
void* BGSRefAlias_GetForcedVoiceType(const BGSRefAlias* key)
{
    void* value = 0;
    AllForcedVoiceMap.Get(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_GetForcedVoiceType

// @f4 0x14057e0f0  shared/tesforms/character/BGSRefAlias.cpp:1239
namespace ns_BGSRefAlias_UpdateFromExternalAlias {
// PC_PDB_2019: Shared/TESForms/Character/BGSRefAlias.cpp

class TESQuest;
class BGSRefAlias;
extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR {
public:
    struct RefObject { void** vtable; volatile long refCount; };
    void** vtable;
    char pad08[0x18];
    RefObject ref;
};

template <unsigned int I, unsigned int G> class BSUntypedPointerHandle { public: unsigned int value; };
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefHandle& h, NiPointer<T>& out) throw();
};

class TESQuest {
public:
    char pad00[0xf4];
    unsigned char flags;
    char padf5[0x1db];
    QueuedPromoteQuestTask* refState;
    RefHandle GetAliasedRef(unsigned int id) const throw();
    void ClearRefAlias(BGSRefAlias const* a) throw();
    void ForceRefIntoAlias(unsigned int id, TESObjectREFR* r) throw();
};

class BGSRefAlias {
    char pad08[8];
    TESQuest* pQuest;
    unsigned int aliasID;
    char pad1c[4];
    unsigned short aliasType;
    char pad22[0xe];
    unsigned int externalAliasID;
public:
    virtual void v0() const throw();
    virtual void Load() const throw();
    virtual void InitItem() const throw();
    virtual void QType() const throw();
    virtual TESQuest* GetOwningQuest() const throw();
    virtual void ClearExternalQuest() const throw();
    virtual void UpdateFromExternalAlias() const throw();
};

static __forceinline void releaseRef(TESObjectREFR* p) throw() {
    TESObjectREFR::RefObject* rc = &p->ref;
    long previous = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(TESObjectREFR::RefObject*))rc->vtable[1])(rc);
}

// src: PC_PDB_2019 0x14057e0f0
void BGSRefAlias::UpdateFromExternalAlias() const throw() {
    if (!pQuest || !(pQuest->flags & 1)) return;
    TESQuest* externalQuest = GetOwningQuest();
    if (!externalQuest) return;

    struct KeyBox { unsigned int key; } kb;
    RefHandle hnewref;

    if (externalQuest->flags & 1) {
        hnewref.value = BSUntypedPointerHandle_21_5_hNull;
        kb.key = hnewref.value;
        if (externalQuest->refState == 0) {
            unsigned int id = (aliasType == 5) ? externalAliasID : 0xffffffff;
            hnewref = externalQuest->GetAliasedRef(id);
            kb.key = hnewref.value;
        }
    } else {
        hnewref.value = BSUntypedPointerHandle_21_5_hNull;
        kb.key = hnewref.value;
    }

    RefHandle hcurrref = pQuest->GetAliasedRef(aliasID);
    if (hcurrref.value == kb.key) return;

    NiPointer<TESObjectREFR> spnew;
    TESObjectREFR* pObj;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hnewref, spnew);
    if (spnew.m_pObject) {
        pObj = spnew.m_pObject;
        pQuest->ForceRefIntoAlias(aliasID, pObj);
    } else {
        NiPointer<TESObjectREFR> spcurr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurrref, spcurr);
        pObj = spcurr.m_pObject;
        if (!pObj) return;
        pQuest->ClearRefAlias(this);
    }
    releaseRef(pObj);
}
}   // namespace ns_BGSRefAlias_UpdateFromExternalAlias

// @f4 0x14057e210  shared/tesforms/character/BGSRefAlias.cpp:1227
namespace ns_BGSRefAlias_GetLinkedAlias {
struct Target
{
	void TESQuest_GetAlias_uint(int32_t a_index);
};

class BGSRefAlias
{
public:
	virtual void Unk00();
	virtual void Load();
	virtual void InitItem();
	virtual void QType();
	virtual Target* GetTarget();  // 20

	void BGSRefAlias_GetLinkedAlias();

	uint8_t  unk08[0x18];
	uint16_t eFillType;   // 20
	uint8_t  unk22[0xE];
	int32_t  index;  // 30
};

void BGSRefAlias::BGSRefAlias_GetLinkedAlias()
{
	Target* target = GetTarget();
	if (target) {
		target->TESQuest_GetAlias_uint(eFillType == 5 ? index : -1);
	}
}
}   // namespace ns_BGSRefAlias_GetLinkedAlias

// @f4 0x14057e260  shared/tesforms/character/BGSRefAlias.cpp:1200
namespace ns_BGSRefAlias_SetDeathItem {
struct BGSRefAlias;
struct TESLevItem;
template <class T> struct PointerMap {
  struct Payload {
    BGSRefAlias *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(BGSRefAlias *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(BGSRefAlias *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern PointerMap<TESLevItem *> AllDeathItemMap_at_8;
extern void BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(PointerMap<TESLevItem *> *);

void BGSRefAlias_SetDeathItem(BGSRefAlias *key, TESLevItem *apItem) {
  PointerMap<TESLevItem *> &table = AllDeathItemMap_at_8;
  typedef PointerMap<TESLevItem *>::Entry Entry;
  if (apItem) {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, apItem, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, apItem))
          break;
        Entry *slot = 0;
        if (!table.freeCount) {
          goto growTable;
        }
        do {
          --table.freeIndex;
          table.freeIndex &= mask;
          if (!table.entries[table.freeIndex].next)
            slot = table.entries + table.freeIndex;
        } while (!slot);
        --table.freeCount;
        Entry *home = table.bucket(entry->key);
        if (entry == home) {
          new (slot) Entry(key, apItem, entry->next);
          entry->next = slot;
        } else {
          while (home->next != entry)
            home = home->next;
          memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
          home->next = slot;
          entry->next = table.sentinel;
          entry->key = key;
          entry->value = apItem;
        }

        break;
      }
    growTable:
      BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(&table);
    }
  } else {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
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
}
}   // namespace ns_BGSRefAlias_SetDeathItem

// @f4 0x14057e4a0  shared/tesforms/character/BGSRefAlias.cpp:1217
namespace ns_BGSRefAlias_SetForcedVoiceType {
class BGSRefAlias;
class BGSVoiceType;
template <class T> struct AliasMap {
  struct Payload {
    BGSRefAlias *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(BGSRefAlias *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(BGSRefAlias *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern AliasMap<BGSVoiceType *> AllForcedVoiceMap_at_8;
extern void BSTScatterTableBase_Rehash_BGSVoiceType(AliasMap<BGSVoiceType *> *);

void BGSRefAlias_SetForcedVoiceType(BGSRefAlias *key, BGSVoiceType *apVoice) {
  AliasMap<BGSVoiceType *> &table = AllForcedVoiceMap_at_8;
  typedef AliasMap<BGSVoiceType *>::Entry Entry;
  if (apVoice) {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, apVoice, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, apVoice))
          break;
        Entry *slot = 0;
        if (table.freeCount) {
          do {
            --table.freeIndex;
            table.freeIndex &= mask;
            if (!table.entries[table.freeIndex].next)
              slot = table.entries + table.freeIndex;
          } while (!slot);
          --table.freeCount;
          Entry *home = table.bucket(entry->key);
          if (entry == home) {
            new (slot) Entry(key, apVoice, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = table.sentinel;
            entry->key = key;
            entry->value = apVoice;
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_BGSVoiceType(&table);
    }
  } else {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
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
}
}   // namespace ns_BGSRefAlias_SetForcedVoiceType

// @f4 0x14057e720  game/ai/AIProcess.h:1380
namespace ns_BGSRefAlias_lambda_2d907275_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSRefAlias_lambda_2d907275_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_2d907275_operator_call

// @f4 0x14057e750  game/ai/AIProcess.h:1395
namespace ns_BGSRefAlias_lambda_7d53ac54_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSRefAlias_lambda_7d53ac54_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_7d53ac54_operator_call

// @f4 0x14057e780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_4f7e8fc3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRefAlias_lambda_4f7e8fc3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_4f7e8fc3_operator_call

// @f4 0x14057e800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_8a25ed20_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRefAlias_lambda_8a25ed20_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_8a25ed20_operator_call

// @f4 0x14057e880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_e7a2ef35_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRefAlias_lambda_e7a2ef35_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_e7a2ef35_operator_call

// @f4 0x14057e910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_592563e0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSRefAlias_lambda_592563e0_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_592563e0_operator_call

// @f4 0x14057e930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_592563e0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSRefAlias_lambda_592563e0_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_592563e0_helper_func_cdecl

// @f4 0x14057e980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_40535f32_operator_call {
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

bool BGSRefAlias_lambda_40535f32_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_40535f32_operator_call

// @f4 0x14057e9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_40535f32_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRefAlias_lambda_40535f32_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRefAlias_lambda_40535f32_helper_func_cdecl

// @f4 0x14057ea90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_5b1ac4fd_operator_call {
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

bool BGSRefAlias_lambda_5b1ac4fd_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_5b1ac4fd_operator_call

// @f4 0x14057eae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_5b1ac4fd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRefAlias_lambda_5b1ac4fd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRefAlias_lambda_5b1ac4fd_helper_func_cdecl

// @f4 0x14057eb60  game/ai/AIProcess.h:1441
namespace ns_BGSRefAlias_lambda_dfb4ff7c_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_dfb4ff7c_operator_call

// @f4 0x14057eba0  game/ai/AIProcess.h:1453
namespace ns_BGSRefAlias_lambda_3fece20b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSRefAlias_lambda_3fece20b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_3fece20b_operator_call

// @f4 0x14057ebe0  game/ai/AIProcess.h:1441
namespace ns_BGSRefAlias_lambda_112c6151_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSRefAlias_lambda_112c6151_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_112c6151_operator_call

// @f4 0x14057ec50  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SpellItem {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(Entry* entries, uint32_t hash, const void* const& key);
};

bool LookupTable::BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(Entry* apTable, uint32_t auiHashValue, const void* const& arKey)
{
    bool removed = false;
    if (apTable)
    {
        const size_t bucket = size_t(capacity - 1) & size_t(auiHashValue);
        Entry* entry = apTable + bucket;
        if (entry->next)
        {
            const void* searchKey = arKey;
            Entry* previous = 0;
            do
            {
                if (entry->key == searchKey)
                {
                    Entry* next = entry->next;
                    removed = true;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SpellItem

// @f4 0x14057ed20  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESFaction {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESFaction

// @f4 0x14057edf0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESPackage {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESPackage

// @f4 0x14057eec0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword

// @f4 0x14057ef90  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm

// @f4 0x14057f060  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage

// @f4 0x14057f130  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection

// @f4 0x14057f200  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType {

// Table bookkeeping: capacity is a power of two; the sentinel ends every chain.
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(ScatterEntry* entries, uint32_t hash, const uint64_t& key);
};

// Removes the entry for key from the chain that starts at its hash slot; returns whether one was removed.
bool ScatterTable::BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t& arKey)
{
    bool removed = false;
    if (apTable)
    {
        ScatterEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry->next)
        {
            ScatterEntry* prev = 0;
            do
            {
                if (entry->key == arKey)
                {
                    ScatterEntry* next = entry->next;
                    removed = true;
                    if (next == sentinel)
                    {
                        if (prev)
                            prev->next = sentinel;
                        entry->next = 0;
                    }
                    else
                    {
                        // The next entry of the chain moves into this slot and its own slot becomes free.
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++free;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType

// @f4 0x14057f2d0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer

// @f4 0x14057f3a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem {
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    PointerEntry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(PointerEntry* entries, uint32_t hash, const void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(PointerEntry* apTable, uint32_t auiHashValue,
    const void* const& arKey)
{
    bool removed = false;
    if (apTable)
    {
        PointerEntry* entry = &apTable[(capacity - 1) & auiHashValue];
        if (entry->next)
        {
            PointerEntry* previous = 0;
            do
            {
                if (entry->key == arKey)
                {
                    PointerEntry* next = entry->next;
                    removed = true;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(PointerEntry), next, sizeof(PointerEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem

// @f4 0x14057f470  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias {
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

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias

// @f4 0x14057f4e0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2(HashMapCtl* map, BucketNode** table, unsigned int want,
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

// @f4 0x14057f550  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_3 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_3(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_3

// @f4 0x14057f5c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias

// @f4 0x14057f630  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias

// @f4 0x14057f6a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias

// @f4 0x14057f720  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSVoiceType {

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSVoiceType : public TESForm
{
public:
    virtual ~BGSVoiceType();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSVoiceType(BGSVoiceType** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<BGSVoiceType*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSVoiceType

// @f4 0x14057f7a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_uint {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_BGSBaseAlias_uint(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage);
};

// Destroys every used slot with the given routine and empties the table, freeing the slot storage when asked to.
void HeapHashMap::BSTScatterTableBase_KillTable_BGSBaseAlias_uint(void (*aFunctor)(uint64_t* key, uint64_t* value), bool abFreeMemory)
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                aFunctor(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_uint

// @f4 0x14057f860  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
struct HashCleanupSlot
{
    void* key;
    void* value;
    HashCleanupSlot* next;
};
typedef void (*DestroyHashEntry)(HashCleanupSlot*, void**);
// src: reasoned name; destroys occupied hash slots and optionally frees storage.
void ClearHashSlotStorage(void* table, DestroyHashEntry aFunctor, bool abFreeMemory)
{
    char* state = static_cast<char*>(table);
    HashCleanupSlot* slot = *reinterpret_cast<HashCleanupSlot**>(state + 0x20);
    if (slot) {
        unsigned int remaining = *reinterpret_cast<unsigned int*>(state + 4);
        while (remaining) {
            --remaining;
            if (slot->next) {
                aFunctor(slot, &slot->value);
                slot->next = 0;
            }
            ++slot;
        }
        if (abFreeMemory) {
            void* allocation = *reinterpret_cast<void**>(state + 0x20);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
            *reinterpret_cast<unsigned int*>(state + 4) = 0;
            *reinterpret_cast<void**>(state + 0x20) = 0;
        }
    } else {
        *reinterpret_cast<unsigned int*>(state + 4) = 0;
    }
    unsigned int capacity = *reinterpret_cast<unsigned int*>(state + 4);
    *reinterpret_cast<unsigned int*>(state + 8) = capacity;
    *reinterpret_cast<unsigned int*>(state + 0xc) = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray_BSTScatterTableHeapAllocator

// @f4 0x14057f920  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SpellItem {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_SpellItem(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_SpellItem

// @f4 0x14057f9e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_TESFaction {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSRefAlias_TESFaction(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_TESFaction

// @f4 0x14057faa0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESPackage {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESPackage(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESPackage

// @f4 0x14057fb60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_BGSKeyword {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSRefAlias_BGSKeyword(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_BGSKeyword

// @f4 0x14057fc20  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_BGSKeywordForm {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSRefAlias_BGSKeywordForm(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_BGSKeywordForm

// @f4 0x14057fce0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSMessage {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSMessage(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSMessage

// @f4 0x14057fda0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSOverridePackCollection {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSOverridePackCollection(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSOverridePackCollection

// @f4 0x14057fe60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSVoiceType {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSVoiceType(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSVoiceType

// @f4 0x14057ff20  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_TESContainer {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSRefAlias_TESContainer(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_TESContainer

// @f4 0x14057ffe0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_TESLevItem {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSRefAlias_TESLevItem(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRefAlias_TESLevItem

// @f4 0x1405800a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray_BSContainer {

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
void BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray(Table* table, int aFunctor, bool abFreeMemory) {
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray_BSContainer

// @f4 0x1405801c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_SpellItem(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SpellItem(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor

// @f4 0x140580340  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor

// @f4 0x1405804c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESPackage(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESPackage(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor

// @f4 0x140580640  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias

// @f4 0x1405807c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor

// @f4 0x140580940  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSMessage(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSMessage(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor

// @f4 0x140580ac0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor

// @f4 0x140580c40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSVoiceType(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSVoiceType(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor

// @f4 0x140580dc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor

// @f4 0x140580f40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor {


extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (apTable) {
        HashEntry* bucket = &apTable[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *aKey) {
                    entry->value = *aValue;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem(table, apTable);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &apTable[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor

// @f4 0x1405810c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableKernel {
struct Entry;

// A hash table keyed by pointers (hashed by address / 8).
struct Table
{
    bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor(Entry* entries, uint32_t hash, void* const* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash_SpellItem();                                                                                // grows the table
    void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableKernel(void* const* key, void* value, void* extra);

    uint8_t          unk00[0x20];
    Entry* entries; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table::BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableKernel(void* const* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(*aKey) >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_SpellItem();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableKernel

// @f4 0x140581160  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableKernel {
extern "C" bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(void* map, void* table, uint32_t hash, void* entry, void* arg5, void* arg6);
extern "C" void BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction(void* map);

// A hash-map key: the stored hash lives in the high bits of its first word.
// src: reasoned name
struct HashKey
{
    uint64_t m_uiHashAndFlags;  // 0x00
};

// The open-addressed table used by the map: the bucket array sits at 0x20.
// src: reasoned name
struct HashTable
{
    uint8_t m_auGap00[0x20];    // 0x00
    void* m_pBuckets;           // 0x20
};

// src: reasoned name — inserts one key, growing the table when it is full.
void Hash_InsertEntry(HashTable* self, HashKey* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = (uint32_t)(aKey->m_uiHashAndFlags >> 3);

    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(self, self->m_pBuckets, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableKernel

// @f4 0x140581200  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableKernel {
struct MappedObject;

struct Entry
{
    KeyObject* key;
    MappedObject* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableKernel(KeyObject* const& key, MappedObject* const& value, bool& inserted);
    bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(Entry* buckets, uint32_t hash, KeyObject* const& key,
                       MappedObject* const& value, bool& inserted);
    void BSTScatterTableBase_Rehash_TESPackage();
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableKernel(KeyObject* const& aKey, MappedObject* const& aValue, bool& arPreviousValue)
{
    const uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(aKey) >> 3);
    bool success = BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue);
    while (!success)
    {
        BSTScatterTableBase_Rehash_TESPackage();
        success = BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue);
    }
    return success;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableKernel

// @f4 0x1405812a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias {
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword(void* table);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias

// @f4 0x140581340  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSKeywordForm_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm(void* table);

void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSKeywordForm_BSTScatterTableKernel(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSKeywordForm_BSTScatterTableKernel

// @f4 0x1405813e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSMessage_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSMessage(void* table);

void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSMessage_BSTScatterTableKernel(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSMessage(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSMessage_BSTScatterTableKernel

// @f4 0x140581480  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSOverridePackCollection(void* table);

void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableKernel(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSOverridePackCollection(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableKernel

// @f4 0x140581520  bscore/BSTScatterTable.h:1058
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSVoiceType(void* table);

void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSVoiceType_BSTScatterTableKernel(void* table, const uint64_t* key, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, key, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSVoiceType(table);
    }
}

// @f4 0x1405815c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESContainer_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer(void* table);

void BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESContainer_BSTScatterTableKernel(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESContainer_BSTScatterTableKernel

// @f4 0x140581660  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESLevItem_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(void* table);

void BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESLevItem_BSTScatterTableKernel(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESLevItem_BSTScatterTableKernel

// @f4 0x140581730  bscore/BSTArray.inl:43
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SpellItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_ctor

// @f4 0x140581750  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESFaction_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_ctor

// @f4 0x140581770  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESPackage_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_ctor

// @f4 0x140582410  bscore/BSTArray.inl:155
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_dtor {
struct SpellItem;  // SpellItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SpellItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SpellItemPtrArray::BSTArray_SpellItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_dtor

// @f4 0x140582450  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_dtor {
struct TESFaction;  // TESFaction
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESFaction_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFactionPtrArray::BSTArray_TESFaction_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_dtor

// @f4 0x140582490  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_dtor {
struct TESPackage;  // TESPackage
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESPackage_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESPackagePtrArray::BSTArray_TESPackage_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_dtor

// @f4 0x1405827d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSBaseAlias_uint {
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

void BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSBaseAlias_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSBaseAlias_uint

// @f4 0x140582890  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray {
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

void BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_BSTArray(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_BSTArray(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray

// @f4 0x140582950  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SpellItem {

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

void BSTScatterTableKernel_NoOpFunctor_SpellItem(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_SpellItem(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_SpellItem(entry, &entry->owner);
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

}   // namespace ns_BSTScatterTableBase_dtor_SpellItem

// @f4 0x140582a10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_TESFaction {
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

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRefAlias_TESFaction(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_TESFaction

// @f4 0x140582ad0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESPackage {
struct ResourceKey;
struct ResourceValue;
struct ResourceEntry
{
    ResourceKey* key;
    ResourceValue* value;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            BSTScatterTableKernel_NoOpFunctor_TESPackage(key, value);
            occupancy = 0;
        }
    }

    static void BSTScatterTableKernel_NoOpFunctor_TESPackage(ResourceKey*& key, ResourceValue*& value);
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;

    void ResetCounters()
    {
        capacity = 0;
        available = 0;
        nextFree = 0;
    }
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableBase_dtor_TESPackage(ResourceTable* table)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        ResourceEntry* storage = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
        table->capacity = 0;
        table->available = 0;
        table->entries = 0;
        table->nextFree = 0;
    }
    else
    {
        table->ResetCounters();
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESPackage

// @f4 0x140582b90  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword {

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

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword(entry, &entry->owner);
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

}   // namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword

// @f4 0x140582c50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm {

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

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm(entry, &entry->owner);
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

}   // namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm

// @f4 0x140582d10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSMessage {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initializationState);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct RegistryEntry
{
    const void* key;
    void* value;
    RegistryEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BGSMessage(const void** key, void** value);

inline void ReleaseEntries(RegistryEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

struct PointerRegistry
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;

    void BSTScatterTableBase_dtor_BGSMessage();
};

void PointerRegistry::BSTScatterTableBase_dtor_BGSMessage()
{
    RegistryEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSMessage(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        ReleaseEntries(entries);
        capacity = freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSMessage

// @f4 0x140582dd0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSOverridePackCollection {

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

void BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSOverridePackCollection(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection(entry, &entry->owner);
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

}   // namespace ns_BSTScatterTableBase_dtor_BGSOverridePackCollection

// @f4 0x140582e90  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSVoiceType {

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

void BSTScatterTableKernel_NoOpFunctor_BGSVoiceType(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSVoiceType(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSVoiceType(entry, &entry->owner);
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

}   // namespace ns_BSTScatterTableBase_dtor_BGSVoiceType

// @f4 0x140582f50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_TESContainer {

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

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRefAlias_TESContainer(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer(entry, &entry->owner);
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

}   // namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_TESContainer

// @f4 0x140583010  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem {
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

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem

// @f4 0x1405833c0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSVoiceType_operator_call {
// src: RTTI
class BGSVoiceType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSVoiceType.
BGSVoiceType* TESForm_DefaultFormIDResolver_BGSVoiceType_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSVoiceType*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSVoiceType_operator_call

// @f4 0x1405833f0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSBaseAlias {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_operator_call_BGSBaseAlias(Alloc* self, void* unused, Alloc* apItem)
{
    if (apItem != nullptr) {
        if (apItem->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(apItem));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apItem) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(apItem) + 0x10);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSBaseAlias

// @f4 0x140583500
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_SpellItem_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140583580
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_TESFaction_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140583600
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor {
class OwnerObject;
struct MemoryManager;
struct InnerRecord
{
    uint32_t value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSTArrayHeapAllocator_Deallocate(OwnerObject* owner);
void BSTArrayBase_dtor(InnerRecord* record);
void BSTArrayHeapAllocator_dtor(OwnerObject* owner);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

class OwnerObject
{
public:
    void* ownedBuffer;
    uint64_t unk08;
    InnerRecord inner;

    // Releases the owned buffer and the inner record, then the object's memory when the delete flag is set. Returns this.
    OwnerObject* BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor(uint32_t deleteFlags);
};

OwnerObject* OwnerObject::BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor(uint32_t deleteFlags)
{
    if (ownedBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(this);
        inner.value = 0;
    }
    BSTArrayBase_dtor(&inner);
    BSTArrayHeapAllocator_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140583680
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SpellItem {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_SpellItem(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SpellItem

// @f4 0x1405836d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESFaction {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESFaction(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESFaction

// @f4 0x140583720
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESPackage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESPackage(OwnedObject* object, uint32_t flags)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESPackage

// @f4 0x140583770
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeyword {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeyword(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeyword

// @f4 0x1405837c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeywordForm {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeywordForm(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeywordForm

// @f4 0x140583810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMessage {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSMessage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMessage

// @f4 0x140583860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection(uint32_t flags)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection

// @f4 0x1405838b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSVoiceType {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSVoiceType(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSVoiceType

// @f4 0x140583900
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESContainer {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESContainer(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESContainer

// @f4 0x140583950
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESLevItem {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESLevItem(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESLevItem

// @f4 0x1405839a0
namespace ns_BGSRefAlias_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSRefAlias_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSRefAlias_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSRefAlias_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSRefAlias_scalar_deleting_dtor

// @f4 0x140583a00  bscore/BSTArray.inl:602
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_SpellItem_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_Add

// @f4 0x140583a60  bscore/BSTArray.inl:602
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESFaction_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_Add

// @f4 0x140583ac0  bscore/BSTArray.inl:602
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_Add_BGSRefAlias {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_TESPackage_BSTArrayHeapAllocator_Add_BGSRefAlias(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_Add_BGSRefAlias

// @f4 0x140583b20  bscore/BSTArray.inl:731
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_AddUninitialized {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SpellItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SpellItem*));
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140583b60  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_AddUninitialized {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFactionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFaction*));
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140583ba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_AddUninitialized {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESPackagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESPackage*));
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140583be0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SpellItem {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SpellItem(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SpellItem

// @f4 0x140583c30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESFaction {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESFaction(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESFaction

// @f4 0x140583c80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESPackage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESPackage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESPackage

// @f4 0x140583cd0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTTuple_BGSKeyword(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140583d20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_BGSKeywordForm {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_BGSKeywordForm(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_BGSKeywordForm

// @f4 0x140583d70  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMessage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSMessage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMessage

// @f4 0x140583dc0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSOverridePackCollection {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSOverridePackCollection(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSOverridePackCollection

// @f4 0x140583e10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSVoiceType {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSVoiceType(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSVoiceType

// @f4 0x140583e60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESContainer {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESContainer(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESContainer

// @f4 0x140583eb0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESLevItem {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESLevItem(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSRefAlias_TESLevItem

// @f4 0x140583f00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_Clear {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SpellItemPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_Clear

// @f4 0x140583f30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_Clear {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFactionPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_Clear

// @f4 0x140583f60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_Clear {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESPackagePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_Clear

// @f4 0x1405842e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSBaseAlias_BSTArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSBaseAlias_BSTArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSBaseAlias_BSTArray

// @f4 0x140584320  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SpellItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SpellItem(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SpellItem

// @f4 0x140584360  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESFaction {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESFaction(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESFaction

// @f4 0x1405843a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESPackage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESPackage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESPackage

// @f4 0x1405843e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_BGSKeyword {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_BGSKeyword(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_BGSKeyword

// @f4 0x140584420  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_BGSKeywordForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_BGSKeywordForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_BGSKeywordForm

// @f4 0x140584460  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMessage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSMessage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMessage

// @f4 0x1405844a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSOverridePackCollection {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSOverridePackCollection(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSOverridePackCollection

// @f4 0x1405844e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSVoiceType {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSVoiceType(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSVoiceType

// @f4 0x140584520  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESContainer(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140584560  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESLevItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESLevItem(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRefAlias_TESLevItem

// @f4 0x1405848d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_4 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_4(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_4

// @f4 0x140584930  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_5 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_5(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_5

// @f4 0x140584990  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_6 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_6(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_6

// @f4 0x1405849f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSVoiceType_BGSRefAlias_2

// @f4 0x140584a50  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESContainer_BGSRefAlias_2

// @f4 0x140584ab0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_TESLevItem_BGSRefAlias_2

// @f4 0x140584d50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SpellItem {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_SpellItem(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SpellItem

// @f4 0x140584db0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction

// @f4 0x140584e10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESPackage {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESPackage(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESPackage

// @f4 0x140584e70  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword

// @f4 0x140584ed0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm

// @f4 0x140584f30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMessage {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSMessage(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMessage

// @f4 0x140584f90  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection

// @f4 0x140584ff0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSVoiceType {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSVoiceType(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSVoiceType

// @f4 0x140585050  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer

// @f4 0x1405850b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem

// @f4 0x1405854d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_MoveItems {
struct SpellItem;  // SpellItem

// BSTArray<SpellItem*, BSTArrayHeapAllocator>
struct SpellItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SpellItemPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(SpellItem*));
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_MoveItems

// @f4 0x140585500  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_MoveItems {
struct TESFaction;  // TESFaction

// BSTArray<TESFaction*, BSTArrayHeapAllocator>
struct TESFactionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFactionPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESFaction*));
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_MoveItems

// @f4 0x140585530  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_MoveItems {
struct TESPackage;  // TESPackage

// BSTArray<TESPackage*, BSTArrayHeapAllocator>
struct TESPackagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESPackagePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESPackage*));
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_MoveItems

// @f4 0x140585560  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint

// @f4 0x140585570  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_BSTArray {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_BSTArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_BSTArray

// @f4 0x140585580  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SpellItem {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SpellItem()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SpellItem

// @f4 0x140585590  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction

// @f4 0x1405855a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESPackage {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESPackage()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESPackage

// @f4 0x1405855b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword

// @f4 0x1405855c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm

// @f4 0x1405855d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMessage {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSMessage()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMessage

// @f4 0x1405855e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection

// @f4 0x1405855f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSVoiceType {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSVoiceType()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSVoiceType

// @f4 0x140585600  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer

// @f4 0x140585610  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem

// @f4 0x140585620  shared/tesforms/character/BGSRefAlias.h:461
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals0(uint16_t* fields) {
    if (fields[16] == 0x0) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x140585630  shared/tesforms/character/BGSRefAlias.h:190
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 4, else -1.
struct BGSRefAlias_QCreateAtAliasRaw_Value
{
    int32_t BGSRefAlias_QCreateAtAliasRaw() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t BGSRefAlias_QCreateAtAliasRaw_Value::BGSRefAlias_QCreateAtAliasRaw() const
{
    return type == 4 ? value : -1;
}

// @f4 0x140585640  shared/tesforms/character/BGSRefAlias.h:198
namespace ns_BGSRefAlias_QCreateInFlag {
// addr: 0x140585640
// src: reasoned name

struct BGSRefAlias {
    char pad[0x20];
    uint16_t eFillType;
    char pad2[0xe];
    int32_t field30;
    bool QCreateInFlag();
};

bool BGSRefAlias::QCreateInFlag()
{
    if (eFillType != 4) return false;
    switch (field30) { case -1: return false; default: break; }
    if (field30 >= 0) return false;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return true;
}
}   // namespace ns_BGSRefAlias_QCreateInFlag

// @f4 0x140585660  shared/tesforms/character/BGSRefAlias.h:186
namespace ns_BGSRefAlias_QCreateObject {
class TESBoundObject;
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0x6];
    void* FillData_iData1;
    void* QCreateObject();
};

void* BGSRefAlias::QCreateObject() { return eFillType == 4 ? FillData_iData1 : 0; }
}   // namespace ns_BGSRefAlias_QCreateObject

// @f4 0x140585670  shared/tesforms/character/BGSRefAlias.h:421
namespace ns_BGSRefAlias_QCreatedFillData {
struct BGSRefAlias
{
    char pad00[0x20];
    uint16_t eFillType;          // 0x20
    char pad22[6];
    char payload[8];        // 0x28

    void* BGSRefAlias_QCreatedFillData();
};

void* BGSRefAlias::BGSRefAlias_QCreatedFillData()
{
    if (eFillType == 4)
        return payload;
    return 0;
}
}   // namespace ns_BGSRefAlias_QCreatedFillData

// @f4 0x140585680  shared/tesforms/character/BGSRefAlias.h:425
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals4(uint16_t* fields) {
    if (fields[16] == 0x4) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x140585690  shared/tesforms/character/BGSRefAlias.h:178
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 3, else -1.
struct BGSRefAlias_QForcedEventData_Value
{
    int32_t BGSRefAlias_QForcedEventData() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t BGSRefAlias_QForcedEventData_Value::BGSRefAlias_QForcedEventData() const
{
    return type == 3 ? value : -1;
}

// @f4 0x1405856a0  shared/tesforms/character/BGSRefAlias.h:358
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals1(uint16_t* fields) {
    if (fields[16] == 0x1) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x1405856b0  shared/tesforms/character/BGSRefAlias.h:162
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 3, else -1.
struct BGSRefAlias_QForcedFromEvent_Value
{
    int32_t BGSRefAlias_QForcedFromEvent() const;

    uint8_t  unk00[0x20];
    uint16_t type;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t BGSRefAlias_QForcedFromEvent_Value::BGSRefAlias_QForcedFromEvent() const
{
    return type == 3 ? value : -1;
}

// @f4 0x1405856c0  shared/tesforms/character/BGSRefAlias.h:158
namespace ns_BGSRefAlias_QForcedRefType {
class BGSLocationRefType;
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0xe];
    void* FillData_iData2;
    void* QForcedRefType();
};

void* BGSRefAlias::QForcedRefType() { return eFillType == 2 ? FillData_iData2 : 0; }
}   // namespace ns_BGSRefAlias_QForcedRefType

// @f4 0x1405856d0  shared/tesforms/character/BGSRefAlias.h:372
namespace ns_BGSRefAlias_QFromAliasFillData {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2(uint16_t* fields) {
    if (fields[16] == 0x2) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromAliasFillData

// @f4 0x1405856e0  shared/tesforms/character/BGSRefAlias.h:376
namespace ns_BGSRefAlias_QFromAliasFillData_2 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2(uint16_t* fields) {
    if (fields[16] == 0x2) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromAliasFillData_2

// @f4 0x1405856f0  shared/tesforms/character/BGSRefAlias.h:406
namespace ns_BGSRefAlias_QFromEventFillData {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3(uint16_t* fields) {
    if (fields[16] == 0x3) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromEventFillData

// @f4 0x140585700  shared/tesforms/character/BGSRefAlias.h:410
namespace ns_BGSRefAlias_QFromEventFillData_2 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3(uint16_t* fields) {
    if (fields[16] == 0x3) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromEventFillData_2

// @f4 0x140585710  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_SpellItem(void* self) { return self; }

// @f4 0x140585720  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_TESFaction(void* self) { return self; }

// @f4 0x140585730  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSRefAlias_BGSKeyword(void* self) { return self; }

// @f4 0x140585740  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSRefAlias_BGSVoiceType_QKey(void* self) { return self; }

// @f4 0x140585750  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSRefAlias_TESContainer_QKey(void* self) { return self; }

// @f4 0x140585760  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSRefAlias_TESLevItem_QKey(void* self) { return self; }

// @f4 0x140585770  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_SpellItem(void* self) { return self; }

// @f4 0x140585780  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESFaction(void* self) { return self; }

// @f4 0x140585790  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSTTuple_BGSKeyword(void* self) { return self; }

// @f4 0x1405857a0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSVoiceType(void* self) { return self; }

// @f4 0x1405857b0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSRefAlias_TESContainer(void* self) { return self; }

// @f4 0x1405857c0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSRefAlias_TESLevItem(void* self) { return self; }

// @f4 0x1405857d0  shared/tesforms/character/BGSRefAlias.h:286
namespace ns_BGSRefAlias_QLinkedAliasArray {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0


struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllLinkedAliasAMap;

unsigned long long BGSRefAlias_QLinkedAliasArray(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllLinkedAliasAMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QLinkedAliasArray

// @f4 0x140585830  shared/tesforms/character/BGSRefAlias.h:392
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals7(uint16_t* fields) {
    if (fields[16] == 0x7) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x140585840  shared/tesforms/character/BGSRefAlias.h:182
// Reasoned: whether the value (0x30, only for kind 3 at 0x20) is the unset marker 0x7fffffff.
struct BGSRefAlias_QRunOnAllEventRefs_Object
{
    bool BGSRefAlias_QRunOnAllEventRefs() const;
    int32_t GetValue() const { return kind == 3 ? value : -1; }

    uint8_t  unk00[0x20];
    uint16_t kind;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

bool BGSRefAlias_QRunOnAllEventRefs_Object::BGSRefAlias_QRunOnAllEventRefs() const
{
    return GetValue() == 0x7fffffff;
}

// @f4 0x140585870  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSBaseAlias_uint;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143a8.
void* BSTScatterTableKernel_QTerminatorAddr_BGSBaseAlias_uint()
{
    return &BSTScatterTableKernel_deadbeef_BGSBaseAlias_uint;
}

// @f4 0x140585880  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSBaseAlias_BSTArray;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143ac.
void* BSTScatterTableKernel_QTerminatorAddr_BGSBaseAlias_BSTArray()
{
    return &BSTScatterTableKernel_deadbeef_BGSBaseAlias_BSTArray;
}

// @f4 0x140585890  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_SpellItem;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b4.
void* BSTScatterTableKernel_QTerminatorAddr_SpellItem()
{
    return &BSTScatterTableKernel_deadbeef_SpellItem;
}

// @f4 0x1405858a0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSRefAlias_TESFaction;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b8.
void* BSTScatterTableKernel_QTerminatorAddr_BGSRefAlias_TESFaction()
{
    return &BSTScatterTableKernel_deadbeef_BGSRefAlias_TESFaction;
}

// @f4 0x1405858b0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_TESPackage;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143bc.
void* BSTScatterTableKernel_QTerminatorAddr_TESPackage()
{
    return &BSTScatterTableKernel_deadbeef_TESPackage;
}

// @f4 0x1405858c0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BSTTuple_BGSKeyword;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143cc.
void* BSTScatterTableKernel_QTerminatorAddr_BSTTuple_BGSKeyword()
{
    return &BSTScatterTableKernel_deadbeef_BSTTuple_BGSKeyword;
}

// @f4 0x1405858d0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSKeywordForm;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c0.
void* BSTScatterTableKernel_QTerminatorAddr_BGSKeywordForm()
{
    return &BSTScatterTableKernel_deadbeef_BGSKeywordForm;
}

// @f4 0x1405858e0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSMessage;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c4.
void* BSTScatterTableKernel_QTerminatorAddr_BGSMessage()
{
    return &BSTScatterTableKernel_deadbeef_BGSMessage;
}

// @f4 0x1405858f0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSOverridePackCollection;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143c8.
void* BSTScatterTableKernel_QTerminatorAddr_BGSOverridePackCollection()
{
    return &BSTScatterTableKernel_deadbeef_BGSOverridePackCollection;
}

// @f4 0x140585900  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSVoiceType;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143d4.
void* BSTScatterTableKernel_QTerminatorAddr_BGSVoiceType()
{
    return &BSTScatterTableKernel_deadbeef_BGSVoiceType;
}

// @f4 0x140585910  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSRefAlias_TESContainer;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143b0.
void* BSTScatterTableKernel_QTerminatorAddr_BGSRefAlias_TESContainer()
{
    return &BSTScatterTableKernel_deadbeef_BGSRefAlias_TESContainer;
}

// @f4 0x140585920  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSRefAlias_TESLevItem;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437143d0.
void* BSTScatterTableKernel_QTerminatorAddr_BGSRefAlias_TESLevItem()
{
    return &BSTScatterTableKernel_deadbeef_BGSRefAlias_TESLevItem;
}

// @f4 0x140585930  shared/tesforms/character/BGSRefAlias.h:234
namespace ns_BGSRefAlias_QType {
class BSFixedString;
class BGSRefAlias;
extern const BSFixedString BGSRefAlias_Type;

// src: RTTI identifies BGSRefAlias at BGSRefAlias_QType_2. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefAlias_QType(const BGSRefAlias*)
{
    return BGSRefAlias_Type;
}
}   // namespace ns_BGSRefAlias_QType

// @f4 0x140585940  shared/tesforms/character/BGSRefAlias.h:220
class TESNPC;
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0x6];
    void* FillData_iData1;
    void* QUniqueActor();
};

void* BGSRefAlias::QUniqueActor() { return eFillType == 6 ? FillData_iData1 : 0; }

// @f4 0x140585950  shared/tesforms/character/BGSRefAlias.h:448
namespace ns_BGSRefAlias_QUniqueActorFillData {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6(uint16_t* fields) {
    if (fields[16] == 0x6) {
        return fields + 20;
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QUniqueActorFillData

// @f4 0x140585960  shared/tesforms/character/BGSRefAlias.h:452
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6(uint16_t* fields) {
    if (fields[16] == 0x6) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x140585970  shared/tesforms/character/BGSBaseAlias.h:92
namespace ns_BGSBaseAlias_QUsesNames {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QUsesNames() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 14; // 0x1C
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t BGSBaseAlias::BGSBaseAlias_QUsesNames() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QUsesNames

// @f4 0x140585980  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_SpellItem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_SpellItem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_SpellItem

// @f4 0x140585990  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSRefAlias_TESFaction {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSRefAlias_TESFaction(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSRefAlias_TESFaction

// @f4 0x1405859a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSRefAlias_BGSKeyword {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSRefAlias_BGSKeyword(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSRefAlias_BGSKeyword

// @f4 0x1405859b0  bscore/BSTScatterTable.h:1616
struct EmbeddedState;
struct StateOwner {
    const void* methods;
    unsigned char state;

    EmbeddedState* BSTScatterTableDefaultKVStorage_BGSRefAlias_BGSVoiceType_QValue();
};

EmbeddedState* StateOwner::BSTScatterTableDefaultKVStorage_BGSRefAlias_BGSVoiceType_QValue()
{
    return reinterpret_cast<EmbeddedState*>(&state);
}

// @f4 0x1405859c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSRefAlias_TESContainer_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BGSRefAlias_TESContainer_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSRefAlias_TESContainer_QValue

// @f4 0x1405859d0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSRefAlias_TESLevItem_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BGSRefAlias_TESLevItem_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSRefAlias_TESLevItem_QValue

// @f4 0x1405859e0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_SpellItem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_SpellItem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_SpellItem

// @f4 0x1405859f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSRefAlias_TESFaction {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSRefAlias_TESFaction(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSRefAlias_TESFaction

// @f4 0x140585a00  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSTTuple_BGSKeyword {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSTTuple_BGSKeyword(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSTTuple_BGSKeyword

// @f4 0x140585a10  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSVoiceType {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSVoiceType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSVoiceType

// @f4 0x140585a20  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSRefAlias_TESContainer {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSRefAlias_TESContainer(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSRefAlias_TESContainer

// @f4 0x140585a30  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSRefAlias_TESLevItem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSRefAlias_TESLevItem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSRefAlias_TESLevItem

// @f4 0x140585a40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SpellItem {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_SpellItem
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_SpellItem* next;
};

struct Table_BSTScatterTableBase_Rehash_SpellItem
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_SpellItem* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_SpellItem* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_SpellItem* a_entry);
	void BSTScatterTableBase_Rehash_SpellItem();
};

void Table_BSTScatterTableBase_Rehash_SpellItem::BSTScatterTableBase_Rehash_SpellItem()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_SpellItem* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_SpellItem* block = (Entry_BSTScatterTableBase_Rehash_SpellItem*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_SpellItem), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_SpellItem* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_SpellItem

// @f4 0x140585b50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* a_entry);
	void BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction();
};

void Table_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction::BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* block = (Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction

// @f4 0x140585c60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESPackage {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_TESPackage
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_TESPackage* next;
};

struct Table_BSTScatterTableBase_Rehash_TESPackage
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_TESPackage* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_TESPackage* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_TESPackage* a_entry);
	void BSTScatterTableBase_Rehash_TESPackage();
};

void Table_BSTScatterTableBase_Rehash_TESPackage::BSTScatterTableBase_Rehash_TESPackage()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_TESPackage* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_TESPackage* block = (Entry_BSTScatterTableBase_Rehash_TESPackage*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_TESPackage), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_TESPackage* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESPackage

// @f4 0x140585d70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* entries;

	void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* a_entry);
	void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword();
};

void Table_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword::BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* block = (Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword

// @f4 0x140585e80  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* a_entry);
	void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm();
};

void Table_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm::BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* block = (Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm

// @f4 0x140585f90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSMessage {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSMessage
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSMessage* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSMessage
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSMessage* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSMessage* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSMessage* a_entry);
	void BSTScatterTableBase_Rehash_BGSMessage();
};

void Table_BSTScatterTableBase_Rehash_BGSMessage::BSTScatterTableBase_Rehash_BGSMessage()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSMessage* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSMessage* block = (Entry_BSTScatterTableBase_Rehash_BGSMessage*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSMessage), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSMessage* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSMessage

// @f4 0x1405860a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSOverridePackCollection {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSOverridePackCollection
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* a_entry);
	void BSTScatterTableBase_Rehash_BGSOverridePackCollection();
};

void Table_BSTScatterTableBase_Rehash_BGSOverridePackCollection::BSTScatterTableBase_Rehash_BGSOverridePackCollection()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* block = (Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSOverridePackCollection* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSOverridePackCollection

// @f4 0x1405861b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSVoiceType {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSVoiceType
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSVoiceType* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSVoiceType
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSVoiceType* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSVoiceType* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSVoiceType* a_entry);
	void BSTScatterTableBase_Rehash_BGSVoiceType();
};

void Table_BSTScatterTableBase_Rehash_BGSVoiceType::BSTScatterTableBase_Rehash_BGSVoiceType()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSVoiceType* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSVoiceType* block = (Entry_BSTScatterTableBase_Rehash_BGSVoiceType*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSVoiceType), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSVoiceType* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSVoiceType

// @f4 0x1405862c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* a_entry);
	void BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer();
};

void Table_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer::BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* block = (Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer

// @f4 0x1405863d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem
{
	uintptr_t key;
	void* value;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* entries;

	void BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* a_entries, uintptr_t a_index, Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* a_entry);
	void BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem();
};

void Table_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem::BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem()
{
	uint32_t oldCapacity = capacity;
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* block = (Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator(entries, entry->key >> 3, entry);
			++entry;
		}
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
	}
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem

// @f4 0x1405864e0  bscore/BSTArray.inl:1040
void BSTArray_SpellItem_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140586540  bscore/BSTArray.inl:1040
void BSTArray_TESFaction_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x1405865a0  bscore/BSTArray.inl:1040
void BSTArray_TESPackage_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140586600  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SpellItem {
void BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_SpellItem(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_SpellItem

// @f4 0x140586630  bscore/bsthashmap.h:238
struct Inner
{
    char pad[0x20];
    void* table;                // 0x20

    void BSTScatterTableKernel_ConditionalRemoveAt_TESFaction(void* table, uint32_t index, uint64_t* key, void** out);
};

struct Outer
{
    uint64_t pad00;
    Inner inner;      // 0x08

    void BSTHashMapBase_Remove_TESFaction(uint64_t* key);
};

void Outer::BSTHashMapBase_Remove_TESFaction(uint64_t* key)
{
    void* out;
    Inner* p = &inner;
    p->BSTScatterTableKernel_ConditionalRemoveAt_TESFaction(p->table, (uint32_t)(*key >> 3), key, &out);
}

// @f4 0x140586660  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESPackage {
void BSTScatterTableKernel_ConditionalRemoveAt_TESPackage(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_TESPackage(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_TESPackage(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_TESPackage

// @f4 0x140586690  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTTuple_BGSKeyword {
void BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_BSTTuple_BGSKeyword(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTTuple_BGSKeyword

// @f4 0x1405866c0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSRefAlias_BGSKeywordForm {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_BGSRefAlias_BGSKeywordForm(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSRefAlias_BGSKeywordForm

// @f4 0x1405866f0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSMessage {

struct ScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t count;
    uint32_t unknown0C;
    ScatterTableEntry* sentinel;
    void* unknown18;
    ScatterTableEntry* entries;
};

struct TableOwner {
    void* unknown0;
    ScatterTable table;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t* value);

// Erases the entry stored under a key and returns its value through `value`.
void BSTHashMapBase_Remove_BGSMessage(TableOwner* owner, const uint64_t* aKey)
{
    ScatterTable& table = owner->table;
    uint64_t value;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage(&table, table.entries, (uint32_t)(*aKey >> 3), aKey, &value);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSMessage

// @f4 0x140586720  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSOverridePackCollection {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_BGSOverridePackCollection(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSOverridePackCollection

// @f4 0x140586750  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSVoiceType {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_BGSVoiceType(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSVoiceType

// @f4 0x140586780  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSRefAlias_TESContainer {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_BGSRefAlias_TESContainer(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSRefAlias_TESContainer

// @f4 0x1405867b0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSRefAlias_TESLevItem {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTHashMapBase_Remove_BGSRefAlias_TESLevItem(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSRefAlias_TESLevItem

// @f4 0x1405867e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SpellItem {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_SpellItem(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SpellItem

// @f4 0x140586800  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESFaction {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESFaction(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESFaction(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESFaction(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESFaction

// @f4 0x140586820  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESPackage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESPackage(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESPackage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESPackage(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESPackage

// @f4 0x140586840  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTTuple_BGSKeyword {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTTuple_BGSKeyword(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTTuple_BGSKeyword

// @f4 0x140586860  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSRefAlias_BGSKeywordForm(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(self, a, b, c, scratch);
}

// @f4 0x140586880  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSMessage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSMessage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSMessage

// @f4 0x1405868a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSOverridePackCollection {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSOverridePackCollection(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSOverridePackCollection

// @f4 0x1405868c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSVoiceType {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSVoiceType(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSVoiceType

// @f4 0x1405868e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSRefAlias_TESContainer {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSRefAlias_TESContainer(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSRefAlias_TESContainer

// @f4 0x140586900  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSRefAlias_TESLevItem {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSRefAlias_TESLevItem(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSRefAlias_TESLevItem

// @f4 0x140586920  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SpellItem {
void BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_SpellItem(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_SpellItem(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SpellItem

// @f4 0x140586950  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESFaction {
void BSTScatterTableKernel_ConditionalRemoveAt_TESFaction(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_TESFaction(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_TESFaction(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESFaction

// @f4 0x140586980  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESPackage {
void BSTScatterTableKernel_ConditionalRemoveAt_TESPackage(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_TESPackage(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_TESPackage(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESPackage

// @f4 0x1405869b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSTTuple_BGSKeyword {
void BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_BSTTuple_BGSKeyword(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BSTTuple_BGSKeyword(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTTuple_BGSKeyword

// @f4 0x1405869e0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSRefAlias_BGSKeywordForm {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_BGSRefAlias_BGSKeywordForm(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSRefAlias_BGSKeywordForm

// @f4 0x140586a10  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSMessage {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_BGSMessage(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSMessage(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSMessage

// @f4 0x140586a40  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSOverridePackCollection {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_BGSOverridePackCollection(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSOverridePackCollection(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSOverridePackCollection

// @f4 0x140586a70  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSVoiceType {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_BGSVoiceType(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSVoiceType(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSVoiceType

// @f4 0x140586aa0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSRefAlias_TESContainer {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_TESContainer(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESContainer(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSRefAlias_TESContainer

// @f4 0x140586ad0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSRefAlias_TESLevItem {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void BSTScatterTableBase_RemoveImpl_BGSRefAlias_TESLevItem(char* apThis, unsigned __int64* aKey)
{
	void* pOut;
	BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_TESLevItem(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*aKey >> 3), aKey, &pOut);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSRefAlias_TESLevItem

// @f4 0x140586b00  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_BGSKeyword {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTTuple_BGSKeyword(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTTuple_BGSKeyword(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_BGSKeyword

// @f4 0x140586c10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_SpellItem(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_SpellItem(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator

// @f4 0x140586d60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESFaction(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableHeapAllocator

// @f4 0x140586eb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_TESPackage(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_TESPackage(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator

// @f4 0x140587000  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2 {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeyword(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2

// @f4 0x140587150  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_BGSKeywordForm(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator

// @f4 0x1405872a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSMessage(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSMessage(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator

// @f4 0x1405873f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSOverridePackCollection(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator

// @f4 0x140587540  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSVoiceType(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSVoiceType(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator

// @f4 0x140587690  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESContainer(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator

// @f4 0x1405877e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* apTable, uint32_t auiHashValue, const Item& apEntry) {
    bool inserted = false;
    if (apTable) {
        Entry* slot = &apTable[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_BGSRefAlias_TESLevItem(this, apTable);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &apTable[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &apEntry, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &apEntry, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator

// @f4 0x140587930  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_SpellItem(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_SpellItem_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_SpellItem(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_SpellItem_BSTScatterTableHeapAllocator

// @f4 0x1405879c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESFaction(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESFaction_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_TESFaction(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESFaction_BSTScatterTableHeapAllocator

// @f4 0x140587a50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_TESPackage(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BSTArray_TESPackage_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_TESPackage(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BSTArray_TESPackage_BSTScatterTableHeapAllocator

// @f4 0x140587ae0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2 {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeyword(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSRefAlias_BSTArray_BGSRefAlias_2

// @f4 0x140587b70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSKeywordForm_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_BGSKeywordForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSKeywordForm_BSTScatterTableHeapAllocator

// @f4 0x140587c00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSMessage(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSMessage_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSMessage(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSMessage_BSTScatterTableHeapAllocator

// @f4 0x140587c90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSOverridePackCollection(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSOverridePackCollection_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSOverridePackCollection(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSOverridePackCollection_BSTScatterTableHeapAllocator

// @f4 0x140587d20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSVoiceType(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSVoiceType(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_BGSVoiceType_BSTScatterTableHeapAllocator

// @f4 0x140587db0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_TESContainer_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_TESContainer(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESContainer_BSTScatterTableHeapAllocator

// @f4 0x140587e40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator(Table* table, const uint64_t* aKey, void* aValue)
{
    void* slot;
    uint32_t hash = (uint32_t)(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_BGSRefAlias_TESLevItem_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &slot)) {
        BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSRefAlias_TESLevItem_BSTScatterTableHeapAllocator

// @f4 0x1429d46a0  shared/tesforms/character/BGSRefAlias.cpp:58
extern uint8_t atexit_BGSRefAlias_AllContainersMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllContainersMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllContainersMap);
}

// @f4 0x1429d46b0  shared/tesforms/character/BGSRefAlias.cpp:63
namespace ns_init_BGSRefAlias_AllDisplayNamesMap {
extern uint8_t atexit_BGSRefAlias_AllDisplayNamesMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllDisplayNamesMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllDisplayNamesMap);
}
}   // namespace ns_init_BGSRefAlias_AllDisplayNamesMap

// @f4 0x1429d46c0  shared/tesforms/character/BGSRefAlias.cpp:60
namespace ns_init_BGSRefAlias_AllFactionArraysMap {
extern uint8_t atexit_BGSRefAlias_AllFactionArraysMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllFactionArraysMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllFactionArraysMap);
}
}   // namespace ns_init_BGSRefAlias_AllFactionArraysMap

// @f4 0x1429d46d0  shared/tesforms/character/BGSRefAlias.cpp:69
namespace ns_init_BGSBaseAlias_AllForceIntoMap {
extern uint8_t atexit_BGSBaseAlias_AllForceIntoMap;
void* atexit_atonexit(void*);

void* init_BGSBaseAlias_AllForceIntoMap(void) {
    return atexit_atonexit(&atexit_BGSBaseAlias_AllForceIntoMap);
}
}   // namespace ns_init_BGSBaseAlias_AllForceIntoMap

// @f4 0x1429d46e0  shared/tesforms/character/BGSRefAlias.cpp:62
namespace ns_init_BGSRefAlias_AllKeywordDataMap {
extern uint8_t atexit_BGSRefAlias_AllKeywordDataMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllKeywordDataMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllKeywordDataMap);
}
}   // namespace ns_init_BGSRefAlias_AllKeywordDataMap

// @f4 0x1429d46f0  shared/tesforms/character/BGSRefAlias.cpp:65
namespace ns_init_BGSRefAlias_AllLinkedAliasAMap {
extern uint8_t atexit_BGSRefAlias_AllLinkedAliasAMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllLinkedAliasAMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllLinkedAliasAMap);
}
}   // namespace ns_init_BGSRefAlias_AllLinkedAliasAMap

// @f4 0x1429d4700  shared/tesforms/character/BGSRefAlias.cpp:66
namespace ns_init_BGSBaseAlias_AllLinkedExternalMap {
extern uint8_t atexit_BGSBaseAlias_AllLinkedExternalMap;
void* atexit_atonexit(void*);

void* init_BGSBaseAlias_AllLinkedExternalMap(void) {
    return atexit_atonexit(&atexit_BGSBaseAlias_AllLinkedExternalMap);
}
}   // namespace ns_init_BGSBaseAlias_AllLinkedExternalMap

// @f4 0x1429d4710  shared/tesforms/character/BGSRefAlias.cpp:64
namespace ns_init_BGSRefAlias_AllOverridePacksMap {
extern uint8_t atexit_BGSRefAlias_AllOverridePacksMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllOverridePacksMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllOverridePacksMap);
}
}   // namespace ns_init_BGSRefAlias_AllOverridePacksMap

// @f4 0x1429d4720  shared/tesforms/character/BGSRefAlias.cpp:61
namespace ns_init_BGSRefAlias_AllPackageArraysMap {
extern uint8_t atexit_BGSRefAlias_AllPackageArraysMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllPackageArraysMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllPackageArraysMap);
}
}   // namespace ns_init_BGSRefAlias_AllPackageArraysMap

// @f4 0x1429d4730  shared/tesforms/character/BGSRefAlias.cpp:59
namespace ns_init_BGSRefAlias_AllSpellArraysMap {
extern uint8_t atexit_BGSRefAlias_AllSpellArraysMap;
void* atexit_atonexit(void*);

void* init_BGSRefAlias_AllSpellArraysMap(void) {
    return atexit_atonexit(&atexit_BGSRefAlias_AllSpellArraysMap);
}
}   // namespace ns_init_BGSRefAlias_AllSpellArraysMap

// @f4 0x1429d4740  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias

// @f4 0x1429d4770  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSRefAlias(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d4780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias

// @f4 0x1429d4790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias

// @f4 0x1429d47a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias

// @f4 0x1429d47b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias

// @f4 0x1429d47c0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias);
}

// @f4 0x1429d47d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias

// @f4 0x1429d47e0  shared/tesforms/character/BGSRefAlias.cpp:55
namespace ns_init_BGSRefAlias_Type {
extern unsigned char BGSRefAlias_Type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BGSRefAlias_Type();

void init_BGSRefAlias_Type()
{
    BSFixedString_ctor_char(BGSRefAlias_Type, "Ref");
    atexit_atonexit(atexit_BGSRefAlias_Type);
}
}   // namespace ns_init_BGSRefAlias_Type

// @f4 0x1429d4810  shared/tesforms/character/BGSRefAlias.cpp:73
namespace ns_init_AllDeathItemMap {
extern uint8_t atexit_AllDeathItemMap;
void* atexit_atonexit(void*);

void* init_AllDeathItemMap(void) {
    return atexit_atonexit(&atexit_AllDeathItemMap);
}
}   // namespace ns_init_AllDeathItemMap

// @f4 0x1429d4820  shared/tesforms/character/BGSRefAlias.cpp:74
namespace ns_init_AllForcedVoiceMap {
extern uint8_t atexit_AllForcedVoiceMap;
void* atexit_atonexit(void*);

void* init_AllForcedVoiceMap(void) {
    return atexit_atonexit(&atexit_AllForcedVoiceMap);
}
}   // namespace ns_init_AllForcedVoiceMap

// @f4 0x1429d4830  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSRefAlias {
extern float DEG_1_BGSRefAlias;
extern float real_41700000;
extern float DEG_15_BGSRefAlias;

void init_DEG_15_BGSRefAlias()
{
	DEG_15_BGSRefAlias = real_41700000 * DEG_1_BGSRefAlias;
}
}   // namespace ns_init_DEG_15_BGSRefAlias

// @f4 0x1429d4850  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSRefAlias {
extern float DEG_TO_RAD_BGSRefAlias;
extern float DEG_1_BGSRefAlias;

void init_DEG_1_BGSRefAlias()
{
    DEG_1_BGSRefAlias = DEG_TO_RAD_BGSRefAlias;
}
}   // namespace ns_init_DEG_1_BGSRefAlias

// @f4 0x1429d4870  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSRefAlias[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSRefAlias()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSRefAlias, 0);
}

// @f4 0x1429d4880  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSRefAlias {
extern float fHk2BSScaleSC_BGSRefAlias;
extern float fBS2HkScaleSC_BGSRefAlias;

float init_bhkConvert_fBS2HkScaleSC_BGSRefAlias()
{
    fBS2HkScaleSC_BGSRefAlias = 1.0f / fHk2BSScaleSC_BGSRefAlias;
    return 1.0f / fHk2BSScaleSC_BGSRefAlias;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSRefAlias

// @f4 0x1429d48a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRefAlias {
extern float DEG_15_BGSRefAlias;
extern float fMaxAngleToConsiderForwardC_BGSRefAlias;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRefAlias()
{
    fMaxAngleToConsiderForwardC_BGSRefAlias = DEG_15_BGSRefAlias;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRefAlias

// @f4 0x1429d48c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias {
extern float DEG_15_BGSRefAlias;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias = DEG_15_BGSRefAlias;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias

// @f4 0x1429d48e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSRefAlias {
extern float DEG_1_BGSRefAlias;
extern float fSmallAngleS_BGSRefAlias;

void init_Movement_Constants_fSmallAngleS_BGSRefAlias()
{
    fSmallAngleS_BGSRefAlias = DEG_1_BGSRefAlias;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSRefAlias

// @f4 0x1429d4900  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSRefAlias {
extern float DEG_1_BGSRefAlias;
extern float fSmallAngleSpeedS_BGSRefAlias;

void init_Movement_Constants_fSmallAngleSpeedS_BGSRefAlias()
{
    fSmallAngleSpeedS_BGSRefAlias = DEG_1_BGSRefAlias;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSRefAlias

// @f4 0x1429d4920  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSRefAlias {
extern float fBS2HkScaleSC_BGSRefAlias;
extern float vBS2HkScaleSC_BGSRefAlias;
extern float vBS2HkScaleSC_m128_f32_1_BGSRefAlias;
extern float vBS2HkScaleSC_m128_f32_2_BGSRefAlias;

void init_bhkConvert_vBS2HkScaleSC_BGSRefAlias()
{
	vBS2HkScaleSC_BGSRefAlias = fBS2HkScaleSC_BGSRefAlias;
	vBS2HkScaleSC_m128_f32_1_BGSRefAlias = fBS2HkScaleSC_BGSRefAlias;
	vBS2HkScaleSC_m128_f32_2_BGSRefAlias = fBS2HkScaleSC_BGSRefAlias;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSRefAlias

// @f4 0x1429d4950  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSRefAlias {
extern float fHk2BSScaleSC_BGSRefAlias;
extern float vHk2BSScaleSC_BGSRefAlias;
extern float vHk2BSScaleSC_m128_f32_1_BGSRefAlias;
extern float vHk2BSScaleSC_m128_f32_2_BGSRefAlias;

void init_bhkConvert_vHk2BSScaleSC_BGSRefAlias()
{
	vHk2BSScaleSC_BGSRefAlias = fHk2BSScaleSC_BGSRefAlias;
	vHk2BSScaleSC_m128_f32_1_BGSRefAlias = fHk2BSScaleSC_BGSRefAlias;
	vHk2BSScaleSC_m128_f32_2_BGSRefAlias = fHk2BSScaleSC_BGSRefAlias;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSRefAlias

// @f4 0x142b6da60
namespace ns_atexit_BGSRefAlias_AllContainersMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllContainersMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_TESContainer(void *object);

void atexit_BGSRefAlias_AllContainersMap() { BSTScatterTableBase_dtor_BGSRefAlias_TESContainer(&BGSRefAlias_AllContainersMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllContainersMap

// @f4 0x142b6da70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllDisplayNamesMap_at_8;
void BSTScatterTableBase_dtor_BGSMessage(void *object);

void atexit_BGSRefAlias_AllDisplayNamesMap() { BSTScatterTableBase_dtor_BGSMessage(&BGSRefAlias_AllDisplayNamesMap_at_8); }

// @f4 0x142b6da80
namespace ns_atexit_BGSRefAlias_AllFactionArraysMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllFactionArraysMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_TESFaction(void *object);

void atexit_BGSRefAlias_AllFactionArraysMap() { BSTScatterTableBase_dtor_BGSRefAlias_TESFaction(&BGSRefAlias_AllFactionArraysMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllFactionArraysMap

// @f4 0x142b6da90
namespace ns_atexit_BGSBaseAlias_AllForceIntoMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSBaseAlias_AllForceIntoMap_at_8;
void BSTScatterTableBase_dtor_BGSBaseAlias_uint(void *object);

void atexit_BGSBaseAlias_AllForceIntoMap() { BSTScatterTableBase_dtor_BGSBaseAlias_uint(&BGSBaseAlias_AllForceIntoMap_at_8); }
}   // namespace ns_atexit_BGSBaseAlias_AllForceIntoMap

// @f4 0x142b6daa0
namespace ns_atexit_BGSRefAlias_AllKeywordDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllKeywordDataMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm(void *object);

void atexit_BGSRefAlias_AllKeywordDataMap() { BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm(&BGSRefAlias_AllKeywordDataMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllKeywordDataMap

// @f4 0x142b6dab0
namespace ns_atexit_BGSRefAlias_AllLinkedAliasAMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllLinkedAliasAMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword(void *object);

void atexit_BGSRefAlias_AllLinkedAliasAMap() { BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword(&BGSRefAlias_AllLinkedAliasAMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllLinkedAliasAMap

// @f4 0x142b6dac0
namespace ns_atexit_BGSBaseAlias_AllLinkedExternalMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSBaseAlias_AllLinkedExternalMap_at_8;
void BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray(void *object);

void atexit_BGSBaseAlias_AllLinkedExternalMap() { BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray(&BGSBaseAlias_AllLinkedExternalMap_at_8); }
}   // namespace ns_atexit_BGSBaseAlias_AllLinkedExternalMap

// @f4 0x142b6dad0
namespace ns_atexit_BGSRefAlias_AllOverridePacksMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllOverridePacksMap_at_8;
void BSTScatterTableBase_dtor_BGSOverridePackCollection(void *object);

void atexit_BGSRefAlias_AllOverridePacksMap() { BSTScatterTableBase_dtor_BGSOverridePackCollection(&BGSRefAlias_AllOverridePacksMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllOverridePacksMap

// @f4 0x142b6dae0
namespace ns_atexit_BGSRefAlias_AllPackageArraysMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllPackageArraysMap_at_8;
void BSTScatterTableBase_dtor_TESPackage(void *object);

void atexit_BGSRefAlias_AllPackageArraysMap() { BSTScatterTableBase_dtor_TESPackage(&BGSRefAlias_AllPackageArraysMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllPackageArraysMap

// @f4 0x142b6daf0
namespace ns_atexit_BGSRefAlias_AllSpellArraysMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_AllSpellArraysMap_at_8;
void BSTScatterTableBase_dtor_SpellItem(void *object);

void atexit_BGSRefAlias_AllSpellArraysMap() { BSTScatterTableBase_dtor_SpellItem(&BGSRefAlias_AllSpellArraysMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllSpellArraysMap

// @f4 0x142b6db00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias

// @f4 0x142b6db60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias

// @f4 0x142b6db70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias

// @f4 0x142b6db80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias

// @f4 0x142b6db90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias

// @f4 0x142b6dba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias

// @f4 0x142b6dbb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias

// @f4 0x142b6dbc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRefAlias_Type;
void BSFixedString_dtor(void *object);

void atexit_BGSRefAlias_Type() { BSFixedString_dtor(&BGSRefAlias_Type); }

// @f4 0x142b6dbd0
namespace ns_atexit_AllDeathItemMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllDeathItemMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem(void *object);

void atexit_AllDeathItemMap() { BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem(&AllDeathItemMap_at_8); }
}   // namespace ns_atexit_AllDeathItemMap

// @f4 0x142b6dbe0
namespace ns_atexit_AllForcedVoiceMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllForcedVoiceMap_at_8;
void BSTScatterTableBase_dtor_BGSVoiceType(void *object);

void atexit_AllForcedVoiceMap() { BSTScatterTableBase_dtor_BGSVoiceType(&AllForcedVoiceMap_at_8); }
}   // namespace ns_atexit_AllForcedVoiceMap
