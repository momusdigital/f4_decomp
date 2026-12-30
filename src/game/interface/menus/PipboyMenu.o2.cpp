// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/AllocatorStub.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "fields/PipboyManager.h"
#include "types/MapMarkerData.h"

// @f4 0x140b97010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_11da5daa_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyMenu_lambda_11da5daa_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMenu_lambda_11da5daa_helper_func_cdecl

// @f4 0x140b97040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_1f3f8807_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PipboyMenu_lambda_1f3f8807_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMenu_lambda_1f3f8807_operator_call

// @f4 0x140b97060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMenu_lambda_1f3f8807_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyMenu_lambda_1f3f8807_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMenu_lambda_1f3f8807_helper_func_cdecl

// @f4 0x140b97090  bscore/BSTArray.h:700
// addr: 0x140b97090
// src: Fallout 4 PC_PDB_2019 0x140b97090 (BSTArray of TESObjectREFR handles, ForEach with a PipboyMenu lambda)
// BSTArray of TESObjectREFR handles, ForEach with the PipboyMenu lambda that
// notifies the travel marker state of every reference with map marker data.

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};


struct LocalTESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;

};

template <class T>
struct NiPointer {
    T* m_pObject;

    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

struct BSPointerHandle {
    uint32_t m_handle;
};

// TESObjectREFR::GetMapMarkerData
MapMarkerData* TESObjectREFR_GetMapMarkerData(LocalTESObjectREFR* apRef) throw();
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle& arHandle, LocalTESObjectREFR*& arPointer) throw();
// TravelMarkerStateChange::NotifyOfChange
void TravelMarkerStateChange_NotifyOfChange(const BSPointerHandle& arHandle, const MapMarkerData* apData, unsigned int auiValue, bool abFlag) throw();

struct NotifyLambda {
    unsigned int* m_pValue;

    void operator()(BSPointerHandle aHandle) const throw()
    {
        NiPointer<LocalTESObjectREFR> spRef;
        {
            LocalTESObjectREFR* pRaw = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aHandle, pRaw);
            spRef.m_pObject = pRaw;
        }
        if (spRef.m_pObject) {
            MapMarkerData* pData = TESObjectREFR_GetMapMarkerData(spRef.m_pObject);
            if (pData) {
                TravelMarkerStateChange_NotifyOfChange(aHandle, pData, *m_pValue, false);
            }
        }
    }
};

struct HandleIterator {
    BSPointerHandle* pCurrent;

    HandleIterator(BSPointerHandle* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const HandleIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    HandleIterator& operator++() { ++pCurrent; return *this; }
    BSPointerHandle& operator*() const { return *pCurrent; }
};

struct HandleArray {
    BSPointerHandle* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0C;
    unsigned int uiSize;

    HandleIterator begin() const
    {
        BSPointerHandle* pResult = 0;
        if (uiSize)
            pResult = pData;
        return HandleIterator(pResult);
    }

    HandleIterator end() const
    {
        if (uiSize == 0)
            return HandleIterator(0);
        return HandleIterator(pData + uiSize);
    }

    int BSTArray_ForEach_lambda_08aa2a5f(const NotifyLambda& arFunctor) const;
};

int HandleArray::BSTArray_ForEach_lambda_08aa2a5f(const NotifyLambda& arFunctor) const
{
    HandleIterator kIter = begin();
    HandleIterator kEnd = end();
    for (; kIter != kEnd; ++kIter) {
        HandleIterator& rIter = kIter;
        arFunctor(*rIter.pCurrent);
    }
    return 1;
}

// @f4 0x140b97180  bscore/BSTScatterTable.h:342
struct HashEntry16 {
    uint16_t key;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t value;
    HashEntry16* next;
};

struct HashTable16 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry16* end;
};

bool BSTScatterTableKernel_GetAt_ushort_char(HashTable16* table, HashEntry16* buckets, uint32_t hash, const uint16_t* key, uint64_t* out)
{
    HashEntry16* found = 0;
    if (buckets != 0) {
        HashEntry16* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint16_t wanted = *key;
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
        *out = found->value;
    return ok;
}

// @f4 0x140b971f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ushort_char {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_ushort_char(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ushort_char

// @f4 0x140b972b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;

    void Set(const uint16_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ushort_char(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint16_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ushort_char(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor

// @f4 0x140b97420  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableKernel {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_ushort_char(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableKernel(void* self, void* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(aKey), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ushort_char(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableKernel

// @f4 0x140b975d0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyMenu"
Registration* TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PipboyMenu", TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_ctor

// @f4 0x140b976f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_char {
// MemoryManager singleton state  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// BSTScatterTableKernel<...>::NoOpFunctor  // src: PDB 1.10.155
extern void BSTScatterTableKernel_NoOpFunctor_ushort_char(unsigned short* key, const char** value);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool zero);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned int* fence);

// BSTScatterTableEntry<unsigned short, const char*, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry {
    unsigned short Key;      // 0x00
    unsigned char pad02[6];  // 0x02
    const char* Value;       // 0x08
    ScatterEntry* pNext;     // 0x10
};                           // 0x18

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTableBase {
    unsigned char pad00[4];  // 0x00
    unsigned int uiSize;     // 0x04
    unsigned int uiFree;     // 0x08
    unsigned int uiLastFree; // 0x0c
    unsigned char pad10[16]; // 0x10
    ScatterEntry* pTable;    // 0x20
};

// BSTScatterTableBase<...>::~BSTScatterTableBase  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_ushort_char(ScatterTableBase* self)
{
    ScatterEntry* pTable = self->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = self->uiSize;
        while (i != 0)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_ushort_char(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
            }
            ++pTable;
        }
        pTable = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable, false);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    }
    else
    {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_char

// @f4 0x140b97854
// src: RTTI PipboyMenu, reasoned names for the two base interfaces
struct PipboyMenuPrimary
{
    virtual void* PipboyMenu_scalar_deleting_dtor(unsigned int flags) = 0;
    unsigned int refCount;
};

struct PipboyMenuSecondary
{
    virtual void* PipboyMenu_scalar_deleting_dtor(unsigned int flags) = 0;
};

// src: RTTI PipboyMenu
// The secondary slot forwards to the same deleting destructor as the primary slot.
class PipboyMenu : public PipboyMenuPrimary, public PipboyMenuSecondary
{
public:
    virtual void* PipboyMenu_scalar_deleting_dtor(unsigned int flags) override;

    template <class Count>
    explicit PipboyMenu(Count initialCount)
    {
        refCount = initialCount;
    }
};

template PipboyMenu::PipboyMenu(unsigned int);

// @f4 0x140b97880
namespace ns_BSTEventSink_IdleInputEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct IdleInputEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UIdleInputEvent@@@@)
template <>
class BSTEventSink<IdleInputEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<IdleInputEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<IdleInputEvent>* object, unsigned int flags)
{
    object->BSTEventSink<IdleInputEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_IdleInputEvent_scalar_deleting_dtor

// @f4 0x140b978d0
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_ushort_char(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140b97920
namespace ns_PipboyMenu_scalar_deleting_dtor {
extern "C" void PipboyMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct PipboyMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PipboyMenu_scalar_deleting_dtor(unsigned int flag);
};

void *PipboyMenu::PipboyMenu_scalar_deleting_dtor(unsigned int flag)
{
    PipboyMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_PipboyMenu_scalar_deleting_dtor

// @f4 0x140b97960  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_char {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ushort_char(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_char

// @f4 0x140b97a50  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_char {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ushort_char(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_char

// @f4 0x140b97af0  bscore/BSTScatterTable.h:301
struct BSTScatterTableEntry
{
    uint16_t Key;
    uint8_t pad02[6];
    const char* Value;
    BSTScatterTableEntry* pNext;
};

class BSTScatterTableKernel
{
public:
    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, uint32_t aHashValue,
                                      const uint16_t& aKey) const;

private:
    uint8_t gap00;
    uint32_t uiSize;
    uint8_t pad08[8];
    const BSTScatterTableEntry* pTerminator;
};

// src: PC_PDB_2019 0x140b97af0
const BSTScatterTableEntry* BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable,
                                                         uint32_t aHashValue,
                                                         const uint16_t& aKey) const
{
    const BSTScatterTableEntry* result = nullptr;
    if (apTable != nullptr)
    {
        const BSTScatterTableEntry* entry = &apTable[aHashValue & (uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != nullptr && entry != pTerminator);
        }
    }
    return result;
}

// @f4 0x140b97b50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ushort_char {
void BSCRC32_GenerateCRC_2(uint32_t *hash, uint32_t key, uint32_t seed);

struct HashEntry {
    uint16_t key;
    uint16_t unk02;
    uint32_t unk04;
    uint64_t value;
    HashEntry *next;
};

struct HashTable {
    uint32_t unk000;
    uint32_t mask;
    uint32_t unk008;
    uint32_t unk00c;
    HashEntry *end;
    uint64_t unk018;
    HashEntry *buckets;
};

bool BSTScatterTableBase_GetAtImpl_ushort_char(HashTable *table, const uint16_t *aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ushort_char

// @f4 0x140b97c00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<ushort, char*>: one slot of the hash table.
struct UshortCharEntry {
    uint16_t key;
    void* value;
    UshortCharEntry* next;
};

// BSTScatterTableKernel for keys ushort and values char*: the counts of a hash table.
struct UshortCharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UshortCharEntry* GetNewEntry(UshortCharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UshortCharEntry* UshortCharEntryKernel::GetNewEntry(UshortCharEntry* entries)
{
    UshortCharEntry* entry = nullptr;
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

// @f4 0x140b97cd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_char {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ushort_char()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_char

// @f4 0x140b97ce0  game/interface/menus/PipboyMenu.h:92
// src: REASONED compares the selected unsigned field with zero.
bool IsByteAt258Positive(const uint8_t* fields) {
    return fields[600] > 0;
}

// @f4 0x140b97cf0  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_unsigned_short_char_QKey(void* object)
{
    return object;
}

// @f4 0x140b97d00  bscore/BSTScatterTable.h:77
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* BSTScatterTableEntry_QKey_ushort_char(UnkObject* self)
{
    return self;
}

// @f4 0x140b97d10  game/interface/Interface3DRenderer.h:205
struct Obj {
    char m_pad_0x0[0x1b0];
    void* m_value;
};

void* Interface3D_Renderer_QNativeAspectCamera(Obj* self) { return self->m_value; }

// @f4 0x140b97d20  game/interface/PipboyManager.h:90
// movzx eax, byte ptr [rcx + 0x1c4]. // src: reasoned name

unsigned char PipboyManager_QPipboyExamineMode(void* self, void* a2)
{
    return *(unsigned char *)&((fields::PipboyManager *)self)->bPipboyExamineMode;
}

// @f4 0x140b97d30  game/interface/PipboyManager.h:88
// PipboyManager_QPipboyLowered: whether the 32-bit value at +0x1A8 is not zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint32_t value;  // 1A8

    bool PipboyManager_QPipboyLowered();
};

bool Object::PipboyManager_QPipboyLowered()
{
    return value != 0;
}

// @f4 0x140b97d40  bsdevices/UserEventDefines.h:164
extern int UserEvents_QQuickData_local_static_guard;
extern unsigned char UserEvents_QQuickData_QuickDataStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickData_QuickDataStr();

void* UserEvents_QQuickData()
{
    if ((UserEvents_QQuickData_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickData_local_static_guard = UserEvents_QQuickData_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickData_QuickDataStr, "QuickData");
        atexit_atonexit(atexit_UserEvents_QQuickData_QuickDataStr);
    }
    return UserEvents_QQuickData_QuickDataStr;
}

// @f4 0x140b97da0  bsdevices/UserEventDefines.h:165
namespace ns_UserEvents_QQuickInventory {
extern int UserEvents_QQuickInventory_local_static_guard;
extern unsigned char UserEvents_QQuickInventory_QuickInventoryStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickInventory_QuickInventoryStr();

void* UserEvents_QQuickInventory()
{
    if ((UserEvents_QQuickInventory_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickInventory_local_static_guard = UserEvents_QQuickInventory_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickInventory_QuickInventoryStr, "QuickInventory");
        atexit_atonexit(atexit_UserEvents_QQuickInventory_QuickInventoryStr);
    }
    return UserEvents_QQuickInventory_QuickInventoryStr;
}
}   // namespace ns_UserEvents_QQuickInventory

// @f4 0x140b97e00  bsdevices/UserEventDefines.h:184
namespace ns_UserEvents_QQuickMap {
extern int UserEvents_QQuickMap_local_static_guard;
extern unsigned char UserEvents_QQuickMap_QuickMapStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickMap_QuickMapStr();

void* UserEvents_QQuickMap()
{
    if ((UserEvents_QQuickMap_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickMap_local_static_guard = UserEvents_QQuickMap_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickMap_QuickMapStr, "QuickMap");
        atexit_atonexit(atexit_UserEvents_QQuickMap_QuickMapStr);
    }
    return UserEvents_QQuickMap_QuickMapStr;
}
}   // namespace ns_UserEvents_QQuickMap

// @f4 0x140b97e60  bsdevices/UserEventDefines.h:185
namespace ns_UserEvents_QQuickRadio {
extern int UserEvents_QQuickRadio_local_static_guard;
extern unsigned char UserEvents_QQuickRadio_QuickRadioStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickRadio_QuickRadioStr();

void* UserEvents_QQuickRadio()
{
    if ((UserEvents_QQuickRadio_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickRadio_local_static_guard = UserEvents_QQuickRadio_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickRadio_QuickRadioStr, "QuickRadio");
        atexit_atonexit(atexit_UserEvents_QQuickRadio_QuickRadioStr);
    }
    return UserEvents_QQuickRadio_QuickRadioStr;
}
}   // namespace ns_UserEvents_QQuickRadio

// @f4 0x140b97ec0  bsdevices/UserEventDefines.h:187
namespace ns_UserEvents_QQuickStats {
extern int UserEvents_QQuickStats_local_static_guard;
extern unsigned char UserEvents_QQuickStats_QuickStatsStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickStats_QuickStatsStr();

void* UserEvents_QQuickStats()
{
    if ((UserEvents_QQuickStats_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickStats_local_static_guard = UserEvents_QQuickStats_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickStats_QuickStatsStr, "QuickStats");
        atexit_atonexit(atexit_UserEvents_QQuickStats_QuickStatsStr);
    }
    return UserEvents_QQuickStats_QuickStatsStr;
}
}   // namespace ns_UserEvents_QQuickStats

// @f4 0x140b97f30  bsdevices/UserEventDefines.h:201
namespace ns_UserEvents_QSelect {
extern int UserEvents_QSelect_local_static_guard;
extern unsigned char UserEvents_QSelect_SelectStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSelect_SelectStr();

void* UserEvents_QSelect()
{
    if ((UserEvents_QSelect_local_static_guard & 1) == 0)
    {
        UserEvents_QSelect_local_static_guard = UserEvents_QSelect_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSelect_SelectStr, "Select");
        atexit_atonexit(atexit_UserEvents_QSelect_SelectStr);
    }
    return UserEvents_QSelect_SelectStr;
}
}   // namespace ns_UserEvents_QSelect

// @f4 0x140b97fe0  bscore/bstevent.h:131
namespace ns_BSTEventSource_IdleInputEvent_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_IdleInputEvent_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_IdleInputEvent_RegisterSink

// @f4 0x140b98190  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_char {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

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
extern "C" void BSTScatterTableKernel_SetAt_ushort_char_BSTScatterTableHeapAllocator(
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

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_ushort_char();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_ushort_char() {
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
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_ushort_char_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_char

// @f4 0x140b982b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ushort_char_BSTScatterTableHeapAllocator {

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ushort_char(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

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
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_ushort_char(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_char_BSTScatterTableHeapAllocator

// @f4 0x140b98400  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable
{
    void* m_flags;    // 0x00
    void* m_next;    // 0x08
    void* m_meta;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_ushort_char();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC_2(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableHeapAllocator(const unsigned short* a_key, void* a_value);
};

void HashTable::BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableHeapAllocator(const unsigned short* aKey, void* aValue)
{
    const unsigned int hash = HashKey(*aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_ushort_char_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash_ushort_char();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_char_BSTScatterTableHeapAllocator

// @f4 0x140b984f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_IdleInputEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_IdleInputEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_IdleInputEvent_UnregisterSink

// @f4 0x142a882c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMenu

// @f4 0x142a882f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a88300  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a88350  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu

// @f4 0x142a88360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu {
// src: reasoned â€” static-init thunk: hands the object at atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu to atexit_atonexit.
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu;
void atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu

// @f4 0x142a88370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu {
// src: reasoned - static-init thunk: hands the object at atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu to atexit_atonexit.
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu;
void atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu

// @f4 0x142a88380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu {
// src: reasoned - static-init thunk: hands the object at atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu to atexit_atonexit.
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu;
void atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu

// @f4 0x142a88390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu {
// src: reasoned - static-init thunk: hands the object at atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu to atexit_atonexit.
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu;
void atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu

// @f4 0x142a883a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyMenu {
extern float DEG_1_PipboyMenu;
extern float DEG_15_PipboyMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyMenu()
{
    DEG_15_PipboyMenu = DEG_1_PipboyMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyMenu

// @f4 0x142a883c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyMenu {
extern float DEG_TO_RAD_PipboyMenu;
extern float DEG_1_PipboyMenu;

void init_DEG_1_PipboyMenu()
{
    DEG_1_PipboyMenu = DEG_TO_RAD_PipboyMenu;
}
}   // namespace ns_init_DEG_1_PipboyMenu

// @f4 0x142a883e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyMenu, 0);
}

// @f4 0x142a883f0  game/interface/menus/PipboyMenu.cpp:138
namespace ns_init_PipboyTutorialEventMap {
// src: reasoned - static-init thunk: hands the object at atexit_PipboyTutorialEventMap to atexit_atonexit.
extern "C" char atexit_PipboyTutorialEventMap;
void atexit_atonexit(void*);

void init_PipboyTutorialEventMap()
{
    atexit_atonexit(&atexit_PipboyTutorialEventMap);
}
}   // namespace ns_init_PipboyTutorialEventMap

// @f4 0x142a88400  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyMenu {
extern float fHk2BSScaleSC_PipboyMenu;
extern float fBS2HkScaleSC_PipboyMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyMenu()
{
    fBS2HkScaleSC_PipboyMenu = 1.0f / fHk2BSScaleSC_PipboyMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyMenu

// @f4 0x142a88490  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMenu {
extern float DEG_15_PipboyMenu;
extern float fMaxAngleToConsiderForwardC_PipboyMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMenu()
{
    fMaxAngleToConsiderForwardC_PipboyMenu = DEG_15_PipboyMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMenu

// @f4 0x142a88590  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyMenu {
extern float DEG_1_PipboyMenu;
extern float fSmallAngleS_PipboyMenu;

void init_Movement_Constants_fSmallAngleS_PipboyMenu()
{
    fSmallAngleS_PipboyMenu = DEG_1_PipboyMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyMenu

// @f4 0x142a885b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyMenu {
extern float DEG_1_PipboyMenu;
extern float fSmallAngleSpeedS_PipboyMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyMenu()
{
    fSmallAngleSpeedS_PipboyMenu = DEG_1_PipboyMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyMenu

// @f4 0x142a885d0  game/interface/menus/PipboyMenu.cpp:56
namespace ns_init_g_PipboyMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_CreateMenu();

uint64_t init_g_PipboyMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PipboyMenu", (void*)&TMenuFactory_PipboyMenu_g_pPipboyMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PipboyMenuFactory

// @f4 0x142a88730  game/interface/menus/PipboyMenu.cpp:1264
namespace ns_init_spInputLayer_PipboyMenu {
// src: reasoned - registration thunk: hands the callback atexit_spInputLayer_PipboyMenu to atexit_atonexit.
void atexit_spInputLayer_PipboyMenu();
void atexit_atonexit(void (*fn)());

void init_spInputLayer_PipboyMenu()
{
    atexit_atonexit(atexit_spInputLayer_PipboyMenu);
}
}   // namespace ns_init_spInputLayer_PipboyMenu

// @f4 0x142a88740  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_PipboyMenu;
extern float vBS2HkScaleSC_PipboyMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyMenu()
{
    vBS2HkScaleSC_PipboyMenu = fBS2HkScaleSC_PipboyMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyMenu = fBS2HkScaleSC_PipboyMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyMenu = fBS2HkScaleSC_PipboyMenu;
}

// @f4 0x142a88770  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyMenu {
extern float fHk2BSScaleSC_PipboyMenu;
extern float vHk2BSScaleSC_PipboyMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyMenu()
{
    vHk2BSScaleSC_PipboyMenu = fHk2BSScaleSC_PipboyMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyMenu = fHk2BSScaleSC_PipboyMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyMenu = fHk2BSScaleSC_PipboyMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyMenu

// @f4 0x142bcf0b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bcf110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMenu

// @f4 0x142bcf120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMenu

// @f4 0x142bcf130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PipboyMenu

// @f4 0x142bcf140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PipboyMenu

// @f4 0x142bcf150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PipboyMenu

// @f4 0x142bcf160
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyTutorialEventMap_at_8;
void BSTScatterTableBase_dtor_ushort_char(void *object);

void atexit_PipboyTutorialEventMap() { BSTScatterTableBase_dtor_ushort_char(&PipboyTutorialEventMap_at_8); }

// @f4 0x142bcf170
namespace ns_atexit_UserEvents_QQuickData_QuickDataStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickData_QuickDataStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickData_QuickDataStr() { BSFixedString_dtor(&UserEvents_QQuickData_QuickDataStr); }
}   // namespace ns_atexit_UserEvents_QQuickData_QuickDataStr

// @f4 0x142bcf180
namespace ns_atexit_UserEvents_QQuickInventory_QuickInventoryStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickInventory_QuickInventoryStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickInventory_QuickInventoryStr() { BSFixedString_dtor(&UserEvents_QQuickInventory_QuickInventoryStr); }
}   // namespace ns_atexit_UserEvents_QQuickInventory_QuickInventoryStr

// @f4 0x142bcf190
namespace ns_atexit_UserEvents_QQuickMap_QuickMapStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickMap_QuickMapStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickMap_QuickMapStr() { BSFixedString_dtor(&UserEvents_QQuickMap_QuickMapStr); }
}   // namespace ns_atexit_UserEvents_QQuickMap_QuickMapStr

// @f4 0x142bcf1a0
namespace ns_atexit_UserEvents_QQuickRadio_QuickRadioStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickRadio_QuickRadioStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickRadio_QuickRadioStr() { BSFixedString_dtor(&UserEvents_QQuickRadio_QuickRadioStr); }
}   // namespace ns_atexit_UserEvents_QQuickRadio_QuickRadioStr

// @f4 0x142bcf1b0
namespace ns_atexit_UserEvents_QQuickStats_QuickStatsStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickStats_QuickStatsStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickStats_QuickStatsStr() { BSFixedString_dtor(&UserEvents_QQuickStats_QuickStatsStr); }
}   // namespace ns_atexit_UserEvents_QQuickStats_QuickStatsStr

// @f4 0x142bcf1c0
namespace ns_atexit_UserEvents_QSelect_SelectStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSelect_SelectStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSelect_SelectStr() { BSFixedString_dtor(&UserEvents_QSelect_SelectStr); }
}   // namespace ns_atexit_UserEvents_QSelect_SelectStr

// @f4 0x142bcf350
namespace ns_atexit_spInputLayer_PipboyMenu {
struct MemoryManager;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* spInputLayer_2;

int BSInputEnableLayer_DecRef(void* a_block);
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);
void MemoryManager_Deallocate(MemoryManager* a_manager, void* a_block, bool a_aligned);

// Frees the block held by spInputLayer_2 through the memory manager (set up first if needed), unless
// BSInputEnableLayer_DecRef says it must be kept.
void atexit_spInputLayer_PipboyMenu()
{
	void* block = spInputLayer_2;
	if (block && !BSInputEnableLayer_DecRef(block)) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
	}
}
}   // namespace ns_atexit_spInputLayer_PipboyMenu

// @f4 0x142bcf3b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strExamineMenuDisable;
void BSFixedString_dtor(void *object);

void atexit_PipboyMenu_ProcessEvent_strExamineMenuDisable() { BSFixedString_dtor(&strExamineMenuDisable); }
