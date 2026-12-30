// Functions of game/savegame/BGSSaveLoadChangesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/TESDataHandler.h"
#include "types/BGSFormChanges.h"

// @f4 0x140cd7fe0  game/savegame/BGSSaveLoadChangesMap.cpp:28
namespace ns_BGSSaveLoadChangesMap_RemoveAllChanges {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Entry32 {
    uint8_t unk00[0x10];
    void* ptr10;
    void* ptr18;
};

struct BGSSaveLoadChangesMap {
    uint8_t unk00[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk18[0x10];
    Entry32* pTable;
    BSReadWriteLock lock30;
    void RemoveAllChanges();
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* p);
}

void BGSSaveLoadChangesMap::RemoveAllChanges() {
    AutoWriteLock guard(&lock30);
    Entry32* it = pTable;
    if (it) {
        uint32_t n = uiSize;
        while (n != 0) {
            --n;
            if (it->ptr18) {
                void* p = it->ptr10;
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(p, false);
                it->ptr10 = 0;
                it->ptr18 = 0;
            }
            ++it;
        }
    } else {
        uiSize = 0;
    }
    uint32_t cap = uiSize;
    uiFree = cap;
    uiLastFree = cap;
}
}   // namespace ns_BGSSaveLoadChangesMap_RemoveAllChanges

// @f4 0x140cd80c0  game/savegame/BGSSaveLoadChangesMap.cpp:38
namespace ns_BGSSaveLoadChangesMap_HasChanges {

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot {
    uint32_t key;               // 0x00
    uint32_t unk04;
    BGSFormChanges value;  // 0x08
    Slot* next;       // 0x18
};

struct BGSSaveLoadChangesMap {
    uint8_t unk00[0xc];
    uint32_t uiSize;              // 0x0c
    uint8_t unk10[8];
    Slot* pTerminator;        // 0x18
    uint8_t unk20[8];
    Slot* pTable;      // 0x28
    uint8_t lock[8];            // 0x30
    bool HasChanges(uint32_t key);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

static inline bool Find(BGSSaveLoadChangesMap* table, uint32_t key, BGSFormChanges* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->pTable) {
        Slot* slot = &table->pTable[hash & (table->uiSize - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->pTerminator);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool BGSSaveLoadChangesMap::HasChanges(uint32_t aiFormID)
{
    ReadGuard guard(lock);
    BGSFormChanges value;
    return Find(this, aiFormID, &value);
}
}   // namespace ns_BGSSaveLoadChangesMap_HasChanges

// @f4 0x140cd8160  game/savegame/BGSSaveLoadChangesMap.cpp:48
namespace ns_BGSSaveLoadChangesMap_GetChanges {

struct BGSSaveLoadChangesMap {
    uint8_t unk00[8];
    uint8_t inner[0x28];
    uint8_t lock[8];            // 0x30
    bool GetChanges(uint32_t key, BGSFormChanges& value);
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool BSTScatterTableBase_GetAtImpl_uint_BGSFormChanges(void* inner, uint32_t* key, BGSFormChanges* value);

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool BGSSaveLoadChangesMap::GetChanges(uint32_t aiFormID, BGSFormChanges& arChanges)
{
    ReadGuard guard(lock);
    return BSTScatterTableBase_GetAtImpl_uint_BGSFormChanges(inner, &aiFormID, &arChanges);
}
}   // namespace ns_BGSSaveLoadChangesMap_GetChanges

// @f4 0x140cd81c0  game/savegame/BGSSaveLoadChangesMap.cpp:57
namespace ns_BGSSaveLoadChangesMap_GetChangeFlags {
// The two words a slot stores.
struct SlotValue {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot {
    uint32_t key;               // 0x00
    uint32_t unk04;
    SlotValue value;  // 0x08
    Slot* next;       // 0x18
};

struct LockedTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;              // 0x0c
    uint64_t unk10;
    Slot* end;        // 0x18
    uint64_t unk20;
    Slot* slots;      // 0x28
    uint64_t lock;              // 0x30
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);


static inline bool Find(LockedTable* table, uint32_t key, SlotValue* value)

{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->slots) {
        Slot* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};


uint32_t* BGSSaveLoadChangesMap_GetChangeFlags(LockedTable* table, uint32_t* __restrict out, uint32_t aiFormID)

{
    ReadGuard guard(&table->lock);
    SlotValue changes;
    if (Find(table, aiFormID, &changes))
        *out = (uint32_t)changes.first;
    else
        *out = 0;
    return out;
}
}   // namespace ns_BGSSaveLoadChangesMap_GetChangeFlags

// @f4 0x140cd8290  game/savegame/BGSSaveLoadChangesMap.cpp:70
namespace ns_BGSSaveLoadChangesMap_CheckChangeFlags {
// The two words a slot stores.
struct BGSFormChanges {
    uint32_t iChangeFlags;     // 0x00
    uint32_t unk04;
    uint64_t UnloadedFormBuffer;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot {
    uint32_t key;               // 0x00
    uint32_t unk04;
    BGSFormChanges value;  // 0x08
    Slot* next;       // 0x18
};

struct BGSSaveLoadChangesMap {
    uint8_t unk00[0xc];
    uint32_t uiSize;              // 0x0c
    uint8_t unk10[8];
    Slot* pTerminator;        // 0x18
    uint8_t unk20[8];
    Slot* pTable;      // 0x28
    uint8_t lock[8];            // 0x30
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

static inline bool Find(BGSSaveLoadChangesMap* table, uint32_t key, BGSFormChanges* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->pTable) {
        Slot* slot = &table->pTable[hash & (table->uiSize - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->pTerminator);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct BGSChangeFlags {
    uint32_t iFlags;
};

bool BGSSaveLoadChangesMap_CheckChangeFlags(BGSSaveLoadChangesMap* table, uint32_t aiFormID, BGSChangeFlags aiChangeFlags)
{
    ReadGuard guard(table->lock);
    BGSFormChanges changes;
    if (Find(table, aiFormID, &changes))
        return (changes.iChangeFlags & aiChangeFlags.iFlags) != 0;
    return false;
}
}   // namespace ns_BGSSaveLoadChangesMap_CheckChangeFlags

// @f4 0x140cd8360  game/savegame/BGSSaveLoadChangesMap.cpp:80
namespace ns_BGSSaveLoadChangesMap_GetChangeBuffer {
// The two words a slot stores.
struct SlotValue {
    uint32_t first;     // 0x00
    uint32_t unk04;
    uint64_t second;    // 0x08
};

// One 32-byte bucket of the table; also the node of a collision chain.
struct Slot {
    uint32_t key;               // 0x00
    uint32_t unk04;
    SlotValue value;  // 0x08
    Slot* next;       // 0x18
};

struct LockedTable {
    uint8_t unk00[0xc];
    uint32_t size;              // 0x0c
    uint8_t unk10[8];
    Slot* end;        // 0x18
    uint8_t unk20[8];
    Slot* slots;      // 0x28
    uint8_t lock[8];            // 0x30
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

static inline bool Find(LockedTable* table, uint32_t key, SlotValue* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Slot* found = 0;
    if (table->slots) {
        Slot* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->value;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

uint64_t* BGSSaveLoadChangesMap_GetChangeBuffer(LockedTable* table, uint64_t* out, uint32_t aiFormID)
{
    ReadGuard guard(table->lock);
    SlotValue changes;
    if (Find(table, aiFormID, &changes))
        *out = changes.second;
    else
        *out = 0;
    return out;
}
}   // namespace ns_BGSSaveLoadChangesMap_GetChangeBuffer

// @f4 0x140cd8430  game/savegame/BGSSaveLoadChangesMap.cpp:91
namespace ns_BGSSaveLoadChangesMap_AddChangeFlags {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140cd8f10
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BGSChangeFlags {
public:
    int iFlags;
};

class BGSFormChanges {
public:
    BGSFormChanges() : changeFlags(), pBuffer(0) {}
    BGSFormChanges(const BGSFormChanges& other) : changeFlags(other.changeFlags), pBuffer(0) { pBuffer = other.pBuffer; }

    BGSChangeFlags changeFlags;
    void* pBuffer;
};

class BGSSaveLoadChangesMap : public BSTHashMap<unsigned int, BGSFormChanges, BSTDefaultScatterTable> {
public:
    void AddChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags);

    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140cd8430
void BGSSaveLoadChangesMap::AddChangeFlags(unsigned int aiFormID, BGSChangeFlags aiChangeFlags)
{
    AutoMemContext context(0x58);
    BSAutoWriteLock lock(RWLock);

    BGSFormChanges changes;
    GetAt(aiFormID, changes);
    if (!changes.pBuffer) {
        changes.changeFlags.iFlags |= aiChangeFlags.iFlags;
        table.SetAt(aiFormID, changes);
    }
}
}   // namespace ns_BGSSaveLoadChangesMap_AddChangeFlags

// @f4 0x140cd8810  game/savegame/BGSSaveLoadChangesMap.cpp:128
namespace ns_BGSSaveLoadChangesMap_RemoveChanges {
// BGSSaveLoadChangesMap::RemoveChanges
// src: New Vegas twin BGSSaveLoadChangesMap::RemoveChanges (fnv_decomp fallout/misc/saveload/bgssaveloadchangesmap.cpp), CC0

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}


class BGSFormChanges
{
public:
	BGSFormChanges() : uiChangeFlags(0), pBuffer(0) {}
	static void Free(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
	void ReleaseBuffer()
	{
		Free(pBuffer);
		pBuffer = 0;
	}

	unsigned int uiChangeFlags;
	void* pBuffer;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct AlwaysMatchExtractValueFunctor
	{
		AlwaysMatchExtractValueFunctor(Value& arValue) : pValue(&arValue) {}
		Value* pValue;
	};

	template <class Functor>
	bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, Functor& arFunctor);

	bool GetAndRemove2(Key akHashKey, const Key& akKey, Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akHashKey);
		AlwaysMatchExtractValueFunctor kFunctor(arValue);
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}
	bool GetAndRemove(Key akKey, Value& arValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		AlwaysMatchExtractValueFunctor kFunctor(arValue);
		return ConditionalRemoveAt(kAllocator.pEntries, uiHash, akKey, kFunctor);
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

typedef BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<FormChangesEntry>, 8> > FormChangesKernel;

class BGSSaveLoadChangesMap
{
public:
	bool RemoveChanges(unsigned int aiFormID);

	unsigned __int64 uiPad00;
	FormChangesKernel kChangesMap;   // 08
	BSReadWriteLock kLock;           // 30
};

// src: PC_PDB_2019 0x140cd8810
bool BGSSaveLoadChangesMap::RemoveChanges(unsigned int aiFormID)
{
	const unsigned int uiFormID = aiFormID;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kAutoLock(kLock);
	BGSFormChanges changes;
	FormChangesKernel& kMap = kChangesMap;
	unsigned int uiHash = kMap.GetHash(uiFormID);
	FormChangesKernel::AlwaysMatchExtractValueFunctor kFunctor(changes);
	bool bRemoved = kMap.ConditionalRemoveAt(kMap.kAllocator.pEntries, uiHash, aiFormID, kFunctor);
	if (bRemoved)
		changes.ReleaseBuffer();
	return bRemoved;
}
}   // namespace ns_BGSSaveLoadChangesMap_RemoveChanges

// @f4 0x140cd88e0  game/savegame/BGSSaveLoadChangesMap.cpp:142
namespace ns_BGSSaveLoadChangesMap_RemoveChangeFlags {
class BGSChangeFlags {
public:
    unsigned flags;
    BGSChangeFlags() : flags(0) {}
};

class BGSFormChanges {
public:
    BGSChangeFlags iChangeFlags;
    void* pUnloadedFormBuffer;
    BGSFormChanges() : pUnloadedFormBuffer(nullptr) {}
};

class BGSFormChanges;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_2(unsigned int & aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned int aiFormID);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(void *self, void * apTable, unsigned int auiHashValue, unsigned int const & arKey, void * arFunctor);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void * apMem, bool abAlignmentRequired);
extern bool BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(void *self, void * apTable, unsigned int auiHashValue, unsigned int const & aKey, class BGSFormChanges const & aValue, void * arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_BGSFormChanges(void *self);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct ScopedWriteLock {
    BSReadWriteLock* lock;
    ScopedWriteLock(BSReadWriteLock& rwLock) : lock(&rwLock) { BSReadWriteLock_LockForWrite(lock); }
    ~ScopedWriteLock() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
};

struct FormChangeEntry {
    unsigned key;
    BGSFormChanges value;
    FormChangeEntry* next;
};

struct FormChangeTable {
    unsigned reserved;
    unsigned size;
    unsigned freeCount;
    unsigned freeOffset;
    FormChangeEntry* sentinel;
    void* allocator;
    FormChangeEntry* entries;

    static unsigned Hash(unsigned key) {
        unsigned crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        return crc;
    }
    bool Find(unsigned key, BGSFormChanges& value) const {
        unsigned hash = Hash(key);
        FormChangeEntry* found = nullptr;
        if (entries) {
            FormChangeEntry* entry = entries + (hash & (size - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) { found = entry; break; }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != nullptr;
        if (present) value = found->value;
        return present;
    }
    void SetAt(unsigned hash, const unsigned& key, const BGSFormChanges& value) {
        struct NoOpPreviousValueFunctor {} handler;
        while (!BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(this, entries, hash, key, value, &handler))
            BSTScatterTableBase_Rehash_uint_BGSFormChanges(this);
    }
};

class BGSSaveLoadChangesMap {
    void* allocator;
    FormChangeTable table;
    BSReadWriteLock RWLock;
public:
    bool RemoveChangeFlags(unsigned aiFormID, BGSChangeFlags aiChangeFlags);
};

// src: PC_PDB_2019 0x140cd88e0
bool BGSSaveLoadChangesMap::RemoveChangeFlags(unsigned aiFormID, BGSChangeFlags aiChangeFlags)
{
    const unsigned key = aiFormID;
    ScopedWriteLock guard(RWLock);
    bool removed = false;
    BGSFormChanges changes;
    FormChangeTable &map = table;
    if (map.Find(key, changes) && !changes.pUnloadedFormBuffer) {
        changes.iChangeFlags.flags &= ~aiChangeFlags.flags;
        if (!changes.iChangeFlags.flags && !TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, key)) {
            removed = true;
            unsigned hash = FormChangeTable::Hash(key);
            BGSFormChanges *extract = &changes;
            if (BSTScatterTableKernel_ConditionalRemoveAt_BGSFormChanges_AlwaysMatchExtractValueFunctor(&map, map.entries, hash, aiFormID, &extract)) {
                void *buffer = changes.pUnloadedFormBuffer;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), buffer, false);
                changes.pUnloadedFormBuffer = nullptr;
            }
        } else {
            map.SetAt(FormChangeTable::Hash(key), aiFormID, changes);
        }
    }
    return removed;
}
}   // namespace ns_BGSSaveLoadChangesMap_RemoveChangeFlags

// @f4 0x140cd8f10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor {
typedef uint32_t ScatterKey;

struct BGSUnloadedFormBuffer {
    uint64_t ptr;
    BGSUnloadedFormBuffer() : ptr(0) {}
};

struct BGSFormChanges {
    uint32_t flags;
    BGSUnloadedFormBuffer data;
    BGSFormChanges() : flags(0), data() {}
    BGSFormChanges(const BGSFormChanges& other) : flags(other.flags), data() { data = other.data; }
};

struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    BGSFormChanges val;
    ScatterEntry* next;
    ScatterEntry(ScatterKey k, const BGSFormChanges& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSFormChanges(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, ScatterKey key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const BGSFormChanges& val, void* functor);
};

// Inserts or updates a key-value entry in the scatter table, resolving bucket collisions.
// src: PC_PDB_2019 0x140cd8f10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const ScatterKey& aKey, const BGSFormChanges& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        ScatterKey k = aKey;
        if (!slot->next) {
            new (slot) ScatterEntry(k, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_uint_BGSFormChanges(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor
