// Functions of bspathfinding/MovementArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/FixedStr.h"
#include "MemoryManager.h"
#include "shared/ScatterEntry.h"

// @f4 0x14253a2b0  bspathfinding/MovementArbiter.cpp:23
namespace ns_MovementArbiter_ctor {
// The state of no movement.  src: modding community (Buffout 4 PDB)
class NullMovementState {
public:
    // BSTSingletonImplicit<NullMovementState>::QInstance  // src: modding community (Buffout 4 PDB)
    static NullMovementState* BSTSingletonImplicit_NullMovementState_QInstance();
};

// A reference count kept in the object.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// Chooses the movement to use.  src: modding community (Buffout 4 PDB)
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    MovementArbiter();
    virtual ~MovementArbiter();

    NullMovementState* state;  // src: reasoned
};

// Starts in the null movement state.  src: modding community (Buffout 4 PDB)
MovementArbiter::MovementArbiter() : state(NullMovementState::BSTSingletonImplicit_NullMovementState_QInstance())
{
}
}   // namespace ns_MovementArbiter_ctor

// @f4 0x14253a2f0  bspathfinding/MovementArbiter.cpp:29
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char MovementArbiter_vftable[];
}

void MovementArbiter_dtor(void* self)
{
    *(void**)self = MovementArbiter_vftable;
}

// @f4 0x14253a310  bspathfinding/MovementArbiter.cpp:36
namespace ns_MovementArbiter_RegisterWithController {
class MovementArbiter;

void MovementArbiter_RegisterWithController(MovementArbiter*)
{
}
}   // namespace ns_MovementArbiter_RegisterWithController

// @f4 0x14253a320  bspathfinding/MovementArbiter.cpp:67
namespace ns_MovementArbiter_GetDebugRenderingInterface {
class MovementHandlerArbiter;

int MovementArbiter_GetDebugRenderingInterface(const MovementHandlerArbiter*)
{
    return 0;
}
}   // namespace ns_MovementArbiter_GetDebugRenderingInterface

// @f4 0x14253a330  bspathfinding/MovementArbiter.cpp:41
class MovementPostUpdateArbiter;

void MovementArbiter_Activate(MovementPostUpdateArbiter*)
{
}

// @f4 0x14253a340  bspathfinding/MovementArbiter.cpp:47
class MovementPathManagerArbiter;

void MovementArbiter_Init(MovementPathManagerArbiter*)
{
}

// @f4 0x14253a350  bspathfinding/MovementArbiter.cpp:52
namespace ns_MovementArbiter_Kill {
class MovementHandlerArbiter;

void MovementArbiter_Kill(MovementHandlerArbiter*)
{
}
}   // namespace ns_MovementArbiter_Kill

// @f4 0x14253a360  bspathfinding/MovementArbiter.cpp:57
namespace ns_MovementArbiter_Deactivate {
class MovementHandlerArbiter;

void MovementArbiter_Deactivate(MovementHandlerArbiter*)
{
}
}   // namespace ns_MovementArbiter_Deactivate

// @f4 0x14253a370  bspathfinding/MovementArbiter.cpp:62
class MovementArbiter;

void MovementArbiter_UnregisterWithController(MovementArbiter*)
{
}

// @f4 0x14253a380  bspathfinding/MovementArbiter.cpp:74
namespace ns_MovementArbiter_SaveGame {
class MovementArbiter;

void MovementArbiter_SaveGame(MovementArbiter*)
{
}
}   // namespace ns_MovementArbiter_SaveGame

// @f4 0x14253a390  bspathfinding/MovementArbiter.cpp:81
namespace ns_MovementArbiter_LoadGame {
class MovementArbiter;

void MovementArbiter_LoadGame(MovementArbiter*)
{
}
}   // namespace ns_MovementArbiter_LoadGame

// @f4 0x14253a3a0  bspathfinding/MovementArbiter.cpp:89
namespace ns_MovementArbiter_AddAgent {
class MovementPostUpdateArbiter;

bool MovementArbiter_AddAgent(const MovementPostUpdateArbiter*)
{
    return false;
}
}   // namespace ns_MovementArbiter_AddAgent

// @f4 0x14253a3b0  bspathfinding/MovementArbiter.cpp:98
class MovementPostUpdateArbiter;

bool MovementArbiter_RemoveAgent(const MovementPostUpdateArbiter*)
{
    return false;
}

// @f4 0x14253a3c0  bspathfinding/MovementArbiter.cpp:105
namespace ns_MovementArbiter_RemoveAllAgents {
class MovementPostUpdateArbiter;

void MovementArbiter_RemoveAllAgents(MovementPostUpdateArbiter*)
{
}
}   // namespace ns_MovementArbiter_RemoveAllAgents

// @f4 0x14253a3d0  bspathfinding/MovementArbiter.cpp:128
namespace ns_MovementArbiter_RegisterSaveType {
extern int32_t kRegisteredTypes_uiLastFree_MovementArbiter;
extern uint32_t S4_MovementArbiter;
extern uint8_t BSTScatterTableKernel_deadbeef_uchar_6[];
extern char kRegisteredTypes_at_8_MovementArbiter[];
extern void* kRegisteredTypes_uiSize_MovementArbiter;
extern void* __restrict kRegisteredTypes_pTerminator_MovementArbiter;
extern void* __restrict kRegisteredTypes_pTable_MovementArbiter;
void* BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2(void*, void*, void*) throw();
void* atexit_atonexit(void (*)(), void*);
void atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes();

void MovementArbiter_RegisterSaveType(unsigned char aucSaveType, void* asArbiterType)
{
    if ((S4_MovementArbiter & 0x1) == 0)
    {
        kRegisteredTypes_uiSize_MovementArbiter = 0;
        kRegisteredTypes_uiLastFree_MovementArbiter = 0;
        S4_MovementArbiter = S4_MovementArbiter | 1u;
        kRegisteredTypes_pTerminator_MovementArbiter = BSTScatterTableKernel_deadbeef_uchar_6;
        kRegisteredTypes_pTable_MovementArbiter = 0;
        atexit_atonexit(atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes, asArbiterType);
    }
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2(kRegisteredTypes_at_8_MovementArbiter, &aucSaveType, asArbiterType);
}
}   // namespace ns_MovementArbiter_RegisterSaveType

// @f4 0x14253a440  bspathfinding/MovementArbiter.cpp:142
namespace ns_MovementArbiter_GetTypeFromSaveType {
extern int32_t kRegisteredTypes_uiLastFree_MovementArbiter;
extern uint32_t S4_MovementArbiter;
extern uint8_t BSTScatterTableKernel_deadbeef_uchar_6[];
extern char kRegisteredTypes_at_8_MovementArbiter[];
extern void* kRegisteredTypes_uiSize_MovementArbiter;
extern void* __restrict kRegisteredTypes_pTerminator_MovementArbiter;
extern void* __restrict kRegisteredTypes_pTable_MovementArbiter;
void* BSTScatterTableBase_GetAtImpl_uchar_6(void*, void*, void*) throw();
void* atexit_atonexit(void (*)(), void*);
void atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes();

void MovementArbiter_GetTypeFromSaveType(unsigned char aucSaveType, void* arsArbiterType)
{
    if ((S4_MovementArbiter & 0x1) == 0)
    {
        kRegisteredTypes_uiSize_MovementArbiter = 0;
        kRegisteredTypes_uiLastFree_MovementArbiter = 0;
        S4_MovementArbiter = S4_MovementArbiter | 1u;
        kRegisteredTypes_pTerminator_MovementArbiter = BSTScatterTableKernel_deadbeef_uchar_6;
        kRegisteredTypes_pTable_MovementArbiter = 0;
        atexit_atonexit(atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes, arsArbiterType);
    }
    BSTScatterTableBase_GetAtImpl_uchar_6(kRegisteredTypes_at_8_MovementArbiter, &aucSaveType, arsArbiterType);
}
}   // namespace ns_MovementArbiter_GetTypeFromSaveType

// @f4 0x14253a4b0  bspathfinding/MovementArbiter.cpp:117
extern uint32_t S4_MovementArbiter;
extern uint64_t kRegisteredTypes_uiSize_MovementArbiter;
extern uint32_t kRegisteredTypes_uiLastFree_MovementArbiter;
extern uint64_t kRegisteredTypes_pTable_MovementArbiter;
extern void* kRegisteredTypes_pTerminator_MovementArbiter;
extern uint8_t kRegisteredTypes_MovementArbiter;
extern uint8_t BSTScatterTableKernel_deadbeef_uchar_6;
extern uint8_t atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes_address;

void atexit_atonexit(void* arg);

void* QRegisteredArbiterTypesMap()
{
    if ((S4_MovementArbiter & 1) == 0)
    {
        kRegisteredTypes_uiSize_MovementArbiter = 0;
        kRegisteredTypes_uiLastFree_MovementArbiter = 0;
        kRegisteredTypes_pTable_MovementArbiter = 0;
        S4_MovementArbiter |= 1;
        kRegisteredTypes_pTerminator_MovementArbiter = &BSTScatterTableKernel_deadbeef_uchar_6;
        atexit_atonexit(&atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes_address);
    }
    return &kRegisteredTypes_MovementArbiter;
}

