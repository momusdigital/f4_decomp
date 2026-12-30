// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x1408a00c0  game/ai/combat/CombatController.cpp:1054
struct CombatAimController;

// Stand-in for the owning object: only the members this function touches, at their real offsets.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct OwnerStub {
    char pad_head[0x30];
    BSSpinLock lock;
    char pad_mid[0x98 - 0x38];
    PointerArray aimControllers;
};

// Scoped guard: takes the lock now and releases it when the scope ends.
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

// Locks the owner, appends the controller to its array under the lock.
void CombatController_AddAimController(OwnerStub* self, CombatAimController* item) {
    SpinLockGuard guard(&self->lock);
    PointerArray* array = &self->aimControllers;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
}

// @f4 0x1408a5b50  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatActorHitEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatActorHitEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatActorHitEvent_uiEventID;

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
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatActorHitEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatActorHitEvent_uiEventID;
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
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatActorHitEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatActorHitEvent

// @f4 0x1408a5d40  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatAreaChangedEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatAreaChangedEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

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
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatAreaChangedEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatAreaChangedEvent_uiEventID;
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
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatAreaChangedEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatAreaChangedEvent

// @f4 0x1408a5f30  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatMeleeAttackEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatMeleeAttackEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatMeleeAttackEvent_uiEventID;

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
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatMeleeAttackEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatMeleeAttackEvent_uiEventID;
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
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatMeleeAttackEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatMeleeAttackEvent

// @f4 0x1408a6120  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatProjectileFiredEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatProjectileFiredEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatProjectileFiredEvent_uiEventID;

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
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatProjectileFiredEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatProjectileFiredEvent_uiEventID;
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
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatProjectileFiredEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatProjectileFiredEvent
