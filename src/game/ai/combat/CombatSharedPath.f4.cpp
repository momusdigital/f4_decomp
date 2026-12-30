// Functions of game/ai/combat/CombatSharedPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Actor.h"
#include "NiPoint3.h"

// @f4 0x1409b4050  game/ai/combat/CombatSharedPath.cpp:38
namespace ns_CombatSharedPath_SendMovementRequest {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class CombatSharedObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class CombatMovementRequest : public CombatSharedObject
{
public:
    int32_t Flags;              // 0x10

    uint32_t GetPriority() const { return (Flags >> 29) & 7; }
};

class CombatMovementRequestEvent
{
public:
    CombatMovementRequestEvent(CombatMovementRequest* apRequest) throw();
    ~CombatMovementRequestEvent() throw()
    {
        CombatMovementRequest* held = spRequest;
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->DeleteThis();
    }

    CombatMovementRequest* spRequest;
};

struct CombatBlackboard { char pad00[0x48]; uint32_t flags; };

class CombatController
{
public:
    char pad00[0x58];
    CombatBlackboard* pInfo;    // 0x58

    bool CombatEventSource_NotifyInternal_CombatMovementRequestEvent(const CombatMovementRequestEvent& arEvent) throw();
};

class Actor
{
public:
    char pad00[0x328];
    CombatController* pCombatController;   // 0x328
};

extern uint32_t CombatBlackboardDisableMovementRequestFlag_uiFlag;

namespace CombatSharedPath
{
    bool SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest);
}

// src: PC_PDB_2019 0x1409b4050
bool CombatSharedPath::SendMovementRequest(Actor& arPartner, CombatMovementRequest* apMovementRequest)
{
    CombatController* pController = arPartner.pCombatController;
    return !((CombatBlackboardDisableMovementRequestFlag_uiFlag & pController->pInfo->flags) > 0)
        && pController->CombatEventSource_NotifyInternal_CombatMovementRequestEvent(CombatMovementRequestEvent(apMovementRequest))
        && apMovementRequest->GetPriority() != 3;
}
}   // namespace ns_CombatSharedPath_SendMovementRequest

// @f4 0x1409b4250  game/ai/combat/CombatSharedPath.cpp:69
namespace ns_CombatSharedPath_CreatePartnerFollowPath {
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3&, const BSPathingLocation&);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    char locationData[0x2b];
    unsigned char flags;
    int locationState;
};
struct PathRequest {
    char requestInfo[0x58];
    BSPathingLocation goal;
    char searchOptions[0xc8];
    float searchDistance;

    void SetGoal(const BSPathingLocation& location) {
        unsigned char savedFlags = goal.flags;
        goal = location;
        goal.flags = savedFlags;
    }
};
struct AvoidNode { float geometry[8];
    AvoidNode(const AvoidNode&); };
class CombatPath {
public:
    virtual void destroy();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void finalize();
    virtual void Start();
    virtual void slot8();
    virtual void slot9();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void slot13();
    virtual void slot14();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual PathRequest* request();
    void AddAvoidNode(const AvoidNode& node);
};
CombatPath* CombatPathUtilities_CreateFollowPath(Actor*, Actor*, float, int64_t);
AvoidNode CombatPathUtilities_CreateActorAvoidNode(const Actor&, float);
extern float fCombatSharedPathPartnerFollowDistance_uValue_str;
class CombatSharedPath {
public:
    static CombatPath* CreatePartnerFollowPath(Actor&, Actor&, const NiPoint3&, float);
};

// src: PC_PDB_2019 0x1409b4250
CombatPath* CombatSharedPath::CreatePartnerFollowPath(Actor& arActor, Actor& arPartner,
    const NiPoint3& arDestination, float afSearchDistance) {
    CombatPath* path = CombatPathUtilities_CreateFollowPath(&arPartner, &arActor, fCombatSharedPathPartnerFollowDistance_uValue_str, 0x16);
    path->AddAvoidNode(CombatPathUtilities_CreateActorAvoidNode(arPartner, FLT_MAX));
    path->request()->searchDistance = afSearchDistance;
    path->request()->SetGoal(BSPathingLocation(arDestination, path->request()->goal));
    path->finalize();
    return path;
}
}   // namespace ns_CombatSharedPath_CreatePartnerFollowPath

// @f4 0x1409b49c0  game/ai/combat/CombatEvent.inl:140
namespace ns_CombatEventSource_IsRegistered_CombatMovementRequestEvent {
// CombatEventSource_IsRegistered_CombatMovementRequestEvent: under the object's spin lock, looks up the entry for the key in CombatEventT_CombatMovementRequestEvent_uiEventID and, when there is
// one, returns what IsInArray_CombatDelegateBase says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;

bool IsInArray_CombatDelegateBase(Value* value, Argument* argument);

struct CombatEventSource
{
    bool CombatEventSource_IsRegistered_CombatMovementRequestEvent(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool CombatEventSource::CombatEventSource_IsRegistered_CombatMovementRequestEvent(Argument* arDelegate)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = CombatEventT_CombatMovementRequestEvent_uiEventID;
    Value* value;
    if (table.GetAt(key, value))
        result = IsInArray_CombatDelegateBase(value, arDelegate);
    return result;
}
}   // namespace ns_CombatEventSource_IsRegistered_CombatMovementRequestEvent

// @f4 0x1409b4ac0  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatMovementRequestEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatMovementRequestEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatMovementRequestEvent_uiEventID;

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
};

// Calls every callback registered under the current key, under the table's lock.
bool CombatEventSource_NotifyInternal_CombatMovementRequestEvent(CombatEventSource* table, void* arEvent)
{
    bool called = false;
    if ((table->uiRegisteredEvents & (1 << CombatEventT_CombatMovementRequestEvent_uiEventID)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = CombatEventT_CombatMovementRequestEvent_uiEventID;
        uint32_t stamp = table->uiModifiedCount;
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray arrayCopy;
            BSTArray_CopyTo_CombatDelegateBase(list, &arrayCopy);

            for (uint32_t i = 0; i < arrayCopy.base.size; ++i) {
                Callback* callback = &arrayCopy.data()[i];
                if (table->uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatMovementRequestEvent(table, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatMovementRequestEvent
