// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <new>
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "shared/CombatTarget.h"
#include "Actor.h"
#include "NiPointer.h"

// @f4 0x14102a210  game/ai/combat/CombatGroup.cpp:2618
namespace ns_CombatGroup_FindRandomMember {
class HandleManager;
class ScrapHeap;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name guessed: frees the object when the count reaches zero

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// The other bases and members of TESObjectREFR are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
public:
    bool IsInActiveCombat() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aspObject)
    {
        T* pObject = aspObject.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum  // names guessed
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int uiHandle;  // name guessed
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (aspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// Holds a reference to the object a handle names while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;  // name guessed
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);  // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apArray);  // BSTArrayBase::~BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity, uint32_t auiItemSize);  // BSTArrayBase::InitialReserve

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U aItem);
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve)
    {
        pScrapHeap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

struct CombatMember
{
    BSPointerHandle<Actor> hActor;  // name guessed
    uint32_t uiUnknown04;           // meaning unknown
    uint64_t uiUnknown08;           // meaning unknown
    uint64_t uiUnknown10;           // meaning unknown
};


class CombatGroup
{
public:
    Actor* FindRandomMember(Actor* apIgnoreMember) const;

    unsigned int uiGroupID;                  // +00
    unsigned int uiGroupNum;                 // +04
    BSTArray<CombatTarget> TargetArray;      // +08 not used here
    BSTArray<CombatMember> MemberArray;      // +20
};

// src: PC_PDB_2019 0x14102a210
Actor* CombatGroup::FindRandomMember(Actor* apIgnoreMember) const
{
    BSScrapArray<Actor*> memberArray(MemberArray.size);
    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (spmember && spmember != apIgnoreMember && spmember->IsInActiveCombat())
            memberArray.Add(spmember);
    }
    uint32_t uiIndex = BSRandom::UnsignedInt(memberArray.size);
    return memberArray.size ? memberArray[uiIndex] : 0;
}
}   // namespace ns_CombatGroup_FindRandomMember

// @f4 0x141032f90  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_CombatStrengthActorData_CombatMember {
// src: PC_PDB_2019 0x141032f90
// BSTArray<CombatStrengthActorData,BSScrapArrayAllocator>::Add<CombatMember*,CombatHandlePtr<Actor> >
// (Game/AI/Combat/CombatGroup.cpp): appends one entry built from a member and its actor handle.



class Actor : public TESObjectREFR
{
};


// src: PC_PDB_2019
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;   // 00
    T* pObject;              // 08
};

class CombatMember;

// src: PC_PDB_2019 (element of the combat group's strength array)
struct CombatStrengthActorData
{
    CombatStrengthActorData(CombatMember* apMember, const CombatHandlePtr<Actor>& aspActor)
        : pMember(apMember), pActor(aspActor.pObject), fHealth(aspActor.pObject->GetHealth())
    {
    }

    CombatMember* pMember;   // 00
    Actor* pActor;           // 08
    float fHealth;           // 10
};

// Builds one element in place.
template <class T, class A0, class A1>
inline void ConstructItem(T* apItem, A0 aP0, A1 aP1)
{
    new (apItem) T(aP0, aP1);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A0, class A1>
    uint32_t Add(A0 aP0, A1 aP1);
};

template <class T, class Allocator>
template <class A0, class A1>
uint32_t BSTArray<T, Allocator>::Add(A0 aP0, A1 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
        ConstructItem(&static_cast<T*>(data)[index], aP0, aP1);
    return index;
}

template uint32_t BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Add<CombatMember*, CombatHandlePtr<Actor> >(
    CombatMember* aP0, CombatHandlePtr<Actor> aP1);
}   // namespace ns_BSTArray_Add_CombatStrengthActorData_CombatMember

// @f4 0x141033090  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_CombatTarget {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x141033090
// BSTArray<CombatStrengthActorData,BSScrapArrayAllocator>::Add<CombatMember*,CombatHandlePtr<Actor> >
// (Game/AI/Combat/CombatGroup.cpp): appends one entry built from a member and its actor handle.



class Actor : public TESObjectREFR
{
};


// src: PC_PDB_2019
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;   // 00
    T* pObject;              // 08
};

class CombatMember;

// src: PC_PDB_2019 (element of the combat group's strength array)
struct CombatStrengthActorData
{
    CombatStrengthActorData(CombatMember* apMember, const CombatHandlePtr<Actor>& aspActor)
        : pMember(apMember), pActor(aspActor.pObject), fHealth(aspActor.pObject->GetHealth())
    {
    }

    CombatMember* pMember;   // 00
    Actor* pActor;           // 08
    float fHealth;           // 10
};

// Builds one element in place.
template <class T, class A0, class A1>
inline void ConstructItem(T* apItem, A0 aP0, A1 aP1)
{
    new (apItem) T(aP0, aP1);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A0, class A1>
    uint32_t Add(A0 aP0, A1 aP1);
};

template <class T, class Allocator>
template <class A0, class A1>
uint32_t BSTArray<T, Allocator>::Add(A0 aP0, A1 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
        ConstructItem(&static_cast<T*>(data)[index], aP0, aP1);
    return index;
}

template uint32_t BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>::Add<CombatMember*, CombatHandlePtr<Actor> >(
    CombatMember* aP0, CombatHandlePtr<Actor> aP1);
}   // namespace ns_BSTArray_Add_CombatTarget

// @f4 0x1410332f0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add_CombatHandlePtr_Actor {
// src: PC_PDB_2019 0x1410332f0
// BSTArray<Actor*,BSScrapArrayAllocator>::Add<CombatHandlePtr<Actor> > (Game/AI/Combat/CombatGroup.cpp): appends the
// actor a combat handle points to.





// src: PC_PDB_2019
template <class T>
class CombatHandlePtr
{
public:
    operator T*() const { return pObject; }

    NiPointer<T> spObject;   // 00
    T* pObject;              // 08
};

// Builds one element in place.
template <class T, class A0>
inline void ConstructItem(T* apItem, A0 aP0)
{
    new (apItem) T(aP0);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A0>
    uint32_t Add(A0 aP0);
};

template <class T, class Allocator>
template <class A0>
uint32_t BSTArray<T, Allocator>::Add(A0 aP0)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
        ConstructItem(&static_cast<T*>(data)[index], aP0);
    return index;
}

template uint32_t BSTArray<Actor*, BSScrapArrayAllocator>::Add<CombatHandlePtr<Actor> >(CombatHandlePtr<Actor> aP0);
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add_CombatHandlePtr_Actor

// @f4 0x141037390  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatActorKilledEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatActorKilledEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;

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
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatActorKilledEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatActorKilledEvent_uiEventID;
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
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatActorKilledEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatActorKilledEvent

// @f4 0x141037580  game/ai/combat/CombatEvent.inl:157
namespace ns_CombatEventSource_NotifyInternal_CombatGroupMergedEvent {
struct Callback;
struct CombatEventSource;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArray_CopyTo_CombatDelegateBase(void* list, void* array);
bool CombatEventSource_IsRegistered_CombatGroupMergedEvent(CombatEventSource* table, Callback* callback);

extern uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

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
    if ((uiRegisteredEvents & (1 << CombatEventT_CombatGroupMergedEvent_uiEventID)) > 0) {
        ScopedLock guard(&lock);

        uint32_t key = CombatEventT_CombatGroupMergedEvent_uiEventID;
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
                if (uiModifiedCount == stamp || CombatEventSource_IsRegistered_CombatGroupMergedEvent(this, callback)) {
                    callback->function(callback, arEvent);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace ns_CombatEventSource_NotifyInternal_CombatGroupMergedEvent
