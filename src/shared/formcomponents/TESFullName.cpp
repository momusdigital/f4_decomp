// Functions of shared/formcomponents/TESFullName in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/FixedString.h"
#include "shared/RefPtr.h"

// @f4 0x1401596e0  shared/formcomponents/TESFullName.cpp:42
namespace ns_TESFullName_InitializeDataComponent {
struct StringEntry;


struct TESFullName {
    const void* dispatch;
    FixedString tag;
    void TESFullName_InitializeDataComponent();
};

extern FixedString BGSLocalizedString_QEmptyString_empty;
extern uint32_t BGSLocalizedString_QEmptyString_local_static_guard;
extern __declspec(thread) int32_t etMemContextS;

extern void BGSLocalizedString_ctor_char(FixedString* string, const char* text);
extern void BSFixedStringCS_operator_assign(FixedString* destination, const FixedString* source);
extern void atexit_BGSLocalizedString_QEmptyString_empty();
extern int atexit_atonexit(void (*cleanup)());

struct AllocationContext {
    int32_t previous;

    void Enter(int32_t next) {
        previous = etMemContextS;
        etMemContextS = next;
    }

    void Leave() { etMemContextS = previous; }
};

void TESFullName::TESFullName_InitializeDataComponent() {
    AllocationContext context;
    context.Enter(0x62);
    const uint32_t flags = BGSLocalizedString_QEmptyString_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1)) {
        BGSLocalizedString_QEmptyString_local_static_guard = flags | 1;
        BGSLocalizedString_ctor_char(&BGSLocalizedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    BSFixedStringCS_operator_assign(&tag, &BGSLocalizedString_QEmptyString_empty);
    context.Leave();
}
}   // namespace ns_TESFullName_InitializeDataComponent

// @f4 0x140159770  shared/formcomponents/TESFullName.cpp:49
// Does nothing (an empty override or callback).
void TESFullName_ClearDataComponent()
{
}

// @f4 0x140159780  shared/formcomponents/TESFullName.cpp:131
namespace ns_TESFullName_CopyComponent {


class TESFullName : public BaseFormComponent
{
public:
    FixedString name;

    void CopyComponent(BaseFormComponent* source);
};

extern __declspec(thread) int32_t etMemContextS;
void BSFixedStringCS_operator_assign(FixedString* destination, const FixedString* source);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void TESFullName::CopyComponent(BaseFormComponent* apCopyFC)
{
    AllocationContextScope context;
    context.Enter(0x62);
    TESFullName* fullName = dynamic_cast<TESFullName*>(apCopyFC);
    if (fullName)
    {
        BSFixedStringCS_operator_assign(&name, &fullName->name);
    }
    context.Leave();
}
}   // namespace ns_TESFullName_CopyComponent

// @f4 0x140159810  shared/formcomponents/TESFullName.cpp:144
// addr: 0x140159810
// src: RTTI (TESFullName : BaseFormComponent)

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t BaseFormComponent_RTTI_Type_Descriptor[];
extern uint8_t TESFullName_RTTI_Type_Descriptor[];

struct BGSLocalizedString
{
    bool BGSLocalizedString_GetEquals_char(const char* text) const;

    const char* data;
};

struct LocalTESFullName
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName() const;

    BGSLocalizedString fullName;
};

bool TESFullName_CompareComponent(LocalTESFullName* self, void* other)
{
    bool different = true;
    if (LocalTESFullName* otherName =
            (LocalTESFullName*)__RTDynamicCast(other, 0, BaseFormComponent_RTTI_Type_Descriptor, TESFullName_RTTI_Type_Descriptor, 0))
    {
        different = !self->fullName.BGSLocalizedString_GetEquals_char(otherName->GetFullName());
    }
    return different;
}

// @f4 0x140159870  shared/formcomponents/TESFullName.cpp:105
// Stand-in for the owner: only the field at offset 8 is handed on.
struct RecordOwner
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

int32_t TESFile_GetTESChunk(void* arg);
void BGSLocalizedString_LoadChunk(void* field, void* arg);

// Accepts the argument when it is tagged 'FULL' and the owner exists.
void TESFullName_LoadFullNameChunk(RecordOwner* owner, void* arg)
{
    if (arg == 0)
        return;
    if (owner != 0 && TESFile_GetTESChunk(arg) == 0x4C4C5546)
        BGSLocalizedString_LoadChunk(&owner->unk08, arg);
}

// @f4 0x1401598c0  shared/formcomponents/TESFullName.cpp:55
namespace ns_TESFullName_GetFullNameLength_TESForm {
namespace detail {
// The engine's interned string.  src: RTTI / symbol map
template <class CharT, bool CaseSensitive>
class BSFixedString {
public:
    const CharT* data;
};
}  // namespace detail

typedef detail::BSFixedString<char, true> BSFixedStringCS;

uint32_t GetLocalizedFullNameLength(const BSFixedStringCS& name);
void BGSLocalizedString_ctor(BSFixedStringCS* name);
void BSFixedStringCS_operator_assign(BSFixedStringCS* name, const BSFixedStringCS* other);
void BSFixedStringCS_dtor(BSFixedStringCS* name);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual uint32_t GetFullNameLength();
};

// One entry of the form-to-name scatter table.
struct FormNameEntry {
    TESForm* key;
    BSFixedStringCS value;
    FormNameEntry* next;
};

// A scatter table from forms to names.  src: modding community (BSTScatterTable)
struct FormNameTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    FormNameEntry* sentinel;
    uint64_t allocatorUnk20;
    FormNameEntry* entries;
};

// A position in the table: the entry and the end of the entries.
struct FormNameIterator {
    FormNameIterator(FormNameEntry* entry, FormNameEntry* last) : entry(entry), last(last) {}
    bool operator!=(const FormNameIterator& other) const { return entry != other.entry; }

    FormNameEntry* entry;
    FormNameEntry* last;
};

inline FormNameIterator FormNameEnd(FormNameTable& table) {
    return FormNameIterator(nullptr, table.entries + table.capacity);
}

inline FormNameIterator FormNameFind(FormNameTable& table, TESForm* const& key) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    FormNameEntry* found = nullptr;
    FormNameEntry* entry = table.entries ? &table.entries[hash & (table.capacity - 1)] : nullptr;
    if (entry && entry->next) {
        do {
            if (entry->key == key) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != table.sentinel);
    }
    return FormNameIterator(found, table.entries + table.capacity);
}

extern FormNameTable SparseFullNameMap;

// Copies the name set for form into name; returns whether there is one.
inline bool GetFormName(TESForm* form, BSFixedStringCS& name) {
    FormNameIterator it = FormNameFind(SparseFullNameMap, form);
    bool found = it != FormNameEnd(SparseFullNameMap);
    if (found) {
        BSFixedStringCS_operator_assign(&name, &it.entry->value);
    }
    return found;
}

// The length of a form's display name: from its full-name component, or from the table of names set at run time.
uint32_t TESFullName_GetFullNameLength_TESForm(TESForm* apObj) {
    TESFullName* fullName = dynamic_cast<TESFullName*>(apObj);
    if (fullName) {
        return fullName->GetFullNameLength();
    } else {
        uint32_t length = 0;
        BSFixedStringCS temp;
        BGSLocalizedString_ctor(&temp);
        if (GetFormName(apObj, temp)) {
            length = GetLocalizedFullNameLength(temp);
        }
        BSFixedStringCS_dtor(&temp);
        return length;
    }
}
}   // namespace ns_TESFullName_GetFullNameLength_TESForm

// @f4 0x140159ac0  shared/formcomponents/TESFullName.cpp:562
namespace ns_TESFullName_ClearSparseFullNames {
struct Item {
    uint64_t a;
    uint64_t b;
    void* c;
};

extern Item* SparseFullNameMap_pTable;
extern uint64_t SparseFullNameMap_uiSize;
extern uint32_t SparseFullNameMap_uiLastFree;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);

static inline void FreeMemory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
}

void TESFullName_ClearSparseFullNames()
{
    Item* arr = SparseFullNameMap_pTable;
    if (arr) {
        uint32_t count = (uint32_t)SparseFullNameMap_uiSize;
        if (count) {
            do {
                --count;
                if (arr->c) {
                    BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString(arr, &arr->b);
                    arr->c = nullptr;
                    BSFixedStringCS_dtor(&arr->b);
                }
                ++arr;
            } while (count);
        }
        FreeMemory(SparseFullNameMap_pTable);
        SparseFullNameMap_pTable = nullptr;
    }
    SparseFullNameMap_uiSize = 0;
    SparseFullNameMap_uiLastFree = 0;
}
}   // namespace ns_TESFullName_ClearSparseFullNames

