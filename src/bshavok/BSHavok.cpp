// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/RefCountedBlock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/NoOpFunctor.h"
#include "shared/HashTable.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"

// @f4 0x141dbacf0  bshavok/bshavok.cpp:110
namespace ns_BSHavok_InitSDM {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (anonymous-namespace vtable name); event sink that sets up Havok memory for new threads.
struct HavokThreadMemorySink;

// The sink singleton and its static storage.
extern HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;
extern char BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer[];

// Havok base system start-up (runs in its own memory context).
void bhkWorld_InitSystem() throw();
// HavokThreadMemorySink constructor (also records itself as the singleton); returns the object.
HavokThreadMemorySink* HavokThreadMemorySink_ctor(void* where) throw();

// src: reasoned name; starts the Havok base system, then creates the thread memory sink once.
void InitializeHavokSystem()
{
    MemoryContextScope scope(0x32);
    bhkWorld_InitSystem();
    if (!BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink)
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = HavokThreadMemorySink_ctor(BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer);
}
}   // namespace ns_BSHavok_InitSDM

// @f4 0x141dbad60  bshavok/bshavok.cpp:118
namespace ns_BSHavok_KillSDM {
struct HavokThreadMemorySink {
    virtual void Destroy(uint32_t flags);
};

extern HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;  // the current instance

void bhkWorld_QuitSystem();

// Destroys the current instance BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink (its first virtual function, flags 0) and clears it, then runs
// bhkWorld_QuitSystem.
void BSHavok_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink) {
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = 0;
    }
    bhkWorld_QuitSystem();
}
}   // namespace ns_BSHavok_KillSDM

// @f4 0x141dbb030  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BSThread_BSHavok {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSThread_BSHavok: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSThread_BSHavok(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSThread_BSHavok

// @f4 0x141dbb050  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSThread_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSThread_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSThread_BSIntToType

// @f4 0x141dbb070  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSThread {
class BSThread;
class bhkThreadMemoryRouter
{
public:
    ~bhkThreadMemoryRouter();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    volatile long lRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPointer;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pPointer;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this) {
            First = arRHS.First;
            Second = arRHS.Second;
        }
        return *this;
    }
    T1 First;
    T2 Second;
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    K Key;                          // +0x00
    V Value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x18
};

template <class K, class V, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class E>
    struct Allocator;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue)
        {
            rValue = arValue;
            return true;
        }
        value_type& rValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;        // +0x08
    unsigned int uiLastFree;    // +0x0c
    entry_type* pSentinel;      // +0x10
};

typedef BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int> RouterTuple;
typedef BSTScatterTableEntry<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage> RouterEntry;
typedef BSTScatterTableTraits<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BSThread*>,
    BSTStaticHashMapBase<const BSThread*, RouterTuple, 96, BSTScatterTableDefaultHashPolicy>::Allocator<RouterEntry>,
    128> RouterTraits;
typedef BSTScatterTableKernel<RouterTraits> RouterKernel;

// src: PC_PDB_2019 0x141dbb070
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->Key == arKey && arFunctor(pEntry->Value)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        pEntry->~entry_type();
                    } else {
                        pEntry->~entry_type();
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
    return bRemoved;
}

template bool RouterKernel::ConditionalRemoveAt<RouterKernel::AlwaysMatchExtractValueFunctor>(RouterEntry*, unsigned int, const BSThread* const&, RouterKernel::AlwaysMatchExtractValueFunctor&);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSThread

// @f4 0x141dbb190  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSThread {
void BSTSmartPointer_operator_assign_BSHavok(void* dest, void* src);

struct HashNode {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    HashNode* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    HashNode* end;
};

struct ValueSlot {
    uint64_t unk00;
    uint32_t unk08;
};

bool BSTScatterTableKernel_GetAt_BSThread(HashTable* table, HashNode* apTable, uint32_t auiHashValue, uint64_t* aKey, ValueSlot* aValue)
{
    HashNode* found = 0;

    if (apTable) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)auiHashValue;
        HashNode* node = (HashNode*)((char*)apTable + index * 32);
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        ValueSlot* slot = (ValueSlot*)&found->unk08;
        if (slot != (ValueSlot*)(aValue + 0)) {
            BSTSmartPointer_operator_assign_BSHavok(aValue, slot);
            aValue->unk08 = slot->unk08;
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSThread

// @f4 0x141dbb230  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSThread {
struct RefCountedBlock;
void bhkThreadMemoryRouter_dtor(RefCountedBlock*);
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct Object {
    void* key;
    void* value;
    uint64_t unk10;
    void* unk18;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t pad[0x1008];
    Object* entries;
};

typedef void (*Callback)(Object*, void** value);

void BSTScatterTableBase_KillTable_BSThread(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Object* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                aFunctor(entry, &entry->value);
                void* object = entry->value;
                entry->unk18 = 0;
                if (object != nullptr && _InterlockedDecrement((long*)object) == 0)
                {
                    bhkThreadMemoryRouter_dtor((RefCountedBlock*)object);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, object, 0);
                }
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            table->count = 0;
            table->entries = nullptr;
        }
    }
    else
    {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSThread

// @f4 0x141dbb320  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSThread;
struct RouterObject {
    volatile long refCount;
};
struct RouterPtr {
    RouterObject* pPtr;
    RouterPtr(const RouterPtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    RouterPtr& BSTSmartPointer_operator_assign_BSHavok(const RouterPtr& arOther);
};
struct RouterValue {
    RouterPtr router;
    unsigned int uiCount;
    RouterValue(const RouterValue& arOther) : router(arOther.router), uiCount(arOther.uiCount) {}
    RouterValue& operator=(const RouterValue& arOther) {
        if (&arOther != this) {
            router.BSTSmartPointer_operator_assign_BSHavok(arOther.router);
            uiCount = arOther.uiCount;
        }
        return *this;
    }
};
struct HandlePair {
    BSThread const* key;
    RouterValue value;
    HandlePair(BSThread const* const& aKey, const RouterValue& aValue) : key(aKey), value(aValue) {}
};
struct HandleEntry {
    HandlePair pair;
    HandleEntry* next;
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BSThread(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141dbb320
bool HandleKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->pair) HandlePair(aKey, aValue);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->pair.key == aKey) {
                    pIter->pair.value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BSThread(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->pair.key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->pair) HandlePair(aKey, aValue);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->pair) HandlePair(aKey, aValue);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok

// @f4 0x141dbb4d0  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BSThread(void* self);
}

struct EntryOwner
{
    char pad_0[0x1018];
    void* entryList_1018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(self, self->entryList_1018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BSThread(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(self, self->entryList_1018, index, item, arg3, arg4);
    }
    return result;
}

// @f4 0x141dbb8c0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSThread {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct bhkThreadMemoryRouter {
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(bhkThreadMemoryRouter* data);

struct RefHolder {
    uint64_t unk00;
    bhkThreadMemoryRouter* data;
};

void BSTScatterTableDefaultKVStorage_dtor_BSThread(RefHolder* holder)
{
    bhkThreadMemoryRouter* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        bhkThreadMemoryRouter_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSThread

// @f4 0x141dbb920  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSThread {
// BSTScatterTableEntry_dtor_BSThread: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the block and returns the block to the small-block pool.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct bhkThreadMemoryRouter
{
    void bhkThreadMemoryRouter_dtor();

    long uiRefCount;
};

struct SharedHandle
{
    void BSTScatterTableEntry_dtor_BSThread();

    void* unk00;
    bhkThreadMemoryRouter* block;
    void* unk10;
    void* cached;
};

void SharedHandle::BSTScatterTableEntry_dtor_BSThread()
{
    bhkThreadMemoryRouter* shared = block;
    cached = 0;
    if (shared && _InterlockedDecrement(&shared->uiRefCount) == 0) {
        shared->bhkThreadMemoryRouter_dtor();
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSThread

// @f4 0x141dbb980  bscore/BSTScatterTable.h:753
namespace ns_BSTScatterTableKernel_dtor_BSThread {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSThread()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSThread

// @f4 0x141dbb990  bscore/bstsingleton.h:179
extern void* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;

void BSTSingletonSDM_HavokThreadMemorySink_BSTSingletonSDMOpStaticBuffer_dtor()
{
    BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = 0;
}

// @f4 0x141dbb9a0  bscore/bstsingleton.h:92
namespace ns_BSTSingletonSDMBase_dtor_HavokThreadMemorySink {
extern void* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;

void BSTSingletonSDMBase_dtor_HavokThreadMemorySink()
{
    BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_HavokThreadMemorySink

// @f4 0x141dbb9b0  bscore/bstsingleton.h:210
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_dtor()
{
}

// @f4 0x141dbb9c0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_bhkThreadMemoryRouter {
struct RefCountedBlock;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct LocalRefCountedBlock
{
    volatile long refCount;
};
void bhkThreadMemoryRouter_dtor(RefCountedBlock*);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_bhkThreadMemoryRouter(LocalRefCountedBlock** slot)
{
    LocalRefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    bhkThreadMemoryRouter_dtor((RefCountedBlock*)object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_bhkThreadMemoryRouter

// @f4 0x141dbba40
namespace ns_BSTTuple_dtor_bhkThreadMemoryRouter {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void bhkThreadMemoryRouter_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTTuple_dtor_bhkThreadMemoryRouter(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    bhkThreadMemoryRouter_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTTuple_dtor_bhkThreadMemoryRouter

// @f4 0x141dbbab0  bshavok/bshavok.cpp:91
namespace ns_HavokThreadMemorySink_dtor {
extern unsigned char HavokThreadMemorySink_vftable[];  // HavokThreadMemorySink vftable
extern unsigned char BSTEventSink_BSThreadEvent_ThreadEvent_vftable[];  // BSTEventSink<BSThreadEvent::ThreadEvent> vftable
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence
extern unsigned HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;         // thread-memory map size
extern unsigned HavokThreadMemorySink_HavokThreadMemoryMap_uiFree;         // thread-memory map free count
extern unsigned HavokThreadMemorySink_HavokThreadMemoryMap_uiLastFree;         // thread-memory map last free count
extern void* HavokThreadMemorySink_HavokThreadMemoryMap_pTable;            // thread-memory map table
extern void* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;            // singleton instance pointer

// Thread-local allocation tag at .tls + 0x9c0.
extern "C" __declspec(thread) int etMemContextS;

extern void BSThreadEvent_UnregisterSink(void* apSink);                        // BSThreadEvent::UnregisterSink
extern void BSTScatterTableKernel_NoOpFunctor_BSThread(void* apKey, void* apValue);          // map slot functor
extern void bhkThreadMemoryRouter_dtor(void* apRouter);                      // bhkThreadMemoryRouter::~bhkThreadMemoryRouter
extern void MemoryManager_UpdateInitState(void* apBuffer, void* apFence);       // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void* apBuffer, void* apObject, bool abZero); // MemoryManager::Deallocate

// One slot of the thread-memory router map.  src: PDB 1.10.155
struct RouterTableEntry
{
    const void* pKey;              // 0x00  BSThread const*
    void* pRouter;                 // 0x08  BSTSmartPointer<bhkThreadMemoryRouter>
    unsigned int uiHash;           // 0x10
    char pad[4];                   // 0x14
    RouterTableEntry* pNext;       // 0x18
};

// Saves the thread-local allocation tag on construction.
struct ThreadMemorySinkTagGuard
{
    int saved;
    ThreadMemorySinkTagGuard() : saved(etMemContextS) { etMemContextS = 50; }
};

struct HavokThreadMemorySink
{
    void* __vftable;  // 0x00
};

// ~HavokThreadMemorySink  // src: PC_PDB_2019 0x141dbbab0
void HavokThreadMemorySink_dtor(HavokThreadMemorySink* self)
{
    self->__vftable = HavokThreadMemorySink_vftable;
    ThreadMemorySinkTagGuard guard;

    BSThreadEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink);

    RouterTableEntry* pTable = (RouterTableEntry*)HavokThreadMemorySink_HavokThreadMemoryMap_pTable;
    unsigned int uiSize;
    if (pTable != nullptr)
    {
        uiSize = HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pTable->pNext != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSThread(&pTable->pKey, &pTable->pRouter);
                    void* pRouter = pTable->pRouter;
                    pTable->pNext = nullptr;
                    if (pRouter != nullptr &&
                        _InterlockedDecrement((long*)pRouter) == 0)
                    {
                        bhkThreadMemoryRouter_dtor(pRouter);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pRouter, false);
                    }
                }
                ++pTable;
            } while (uiSize != 0);
            uiSize = HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;
        }
    }
    else
    {
        uiSize = 0;
        HavokThreadMemorySink_HavokThreadMemoryMap_uiSize = 0;
    }

    HavokThreadMemorySink_HavokThreadMemoryMap_uiFree = uiSize;
    HavokThreadMemorySink_HavokThreadMemoryMap_uiLastFree = uiSize;
    etMemContextS = guard.saved;
    BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = nullptr;
    self->__vftable = BSTEventSink_BSThreadEvent_ThreadEvent_vftable;
}
}   // namespace ns_HavokThreadMemorySink_dtor

// @f4 0x141dbbbf0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSHavok {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void bhkThreadMemoryRouter_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSHavok(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0) {
            bhkThreadMemoryRouter_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSHavok

// @f4 0x141dbbc70  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSHavok_2 {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* BSTSmartPointer_operator_assign_BSHavok_2(RefCountedPtr* a_this, RefCountedObject* apRhs)
{
    RefCountedObject* old = a_this->ptr;
    if (apRhs != old) {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        a_this->ptr = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            bhkThreadMemoryRouter_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSHavok_2

// @f4 0x141dbbce0  bscore/bsttuple.h:46
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Assigns the source to the target: the common part with BSTSmartPointer_operator_assign_BSHavok and the 32-bit value at +0x8, unless both are
// the same object; returns the target.
char* BSTTuple_operator_assign(char* target, const char* source)
{
    if (source != target) {
        BSTSmartPointer_operator_assign_BSHavok(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return target;
}

// @f4 0x141dbbd30  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSThread {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Assigns the source to the object the holder points to (BSTSmartPointer_operator_assign_BSHavok and the 32-bit value at +0x8), unless it is
// that object; answers true.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSThread(char** holder, void* unused, const char* arValue)
{
    char* target = *holder;
    if (arValue != target) {
        BSTSmartPointer_operator_assign_BSHavok(target, arValue);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(arValue + 8);
    }
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSThread

// @f4 0x141dbbd70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSThread {
struct Object;
struct bhkThreadMemoryRouter;

struct Object
{
    uint8_t pad0[0x8];
    bhkThreadMemoryRouter* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct bhkThreadMemoryRouter
{
    int uiRefCount; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* bhkThreadMemoryRouter_dtor(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSThread(Object* apArg1, int apArg2)
{
    bhkThreadMemoryRouter* value = apArg1->m8;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->uiRefCount) == 0)
        {
            bhkThreadMemoryRouter_dtor(value, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSThread

// @f4 0x141dbbe20
namespace ns_HavokThreadMemorySink_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void HavokThreadMemorySink_dtor(void*, int);

void* HavokThreadMemorySink_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HavokThreadMemorySink_dtor(apArg1, apArg2);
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
}   // namespace ns_HavokThreadMemorySink_scalar_deleting_dtor

// @f4 0x141dbbe80
namespace ns_bhkThreadMemoryRouter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkThreadMemoryRouter_dtor(void*, int);

void* bhkThreadMemoryRouter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkThreadMemoryRouter_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkThreadMemoryRouter_scalar_deleting_dtor

// @f4 0x141dbbfa0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSThread {
struct Arg1;
struct Object;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Member8_Object
{
	char data[0x1018];
	unsigned __int64 u1018;
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC_uint64(void*, unsigned __int64, unsigned int);
void BSTScatterTableKernel_GetAt_BSThread(void*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void BSTHashMapBase_GetAt_BSThread(Object* apThis, Arg1* aKey, unsigned __int64 aValue)
{
	Member8_Object* t = &apThis->k8;
	Local8 kLocal8;
	BSCRC32_GenerateCRC_uint64(&kLocal8, aKey->u0, 0);
	BSTScatterTableKernel_GetAt_BSThread(t, t->u1018, kLocal8.u0, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSThread

// @f4 0x141dbc050  bscore/BSTScatterTable.h:1133
uint64_t BSCRC32_GenerateCRC_uint64(uint64_t, uint64_t, uint32_t);
uint64_t BSTScatterTableKernel_GetAt_BSThread(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t BSTScatterTableBase_GetAtImpl_BSThread(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aKey);
    BSCRC32_GenerateCRC_uint64(reinterpret_cast<uintptr_t>(&outputValue1), value1, 0);
    const uint32_t value3 = outputValue1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x1018);
    const uint64_t callResult2 = BSTScatterTableKernel_GetAt_BSThread(self, value4, value3, aKey, aValue);
    return callResult2;
}

// @f4 0x141dbc0b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSThread {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSThread(HashTable* table, HashEntry* apTable)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &apTable[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSThread

// @f4 0x141dbc100  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSThread_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSThread_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSThread_Hash

// @f4 0x141dbc170  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_HavokThreadMemorySink {
extern unsigned char BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;
void* HavokThreadMemorySink_ctor(void*);

void BSTSingletonSDM_InitSDM_HavokThreadMemorySink()
{
    if (BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = HavokThreadMemorySink_ctor(BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HavokThreadMemorySink

// @f4 0x141dbc1a0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_HavokThreadMemorySink {
extern unsigned char BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;
void* HavokThreadMemorySink_ctor(void*);

void BSTSingletonSDMBase_InitSDM_HavokThreadMemorySink()
{
    if (BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = HavokThreadMemorySink_ctor(BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HavokThreadMemorySink

// @f4 0x141dbc1f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HavokThreadMemorySink {
class HavokThreadMemorySink {
public:
    virtual void Destroy(bool releaseStorage);
};
extern HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_HavokThreadMemorySink() {
    if (BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink) {
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HavokThreadMemorySink

// @f4 0x141dbc220  bscore/bstsingleton.h:128
// `anonymous_namespace'::HavokThreadMemorySink: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_HavokThreadMemorySink {
public:
    virtual ~Anonymous_namespace_HavokThreadMemorySink();
};

extern Anonymous_namespace_HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::HavokThreadMemorySink,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::HavokThreadMemorySink>>>
struct Anonymous_namespace_HavokThreadMemorySinkSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_HavokThreadMemorySinkSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink_global) {
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink_global->~Anonymous_namespace_HavokThreadMemorySink();
        BSTSingletonSDMBase_pinstanceS_HavokThreadMemorySink_global = nullptr;
    }
}

// @f4 0x141dbc250  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSThread()
{
}

// @f4 0x141dbc650  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSThread {
struct BSTScatterTableBase_Rehash_BSThread_Bucket {
    void* key;
    void* unknown8;
    void* unknown10;
    void* used;
};

struct BSTScatterTableBase_Rehash_BSThread_Table {
    uint32_t unknown0;
    uint32_t capacity;
    uint32_t unknown8;
    uint32_t unknownC;
    char unknown10[8];
    BSTScatterTableBase_Rehash_BSThread_Bucket inlineBuckets[0x80];
    BSTScatterTableBase_Rehash_BSThread_Bucket* buckets;

    void BSTScatterTableBase_Rehash_BSThread();
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, int seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2(BSTScatterTableBase_Rehash_BSThread_Table* table, BSTScatterTableBase_Rehash_BSThread_Bucket* buckets, uint32_t hash, BSTScatterTableBase_Rehash_BSThread_Bucket* source);

// Doubles the bucket count (starting at 128, in the inline storage) and reinserts every used entry of the old buckets.
void BSTScatterTableBase_Rehash_BSThread_Table::BSTScatterTableBase_Rehash_BSThread()
{
    uint32_t oldCount = capacity;
    BSTScatterTableBase_Rehash_BSThread_Bucket* old = buckets;
    uint32_t newCount = oldCount ? oldCount * 2 : 0x80;
    BSTScatterTableBase_Rehash_BSThread_Bucket* fresh = inlineBuckets;
    capacity = newCount;
    unknown8 = newCount;
    buckets = fresh;
    unknownC = newCount;
    if (fresh && newCount) {
        uint32_t remaining = newCount;
        do {
            fresh->used = 0;
            fresh++;
            remaining--;
        } while (remaining);
    }
    if (old && oldCount) {
        uint32_t remaining = oldCount;
        do {
            remaining--;
            if (old->used) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, old->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2(this, buckets, hash, old);
            }
            old++;
        } while (remaining);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSThread

// @f4 0x141dbc700  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_bhkThreadMemoryRouter_Release {
class MemoryManager;

struct bhkThreadMemoryRouter {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void bhkThreadMemoryRouter_dtor(bhkThreadMemoryRouter* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(bhkThreadMemoryRouter* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0) {
        bhkThreadMemoryRouter_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_bhkThreadMemoryRouter_Release

// @f4 0x141dbc750  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSThread {
struct Sub
{
    char pad00[0x1018];
    void* table;   // 0x1018
};

class Owner
{
public:
    void* BSTHashMapBase_RemoveAt_BSThread(void** key, void* value);

    char pad00[8];
    Sub sub;   // 0x08
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, void* key, int flag);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSThread(Sub* self, void* table, uint32_t hash, void** key, void** value);

void* Owner::BSTHashMapBase_RemoveAt_BSThread(void** aKey, void* value)
{
    Sub* s = &sub;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    void* v = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSThread(s, s->table, hash, aKey, &v);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSThread

// @f4 0x141dbc7b0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSThread {
// src: PDB 1.10.155
struct AlwaysMatchExtractValueFunctor {
    void* value;
    AlwaysMatchExtractValueFunctor(void* v) : value(v) {}
};

__int64 BSTScatterTableKernel_ConditionalRemoveAt_BSThread(void* self, void* apTable, unsigned int auiHashValue, void* aKey, AlwaysMatchExtractValueFunctor& functor);

// BSTScatterTableKernel<...>::RemoveAt // src: PDB 1.10.155
__int64 BSTScatterTableKernel_RemoveAt_BSThread(void* self, void* apTable, unsigned int auiHashValue, void* aKey, void* aValue)
{
    return BSTScatterTableKernel_ConditionalRemoveAt_BSThread(self, apTable, auiHashValue, aKey, AlwaysMatchExtractValueFunctor(aValue));
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSThread

// @f4 0x141dbc7e0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSThread {
void BSCRC32_GenerateCRC_uint64(uint64_t, uint64_t, uint64_t);
void BSTScatterTableKernel_ConditionalRemoveAt_BSThread(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_RemoveAtImpl_BSThread(int64_t self,uint64_t *aKey,uint64_t aValue)

{

  uint32_t auStackX_8 [2];

  uint64_t uStackX_18;

  BSCRC32_GenerateCRC_uint64((uint64_t)(auStackX_8),(uint64_t)(*aKey),(uint64_t)(0));

  uStackX_18 = aValue;

  BSTScatterTableKernel_ConditionalRemoveAt_BSThread((uint64_t)(self),(uint64_t)(*(uint64_t *)(self + 0x1018)),(uint64_t)(auStackX_8[0]),(uint64_t)(aKey),(uint64_t)(&uStackX_18));

  return;

}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSThread

// @f4 0x141dbc840  bscore/bsttuple.h:37
namespace ns_BSTTuple_Set {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
};

void BSTSmartPointer_operator_assign_BSHavok();

void BSTTuple_Set(Object* apThis, Arg1* aRhs)
{
	BSTSmartPointer_operator_assign_BSHavok();
	unsigned int v0 = aRhs->u8;
	apThis->u8 = v0;
}
}   // namespace ns_BSTTuple_Set

// @f4 0x141dbc880  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2

// @f4 0x141dbca20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2 {
struct BSThread;
struct bhkThreadMemoryRouter;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
struct BSTSmartPointer
{
    T* ptr;
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T, class V, int N, class H> struct BSTStaticHashMapBase;


struct BSThreadValue
{
    BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount> router;
    uint32_t index;
};

struct ScatterTableTraits
{
    const BSThread* key;
    BSThreadValue value;
    BSTScatterTableDefaultKVStorage* storage;
    BSTScatterTableDefaultHashPolicy<const BSThread*>* hashPolicy;
};

struct ScatterTableAllocator
{
    BSTScatterTableEntry<const BSThread*, BSThreadValue, BSTScatterTableDefaultKVStorage>* entry;
};

struct ScatterTableKernel
{
    char pad00[0x1018];
    void* entries;
};

struct ScatterTableBase
{
    char pad00[0x1018];
    void* entries;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(ScatterTableKernel* table, void* entries, uint32_t hash,
                          const BSThread* const* key, const BSThreadValue* value,
                          NoOpPreviousValueFunctor* functor);
extern void BSTScatterTableBase_Rehash_BSThread(ScatterTableBase* table);

template <class Traits, int Capacity>
struct BSTScatterTableBase
{
    bool SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue);
};

// src: PC_PDB_2019 0x141dbca20
bool BSTScatterTableBase<ScatterTableTraits, 128>::SetAtImpl(const BSThread* const& aKey, const BSThreadValue& aValue)
{
    uint32_t hashOut;
    BSCRC32_GenerateCRC_uint64(&hashOut, aKey, 0);
    uint32_t hash = hashOut;
    NoOpPreviousValueFunctor functor;
    bool inserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(reinterpret_cast<ScatterTableKernel*>(this),
                                  reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                  hash, &aKey, &aValue, &functor);
    while (!inserted) {
        BSTScatterTableBase_Rehash_BSThread(reinterpret_cast<ScatterTableBase*>(this));
        inserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok(reinterpret_cast<ScatterTableKernel*>(this),
                                 reinterpret_cast<ScatterTableKernel*>(this)->entries,
                                 hash, &aKey, &aValue, &functor);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSThread_BSTTuple_BSHavok_2

// @f4 0x141dbcac0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSThread {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Assigns the source to the object's member at +0x8 (BSTSmartPointer_operator_assign_BSHavok plus its 32-bit value at +0x8), unless it is that
// member already.
void BSTScatterTableDefaultKVStorage_SetValue_BSThread(char* object, const char* aValue)
{
    char* member = object + 8;
    if (aValue != member) {
        BSTSmartPointer_operator_assign_BSHavok(member, aValue);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(aValue + 8);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSThread

// @f4 0x141dbcaf0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_BSThread {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Copies the source into the object's member at +0x8 (BSTSmartPointer_operator_assign_BSHavok and the 32-bit value at +0x8), unless it is that
// member already.
void BSTScatterTableEntry_SetValue_BSThread(char* object, const char* aValue)
{
    char* member = object + 8;
    if (aValue != member) {
        BSTSmartPointer_operator_assign_BSHavok(member, aValue);
        *reinterpret_cast<uint32_t*>(member + 8) = *reinterpret_cast<const uint32_t*>(aValue + 8);
    }
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSThread

// @f4 0x142af85e0  bshavok/bshavok.cpp:102
void atexit_HavokThreadMemorySink_HavokThreadMemoryMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_HavokThreadMemorySink_HavokThreadMemoryMap()
{
    atexit_atonexit(atexit_HavokThreadMemorySink_HavokThreadMemoryMap);
}

// @f4 0x142af85f0  bshavok/bshavok.cpp:103
namespace ns_init_HavokThreadMemorySink_MapLock {
void atexit_HavokThreadMemorySink_MapLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_HavokThreadMemorySink_MapLock()
{
    atexit_atonexit(atexit_HavokThreadMemorySink_MapLock);
}
}   // namespace ns_init_HavokThreadMemorySink_MapLock

// @f4 0x142af8600  bshavok/bshavok.cpp:24
namespace ns_init_HavokStackThreadNameSC {
class BSFixedString;

extern BSFixedString HavokStackThreadNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HavokStackThreadNameSC();

// src: The initializer's string literal supplies the name.
void InitializeBSThreadFixedString()
{
    BSFixedString_ctor_char(&HavokStackThreadNameSC, "BSThread");
    atexit_atonexit(atexit_HavokStackThreadNameSC);
}
}   // namespace ns_init_HavokStackThreadNameSC

// @f4 0x142af8630  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSHavok {
extern float real_3f800000;
extern float fHk2BSScaleSC_BSHavok;
extern float fBS2HkScaleSC_BSHavok;

void init_bhkConvert_fBS2HkScaleSC_BSHavok()
{
    fBS2HkScaleSC_BSHavok = real_3f800000 / fHk2BSScaleSC_BSHavok;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSHavok

// @f4 0x142af8650  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSHavok;
extern float vBS2HkScaleSC_BSHavok;
extern float vBS2HkScaleSC_m128_f32_1_BSHavok;
extern float vBS2HkScaleSC_m128_f32_2_BSHavok;

void init_bhkConvert_vBS2HkScaleSC_BSHavok()
{
	vBS2HkScaleSC_BSHavok = fBS2HkScaleSC_BSHavok;
	vBS2HkScaleSC_m128_f32_1_BSHavok = fBS2HkScaleSC_BSHavok;
	vBS2HkScaleSC_m128_f32_2_BSHavok = fBS2HkScaleSC_BSHavok;
}

// @f4 0x142c00430
namespace ns_atexit_HavokThreadMemorySink_HavokThreadMemoryMap {
extern unsigned char HavokThreadMemorySink_HavokThreadMemoryMap_at_8[];
void BSTScatterTableBase_KillTable_BSThread(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSThread(void*);
void BSTScatterTableKernel_NoOpFunctor_BSThread();

void atexit_HavokThreadMemorySink_HavokThreadMemoryMap()
{
    BSTScatterTableBase_KillTable_BSThread(HavokThreadMemorySink_HavokThreadMemoryMap_at_8, BSTScatterTableKernel_NoOpFunctor_BSThread, 1);
    BSTScatterTableKernel_dtor_BSThread(HavokThreadMemorySink_HavokThreadMemoryMap_at_8);
}
}   // namespace ns_atexit_HavokThreadMemorySink_HavokThreadMemoryMap

// @f4 0x142c00460
namespace ns_atexit_HavokThreadMemorySink_MapLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_HavokThreadMemorySink_MapLock()
{
}
}   // namespace ns_atexit_HavokThreadMemorySink_MapLock

// @f4 0x142c00470
namespace ns_atexit_HavokStackThreadNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HavokStackThreadNameSC;
void BSFixedString_dtor(void *object);

void atexit_HavokStackThreadNameSC() { BSFixedString_dtor(&HavokStackThreadNameSC); }
}   // namespace ns_atexit_HavokStackThreadNameSC
