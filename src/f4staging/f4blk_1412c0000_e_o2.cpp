// src/f4staging/f4blk_1412c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1412ce090
namespace f4m_1412ce090 {
extern "C" {
    int __fastcall FUN_140466520(void* stream, size_t size);
}

struct WriteBuf_1412ce090 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_1412ce090 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(size_t size, const void* data);
    uint64_t f08;
    WriteBuf_1412ce090* buf;
    bool buffered;

    bool WriteU64(uint64_t v) {
        if (buffered && buf) {
            if (FUN_140466520(this, 8) != 0) {
                return false;
            }
            WriteBuf_1412ce090* b = buf;
            *reinterpret_cast<uint64_t*>(b->cur) = v;
            b->cur += 8;
            return true;
        }
        return WriteRaw(8, &v) == 0;
    }
};

struct Mapper_1412ce090 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint64_t Map(uint64_t id);
};

struct ValObj_1412ce090 {
    uint64_t f00;
    uint64_t id;
};

struct Ctx_1412ce090 {
    bool ok;
    uint8_t pad[7];
    Stream_1412ce090* stream;
    Mapper_1412ce090* mapper;
};

struct Entry_1412ce090 {
    uint64_t key;
    ValObj_1412ce090* val;
    Entry_1412ce090* next;
};

struct Table_1412ce090 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_1412ce090* entries;

    void ForEachSave(Ctx_1412ce090* ctx);
};

static __forceinline bool WriteMapped_1412ce090(Stream_1412ce090* s, Mapper_1412ce090* m, ValObj_1412ce090* v) {
    uint64_t mapped = m->Map(v->id);
    return s->WriteU64(mapped);
}

// Iterates occupied hash-table entries and writes each mapped entry identifier to the output stream.
// src: PC_PDB_2019 0x1412ce090
void Table_1412ce090::ForEachSave(Ctx_1412ce090* ctx) {
    Entry_1412ce090* cur = 0;
    Entry_1412ce090* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1412ce090* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        ctx->ok = ctx->ok && cur->val != 0 && WriteMapped_1412ce090(ctx->stream, ctx->mapper, cur->val);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1412ce090

// @f4 0x1412ce1c0
namespace f4m_1412ce1c0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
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

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The reference count policy of a smart pointer.  src: modding community (Buffout 4 PDB, name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A counted reference.  src: modding community (Buffout 4 PDB, name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return object; }
    operator T*() const { return object; }

    T* object;
};

namespace BSScript {
// The save and load interface of the script machine.  src: RTTI
class IVMSaveLoadInterface;
}

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
namespace Internal {
// src: modding community (Buffout 4 PDB, name)
class CallbackList {
public:
    // GameScript::Internal::CallbackList::Save  // src: modding community (Buffout 4 PDB)
    bool FUN_1412c9770(BSScript::IVMSaveLoadInterface& saveLoad, BSStorage& storage);
};
}
}

// A hash table: keys to script callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CallbackTable {
public:
    struct Entry {
        BSFixedString key;
        BSTSmartPointer<GameScript::Internal::CallbackList> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveMapFunctor<BSFixedString,BSTSmartPointe  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1412ce1c0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each value of a map until one fails.  src: modding community (Buffout 4 PDB, name)
template <class K, class V>
struct SaveMapFunctor {
    BSContainer::ForEachResult operator()(K& key, V& value)
    {
        ok = ok && value && value->FUN_1412c9770(saveLoad, storage);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool ok;
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& saveLoad;
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void CallbackTable::FUN_1412ce1c0<GameScript::SaveMapFunctor<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >>(GameScript::SaveMapFunctor<BSFixedString, BSTSmartPointer<GameScript::Internal::CallbackList> >& functor)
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
}   // namespace f4m_1412ce1c0

// @f4 0x1412ce290
namespace f4m_1412ce290 {
struct Object_1412ce290
{
    virtual void unk00(int flags) = 0;

    long refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct HashBucket_1412ce290
{
    uint32_t key;
    uint32_t unk04;
    Object_1412ce290* value;
    HashBucket_1412ce290* next;
};

struct HashTable_1412ce290
{
    uint32_t unk00;
    uint32_t mask;
    HashBucket_1412ce290* buckets;
    HashBucket_1412ce290* end;
};

bool FUN_1412ce290(HashTable_1412ce290* table, HashBucket_1412ce290* buckets, uint32_t hash, uint32_t* key, Object_1412ce290** out)
{
    HashBucket_1412ce290* found = 0;

    if (buckets != 0)
    {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        HashBucket_1412ce290* bucket = &buckets[index];
        if (bucket != 0 && bucket->next != 0)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
                if (bucket == 0)
                    break;
            } while (bucket != table->end);
        }
    }

    bool result = found != 0;
    if (result)
    {
        Object_1412ce290* incoming = found->value;
        Object_1412ce290* previous = *out;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            *out = incoming;
            if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
                previous->unk00(1);
        }
    }

    return result;
}
}   // namespace f4m_1412ce290

