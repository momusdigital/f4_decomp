// Functions of bsanimation/AnimationStanceDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/BSAnimationDBData.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/HashMap.h"
#include "shared/IBSTCreator.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/HashEntry.h"
#include "shared/RefCountedObject.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "BSTSingletonSDM.h"
#include "BSTSingletonImplicit.h"
#include "types/IAnimationStanceData.h"
#include "types/AnimationStanceDataSingletonDBData.h"

// @f4 0x1416ab540  bsanimation/AnimationStanceDataSingleton.cpp:191
namespace ns_AnimationStanceDataSingleton_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void AnimationStanceDataSingleton_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton)
        BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = AnimationStanceDataHelperSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton);
}
}   // namespace ns_AnimationStanceDataSingleton_InitSDM

// @f4 0x1416ab570  bsanimation/AnimationStanceDataSingleton.cpp:197
namespace ns_AnimationStanceDataSingleton_KillSDM {
extern char* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern char BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData;

void BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global. Name unknown.
void AnimationStanceDataSingleton_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton) {
        BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton + 0x10, &BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData, true);
        BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = 0;
    }
}
}   // namespace ns_AnimationStanceDataSingleton_KillSDM

// @f4 0x1416ab5b0  bsanimation/AnimationStanceDataSingleton.cpp:203
namespace ns_AnimationStanceDataSingleton_GetStanceDataTypeName {
extern char AnimationStanceDBDataNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingleton_GetStanceDataTypeName() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingleton_GetStanceDataTypeName() const
{
    return &AnimationStanceDBDataNameSC;
}
}   // namespace ns_AnimationStanceDataSingleton_GetStanceDataTypeName

// @f4 0x1416ab5c0  bsanimation/AnimationStanceDataSingleton.cpp:211
// Returns the string "Meshes\\AnimTextData\\AnimationStanceData".  src: STRING "Meshes\\AnimTextData\\AnimationStanceData"
const char* GetMeshesAnimTextDataAnimationStanceDataPath()
{
    return "Meshes\\AnimTextData\\AnimationStanceData";
}

// @f4 0x1416ab5d0  bsanimation/AnimationStanceDataSingleton.cpp:222
namespace ns_AnimationStanceDataSingleton_GetStanceDataForSubgraph {
struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;

void AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(Manager* manager, void* first, void* second);

// Forwards both arguments to the global manager.
void AnimationStanceDataSingleton_GetStanceDataForSubgraph(void* arIdentifierC, void* arspStanceData)
{
    AnimationStanceDataHelperSingleton_GetStanceDataForSubgraph(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton, arIdentifierC, arspStanceData);
}
}   // namespace ns_AnimationStanceDataSingleton_GetStanceDataForSubgraph

// @f4 0x1416ab5f0  bsanimation/AnimationStanceDataSingleton.cpp:231
namespace ns_AnimationStanceDataSingleton_QueueStanceDataForSubgraph {
struct FixedStringBuffer260 {
    char m_o00[0x108];
    const char* m_o108;
    uint32_t m_o110;
    uint32_t m_o114;
};

extern char str_empty;
extern uint8_t AnimationStanceDBDataNameSC;
extern int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(FixedStringBuffer260*, const char*, ...);
extern void FilePathUtilities_Join(const char*, const char*, FixedStringBuffer260*);
extern void* BShkbHkxDB_QueuedHandles_AddRequest(void*, const char*, uint32_t, void*);

void* AnimationStanceDataSingleton_QueueStanceDataForSubgraph(uint64_t* arIdentifierC, void* arQueuedHandles) {
    FixedStringBuffer260 identifierFilename;
    identifierFilename.m_o108 = nullptr;
    identifierFilename.m_o110 = 0;

    FixedStringBuffer260 filePath;
    filePath.m_o108 = nullptr;
    filePath.m_o110 = 0;

    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&identifierFilename, "%llu.txt", *arIdentifierC);
    const char* s1 = identifierFilename.m_o108 ? identifierFilename.m_o108 : &str_empty;
    FilePathUtilities_Join("Meshes\\AnimTextData\\AnimationStanceData", s1, &filePath);
    const char* s2 = filePath.m_o108 ? filePath.m_o108 : &str_empty;
    return BShkbHkxDB_QueuedHandles_AddRequest(arQueuedHandles, s2, 0, &AnimationStanceDBDataNameSC);
}
}   // namespace ns_AnimationStanceDataSingleton_QueueStanceDataForSubgraph

// @f4 0x1416ab6b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationStanceDataSingleton_lambda_b422edfd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AnimationStanceDataSingleton_lambda_b422edfd_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AnimationStanceDataSingleton_lambda_b422edfd_operator_call

// @f4 0x1416ab740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationStanceDataSingleton_lambda_3b9aff89_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationStanceDataSingleton_lambda_3b9aff89_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationStanceDataSingleton_lambda_3b9aff89_operator_call

// @f4 0x1416ab790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationStanceDataSingleton_lambda_3b9aff89_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationStanceDataSingleton_lambda_3b9aff89_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationStanceDataSingleton_lambda_3b9aff89_helper_func_cdecl

// @f4 0x1416ab7f0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier {
struct IAnimationStanceData {
    virtual ~IAnimationStanceData();
    volatile long refCount;
};

struct SmartPtr {
    IAnimationStanceData* ptr;

    __forceinline ~SmartPtr() {
        IAnimationStanceData* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }

    __forceinline SmartPtr& operator=(const SmartPtr& o) {
        IAnimationStanceData* np = o.ptr;
        IAnimationStanceData* old = ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    SmartPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x1416ab7f0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier

// @f4 0x1416ab950  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton {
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

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton

// @f4 0x1416ab9c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SubgraphIdentifier_IAnimationStanceData_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_SubgraphIdentifier_IAnimationStanceData_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_SubgraphIdentifier_IAnimationStanceData_NoOpPreviousValueFunctor

// @f4 0x1416aba30  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton {
// BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData();

    long uiRefCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->uiRefCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<IAnimationStanceData> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<IAnimationStanceData>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(Entry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                 CountedPointer<IAnimationStanceData>& aValue) const
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[auiHashValue & (capacity - 1)];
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
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton

// @f4 0x1416abad0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;
};

// One slot of a hash table with a plain key and a reference-counted value.
struct HashEntry
{
    uint64_t key;         // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// Hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(HashTable* table, HashEntryVisitor aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
            }
            ++entry;
        }
        if (abFreeMemory) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData

// @f4 0x1416abbc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_IAnimationStanceData_4 {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void BSFixedString_dtor(SlotEntry* entry);

void BSTScatterTableBase_KillTable_IAnimationStanceData_4(SlotTable* table, SlotCallback aFunctor, bool abFreeMemory)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    aFunctor(entry, entry->field_8);
                    entry->payload = 0;
                    BSFixedString_dtor(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_IAnimationStanceData_4

// @f4 0x1416abc60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton {
struct IAnimationStanceData {
    virtual ~IAnimationStanceData();
    volatile long refCount;
};

struct Ptr {
    IAnimationStanceData* ptr;

    __forceinline Ptr& operator=(const Ptr& other) {
        IAnimationStanceData* old = ptr;
        IAnimationStanceData* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    Ptr(const Ptr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry {
    uint64_t key;
    Ptr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const Ptr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const Ptr* value);
};

// src: PC_PDB_2019 0x1416abc60
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const Ptr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton

// @f4 0x1416abe30  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_AnimationStanceDataSingleton(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData(table);
    }
}

// @f4 0x1416abec0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_AnimationStanceDataSingletonDBData {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_AnimationStanceDataSingletonDBData[];
extern const void* const AutoRegisterCreator_vftable_AnimationStanceDataSingletonDBData[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_AnimationStanceDataSingletonDBData(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_AnimationStanceDataSingletonDBData(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_AnimationStanceDataSingletonDBData;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_AnimationStanceDataSingletonDBData;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_AnimationStanceDataSingletonDBData

// @f4 0x1416abf10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_AnimationStanceDataSingletonDBData {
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
    bool BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSFixedString& key, IBSTCreator<BSAnimationDBData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData >, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAnimationDBData>* creator = this;
    BSTSingletonImplicit_QInstance_BSAnimationDBData()->creators.BSTScatterTableBase_SetAtImpl_BSAnimationDBData(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_AnimationStanceDataSingletonDBData

// @f4 0x1416ac220  bsanimation/AnimationStanceDataSingleton.cpp:32
namespace ns_AnimationStanceDataHelperSingleton_ctor {
class IAnimationStanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P> class BSTSmartPointer {
public:
    T* pPtr;
};

template<class T, class A, unsigned N> class BSTObjectArena : public A {
public:
    struct Page {
        T Items[N]; // element storage for one arena page
        Page* pNext;
    };

    struct Iterator {
        Iterator(char* pos, Page* page) : pPos(pos), pPage(page) {}
        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        bool operator!=(const Iterator& other) const { return pPos != other.pPos; }
        Iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= reinterpret_cast<char*>(pPage->Items + N)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<char*>(pPage->Items);
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Iterator end() const
    {
        char* pos = pCurrAddPos;
        if (pCurr && pos >= reinterpret_cast<char*>(pCurr->Items + N) && pCurr->pNext)
            pos = reinterpret_cast<char*>(pCurr->pNext->Items);
        return Iterator(pos, 0);
    }

    BSTObjectArena() throw() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() throw();
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> StanceArena;
namespace AnimationSystemUtils {
    void RetrieveStanceInfoSubgraphsWithFiles(StanceArena&) throw();
}
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, uint64_t, unsigned int) throw();
}

extern unsigned char BSTScatterTableKernel_deadbeef_SubgraphIdentifier_IAnimationStanceData;
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K> struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& key) const throw() {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key.ulIdentifier, 0);
        return crc;
    }
};
template<class E> struct BSTScatterTableHeapAllocator {};
template<class K, class V, template<class, class> class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K,V,S> Entry;
    typedef A Allocator;
    typedef H Hash;
};
template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::Hash {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned int,
        const typename Traits::Key&, const typename Traits::Value&, F&) throw();
    BSTScatterTableKernel() throw() : uiSize(0), uiFree(0), uiLastFree(0),
        pTerminator(reinterpret_cast<typename Traits::Entry*>(&BSTScatterTableKernel_deadbeef_SubgraphIdentifier_IAnimationStanceData)) {}
    unsigned int uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};
template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
public:
    BSTScatterTableBase() throw() : pTable(0) {}
    void SetAtImpl(const typename Traits::Key& key, const typename Traits::Value& value) throw() {
        NoOpPreviousValueFunctor previous;
        const unsigned int hash = this->Hash::operator()(key);
        while (!this->SetAt(pTable, hash, key, value, previous))
            Rehash();
    }
private:
    void Rehash() throw();
    typename Traits::Entry* pTable;
};
template<class K, class V> struct BSTDefaultScatterTable {
    typedef BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,BSTScatterTableHeapAllocator<Entry>,8> > Table;
};
template<class K,class V, template<class,class> class T> struct BSTHashMapTraits {};
template<class K,class V, template<class,class> class T> class BSTHashMap :
    public BSTHashMapTraits<K,V,T>, public T<K,V>::Table {};

class BSReadWriteLock {
public:
    BSReadWriteLock() throw();
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread; // inferred name
    volatile unsigned int uiLockCount; // inferred name
};

class AnimationStanceDataHelperSingleton;
extern AnimationStanceDataHelperSingleton* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() throw() { BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = static_cast<T*>(this); }
};

class AnimationStanceDataHelperSingleton :
    public BSTSingletonSDM<AnimationStanceDataHelperSingleton,BSTSingletonSDMOpStaticBuffer> {
public:
    AnimationStanceDataHelperSingleton() throw();
private:
    typedef BSTSmartPointer<IAnimationStanceData,BSTSmartPointerIntrusiveRefCount> StancePtr;
    BSTHashMap<SubgraphIdentifier,StancePtr,BSTDefaultScatterTable> StanceDataMap;
    BSReadWriteLock InternalsLock;
};

// src: PC_PDB_2019 0x1416ac220
AnimationStanceDataHelperSingleton::AnimationStanceDataHelperSingleton() throw()
{
    StanceArena StanceInfoSubgraphsWithFileA;
    AnimationSystemUtils::RetrieveStanceInfoSubgraphsWithFiles(StanceInfoSubgraphsWithFileA);
    BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> lock(InternalsLock);
    StanceArena::Iterator it = StanceInfoSubgraphsWithFileA.begin();
    StanceArena::Iterator end = StanceInfoSubgraphsWithFileA.end();
    StancePtr empty;
    if (it != end) {
        empty.pPtr = 0;
        do {
            StanceDataMap.SetAtImpl(*it, empty);
            ++it;
        } while (it != end);
    }
}
}   // namespace ns_AnimationStanceDataHelperSingleton_ctor

// @f4 0x1416ac420  bsanimation/AnimationStanceDataSingleton.cpp:133
namespace ns_AnimationStanceDataSingletonDBData_ctor {
extern void* AnimationStanceDataSingletonDBData_vftable[];
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* apThis);

void** AnimationStanceDataSingletonDBData_ctor(void** apThis)
{
	*apThis = AnimationStanceDataSingletonDBData_vftable;
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(apThis + 1);
	return apThis;
}
}   // namespace ns_AnimationStanceDataSingletonDBData_ctor

// @f4 0x1416ac530  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IAnimationStanceData {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t unk08;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_IAnimationStanceData_4(Entry* entry, uint64_t* out);

struct Map {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[25];
    Entry* items;

    void BSTScatterTableBase_dtor_IAnimationStanceData();
};

void Map::BSTScatterTableBase_dtor_IAnimationStanceData() {
    Entry* cur = items;
    if (cur != nullptr) {
        uint32_t n = count;
        if (n != 0) {
            do {
                --n;
                if (cur->ptr10 != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_IAnimationStanceData_4(cur, &cur->unk08);
                    cur->ptr10 = nullptr;
                    cur->key.~BSFixedString();
                }
                ++cur;
            } while (n != 0);
        }
        count = 0;
        unk08 = 0;
        items = nullptr;
        unk0c = 0;
    } else {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_IAnimationStanceData

// @f4 0x1416ac6d0  bsanimation/AnimationStanceDataSingleton.cpp:43
namespace ns_AnimationStanceDataHelperSingleton_dtor {
extern uint8_t BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;

void BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(void* arg0, void* arg1, bool arg2);

void AnimationStanceDataHelperSingleton_dtor(uint8_t* object)
{
    BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(object + 0x10, &BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address, true);
    BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = 0;
}
}   // namespace ns_AnimationStanceDataHelperSingleton_dtor

// @f4 0x1416ac700  bsanimation/AnimationStanceDataSingleton.cpp:135
namespace ns_AnimationStanceDataSingletonDBData_dtor {
// The base animation database object.  src: RTTI (base of the class, placeholder name binds the destructor)
class _BSAnimationDBData_dtor
{
public:
    virtual ~_BSAnimationDBData_dtor();
};

// The singleton stance database.  src: RTTI (class key)
class AnimationStanceDataSingletonDBData : public _BSAnimationDBData_dtor
{
public:
    virtual ~AnimationStanceDataSingletonDBData();

    void* m_pUnk008;  // 0x08
};

// The global stance database registry.  src: reasoned name
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;

// Removes a registered stance database entry.  src: reasoned name
extern "C" void AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(void* pRegistry, void** ppEntry);

AnimationStanceDataSingletonDBData::~AnimationStanceDataSingletonDBData()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton != NULL && m_pUnk008 != NULL)
        AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton, &m_pUnk008);
}
}   // namespace ns_AnimationStanceDataSingletonDBData_dtor

// @f4 0x1416ac750  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_SubgraphIdentifier {
struct IAnimationStanceData {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

extern "C" bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_SubgraphIdentifier(void** slot, void* unused, void** arValue)
{
    void** target = *reinterpret_cast<void***>(slot);
    IAnimationStanceData* incoming = *reinterpret_cast<IAnimationStanceData**>(arValue);
    IAnimationStanceData* current = *reinterpret_cast<IAnimationStanceData**>(target);
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *target = incoming;
        if (current != nullptr) {
            long prev = _InterlockedExchangeAdd(&current->refCount, -1) - 1;
            if (prev == 0) {
                current->Release(1);
            }
        }
    }
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_SubgraphIdentifier

// @f4 0x1416ac790
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_AnimationStanceDataSingletonDBData {

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    static void operator delete(void* block) { MemoryManager_Deallocate(&MemoryManager::GetSingleton(), block, false); }

    void* AutoRegisterCreator_scalar_deleting_dtor_AnimationStanceDataSingletonDBData(uint32_t flags);
};

// The deleting destructor (vtable slot 0) of AutoRegisterCreator<AnimationStanceDataSingletonDBData, ...>, written
// out by hand: the derived destructor is empty, so only the base class part remains.
template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterCreator_scalar_deleting_dtor_AnimationStanceDataSingletonDBData(uint32_t flags)
{
    this->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_AnimationStanceDataSingletonDBData

// @f4 0x1416ac7e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_AnimationStanceDataSingletonDBData {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_AnimationStanceDataSingletonDBData(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_dtor_AnimationStanceDataSingletonDBData(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_AnimationStanceDataSingletonDBData

// @f4 0x1416ac830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_AnimationStanceDataSingletonDBData {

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
//   BSTDerivedCreator<AnimationStanceDataSingletonDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_AnimationStanceDataSingletonDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_AnimationStanceDataSingletonDBData

// @f4 0x1416ac880
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_IAnimationStanceData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct IAnimationStanceData
{
    virtual ~IAnimationStanceData() throw();
    long uiRefCount;
};

struct ObjectHandle
{
    IAnimationStanceData* object;

    ~ObjectHandle() throw()
    {
        IAnimationStanceData* current = object;
        if (current && !_InterlockedDecrement(&current->uiRefCount))
            delete current;
    }
};

struct ObjectOwner
{
    const void* dispatch;
    ObjectHandle object;
    void* context;

    ~ObjectOwner() throw()
    {
        context = 0;
    }

    ObjectOwner* BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_IAnimationStanceData(uint32_t flags);
};

ObjectOwner* ObjectOwner::BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_IAnimationStanceData(uint32_t flags)
{
    this->ObjectOwner::~ObjectOwner();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SubgraphIdentifier_IAnimationStanceData

// @f4 0x1416ac900
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_IAnimationStanceData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_IAnimationStanceData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_IAnimationStanceData

// @f4 0x1416ac960
namespace ns_AnimationStanceDataHelperSingleton_scalar_deleting_dtor {
struct AnimationStanceDataHelperSingleton;

struct AnimationStanceDataHelperSingleton
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
void* BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceDataHelperSingleton_scalar_deleting_dtor(AnimationStanceDataHelperSingleton* apArg1, int apArg2)
{
    BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(&apArg1->m10, BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData, 1);
    BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = 0;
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
}   // namespace ns_AnimationStanceDataHelperSingleton_scalar_deleting_dtor

// @f4 0x1416ac9d0
namespace ns_AnimationStanceDataSingletonDBData_scalar_deleting_dtor {
struct AnimationStanceDataSingletonDBData;

struct AnimationStanceDataSingletonDBData
{
    void* m0; // +0x0
    void* IdentifierForData; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char AnimationStanceDataSingletonDBData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
void* BSAnimationDBData_dtor(void*);
void* AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceDataSingletonDBData_scalar_deleting_dtor(AnimationStanceDataSingletonDBData* apArg1, int apArg2)
{
    apArg1->m0 = AnimationStanceDataSingletonDBData_vftable;
    if (BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton != 0 && apArg1->IdentifierForData != 0)
    {
        AnimationStanceDataHelperSingleton_RemoveStanceDataForSubgraph(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton, &apArg1->IdentifierForData);
    }
    BSAnimationDBData_dtor(apArg1);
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
}   // namespace ns_AnimationStanceDataSingletonDBData_scalar_deleting_dtor

// @f4 0x1416acb80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_IAnimationStanceData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_IAnimationStanceData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_IAnimationStanceData

// @f4 0x1416acc00  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_BSFixedString_IAnimationStanceData_4_Create {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IAnimationStanceData();
FactoryCreator* BSTFactoryManager_GetFactory_IAnimationStanceData(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IAnimationStanceData(BSTSingletonImplicit_QInstance_IAnimationStanceData(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IAnimationStanceData_4_Create

// @f4 0x1416acc40  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_AnimationStanceDataSingletonDBData {
struct Result1;

struct Member8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	Member8_Result1 k8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* AnimationStanceDataSingletonDBData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*);

Result1* BSTDerivedCreator_Create_AnimationStanceDataSingletonDBData()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->pVtable = AnimationStanceDataSingletonDBData_vftable;
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(&r1->k8);
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_Create_AnimationStanceDataSingletonDBData

// @f4 0x1416accc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_IAnimationStanceData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_IAnimationStanceData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_IAnimationStanceData

// @f4 0x1416acd10  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_AnimationStanceDataSingletonDBData(void*, BSAnimationDBData* product)
{
    delete product;
}
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1416acd30  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_Destroy {
extern uint8_t BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;

void BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(void* arg0, void* arg1, bool arg2);

void BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_Destroy(uint8_t* apPtr)
{
    BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(apPtr + 0x10, &BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address, true);
    BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_Destroy

// @f4 0x1416acda0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SubgraphIdentifier {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SubgraphIdentifier(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SubgraphIdentifier

// @f4 0x1416ace10  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton_2

// @f4 0x1416ace70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceDataSingleton_2

// @f4 0x1416aced0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_IAnimationStanceData {
struct Resource;
struct ResourceRef {
    Resource* resource;
};

struct ResourceEntry {
    uint64_t key;
    ResourceRef value;
    ResourceEntry* next;
};

struct ResourceMap {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ResourceEntry* endOfChain;
    void* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(ResourceEntry* bucketArray, uint32_t hash,
                       const uint64_t& key, ResourceRef* output);
    bool BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_IAnimationStanceData(const uint64_t& key, ResourceRef* output);
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t value, uint32_t seed);

bool ResourceMap::BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_IAnimationStanceData(const uint64_t& aKey, ResourceRef* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return BSTScatterTableKernel_GetAt_AnimationStanceDataSingleton(entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_IAnimationStanceData

// @f4 0x1416acf30  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IAnimationStanceData_4 {
// BSTScatterTableBase_GetAtImpl_IAnimationStanceData_4: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 8 entries (field names after CommonLibF4); a private stand-in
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

    bool BSTScatterTableBase_GetAtImpl_IAnimationStanceData_4(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0xc0];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_IAnimationStanceData_4(const uint64_t& aKey, uint64_t& aValue) const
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
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IAnimationStanceData_4

// @f4 0x1416acfd0  bsanimation/AnimationStanceDataSingleton.cpp:144
namespace ns_AnimationStanceDataSingletonDBData_GetDBDataTypeImpl {
extern char AnimationStanceDBDataNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceDataSingletonDBData_GetDBDataTypeImpl() const
{
    return &AnimationStanceDBDataNameSC;
}
}   // namespace ns_AnimationStanceDataSingletonDBData_GetDBDataTypeImpl

// @f4 0x1416acfe0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IAnimationStanceData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0xc0];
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
}   // namespace ns_BSTFactoryManager_GetFactory_IAnimationStanceData

// @f4 0x1416ad070  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData

// @f4 0x1416ad1e0  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_AnimationStanceDataHelperSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton)
        BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = AnimationStanceDataHelperSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton);
}

// @f4 0x1416ad210  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationStanceDataHelperSingleton {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton;
Singleton* AnimationStanceDataHelperSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AnimationStanceDataHelperSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton)
        BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = AnimationStanceDataHelperSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationStanceDataHelperSingleton

// @f4 0x1416ad260  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationStanceDataHelperSingleton {
extern char* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern char BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address;

void BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(void* list, void* callback, bool flag);

// src: reasoned; unregisters the global object callback (+0x10 list) and clears the global (a second copy). Name unknown.
void BSTSingletonSDM_KillSDM_AnimationStanceDataHelperSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton) {
        BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton + 0x10, &BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address, true);
        BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationStanceDataHelperSingleton

// @f4 0x1416ad2a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationStanceDataHelperSingleton {
struct Holder
{
    char pad[0x10];
    char member[8];
};

extern Holder* BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern char BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address;

void BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(void* member, void* arg, bool flag);

void BSTSingletonSDMBase_KillSDM_AnimationStanceDataHelperSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton)
    {
        BSTScatterTableBase_KillTable_SubgraphIdentifier_IAnimationStanceData(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton->member, &BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData_address, true);
        BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationStanceDataHelperSingleton

// @f4 0x1416ad2e0  bsanimation/AnimationStanceDataSingleton.cpp:152
namespace ns_AnimationStanceDataSingletonDBData_LoadImpl {
// ---------------------------------------------------------------------------
// Types used by the animation stance data loading code.
// ---------------------------------------------------------------------------

namespace BSStringPool {
	struct Entry;
}

// A string with its own fixed-size buffer.  src: PDB 1.10.155
template <unsigned short N>
class BSStaticStringT
{
public:
	char pMemberString[N];
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

// A node of the animation graph; the value that names a subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
	SubgraphIdentifier(unsigned __int64 aulIdentifier);

	unsigned __int64 ulIdentifier;
};

namespace BSResource {
	class Stream;
}

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155
template <class T, template <class> class RefPolicy>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// src: PDB 1.10.155
class NiBinaryStream
{
public:
	void* pVtbl;
	unsigned __int64 m_uiAbsoluteCurrentPos;
};

// A stream over a resource file; its storage sits at 0x10.  src: PDB 1.10.155
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
	BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
	void* pBuffer;
	unsigned __int64 uiStreamPos;
	int eLastError;
};


class AnimationBoneTransformData;
class NiAVObject;

// src: PDB 1.10.155
class IAnimationStanceData : public BSIntrusiveRefCounted
{
public:
	virtual ~IAnimationStanceData();
	virtual void AddNodeLocationData(unsigned int auiNodeIndex, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(unsigned int auiNodeIndex, const void* apLocationPoint, const AnimationBoneTransformData* apTransformData);
	virtual void AddFireLocationData(const void* apTransformData, unsigned int auiNodeIndex, const void* apLocationPoint, const void* apLocationPoint2);
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apRoot, void* apOut);
	virtual void GenerateFireLocationDataArray(unsigned int auiNodeIndex, const NiAVObject* apRoot, const void* apLocationPoint, void* apOut);
	virtual const BSFixedString* GetType();
	virtual bool LoadBinary(NiBinaryStream* apStream);
};


// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableDefaultKVStorage
{
	KeyT Key;
	ValueT Value;
};

// src: PDB 1.10.155
template <class KeyT, class ValueT>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<KeyT, ValueT>
{
	BSTScatterTableEntry* pNext;
};

// The open-addressing table that backs a static hash map.  src: PDB 1.10.155
template <class EntryT>
struct BSTScatterTableKernel
{
	unsigned char pAllocatorStorage[0xc];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	EntryT* pTerminator;
	unsigned char pTableStorage[0xc0];
	EntryT* pTable;
};


// src: PDB 1.10.155
template <class KeyT, class ValueT, unsigned int N, template <class> class SingletonPolicy>
class BSTFactoryManager : public BSTSingletonImplicit<BSTFactoryManager<KeyT, ValueT, N, SingletonPolicy> >
{
public:
	typedef BSTScatterTableEntry<KeyT, ValueT*> TableEntry;

	BSTScatterTableKernel<TableEntry> Factories;
};

// src: PDB 1.10.155
class AnimationStanceDataHelperSingleton
{
public:
	bool AddStanceDataForSubgraph(const SubgraphIdentifier& arIdentifier, const BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount>& arStanceData);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> AnimationStanceDataFactoryManager;
typedef AnimationStanceDataFactoryManager::TableEntry AnimationStanceDataFactoryEntry;


// src: PDB 1.10.155
struct AnimationStanceDataSingletonDBData : BSAnimationDBData
{
private:
	virtual bool LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream);  // vtable slot 2

public:
	SubgraphIdentifier IdentifierForData;
};

// ---------------------------------------------------------------------------
// External routines and data.  The constructors and destructors below keep the
// names the executable binds them to; the two objects they build are released
// by explicit calls, so the function carries no exception cleanup for them.
// ---------------------------------------------------------------------------

void BSResourceNiBinaryStream_ctor_BSTSmartPointer(BSResourceNiBinaryStream* apStream, const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abTakeOwnership, bool abSync);
void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* apStream);
void BSFixedString_ctor(BSFixedString* apString);   // BSFixedString::BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apString);   // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void SaveLoadBinaryHelpers_LoadFixedString(BSResourceNiBinaryStream& arStream, BSFixedString& arString);  // SaveLoadBinaryHelpers  // src: PDB 1.10.155

namespace BSCRC32 {
	void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aullData, unsigned int auiLen);
}

namespace FilePathUtilities {
	bool SplitPath(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
	bool SplitExt(const char* apPath, BSStaticStringT<260>& arFileName, BSStaticStringT<260>& arExtension);
}

extern "C" {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton;
extern const char str_empty[];
extern unsigned __int64 (*imp_strtoui64)(const char* apString, char** appEnd, int aiRadix);
}

// The lookup of the factory table: the entry whose key matches, or null.
inline AnimationStanceDataFactoryEntry* FindStanceDataFactory(const BSTScatterTableKernel<AnimationStanceDataFactoryEntry>& arTable, unsigned int auiCRC, const BSFixedString& arKey)
{
	if (arTable.pTable == nullptr)
	{
		return nullptr;
	}

	AnimationStanceDataFactoryEntry* pEntry = &arTable.pTable[auiCRC & (arTable.uiSize - 1)];
	if (pEntry == nullptr || pEntry->pNext == nullptr)
	{
		return nullptr;
	}

	for (; pEntry->Key.pData != arKey.pData; pEntry = pEntry->pNext)
	{
		AnimationStanceDataFactoryEntry* pNext = pEntry->pNext;
		if (pNext == nullptr || pNext == arTable.pTerminator)
		{
			return nullptr;
		}
	}

	return pEntry;
}

// ---------------------------------------------------------------------------
// AnimationStanceDataSingletonDBData::LoadImpl
// ---------------------------------------------------------------------------

// src: PC_PDB_2019 0x1416ad2e0
bool AnimationStanceDataSingletonDBData::LoadImpl(const char* apAssetName, BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream)
{
	bool result = false;

	BSResourceNiBinaryStream stanceDataFile;
	BSResourceNiBinaryStream_ctor_BSTSmartPointer(&stanceDataFile, arpStream, true, false);

	BSFixedString stanceDataType;
	BSFixedString_ctor(&stanceDataType);
	SaveLoadBinaryHelpers_LoadFixedString(stanceDataFile, stanceDataType);

	IAnimationStanceData* pStanceData = nullptr;

	AnimationStanceDataFactoryManager* pFactoryManager = &AnimationStanceDataFactoryManager::QInstance();

	unsigned int aiCRC;
	BSCRC32::GenerateCRC(aiCRC, reinterpret_cast<unsigned __int64>(stanceDataType.pData), 0);

	AnimationStanceDataFactoryEntry* pEntry = nullptr;
	if (pFactoryManager->Factories.pTable != nullptr)
	{
		AnimationStanceDataFactoryEntry* pCursor = &pFactoryManager->Factories.pTable[aiCRC & (pFactoryManager->Factories.uiSize - 1)];
		if (pCursor != nullptr && pCursor->pNext != nullptr)
		{
			while (pCursor->Key.pData != stanceDataType.pData)
			{
				pCursor = pCursor->pNext;
				if (pCursor != nullptr && pCursor != pFactoryManager->Factories.pTerminator) continue;
				pCursor = nullptr;
				break;
			}
			pEntry = pCursor;
		}
	}

	if (pEntry != nullptr)
	{
		IBSTCreator<IAnimationStanceData>* pCreator = pEntry->Value;
		if (pCreator != nullptr)
		{
			pStanceData = pCreator->Create();
		}
	}

	BSTSmartPointer<IAnimationStanceData, BSTSmartPointerIntrusiveRefCount> spstanceData;
	spstanceData.pPtr = pStanceData;

	if (pStanceData != nullptr)
	{
		_InterlockedIncrement(&pStanceData->uiRefCount);

		if (pStanceData->LoadBinary(&stanceDataFile))
		{
			BSStaticStringT<260> identifier;
			BSStaticStringT<260> unusedPath;
			BSStaticStringT<260> unusedExt;

			unusedPath.pString = nullptr;
			unusedPath.sLen = 0;
			unusedPath.sMaxLen = 0;
			identifier.pString = nullptr;
			identifier.sLen = 0;
			identifier.sMaxLen = 0;
			unusedExt.pString = nullptr;
			unusedExt.sLen = 0;
			unusedExt.sMaxLen = 0;

			FilePathUtilities::SplitPath(apAssetName, unusedPath, identifier);

			const char* pIdentifier = identifier.pString != nullptr ? identifier.pString : str_empty;
			FilePathUtilities::SplitExt(pIdentifier, identifier, unusedExt);

			const char* pNumber = identifier.pString != nullptr ? identifier.pString : str_empty;
			unsigned __int64 uiIdentifier = imp_strtoui64(pNumber, nullptr, 10);

			this->IdentifierForData = SubgraphIdentifier(uiIdentifier);

			AnimationStanceDataHelperSingleton* pHelper = reinterpret_cast<AnimationStanceDataHelperSingleton*>(BSTSingletonSDMBase_pinstanceS_AnimationStanceDataHelperSingleton);
			result = pHelper->AddStanceDataForSubgraph(this->IdentifierForData, spstanceData);
		}

		if (_InterlockedDecrement(&pStanceData->uiRefCount) == 0)
		{
			delete pStanceData;
		}
	}

	BSFixedString_dtor(&stanceDataType);
	BSResourceNiBinaryStream_dtor(&stanceDataFile);

	return result;
}
}   // namespace ns_AnimationStanceDataSingletonDBData_LoadImpl

// @f4 0x1416ad4e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_IAnimationStanceData

// @f4 0x1416ad4f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_IAnimationStanceData_4 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IAnimationStanceData_4()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IAnimationStanceData_4

// @f4 0x1416ad500  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationStanceDataHelperSingleton;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_AnimationStanceDataHelperSingleton_QBuffer

// @f4 0x1416ad510  bscore/bsthashmap.h:216
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_IAnimationStanceData(void*);

void BSTHashMapBase_QContainsKey_IAnimationStanceData(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_IAnimationStanceData(&apArg1->m8);
}

// @f4 0x1416ad520  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_IAnimationStanceData {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_IAnimationStanceData(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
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
}   // namespace ns_BSTScatterTableKernel_QContainsKey_IAnimationStanceData

// @f4 0x1416ad590  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_IAnimationStanceData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);


struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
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

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_IAnimationStanceData

// @f4 0x1416ad630  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_IAnimationStanceData {
// src: PC_PDB_2019 0x1416ad630
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IAnimationStanceData>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IAnimationStanceData_4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IAnimationStanceData_4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAnimationStanceData>, 4, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_IAnimationStanceData;
extern uint32_t BSTSingletonImplicit_local_static_guard_IAnimationStanceData;
extern FactoryInstance BSTSingletonImplicit_instance_IAnimationStanceData;
void atexit_BSTSingletonImplicit_instance_IAnimationStanceData();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IAnimationStanceData;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IAnimationStanceData, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_IAnimationStanceData;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IAnimationStanceData & 1))
    {
        BSTSingletonImplicit_local_static_guard_IAnimationStanceData |= 1;
        new (&BSTSingletonImplicit_instance_IAnimationStanceData) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_IAnimationStanceData);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IAnimationStanceData = 2;
    }
    return BSTSingletonImplicit_instance_IAnimationStanceData;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_IAnimationStanceData

// @f4 0x1416ad7e0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData

// @f4 0x1416ad8f0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_SubgraphIdentifier {
// BSTHashMapBase_RemoveAt_SubgraphIdentifier: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_SubgraphIdentifier(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_SubgraphIdentifier(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_SubgraphIdentifier

// @f4 0x1416ad950  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_SubgraphIdentifier {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_SubgraphIdentifier(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_SubgraphIdentifier

// @f4 0x1416ad980  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier {
struct BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier_Table {
    uint8_t base[0x20];
    void* entries;
};

struct BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier_Hash {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier_Hash* result, uint64_t key, int seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier(BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier(BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier_Table* table, const uint64_t* aKey, uint64_t value)
{
    BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier_Hash hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint64_t pending = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_SubgraphIdentifier(table, table->entries, hash.value, aKey, &pending);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_SubgraphIdentifier

// @f4 0x1416ada80  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SubgraphIdentifier_IAnimationStanceData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton_2

// @f4 0x1416adbd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_AnimationStanceDataSingleton_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_AnimationStanceDataSingleton_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationStanceDataSingleton(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SubgraphIdentifier_IAnimationStanceData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AnimationStanceDataSingleton_2

// @f4 0x142ae0a70  bsanimation/AnimationStanceDataSingleton.cpp:25
namespace ns_init_AnimationStanceDBDataNameSC {
class BSFixedString;
extern BSFixedString AnimationStanceDBDataNameSC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationStanceDBDataNameSC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "AnimationStanceDBData" string literal.
void InitializeAnimationStanceDBDataFixedString()
{
    BSFixedString_ctor_char(&AnimationStanceDBDataNameSC, "AnimationStanceDBData");
    atexit_atonexit(atexit_AnimationStanceDBDataNameSC);
}
}   // namespace ns_init_AnimationStanceDBDataNameSC

// @f4 0x142ae0aa0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationStanceDataSingleton {
extern float DEG_1_AnimationStanceDataSingleton;
extern float DEG_15_AnimationStanceDataSingleton;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationStanceDataSingleton()
{
    DEG_15_AnimationStanceDataSingleton = DEG_1_AnimationStanceDataSingleton * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationStanceDataSingleton

// @f4 0x142ae0ac0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationStanceDataSingleton {
extern float DEG_TO_RAD_AnimationStanceDataSingleton;
extern float DEG_1_AnimationStanceDataSingleton;

void init_DEG_1_AnimationStanceDataSingleton()
{
    DEG_1_AnimationStanceDataSingleton = DEG_TO_RAD_AnimationStanceDataSingleton;
}
}   // namespace ns_init_DEG_1_AnimationStanceDataSingleton

// @f4 0x142ae0ae0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationStanceDataSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationStanceDataSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationStanceDataSingleton, 0);
}

// @f4 0x142ae0af0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_AnimationStanceDataSingleton;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationStanceDataSingleton = DEG_15_AnimationStanceDataSingleton;
}

// @f4 0x142ae0b10  bsanimation/AnimationStanceDataSingleton.cpp:185
namespace ns_init_registerAnimationStanceDataSingletonDBData {
extern unsigned char atexit_registerAnimationStanceDataSingletonDBData[];
extern unsigned char AutoRegisterCreator_vftable_AnimationStanceDataSingletonDBData[];
extern unsigned char registerAnimationStanceDataSingletonDBData[];
extern unsigned char AnimationStanceDBDataNameSC[];
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BSAnimationDBData();
void BSTScatterTableBase_Rehash_BSAnimationDBData(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

void init_registerAnimationStanceDataSingletonDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 bSAnimationDBData;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char bShkbHkxDB;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char bShkbHkxDB2;
        char v_lh0;
        v1003 = (__int64)((__int64)registerAnimationStanceDataSingletonDBData);
        v_lh2 = (__int64)(v1003);
        bSAnimationDBData = (__int64)BSTSingletonImplicit_QInstance_BSAnimationDBData();
        v1017 = (__int64)((__int64)(*(__int64*)AnimationStanceDBDataNameSC));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(bSAnimationDBData + (__int64)8);
        BSCRC32_GenerateCRC_uint64((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)AnimationStanceDBDataNameSC);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        bShkbHkxDB = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (bShkbHkxDB == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BSAnimationDBData((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)AnimationStanceDBDataNameSC);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                bShkbHkxDB2 = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (bShkbHkxDB2 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_AnimationStanceDataSingletonDBData);
    __int64 v1088 = (__int64)((__int64)atexit_registerAnimationStanceDataSingletonDBData);
    *(__int64*)registerAnimationStanceDataSingletonDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerAnimationStanceDataSingletonDBData

// @f4 0x142bfc680
namespace ns_atexit_AnimationStanceDBDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDBDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_AnimationStanceDBDataNameSC() { BSFixedString_dtor(&AnimationStanceDBDataNameSC); }
}   // namespace ns_atexit_AnimationStanceDBDataNameSC

// @f4 0x142bfc690
namespace ns_atexit_BSTSingletonImplicit_instance_IAnimationStanceData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_AnimationStanceDataSingleton;
void BSTScatterTableBase_dtor_IAnimationStanceData(void *object);

void atexit_BSTSingletonImplicit_instance_IAnimationStanceData() { BSTScatterTableBase_dtor_IAnimationStanceData(&instance_at_8_AnimationStanceDataSingleton); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IAnimationStanceData

// @f4 0x142bfc6a0
namespace ns_atexit_registerAnimationStanceDataSingletonDBData {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSAnimationDBData_vftable;
extern void* registerAnimationStanceDataSingletonDBData;

void atexit_registerAnimationStanceDataSingletonDBData()
{
    registerAnimationStanceDataSingletonDBData = &IBSTCreator_BSAnimationDBData_vftable;
}
}   // namespace ns_atexit_registerAnimationStanceDataSingletonDBData