// @f4 0x14253a510  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter {
struct HashEntry
{
    uint8_t key;
    uint8_t unknown001[7];
    uint8_t unknown008;
    uint8_t unknown009[7];
    HashEntry* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashEntry* endEntry;
};

void BSFixedString_operator_assign(void* context, void* value);

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint8_t* aKey, void* aValue)
{
    HashEntry* found = NULL;
    if (apTable != NULL)
    {
        uint32_t index = (table->capacity - 1) & auiHashValue;
        HashEntry* entry = &apTable[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint8_t wanted = *aKey;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        BSFixedString_operator_assign(aValue, &found->unknown008);
    return matched;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter

// @f4 0x14253a580  bscore/BSTScatterTable.h:962
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0xc8];
    void* unk_d8;
};

struct Elem {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BSTScatterTableBase_KillTable_uchar_6(Cls* self, void (*callback)(void*, void*), uint8_t flag)
{
    void* rdi = self->unk_d8;
    if (rdi != nullptr) {
        uint32_t esi = self->unk04;
        if (esi != 0) {
            Elem* rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            do {
                --esi;
                if (rbx->unk08 != nullptr) {
                    callback(rdi, rbx);
                    rbx->unk08 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
                rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (esi != 0);
        }
        if (flag != 0) {
            self->unk04 = 0;
            self->unk_d8 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}

// @f4 0x14253a630  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
void BSFixedString_operator_assign(FixedStr* dst, const FixedStr* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_uchar_6(ScatterEntry* dst, ScatterEntry* next, const uint8_t* key, const FixedStr* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uchar_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry {
    uint8_t key;
    FixedStr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint8_t& newKey, const FixedStr& newValue) {
        key = newKey; BSFixedString_ctor_2(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint8_t* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x14253a630
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint8_t* aKey, const FixedStr* aValue) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uchar_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, &entry->key, 1, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uchar_6(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uchar_6(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter

// @f4 0x14253a7a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter {
void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t length, uint32_t seed);

__forceinline uint32_t CalcHash(const void* key) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 1, 0);
    return hash;
}

struct NameTable {
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(void* entries, uint32_t hash, const void* key, void* value, void* inserted);
    void BSTScatterTableBase_Rehash_uchar_6();
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(const void* key, void* value, void* inserted);

    uint8_t unk00[0xd8];
    void* entries;
};

// Inserts key, growing the table until it fits.
void NameTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(const void* aKey, void* aValue, void* arPreviousValue) {
    uint32_t hash = CalcHash(aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_uchar_6();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter

// @f4 0x14253a950  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uchar_6 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    void* key;           // 00
    BSFixedString name;  // 08
    void* value;         // 10
};

struct Table {
    uint32_t unk00;
    uint32_t count;      // 04
    uint32_t used;       // 08
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    Entry* entries;      // d8
};

void BSTScatterTableKernel_NoOpFunctor_uchar_6(Entry* entry, BSFixedString* name) throw();

void BSTScatterTableBase_dtor_uchar_6(Table* self)
{
    Entry* e = self->entries;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->value) {
                    BSTScatterTableKernel_NoOpFunctor_uchar_6(e, &e->name);
                    e->value = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        self->count = 0;
        self->used = 0;
        self->entries = 0;
        self->unk0c = 0;
    } else {
        self->count = 0;
        self->used = 0;
        self->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uchar_6

// @f4 0x14253aa40
namespace ns_MovementArbiter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MovementArbiter, vtable slot 0 is its scalar deleting destructor)
class MovementArbiter
{
public:
	virtual ~MovementArbiter() {}

	void* MovementArbiter_scalar_deleting_dtor(unsigned int flags);
};

void* MovementArbiter::MovementArbiter_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementArbiter::~MovementArbiter();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementArbiter_scalar_deleting_dtor

// @f4 0x14253ab20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2 {
struct Entry {
    uint8_t key;
    uint8_t unk01[0x0F];
    Entry* next;
};

struct Table {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Entry* sentinel;
};

Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2(Table* self, Entry* apTable, uint32_t aHashValue, const uint8_t& aKey) {
    Entry* found = nullptr;
    if (apTable) {
        Entry* e = &apTable[(self->capacity - 1) & aHashValue];
        if (e && e->next != nullptr) {
            do {
                if (e->key == aKey) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2

// @f4 0x14253ab80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uchar_6 {
struct InternedStringValue { const char* value; };
struct ByteStringMapEntry {
    uint8_t key;
    InternedStringValue value;
    ByteStringMapEntry* next;
};

struct ByteStringMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ByteStringMapEntry* sentinel;
    ByteStringMapEntry inlineEntries[8];
    ByteStringMapEntry* entries;
    bool FindString(const uint8_t& key, InternedStringValue& output) const;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, const void* bytes, uint32_t length, uint32_t seed);
extern InternedStringValue& BSFixedString_operator_assign(InternedStringValue* destination, const InternedStringValue* source);

// src: reasoned name; hashes a byte key and copies its interned string when present.
bool ByteStringMap::FindString(const uint8_t& aKey, InternedStringValue& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, &aKey, 1, 0);
    ByteStringMapEntry* result = 0;
    if (entries) {
        ByteStringMapEntry* entry = entries + ((capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        BSFixedString_operator_assign(&aValue, &result->value);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uchar_6

// @f4 0x14253ac30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uchar_6 {
// BSTScatterTableEntry<uchar, BSFixedString>: one slot of the hash table.
struct UcharBSFixedStringEntry {
    uint8_t key;
    void* value;
    UcharBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uchar and values BSFixedString: the counts of a hash table.
struct UcharBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UcharBSFixedStringEntry* BSTScatterTableKernel_GetNewEntry_uchar_6(UcharBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UcharBSFixedStringEntry* UcharBSFixedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_uchar_6(UcharBSFixedStringEntry* apTable)
{
    UcharBSFixedStringEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uchar_6

// @f4 0x14253ad00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uchar_6 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uchar_6()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uchar_6

// @f4 0x14253ad10  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uchar {
extern char BSTScatterTableKernel_deadbeef_uchar_6;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_uchar() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_uchar() const
{
    return &BSTScatterTableKernel_deadbeef_uchar_6;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uchar

// @f4 0x14253ad20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uchar_6 {
void BSCRC32_GenerateCRC(uint32_t* result, void* argument, uint32_t a, uint32_t b);

struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t used;
};

struct InlineEntries
{
    Entry entries[8];
};

struct Header
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t limit;
    uint64_t pad10;
};

struct Table : public Header, public InlineEntries
{
    Entry* data;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2(Table* table, Entry* data, uint32_t hash, Entry* entry);

void BSTScatterTableBase_Rehash_uchar_6(Table* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry* oldData = table->data;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    InlineEntries* storage = table;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->data = storage->entries;
    table->limit = newCapacity;
    if (storage && newCapacity)
    {
        Entry* entry = storage->entries;
        uint32_t remainingNew = newCapacity;
        do
        {
            entry->used = 0;
            ++entry;
        } while (--remainingNew);
    }
    if (oldData && oldCapacity)
    {
        int32_t remaining = oldCapacity;
        do
        {
            --remaining;
            if (oldData->used)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, oldData, 1, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2(table, table->data, hash, oldData);
            }
            ++oldData;
        } while (remaining);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uchar_6

// @f4 0x14253ade0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2 {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uchar_6(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_uchar_6(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket, 0x1, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2

// @f4 0x14253af40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* argument, uint32_t a, uint32_t b);

struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t used;
};

struct Table
{
    uint32_t pad0;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t limit;
    uint64_t pad10;
    Entry entries[8];
    Entry* data;          // 0xd8
};

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(Table* table, Entry* data, uint32_t hash, const uint8_t* key,
                   const uint64_t* value, bool* found);
void BSTScatterTableBase_Rehash_uchar_6(Table* table);

// Inserts (key, value), growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2(Table* table, const uint8_t* aKey, const uint64_t* aValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC(&hashValue, aKey, 1, 0);
    uint32_t hash = hashValue;
    bool found;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter(table, table->data, hash, aKey, aValue, &found))
        BSTScatterTableBase_Rehash_uchar_6(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uchar_BSFixedString_MovementArbiter_2

// @f4 0x142c032c0
namespace ns_atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kRegisteredTypes_at_8_MovementArbiter;
void BSTScatterTableBase_dtor_uchar_6(void *object);

void atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes() { BSTScatterTableBase_dtor_uchar_6(&kRegisteredTypes_at_8_MovementArbiter); }
}   // namespace ns_atexit_anonymous_namespace_QRegisteredArbiterTypesMap_kRegisteredTypes
