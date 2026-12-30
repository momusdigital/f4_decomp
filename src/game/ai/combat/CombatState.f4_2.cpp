// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141090510  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatNewThreatEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatNewThreatEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatNewThreatEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatNewThreatEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatNewThreatEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatNewThreatEvent

// @f4 0x141090700  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatUnreachableTargetAddedEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatUnreachableTargetAddedEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { BSTArrayBase_ctor(&base); }

    ~CallbackArray()
    {
        if (data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CombatEventSource {
    uint8_t field_00[0xc];
    uint32_t Map_uiSize;
    uint8_t field_10[0x8];
    TableEntry* Map_pTerminator;
    uint8_t field_20[0x8];
    TableEntry* Map_pTable;
    BSSpinLock lock;
    uint32_t uiRegisteredEvents;
    uint32_t uiModifiedCount;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (Map_pTable) {
            TableEntry* entry = &Map_pTable[hash & (Map_uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != Map_pTerminator);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
    bool NotifyInternal(void* argument);
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource::NotifyInternal(void* arEvent)
{
    bool called = false;
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;
        uint32_t stamp = uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatUnreachableTargetAddedEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatUnreachableTargetAddedEvent
