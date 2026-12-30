// Functions of game/ai/animation/ActorEventSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "shared/FactoryCreator.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/IBSTCreator.h"
#include "shared/KeyReference.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/NoOpFunctor.h"
#include "shared/RefCountedObject.h"
#include "shared/FixedStr.h"
#include "shared/RefCounted.h"
#include "shared/InternedString.h"
#include "shared/Resource.h"
#include "BSTSingletonImplicit.h"
#include "enums/BSContainer.h"

// @f4 0x140f646f0  game/ai/animation/ActorEventSystem.cpp:116
extern "C" void LoadResponseDefinition_ActorAnimationResponseDictionaryLookup(__int64, __int64);

void ResponseDefinitionMissPolicy_OnMiss(__int64 self, __int64 arsIdentifier, __int64 arspReturnedObject)
{

    {
      __int64 v1002;

      {
        __int64 v_lh3;
        v1002 = (__int64)((__int64)&v_lh3);
      }
      LoadResponseDefinition_ActorAnimationResponseDictionaryLookup((__int64)((((__int64)(arsIdentifier)))), (__int64)(v1002));
    }
    return;
}

// @f4 0x140f64710  game/ai/animation/ActorEventSystem.cpp:125
namespace ns_PreloadResponsesInitializationPolicy_Initialize {
struct Response
{
    virtual ~Response();
    volatile long refCount;
    long DecRefCount() throw()
    {
        return _InterlockedDecrement(&refCount);
    }
};

struct ResponsePtr
{
    ResponsePtr() throw() : ptr(0) {}
    ~ResponsePtr() throw()
    {
        if (ptr && ptr->DecRefCount() == 0)
            delete ptr;
    }
    Response* ptr;
};


void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t initial) throw();

inline uint32_t HashKey(const uint64_t& key) throw()
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, key, 0);
    return crc;
}

struct ScatterTable
{
    uint8_t data[0x20];
    void* entries;

    __declspec(noalias) bool BSTScatterTableKernel_SetAt_Actor_2(void* apEntries, uint32_t hash, const uint64_t& key, const ResponsePtr& value, NoOpFunctor& functor) throw();
    void BSTScatterTableBase_Rehash_BSResponse() throw();

    bool Insert(const uint64_t& key, const ResponsePtr& value) throw()
    {
        uint32_t hash = HashKey(key);
        NoOpFunctor functor;
        while (!BSTScatterTableKernel_SetAt_Actor_2(entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash_BSResponse();
        return true;
    }
};

struct MapBase
{
    virtual ~MapBase();
};

struct MapObject : MapBase, ScatterTable
{
};

struct MapLookup
{
    MapObject* map;
};

extern uint64_t FixedStrings_strActorResponse;
extern uint64_t FixedStrings_strPlayerResponse;

__declspec(noalias) bool LoadResponseDefinition_MapResponseLookup(const uint64_t& name, const MapLookup& lookup, ResponsePtr& response) throw();

struct Policy
{
    void Initialize(MapObject& arMapToInitialize) throw();
};

// src: PC_PDB_2019 0x140f64710
void Policy::Initialize(MapObject& arMapToInitialize) throw()
{
    MapLookup mapLookup;
    mapLookup.map = &arMapToInitialize;
    ResponsePtr sploadedResponse;

    if (LoadResponseDefinition_MapResponseLookup(FixedStrings_strActorResponse, mapLookup, sploadedResponse))
        arMapToInitialize.Insert(FixedStrings_strActorResponse, sploadedResponse);

    if (LoadResponseDefinition_MapResponseLookup(FixedStrings_strPlayerResponse, mapLookup, sploadedResponse))
        arMapToInitialize.Insert(FixedStrings_strPlayerResponse, sploadedResponse);
}
}   // namespace ns_PreloadResponsesInitializationPolicy_Initialize

// @f4 0x140f648c0  game/ai/animation/ActorEventSystem.cpp:141
namespace ns_HandlerCreationMissPolicy_OnMiss {
// HandlerCreationMissPolicy_OnMiss: creates an object of the given kind through its registered creator and
// stores it in the output pointer; returns whether an object was produced.

struct CreatedObject
{
    virtual void DeleteThis(unsigned int a_flags);

    long refCount;
};

struct CreatedPtr
{
    CreatedPtr& operator=(CreatedObject* a_rhs)
    {
        CreatedObject* old = ptr;
        if (a_rhs != old) {
            if (a_rhs) {
                _InterlockedIncrement(&a_rhs->refCount);
            }
            ptr = a_rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    CreatedObject* ptr;
};

class ObjectCreator
{
public:
    virtual void Unk_00();
    virtual CreatedObject* Create();
};

struct CreatorRegistry
{
    ObjectCreator* BSTFactoryManager_GetFactory_IHandlerFunctor(void* a_kind);
};

struct ObjectFactory
{
    bool HandlerCreationMissPolicy_OnMiss(void* a_kind, CreatedPtr* a_out);
    CreatorRegistry* BSTSingletonImplicit_QInstance_IHandlerFunctor();
};

bool ObjectFactory::HandlerCreationMissPolicy_OnMiss(void* arsIdentifier, CreatedPtr* arspReturnedObject)
{
    CreatedObject* created = 0;
    ObjectCreator* creator = BSTSingletonImplicit_QInstance_IHandlerFunctor()->BSTFactoryManager_GetFactory_IHandlerFunctor(arsIdentifier);
    if (creator) {
        created = creator->Create();
    }
    *arspReturnedObject = created;
    return arspReturnedObject->ptr != 0;
}
}   // namespace ns_HandlerCreationMissPolicy_OnMiss

// @f4 0x140f64960  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_IHandlerFunctor {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void BSCRC32_GenerateCRC_uint64(HashKey* hash, uint64_t key, uint32_t flags);
bool BSTScatterTableKernel_SetAt_ActorEventSystem(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    BSCRC32_GenerateCRC_uint64(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!BSTScatterTableKernel_SetAt_ActorEventSystem(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(state);
        } while (!BSTScatterTableKernel_SetAt_ActorEventSystem(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void BSTScatterTableBase_ForEachImpl_IHandlerFunctor(HashTable* table, VisitOwner** aFunctor) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*aFunctor)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_IHandlerFunctor

// @f4 0x140f64a80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_ActorEventSystem {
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

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_ActorEventSystem(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_ActorEventSystem

// @f4 0x140f64af0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_IHandlerFunctor_256 {
// BSTScatterTableBase_KillTable_IHandlerFunctor_256: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable_IHandlerFunctor_256(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x1808];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_IHandlerFunctor_256(EntryCallback aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                aFunctor(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (abFreeMemory)
        {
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
}   // namespace ns_BSTScatterTableBase_KillTable_IHandlerFunctor_256

// @f4 0x140f64b90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_IHandlerFunctor_Actor {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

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

    ~RefCountedPtr()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// String-keyed hash table of reference-counted objects.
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
void BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(HashTable* table, HashEntryVisitor aFunctor, bool abFreeMemory)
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
                entry->key.~BSFixedString();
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
}   // namespace ns_BSTScatterTableBase_KillTable_IHandlerFunctor_Actor

// @f4 0x140f65af0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ActorEventSystem {

extern "C" void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);

struct RefObj {
    virtual ~RefObj();
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        RefObj* old = ptr;
        RefObj* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_Actor(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_Actor(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140f65af0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const SmartPtr* aValue) {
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
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_Actor(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_Actor(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_Actor(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ActorEventSystem

// @f4 0x140f65ca0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ActorEventSystem {
void BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_ActorEventSystem(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_ActorEventSystem(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ActorEventSystem(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ActorEventSystem

// @f4 0x140f65d30  bsanimation/bsresponse.h:51
namespace ns_BSResponse_ctor {
extern char BSResponse_vftable;


struct Object {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10[8];
    uint8_t unk18[0x28];
    RefCounted* unk40;
};

void BSTScatterTableBase_ctor_IHandlerFunctor(void* dest, uint32_t count);
void BSTScatterTableBase_ForEachImpl_IHandlerFunctor(void* source, void** out);

Object* BSResponse_ctor(Object* self, uint8_t* armResponse, RefCounted** arspBackup)
{
    uint8_t* src = armResponse + 8;
    self->unk08 = 0;
    self->vtable = &BSResponse_vftable;
    uint32_t count = *(uint32_t*)(src + 4) - *(uint32_t*)(src + 8);
    uint8_t* dest = (uint8_t*)self + 0x10;
    BSTScatterTableBase_ctor_IHandlerFunctor(dest + 8, count);
    void* local = dest;
    BSTScatterTableBase_ForEachImpl_IHandlerFunctor(src, &local);
    RefCounted* r = *arspBackup;
    self->unk40 = r;
    r = *arspBackup;
    if (r)
        _InterlockedIncrement(&r->refCount);
    return self;
}
}   // namespace ns_BSResponse_ctor

// @f4 0x140f65dc0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_ctor_IHandlerFunctor {
void BSTScatterTableBase_ctor_IHandlerFunctor(void* apThis);

void* BSTDefaultScatterTable_ctor_IHandlerFunctor(void* apThis)
{
	BSTScatterTableBase_ctor_IHandlerFunctor(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_IHandlerFunctor

// @f4 0x140f65e40  bscore/bsthashmap.h:457
namespace ns_BSTHashMap_ctor_IHandlerFunctor {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor_IHandlerFunctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl_IHandlerFunctor(void* detail, Context* context);

Object* BSTHashMap_ctor_IHandlerFunctor(Object* object, Source* aRhs)
{
    SourceDetail* detail = &aRhs->unknown008;
    BSTScatterTableBase_ctor_IHandlerFunctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl_IHandlerFunctor(detail, &context);
    return object;
}
}   // namespace ns_BSTHashMap_ctor_IHandlerFunctor

// @f4 0x140f65ec0  bscore/bsthashmap.inl:16
namespace ns_BSTHashMapBase_ctor_IHandlerFunctor {
// A slot of the scatter table (key + value + chain link); only its addresses
// are handled here.
struct BSTScatterTableEntry;

// Scatter table that backs a BSTHashMap, subobject at offset 8 of the map.
struct BSTScatterTableBase
{
    uint32_t m_lock;                  // +0x00
    uint32_t uiSize;                  // +0x04  slots in the table
    uint32_t uiFree;                  // +0x08  slots still unused
    uint32_t m_good;                  // +0x0C
    uint64_t m_sentinel;              // +0x10
    uint64_t m_reserved;              // +0x18
    BSTScatterTableEntry* m_entries;  // +0x20
};

// BSTHashMapBase<BSFixedString, BSTSmartPointer<IHandlerFunctor<...>>>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    uint64_t m_reserved;          // +0x00
    BSTScatterTableBase m_table;  // +0x08
};

// Copy functor: the source table applies it to every stored entry, copying the
// entry into the map it points at.
struct CopyKV
{
    BSTHashMapBase* pMap;
};

// Builds the empty table for aCopy->uiSize - aCopy->uiFree slots.
void BSTScatterTableBase_ctor_IHandlerFunctor(BSTScatterTableBase* aTable, uint32_t aCount);
// Copies every entry of aSource into aCopy->pMap.
void BSTScatterTableBase_ForEachImpl_IHandlerFunctor(BSTScatterTableBase* aSource, const CopyKV* aCopy);

// BSTHashMapBase copy constructor  // src: PDB 1.10.155
BSTHashMapBase* BSTHashMapBase_ctor_IHandlerFunctor(BSTHashMapBase* aThis, const BSTHashMapBase* aRhs)
{
    BSTScatterTableBase* src = const_cast<BSTScatterTableBase*>(&aRhs->m_table);
    BSTScatterTableBase_ctor_IHandlerFunctor(&aThis->m_table, src->uiSize - src->uiFree);

    CopyKV copy;
    copy.pMap = aThis;
    BSTScatterTableBase_ForEachImpl_IHandlerFunctor(src, &copy);
    return aThis;
}
}   // namespace ns_BSTHashMapBase_ctor_IHandlerFunctor

// @f4 0x140f65f40  bscore/BSTScatterTable.h:1593
void BSTScatterTableBase_ctor_IHandlerFunctor(void* apThis);

void* BSTScatterTable_ctor_IHandlerFunctor(void* apThis)
{
	BSTScatterTableBase_ctor_IHandlerFunctor(apThis);
	return apThis;
}

// @f4 0x140f65fa0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_IHandlerFunctor {
extern char BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_IHandlerFunctor(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_IHandlerFunctor_Actor;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_IHandlerFunctor

// @f4 0x140f660a0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};


struct NamedRef
{
    NamedRef(const BSFixedString& n, RefCounted* const* source);

    BSFixedString name;             // 0x00
    RefCounted* object;   // 0x08
};

NamedRef::NamedRef(const BSFixedString& aKey, RefCounted* const* aValue) : name(aKey)
{
    object = *aValue;
    RefCounted* p = *aValue;
    if (p)
        _InterlockedIncrement(&p->refCount);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount

// @f4 0x140f660e0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSTScatterTableEntry_ctor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount(uint64_t self, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2(self, aKey);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(aValue);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(aValue);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x10) = apNext;
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value4)->value);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount

// @f4 0x140f66280  bsanimation/bsresponse.h:54
namespace ns_BSResponse_dtor {
struct ResponseAction;
struct ResponseEntry;
struct ResponseKey;

struct ActionDispatch
{
    ResponseAction* (*destroy)(ResponseAction* action, uint32_t flags);
};

struct ResponseAction
{
    const ActionDispatch* dispatch;
    volatile long references;
};

struct ResponseTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResponseEntry* chainEnd;
    void* allocator;
    ResponseEntry* entries;
};

struct ActorResponse
{
    const void* dispatch;
    void* owner;
    void* filters;
    ResponseTable responses;
    ResponseAction* defaultAction;
};

extern const char BSResponse_vftable;
extern const char DoNothingUnhandledPolicy_BSFixedString_vftable;

void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor(ResponseKey* key, ResponseAction** action);
void BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(ResponseTable* table, void (*onRemove)(ResponseKey*, ResponseAction**), bool releaseStorage);

void BSResponse_dtor(ActorResponse* response)
{
    response->dispatch = &BSResponse_vftable;
    ResponseAction* action = response->defaultAction;
    if (action && !_InterlockedDecrement(&action->references))
        action->dispatch->destroy(action, 1);

    BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(&response->responses, BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor, true);
    response->dispatch = &DoNothingUnhandledPolicy_BSFixedString_vftable;
}
}   // namespace ns_BSResponse_dtor

// @f4 0x140f66370  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_IHandlerFunctor {

struct ResourceEntry
{
    InternedString key;
    Resource* value;
    ResourceEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_256(InternedString* key, Resource** value);
void BSFixedString_dtor(InternedString* key);

struct ResourceTable
{
    struct Counts
    {
        uint32_t capacity;
        uint32_t freeSlots;
    };

    uint32_t hashSeed;
    Counts counts;
    uint32_t freeHint;
    ResourceEntry* chainEnd;
    ResourceEntry inlineEntries[256];
    ResourceEntry* entries;

    void BSTScatterTableBase_dtor_IHandlerFunctor();
};

void ResourceTable::BSTScatterTableBase_dtor_IHandlerFunctor()
{
    ResourceEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = counts.capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_256(&entry->key, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }
        counts.capacity = 0;
        counts.freeSlots = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.capacity = 0;
        counts.freeSlots = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_IHandlerFunctor

// @f4 0x140f66430
namespace ns_BSTScatterTableDefaultKVStorage_dtor_IHandlerFunctor {
uint64_t BSFixedString_dtor(uint64_t);
class DispatchInterface_20 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSTScatterTableDefaultKVStorage_dtor_IHandlerFunctor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return BSFixedString_dtor(self);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return BSFixedString_dtor(self);
    }
    reinterpret_cast<DispatchInterface_20*>(value1)->Invoke(1);
    return BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_IHandlerFunctor

// @f4 0x140f66470  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_IHandlerFunctor {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x8];
    RefCounted* refCounted;
    uint64_t unknown010;
};

void BSFixedString_dtor(Owner* object);

void BSTScatterTableEntry_dtor_IHandlerFunctor(Owner* object)
{
    object->unknown010 = 0;
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown000(1);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableEntry_dtor_IHandlerFunctor

// @f4 0x140f66530  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSResponse_ActorEventSystem {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_BSResponse_ActorEventSystem(RefCounted** apThis, RefCounted* apRhs)
{
	RefCounted* pOld = *apThis;
	if (apRhs != pOld)
	{
		if (apRhs)
			_InterlockedIncrement(&apRhs->iRefCount);
		*apThis = apRhs;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSResponse_ActorEventSystem

// @f4 0x140f66570  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_IHandlerFunctor_ActorEventSystem {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_IHandlerFunctor_ActorEventSystem(RefCounted** apThis, RefCounted* apRhs)
{
	RefCounted* pOld = *apThis;
	if (apRhs != pOld)
	{
		if (apRhs)
			_InterlockedIncrement(&apRhs->iRefCount);
		*apThis = apRhs;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_IHandlerFunctor_ActorEventSystem

// @f4 0x140f66610  bscore/bsthashmap.h:435
namespace ns_BSTHashMapBase_CopyKV_operator_call_IHandlerFunctor {
void BSTScatterTableBase_SetAtImpl_ActorEventSystem_2(void*);

int BSTHashMapBase_CopyKV_operator_call_IHandlerFunctor(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_ActorEventSystem_2(v1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTHashMapBase_CopyKV_operator_call_IHandlerFunctor

// @f4 0x140f66640  game/ai/animation/ActorEventSystem.cpp:99
namespace ns_MapResponseLookup_operator_call {
// Hash map owner: the table header (bucket mask at +4, chain sentinel at +0x10) starts at
// +0x08 and its bucket array pointer sits at +0x20 inside the table (+0x28 in the owner).

struct HashTable
{
    char unknown[0x20];
    void* entries; // bucket array operated on by BSTScatterTableKernel_GetAt_Actor_3
};

struct HashMapOwner
{
    char unknown[8];
    HashTable table;
};

void BSCRC32_GenerateCRC_uint64(unsigned int* out, void* value, unsigned int seed);
bool BSTScatterTableKernel_GetAt_Actor_3(HashTable* table, void* entries, unsigned int hash, void** key, void** valueCell);

// Hashes the pointer stored at *key (seed 0) and forwards the pair to the table op.
inline bool InsertEntry(HashTable* table, void** key, void** valueCell)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_Actor_3(table, table->entries, hash, key, valueCell);
}

void MapResponseLookup_operator_call(HashMapOwner** self, void** arsIdentifier, void** arspReturnedObject)
{
    HashMapOwner* owner = *self;
    InsertEntry(&owner->table, arsIdentifier, arspReturnedObject);
}
}   // namespace ns_MapResponseLookup_operator_call

// @f4 0x140f666a0
namespace ns_BSResponse_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char DoNothingUnhandledPolicy_BSFixedString_vftable[];
extern unsigned char BSResponse_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSResponse_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSResponse_vftable;
    if (apArg1->m40 != 0)
    {
        Object2* value = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSTScatterTableBase_KillTable_IHandlerFunctor_Actor(&apArg1->m18, BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor, 1);
    apArg1->m0 = DoNothingUnhandledPolicy_BSFixedString_vftable;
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
}   // namespace ns_BSResponse_scalar_deleting_dtor

// @f4 0x140f66740
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_IHandlerFunctor_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_IHandlerFunctor_Actor(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_IHandlerFunctor_Actor

// @f4 0x140f667a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IHandlerFunctor_Actor_BSTSmartPointerIntrusiveRefCount

// @f4 0x140f66820
namespace ns_DoNothingUnhandledPolicy_BSFixedString_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

template <class T> class DoNothingUnhandledPolicy;

// src: RTTI (.?AV?$DoNothingUnhandledPolicy@VBSFixedString@@@@)
template <>
class DoNothingUnhandledPolicy<BSFixedString> {
public:
    virtual ~DoNothingUnhandledPolicy() {}
};

// src: RTTI (slot 0 of DoNothingUnhandledPolicy<BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DoNothingUnhandledPolicy<BSFixedString>* object, unsigned int flags)
{
    object->DoNothingUnhandledPolicy<BSFixedString>::~DoNothingUnhandledPolicy();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DoNothingUnhandledPolicy_BSFixedString_scalar_deleting_dtor

// @f4 0x140f66870  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_IHandlerFunctor(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140f66900  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_Actor {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_Actor(TargetObject* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_IHandlerFunctor_Actor

// @f4 0x140f66950  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_Create_IHandlerFunctor {
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_IHandlerFunctor();
FactoryCreator* BSTFactoryManager_GetFactory_IHandlerFunctor(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& arIdentifier)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_IHandlerFunctor(BSTSingletonImplicit_QInstance_IHandlerFunctor(), arIdentifier);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_Create_IHandlerFunctor

// @f4 0x140f66990  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_IHandlerFunctor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_IHandlerFunctor(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_IHandlerFunctor

// @f4 0x140f669f0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_IHandlerFunctor {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_IHandlerFunctor(void** apEntry)
{
	apEntry[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apEntry[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apEntry)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_IHandlerFunctor

// @f4 0x140f66a70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_ActorEventSystem_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_ActorEventSystem_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_ActorEventSystem_2

// @f4 0x140f66ad0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IHandlerFunctor_256 {
// BSTScatterTableBase_GetAtImpl_IHandlerFunctor_256: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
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

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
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

    bool BSTScatterTableBase_GetAtImpl_IHandlerFunctor_256(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_IHandlerFunctor_256(const uint64_t& aKey, uint64_t& aValue) const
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IHandlerFunctor_256

// @f4 0x140f66b70  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IHandlerFunctor {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x1800];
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
}   // namespace ns_BSTFactoryManager_GetFactory_IHandlerFunctor

// @f4 0x140f66c00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140f66cf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_256 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_256()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_256

// @f4 0x140f66d00  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IHandlerFunctor_Actor()
{
}

// @f4 0x140f66d10  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140f66d10
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template<class Owner,class Name> class IHandlerFunctor;

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IHandlerFunctor_256;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IHandlerFunctor_256), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >, 256, BSTSingletonImplicit> HandlerFactory;

extern unsigned int BSTSingletonImplicit_initBarrier_IHandlerFunctor;
extern uint32_t BSTSingletonImplicit_local_static_guard_IHandlerFunctor;
extern HandlerFactory BSTSingletonImplicit_instance_IHandlerFunctor;
void atexit_BSTSingletonImplicit_instance_IHandlerFunctor();

template <>
HandlerFactory& BSTSingletonImplicit<HandlerFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IHandlerFunctor;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IHandlerFunctor, 1, 0);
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
                uiBarrier = BSTSingletonImplicit_initBarrier_IHandlerFunctor;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IHandlerFunctor & 1))
    {
        BSTSingletonImplicit_local_static_guard_IHandlerFunctor |= 1;
        new (&BSTSingletonImplicit_instance_IHandlerFunctor) HandlerFactory;
        atexit(atexit_BSTSingletonImplicit_instance_IHandlerFunctor);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IHandlerFunctor = 2;
    }
    return BSTSingletonImplicit_instance_IHandlerFunctor;
}

// @f4 0x140f66ea0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IHandlerFunctor_Actor {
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
extern "C" void BSTScatterTableKernel_SetAt_ActorEventSystem_2(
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
    void BSTScatterTableBase_Rehash_IHandlerFunctor_Actor();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_IHandlerFunctor_Actor() {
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
                BSTScatterTableKernel_SetAt_ActorEventSystem_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IHandlerFunctor_Actor

// @f4 0x140f66ff0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ActorEventSystem_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_Actor(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_ActorEventSystem_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IHandlerFunctor_Actor(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_ActorEventSystem_2

// @f4 0x140f67140  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ActorEventSystem_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ActorEventSystem(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(HashMap* map);

void BSTScatterTableBase_SetAtImpl_ActorEventSystem_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ActorEventSystem(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_IHandlerFunctor_Actor(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ActorEventSystem_2

// @f4 0x140f67260  bsanimation/bstobjectdictionary.h:79
namespace ns_BSTObjectDictionary_getObjectDefinition_IHandlerFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry
{
public:
    bool BSTObjectDictionary_getObjectDefinition_IHandlerFunctor(const uint64_t* key, void* value);
    bool HandlerCreationMissPolicy_OnMiss(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool BSTScatterTableKernel_GetAt_Actor_4(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void BSTScatterTableBase_SetAtImpl_ActorEventSystem_2(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise HandlerCreationMissPolicy_OnMiss decides whether to insert.
bool Registry::BSTObjectDictionary_getObjectDefinition_IHandlerFunctor(const uint64_t* arObjectID, void* arReturnedObject)
{
    bool result = true;
    BSAutoLock guard(&lock);
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, *arObjectID, 0);
    Map& table = map;
    if (!table.BSTScatterTableKernel_GetAt_Actor_4(table.entries, hash, arObjectID, arReturnedObject))
    {
        if (HandlerCreationMissPolicy_OnMiss(arObjectID, arReturnedObject))
            table.BSTScatterTableBase_SetAtImpl_ActorEventSystem_2(arObjectID, arReturnedObject);
        else
            result = false;
    }
    return result;
}
}   // namespace ns_BSTObjectDictionary_getObjectDefinition_IHandlerFunctor

// @f4 0x142ab3360  game/ai/animation/ActorEventSystem.cpp:24
namespace ns_init_ResponseDefinitionRootDirSC {
struct BSFixedString;
extern BSFixedString ResponseDefinitionRootDirSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ResponseDefinitionRootDirSC();
int atexit_atonexit(void (*function)());

// Builds the global "Meshes/Responses/" string and schedules its release.  src: STRING "Meshes/Responses/"
int init_ResponseDefinitionRootDirSC()
{
    BSFixedString_ctor_char(&ResponseDefinitionRootDirSC, "Meshes/Responses/");
    return atexit_atonexit(atexit_ResponseDefinitionRootDirSC);
}
}   // namespace ns_init_ResponseDefinitionRootDirSC

// @f4 0x142be72e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ResponseDefinitionRootDirSC;
void BSFixedString_dtor(void *object);

void atexit_ResponseDefinitionRootDirSC() { BSFixedString_dtor(&ResponseDefinitionRootDirSC); }

// @f4 0x142be72f0
namespace ns_atexit_BSTSingletonImplicit_instance_IHandlerFunctor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_ActorEventSystem;
void BSTScatterTableBase_dtor_IHandlerFunctor(void *object);

void atexit_BSTSingletonImplicit_instance_IHandlerFunctor() { BSTScatterTableBase_dtor_IHandlerFunctor(&instance_at_8_ActorEventSystem); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IHandlerFunctor