// @f4 0x1412ce330
namespace f4m_1412ce330 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_1412d0630(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1412ce330(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_1412d0630(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1412ce330

// @f4 0x1412ce3a0
namespace f4m_1412ce3a0 {
struct RefCounted
{
    long refCount;
};

void FUN_1412d1420(RefCounted* object, int flags);

struct HashEntry
{
    uint64_t key;
    RefCounted* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;

    bool FUN_1412ce3a0(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result);
};

bool HashTable::FUN_1412ce3a0(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool ok = found != 0;
    if (ok) {
        RefCounted* newValue = found->value;
        RefCounted* oldValue = *result;
        if (newValue != oldValue) {
            if (newValue)
                _InterlockedIncrement(&newValue->refCount);
            *result = newValue;
            if (oldValue && _InterlockedDecrement(&oldValue->refCount) == 0)
                FUN_1412d1420(oldValue, 1);
        }
    }
    return ok;
}
}   // namespace f4m_1412ce3a0

// @f4 0x1412ce4c0
namespace f4m_1412ce4c0 {
// Clears the hash table: for every occupied entry calls a_callback(entry, &entry->value), marks it free and releases
// its counted value; frees the entry storage when a_freeMemory is set; resets the free count and grow threshold.

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct HashEntry1412ce4c0
{
	uint64_t key;          // 00
	RefCounted* value;     // 08
	HashEntry1412ce4c0* next;  // 10
};

typedef void (*EntryCallback)(HashEntry1412ce4c0* a_entry, RefCounted** a_value);

struct HashTable1412ce4c0
{
	uint32_t FUN_1412ce4c0(EntryCallback a_callback, bool a_freeMemory);

	uint32_t unk00;              // 00
	uint32_t capacity;           // 04
	uint32_t freeCount;          // 08
	uint32_t growThreshold;      // 0C
	uint64_t unk10;              // 10
	uint64_t unk18;              // 18
	HashEntry1412ce4c0* entries; // 20
};

uint32_t HashTable1412ce4c0::FUN_1412ce4c0(EntryCallback a_callback, bool a_freeMemory)
{
	HashEntry1412ce4c0* entry = entries;
	if (entry) {
		for (uint32_t remaining = capacity; remaining;) {
			--remaining;
			if (entry->next) {
				a_callback(entry, &entry->value);
				RefCounted* value = entry->value;
				entry->next = 0;
				if (value && _InterlockedDecrement(&value->refCount) == 0)
					value->DeleteThis(1);
			}
			++entry;
		}
		if (a_freeMemory) {
			HashEntry1412ce4c0* storage = entries;
			if (DAT_1438cce00 != 2)
				DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
			DAT_1438cc980.FUN_141b0f2e0(storage, false);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	growThreshold = capacity;
	return capacity;
}
}   // namespace f4m_1412ce4c0

// @f4 0x1412ce5b0
namespace f4m_1412ce5b0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FUN_1412d02f0(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void FUN_1412ce5b0(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FUN_1412d02f0(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_1412ce5b0

// @f4 0x1412ce6c0
namespace f4m_1412ce6c0 {
struct ObjectPool;

struct RefTableEntry_1412ce6c0;
struct Object2_1412ce6c0;

typedef void (*EntryReleaseCallback_1412ce6c0)(RefTableEntry_1412ce6c0* entry, Object2_1412ce6c0** object);

void FUN_1412d1420(Object2_1412ce6c0* object, int flags);
void FUN_141b0f450(ObjectPool*,int32_t*);
void FUN_141b0f2e0(ObjectPool*,void*,uint32_t);
void FUN_141b41e60(void* str);

extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct RefTable_1412ce6c0 {
    uint32_t unk00;                     
    uint32_t count;                     
    uint32_t unk08;                     
    uint32_t unk0c;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    RefTableEntry_1412ce6c0* entries;   
};

struct Object2_1412ce6c0 {
    long refCount;                      
};

struct RefTableEntry_1412ce6c0 {
    void* slot;                         
    Object2_1412ce6c0* object; 
    int64_t unk10;                      
};

int FUN_1412ce6c0(RefTable_1412ce6c0* self, EntryReleaseCallback_1412ce6c0 release, bool freeAll)
{
    RefTableEntry_1412ce6c0* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                release(entry, &entry->object);
                Object2_1412ce6c0* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
                    FUN_1412d1420(object, 1);
                FUN_141b41e60(&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            RefTableEntry_1412ce6c0* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450((ObjectPool*)&DAT_1438cc980, (int32_t*)&DAT_1438cce00);
            }
            FUN_141b0f2e0((ObjectPool*)&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1412ce6c0

// @f4 0x1412ce7b0
namespace f4m_1412ce7b0 {
extern char DAT_142d8e108;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1412ce7b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8e108;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412ce7b0

// @f4 0x1412ce830
namespace f4m_1412ce830 {
extern char DAT_142d8e120;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1412ce830(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8e120;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412ce830

// @f4 0x1412ce8b0
namespace f4m_1412ce8b0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dfc8;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_1412ce8b0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dfc8;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_1412ce8b0

// @f4 0x1412ce930
namespace f4m_1412ce930 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412ce930(char* arg0, char* arg1)
{
    char* out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, char**)>(arg0))[4](arg0, 8, &out1);
    if (result2 == 0) {
        char* value3 = out1;
        *reinterpret_cast<char**>(arg1) = value3;
    }
    return result2;
}
}   // namespace f4m_1412ce930

// @f4 0x1412ce960
namespace f4m_1412ce960 {
struct RefObj_1412ce960 {
    virtual ~RefObj_1412ce960();
    volatile long refCount;
};

struct Ptr_1412ce960 {
    RefObj_1412ce960* ptr;

    __forceinline Ptr_1412ce960& operator=(const Ptr_1412ce960& other) {
        RefObj_1412ce960* old = ptr;
        RefObj_1412ce960* p = other.ptr;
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

    Ptr_1412ce960(const Ptr_1412ce960& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_1412ce960 {
    uint32_t key;
    Ptr_1412ce960 value;
    ScatterEntry_1412ce960* next;
    ScatterEntry_1412ce960(const uint32_t& newKey, const Ptr_1412ce960& newValue, ScatterEntry_1412ce960* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ce960;
extern ScatterEntry_1412ce960* FUN_1412d2940(ScatterTable_1412ce960* table, ScatterEntry_1412ce960* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1412ce960 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ce960* sentinel;
    bool SetAt(ScatterEntry_1412ce960* entries, uint32_t hash, const uint32_t* key, const Ptr_1412ce960* value);
};

// src: PC_PDB_2019 0x1412ce960
bool ScatterTable_1412ce960::SetAt(ScatterEntry_1412ce960* entries, uint32_t hash, const uint32_t* key, const Ptr_1412ce960* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ce960* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ce960(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ce960* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412ce960* freeEntry = FUN_1412d2940(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1412ce960* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412ce960(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ce960), entry, sizeof(ScatterEntry_1412ce960));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412ce960(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ce960

// @f4 0x1412ceb20
namespace f4m_1412ceb20 {
struct RefObj_1412ceb20 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_1412d02f0(RefObj_1412ceb20* obj);
}

struct SmartPtr_1412ceb20 {
    RefObj_1412ceb20* ptr;

    __forceinline SmartPtr_1412ceb20& operator=(const SmartPtr_1412ceb20& other) {
        RefObj_1412ceb20* old = ptr;
        RefObj_1412ceb20* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1412d02f0(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_1412ceb20(const SmartPtr_1412ceb20& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412ceb20 {
    uint64_t key;
    SmartPtr_1412ceb20 value;
    ScatterEntry_1412ceb20* next;

    ScatterEntry_1412ceb20(const uint64_t& newKey, const SmartPtr_1412ceb20& newValue, ScatterEntry_1412ceb20* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ceb20;
extern ScatterEntry_1412ceb20* FUN_1412d29a0(ScatterTable_1412ceb20* table, ScatterEntry_1412ceb20* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1412ceb20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ceb20* sentinel;

    bool SetAt(ScatterEntry_1412ceb20* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412ceb20* value);
};

// src: PC_PDB_2019 0x1412ceb20
bool ScatterTable_1412ceb20::SetAt(ScatterEntry_1412ceb20* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412ceb20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ceb20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ceb20(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ceb20* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1412ceb20* freeEntry = FUN_1412d29a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1412ceb20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412ceb20(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ceb20), entry, sizeof(ScatterEntry_1412ceb20));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412ceb20(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ceb20

// @f4 0x1412ced10
namespace f4m_1412ced10 {
struct FixedStr_1412ced10;
extern "C" void FUN_141b41d70(FixedStr_1412ced10* dst, const FixedStr_1412ced10* src);

struct FixedStr_1412ced10 {
    void* pData;
    __forceinline FixedStr_1412ced10(const FixedStr_1412ced10& o) { FUN_141b41d70(this, &o); }
};

struct RefObj_1412ced10 {
    volatile long refCount;
};

extern "C" {
void FUN_1412d1420(RefObj_1412ced10* obj, uint32_t flags);
}

struct SmartPtr_1412ced10 {
    RefObj_1412ced10* ptr;

    __forceinline SmartPtr_1412ced10& operator=(const SmartPtr_1412ced10& other) {
        RefObj_1412ced10* old = ptr;
        RefObj_1412ced10* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1412d1420(old, 1);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_1412ced10(const SmartPtr_1412ced10& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412ced10;
extern "C" void FUN_1412d20a0(ScatterEntry_1412ced10* dst, ScatterEntry_1412ced10* next, const FixedStr_1412ced10* key, const SmartPtr_1412ced10* value);

struct ScatterEntry_1412ced10 {
    FixedStr_1412ced10 key;
    SmartPtr_1412ced10 value;
    ScatterEntry_1412ced10* next;

    __forceinline ScatterEntry_1412ced10(ScatterEntry_1412ced10* nextEntry, const FixedStr_1412ced10& newKey, const SmartPtr_1412ced10& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412ced10;
extern ScatterEntry_1412ced10* FUN_1412d2a00(ScatterTable_1412ced10* table, ScatterEntry_1412ced10* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1412ced10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412ced10* sentinel;
    bool SetAt(ScatterEntry_1412ced10* entries, uint32_t hash, const FixedStr_1412ced10* key, const SmartPtr_1412ced10* value);
};

// src: PC_PDB_2019 0x1412ced10
bool ScatterTable_1412ced10::SetAt(ScatterEntry_1412ced10* entries, uint32_t hash, const FixedStr_1412ced10* key, const SmartPtr_1412ced10* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412ced10* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412ced10(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412ced10* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412ced10* freeEntry = FUN_1412d2a00(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1412ced10* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1412d20a0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412ced10), entry, sizeof(ScatterEntry_1412ced10));
                        home->next = freeEntry;
                        FUN_1412d20a0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412ced10

// @f4 0x1412ceec0
namespace f4m_1412ceec0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412ce960(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412d2f30(Object* object);

// Retries an operation until it succeeds.
void FUN_1412ceec0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412ce960(object, object->field_20, value, id, arg, extra))
        FUN_1412d2f30(object);
}
}   // namespace f4m_1412ceec0

// @f4 0x1412cef50
namespace f4m_1412cef50 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1412d3040(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412ceb20(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412cef50(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412ceb20(table, table->entries, keyHash, key, value, extra)) {
        FUN_1412d3040(table);
    }
}
}   // namespace f4m_1412cef50

// @f4 0x1412cefe0
namespace f4m_1412cefe0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1412d3150(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412ced10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412cefe0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412ced10(table, table->entries, keyHash, key, value, extra)) {
        FUN_1412d3150(table);
    }
}
}   // namespace f4m_1412cefe0