// @f4 0x140159b90  shared/formcomponents/TESFullName.cpp:570
namespace ns_TESFullName_SetSparseFullName {
// The request slot handed to the helpers; the owner is its first word.
// src: reasoned name
struct RequestSlot {
    void* m_pOwner;             // 0x00
};

// The result slot the helpers fill in.  src: reasoned name
struct ResultSlot {
    int32_t m_iValue;           // 0x00
};

// The queue the helpers operate on.  src: reasoned name
extern "C" char SparseFullNameMap_at_8[];

// The queue's data pointer.  src: reasoned name
extern "C" char* SparseFullNameMap_pTable;

// Tests the argument against the owner.  src: traced callee
extern "C" bool BGSLocalizedString_QEmpty(void* argument);

// Reads the current value of the owner.  src: traced callee
extern "C" void BSCRC32_GenerateCRC_uint64(void* value, void* owner, uint32_t unused);

// Stores the request in the queue.  src: traced callee
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(void* queue, char* data, int32_t value,
                              RequestSlot* request, ResultSlot* result);

// Tries to find the argument in the queue.  src: traced callee
extern "C" bool BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor(void* queue, char* data, int32_t value,
                              RequestSlot* request, void* argument, ResultSlot* result);

// Advances the queue to its next entry.  src: traced callee
extern "C" void BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(void* queue);

// Stores the request, or retries until the queue accepts the argument.
// src: reasoned name
void TESFullName_SetSparseFullName(RequestSlot apForm, void* arString)
{
    void* owner = apForm.m_pOwner;
    ResultSlot result;

    if (BGSLocalizedString_QEmpty(arString))
    {
        int32_t value;
        BSCRC32_GenerateCRC_uint64(&value, owner, 0);
        BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(SparseFullNameMap_at_8, SparseFullNameMap_pTable, value, &apForm, &result);
    }
    else
    {
        int32_t value;
        BSCRC32_GenerateCRC_uint64(&value, owner, 0);
        int32_t current = value;
        while (!BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor(SparseFullNameMap_at_8, SparseFullNameMap_pTable, current,
                              &apForm, arString, &result))
        {
            BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(SparseFullNameMap_at_8);
        }
    }
}
}   // namespace ns_TESFullName_SetSparseFullName

// @f4 0x140159c80  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESForm_TESFullName: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESForm_TESFullName(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140159ca0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESForm_BSIntToType_TESFullName {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_TESForm_BSIntToType_TESFullName(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESForm_BSIntToType_TESFullName

// @f4 0x140159cc0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString {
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString

// @f4 0x140159dc0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESForm_BGSLocalizedString_TESFullName {
struct HashNode {
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable {
    uint8_t header[4];
    uint32_t bucketCount;
    uint8_t reserved[8];
    HashNode* sentinel;
};

void BSFixedStringCS_operator_assign(void* context, uint64_t* value);

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESForm_BGSLocalizedString_TESFullName(HashTable* table, HashNode* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue)
{
    HashNode* found = nullptr;
    if (apTable != nullptr) {
        HashNode* node = &apTable[auiHashValue & (table->bucketCount - 1)];
        if (node != nullptr && node->next != nullptr) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->sentinel);
        }
    }
    bool hit = found != nullptr;
    if (hit) {
        BSFixedStringCS_operator_assign(aValue, &found->value);
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESForm_BGSLocalizedString_TESFullName

// @f4 0x140159e30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESForm_BGSLocalizedString {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct BGSLocalizedString {
    uint64_t StringData;
};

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

void BSTScatterTableBase_KillTable_TESForm_BGSLocalizedString(HashMap* map, HashMapEntryVisitor aFunctor, bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESForm_BGSLocalizedString

// @f4 0x140159f10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor {
struct BGSLocalizedString {
    uint64_t StringData;
};

extern "C" {
void BSFixedStringCS_ctor_2(BGSLocalizedString* dst, const BGSLocalizedString* src);
void BSFixedStringCS_operator_assign(BGSLocalizedString* dst, const BGSLocalizedString* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_TESForm_BGSLocalizedString(ScatterEntry* dst, ScatterEntry* next, const uint64_t* key, const BGSLocalizedString* value);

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
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const BGSLocalizedString* value);
};

// src: PC_PDB_2019 0x140159f10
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_TESForm_BGSLocalizedString(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_TESForm_BGSLocalizedString(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor

// @f4 0x14015a080  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESForm_BGSLocalizedString_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(table);
    }
}

// @f4 0x14015a1c0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_ctor {

void BSFixedStringCS_ctor_2(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

RefCountedHolder* BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_ctor(RefCountedHolder* self, const RefCountedHolder* aKey, const RefPtr* aValue)
{
    self->unk00 = aKey->unk00;
    BSFixedStringCS_ctor_2(&self->unk08, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_ctor

// @f4 0x14015a1f0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_TESForm_BGSLocalizedString {
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result* BSTScatterTableEntry_ctor_TESForm_BGSLocalizedString(Result* self, uint64_t apNext, uint64_t* aKey, void* aValue)
{
    self->unk00 = *aKey;
    BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, aValue);
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_TESForm_BGSLocalizedString

// @f4 0x14015a260
namespace ns_BGSLocalizedString_ctor_TESFullName {
void BSFixedStringCS_ctor_2(void* apThis);

void* BGSLocalizedString_ctor_TESFullName(void* apThis)
{
	BSFixedStringCS_ctor_2(apThis);
	return apThis;
}
}   // namespace ns_BGSLocalizedString_ctor_TESFullName

// @f4 0x14015a2c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESForm_BGSLocalizedString {
struct StringEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

inline void ReleaseStorage(void* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
}

struct BGSLocalizedString
{
    StringEntry* StringData;
};

struct Bucket
{
    uint64_t key;
    BGSLocalizedString value;
    Bucket* next;
};

void BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString(Bucket* bucket, BGSLocalizedString* value);
void BSFixedStringCS_dtor(BGSLocalizedString* value);

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    void BSTScatterTableBase_dtor_TESForm_BGSLocalizedString();
};

void WideStringTable::BSTScatterTableBase_dtor_TESForm_BGSLocalizedString()
{
    Bucket* bucket = buckets;
    if (bucket)
    {
        for (uint32_t remaining = capacity; remaining; )
        {
            --remaining;
            if (bucket->next)
            {
                BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString(bucket, &bucket->value);
                bucket->next = 0;
                BSFixedStringCS_dtor(&bucket->value);
            }
            ++bucket;
        }
        ReleaseStorage(buckets);
        capacity = 0;
        freeCount = 0;
        buckets = 0;
        nextFree = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        nextFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TESForm_BGSLocalizedString

// @f4 0x14015a420
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BGSLocalizedString {

struct NamedBinding
{
    void* dispatch;
    FixedString name;
    void* target;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void BSFixedStringCS_dtor(FixedString* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

NamedBinding* BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BGSLocalizedString(NamedBinding* binding, uint32_t flags)
{
    binding->target = 0;
    BSFixedStringCS_dtor(&binding->name);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, binding, false);
    }
    return binding;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BGSLocalizedString

// @f4 0x14015a490  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESForm_BGSLocalizedString {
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

// BSTScatterTableEntry<TESForm*, BGSLocalizedString>: one slot of the hash table.
struct TESFormBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESFormBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm*, BGSLocalizedString>>
struct TESFormBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESForm_BGSLocalizedString(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFormBGSLocalizedStringEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESForm_BGSLocalizedString(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(TESFormBGSLocalizedStringEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESForm_BGSLocalizedString

// @f4 0x14015a510  bscore/BSTScatterTable.h:209
extern "C" void BSFixedStringCS_ctor_2(void* self, void* src);

extern "C" void BSTScatterTableKernel_ConstructEntry_TESForm_BGSLocalizedString(void* self, void* apNext, void** aKey, void* aValue)
{
    if (self == nullptr)
        return;
    uint64_t* p = reinterpret_cast<uint64_t*>(self);
    p[0] = *reinterpret_cast<uint64_t*>(aKey);
    BSFixedStringCS_ctor_2(reinterpret_cast<uint8_t*>(self) + 8, aValue);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = apNext;
}

// @f4 0x14015a550  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESForm_BGSLocalizedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_TESForm_BGSLocalizedString(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESForm_BGSLocalizedString

// @f4 0x14015a5c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESForm_BGSLocalizedString_TESFullName_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESForm_BGSLocalizedString_TESFullName_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESForm_BGSLocalizedString_TESFullName_2

// @f4 0x14015a620  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_BGSLocalizedString {
// Looks a 64-bit key up in a scatter table; when it is there, assigns its value to the given one. Returns whether
// it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A value assigned through a call (a string-like handle); a private stand-in.
class BGSLocalizedString
{
public:
    void BSFixedStringCS_operator_assign(const BGSLocalizedString& other);  // assigns another value

    void* StringData;
};

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        BGSLocalizedString value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_TESForm_BGSLocalizedString(const uint64_t& key, BGSLocalizedString& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_TESForm_BGSLocalizedString(const uint64_t& aKey, BGSLocalizedString& aValue) const
{
    uint32_t hash = HashKey(aKey);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue.BSFixedStringCS_operator_assign(result->value);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESForm_BGSLocalizedString

// @f4 0x14015a6c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString {
// BSTScatterTableEntry<TESForm*, BGSLocalizedString>: one slot of the hash table.
struct TESFormBGSLocalizedStringEntry {
    void* key;
    void* value;
    TESFormBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys TESForm* and values BGSLocalizedString: the counts of a hash table.
struct TESFormBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFormBGSLocalizedStringEntry* BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString(TESFormBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFormBGSLocalizedStringEntry* TESFormBGSLocalizedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString(TESFormBGSLocalizedStringEntry* apTable)
{
    TESFormBGSLocalizedStringEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString

// @f4 0x14015a720  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESForm_Hash_TESFullName(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x14015a7b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString {
void BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESForm_BGSLocalizedString

// @f4 0x14015a7c0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_QKey(void* self) { return self; }

// @f4 0x14015a7d0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESForm_BGSLocalizedString(void* self) { return self; }

// @f4 0x14015a7e0  bscore/BSTScatterTable.h:163
extern uint32_t BSTScatterTableKernel_deadbeef_TESForm_BGSLocalizedString;

// Returns the address of a static data block (first word 0xDEADBEEF).
uint32_t* BSTScatterTableKernel_QTerminatorAddr_TESForm_BGSLocalizedString()
{
    return &BSTScatterTableKernel_deadbeef_TESForm_BGSLocalizedString;
}

// @f4 0x14015a7f0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESForm_BGSLocalizedString_QValue

// @f4 0x14015a800  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESForm_BGSLocalizedString {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESForm_BGSLocalizedString(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESForm_BGSLocalizedString

// @f4 0x14015a810  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(unsigned char* table)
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
                BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14015a920  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESForm_BGSLocalizedString {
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
void BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESForm_BGSLocalizedString(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESForm_BGSLocalizedString

// @f4 0x14015a970  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESForm_BGSLocalizedString {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESForm_BGSLocalizedString(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESForm_BGSLocalizedString

// @f4 0x14015a990  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESForm_BGSLocalizedString {
struct StringEntry;
struct InternedString;
struct StringErasePolicy {};

struct StringTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringEntry* chainEnd;
    void* allocator;
    StringEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_TESForm_BGSLocalizedString(InternedString* const& key);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(StringTable* table, StringEntry* entries, uint32_t hash,
                   InternedString* const& key, StringErasePolicy* policy);

bool StringTable::BSTScatterTableBase_RemoveImpl_TESForm_BGSLocalizedString(InternedString* const& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uintptr_t>(aKey), 0);
    StringErasePolicy policy;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESForm_BGSLocalizedString(this, entries, hash, aKey, &policy);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESForm_BGSLocalizedString

// @f4 0x14015a9f0  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESForm_BGSLocalizedString(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x14015ab40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLocalizedString_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESForm_BGSLocalizedString_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESForm_BGSLocalizedString_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESForm_BGSLocalizedString(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESForm_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x1429ac150  shared/formcomponents/TESFullName.cpp:36
extern uint8_t atexit_SparseFullNameMap;
void* atexit_atonexit(void*);

void* init_SparseFullNameMap(void) {
    return atexit_atonexit(&atexit_SparseFullNameMap);
}

// @f4 0x142b57d70
namespace ns_atexit_SparseFullNameMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SparseFullNameMap_at_8;
void BSTScatterTableBase_dtor_TESForm_BGSLocalizedString(void *object);

void atexit_SparseFullNameMap() { BSTScatterTableBase_dtor_TESForm_BGSLocalizedString(&SparseFullNameMap_at_8); }
}   // namespace ns_atexit_SparseFullNameMap
