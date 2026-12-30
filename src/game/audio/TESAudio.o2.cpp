// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stdarg.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include <stdio.h>
#include "TESObjectREFR.h"
#include <atomic>
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RemovedEntry.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/Descriptor.h"
#include "shared/ScatterEntry.h"
#include "BSTSingletonImplicit.h"
#include "BSSoundHandle.h"

// @f4 0x140c9e080  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_TESAudio_RepeaterData_Release {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSSoundHandle_FadeOutAndRelease(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_TESAudio_RepeaterData_Release(char* apPtr)
{
    if (apPtr != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(apPtr));
        if (interlockedDecrement == 0) {
            uint32_t value2 = *reinterpret_cast<uint32_t*>((apPtr + 0x4));
            if (value2 != 0xFFFFFFFF) {
                BSSoundHandle_FadeOutAndRelease((apPtr + 0x4), 0x1F4);
            }
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_TESAudio_RepeaterData_Release

// @f4 0x140c9e0e0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TESAudio {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, uint8_t flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct SpeechEntry {
    volatile long refCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_Release_TESAudio(SpeechEntry* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_TESAudio

// @f4 0x140c9e140  bscore/BSTArray.inl:1040
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}

// @f4 0x140c9e1c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_TESAudio {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

namespace TESAudio { namespace VoiceCategoryMgmt {
class SpeechEntry {
public:
    long refCount;
    static void operator delete(void* storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
    }
};
}}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* entry = pPtr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> SpeechPtr;

extern void BSTArray_DestructItems_TESAudio(void* self, unsigned int aiStartIndex, unsigned int aiCount);

template<>
// src: PC_PDB_2019 0x140c9e1c0
void BSTArray<SpeechPtr, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        SpeechPtr* next = static_cast<SpeechPtr*>(data);
        if (next) {
            for (unsigned i = 0, count = size; i < count; ++i, ++next)
                next->~SpeechPtr();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_TESAudio(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(SpeechPtr));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_TESAudio

// @f4 0x140c9e290  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint_BSSoundHandle {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_uint_BSSoundHandle(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint_BSSoundHandle

// @f4 0x140c9e2e0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_ChildMarkerSet {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_ChildMarkerSet(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_ChildMarkerSet

// @f4 0x140c9e330  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESAudio {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TESAudio(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESAudio

// @f4 0x140c9e380  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSSoundHandle_BSTScatterTableDefaultKVStorage {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BSSoundHandle_BSTScatterTableDefaultKVStorage(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSSoundHandle_BSTScatterTableDefaultKVStorage

// @f4 0x140c9e3a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x140c9e3c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_ChildMarkerSet {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_ChildMarkerSet(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ChildMarkerSet

// @f4 0x140c9e3e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_RepeaterData {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_RepeaterData(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_RepeaterData

// @f4 0x140c9e400  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CategoryDuckingType {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_CategoryDuckingType(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CategoryDuckingType

// @f4 0x140c9e420  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESAudio {
namespace TESAudio {
namespace VoiceCategoryMgmt {
class SpeechEntry;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140c9e420
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_TESAudio

// @f4 0x140c9e490  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSSoundHandle {
// BSTHashMapBase_RemoveAt_BSSoundHandle: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_BSSoundHandle(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_BSSoundHandle(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSSoundHandle

// @f4 0x140c9e4f0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSSoundHandle {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSSoundHandle(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSSoundHandle

// @f4 0x140c9e520  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSSoundHandle {
// BSTScatterTableBase_RemoveAtImpl_BSSoundHandle: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BSSoundHandle(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BSSoundHandle(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSSoundHandle

// @f4 0x140c9e580  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESAudio {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR>, BSTSmartPointer<RefAnimSounds>, ...>
struct ScatterEntry
{
    unsigned int Key;      // +0
    void* Value;           // +8
    ScatterEntry* pNext;   // +0x10
};

// BSTScatterTableBase for animation-sound references
struct ScatterTable
{
    unsigned char gap0;
    unsigned int uiSize;               // +4
    unsigned int uiFree;               // +8
    unsigned int uiLastFree;           // +0xC
    ScatterEntry* pTerminator;         // +0x10
    unsigned char gap18;
    ScatterEntry* pTable;              // +0x20
};

// Iterator of the same table
struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

static bool IsEmpty(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aiCRC, unsigned int key, int seed);
extern "C" void BSTSmartPointer_operator_assign_TESAudio(void* destination, const void* source);
extern "C" void BSTScatterTableEntry_dtor_TESAudio(ScatterEntry* entry);

// BSTScatterTableBase<...>::RemoveAtImpl  // src: PC_PDB_2019 0x140170950
ScatterIterator* BSTScatterTableBase_RemoveAtImpl_TESAudio(ScatterTable* table, ScatterIterator* result, const ScatterIterator* aWhere)
{
    ScatterEntry* pCurr = aWhere->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pNext = pCurr->pNext;
        if (pNext != nullptr)
        {
            if (pNext == table->pTerminator)
            {
                unsigned int aiCRC;
                BSCRC32_GenerateCRC_2(&aiCRC, pCurr->Key, 0);
                ScatterEntry* bucket = &table->pTable[aiCRC & (unsigned __int64)(table->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* predecessor = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (predecessor->pNext != pCurr)
                    {
                        do
                        {
                            predecessor = *link;
                            link = &predecessor->pNext;
                        } while (predecessor->pNext != pCurr);
                    }
                    predecessor->pNext = table->pTerminator;
                }
                pNext = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pNext->Key;

                BSTSmartPointer_operator_assign_TESAudio(&pCurr->Value, &pNext->Value);
                pCurr->pNext = pNext->pNext;
                if (pNext < pCurr)
                    ++pCurr;
            }
            BSTScatterTableEntry_dtor_TESAudio(pNext);
            ++table->uiFree;
        }
        while (IsEmpty(pCurr, aWhere->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = aWhere->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESAudio

// @f4 0x140c9e670  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_BSPointerHandle {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_BSPointerHandle(UnkOwner* a_this, const uint32_t* arElem)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *arElem, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(map, map->entries, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BSPointerHandle

// @f4 0x140c9e6c0  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_TESAudio {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTSetBase_RemoveElement_TESAudio(UnkOwner* a_this, const uint32_t* arElem)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *arElem, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType(map, map->entries, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_TESAudio

// @f4 0x140c9e710  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MenuModeCounterChangedEvent {
void BSTArray_RemoveFast_MenuModeCounterChangedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MenuModeCounterChangedEvent

// @f4 0x140c9e770  bscore/BSTArray.inl:1121
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_TESAudio_VoiceCategoryMgmt_SpeechEntry(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_TESAudio_VoiceCategoryMgmt_SpeechEntry_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_TESAudio_VoiceCategoryMgmt_SpeechEntry_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_TESAudio_VoiceCategoryMgmt_SpeechEntry(uiIndex, 1);
    return At(uiIndex);
}

// @f4 0x140c9e7e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_TESAudio_VoiceCategoryMgmt_SpeechEntry_BSTSmartPointerIntrusiveRefCount_uint {
extern void BSTArray_DestructItems_TESAudio(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_BSTSmartPointer_TESAudio_VoiceCategoryMgmt_SpeechEntry(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_DestructItems_TESAudio(self, aiIndex, aiHowMany);
    base->MoveItems(*reinterpret_cast<void**>(raw), aiIndex, base->size - moveCount, moveCount, 0x8);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_TESAudio_VoiceCategoryMgmt_SpeechEntry_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x140c9e860  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSSoundHandle {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_uint_BSSoundHandle(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSSoundHandle_AlwaysMatchFunctor(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint_BSSoundHandle

// @f4 0x140c9e8b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectREFR_BSTSetKeyValuePolicy(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_BSTSetKeyValuePolicy(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x140c9e900  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_ChildMarkerSet {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_ChildMarkerSet(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_ChildMarkerSet(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ChildMarkerSet

// @f4 0x140c9e950  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_RepeaterData {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_RepeaterData(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_RepeaterData(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_RepeaterData

// @f4 0x140c9e9a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CategoryDuckingType {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_CategoryDuckingType(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_CategoryDuckingType(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CategoryDuckingType

// @f4 0x140c9ea30  bscore/bsstring.h:813
// BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF: variadic wrapper that forwards its arguments as a va_list.
void BSStringT_char_128_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

void BSStringT_char_128_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_128_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
}

// @f4 0x140c9ea80  bscore/bsstring.h:717
struct StaticString {
    char buf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x80;
        if (maxLen > 0x80) {
            maxLen = 0x80;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}

// @f4 0x140c9ec00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSSoundHandle_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BSSoundHandle(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSSoundHandle_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BSSoundHandle(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSSoundHandle_BSTScatterTableHeapAllocator

// @f4 0x140c9ed50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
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
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140c9eef0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSSoundCategory {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSSoundCategory(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_SnapTransitionData(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSSoundCategory(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_SnapTransitionData(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSSoundCategory

// @f4 0x140c9f040  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSScene {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSScene(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableScrapAllocator(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSScene(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSScene_float_BSTScatterTableScrapAllocator(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSScene

// @f4 0x140c9f190  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_DuckingMgmt(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_DuckingMgmt(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2

// @f4 0x140c9f2e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_4 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ChildMarkerSet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESAudio_4(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ChildMarkerSet(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_4

// @f4 0x140c9f430  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_5 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESAudio_RepeaterData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESAudio_5(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESAudio_RepeaterData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_5

// @f4 0x140c9f580  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESAudio_6 {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_TESAudio_6(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESAudio_6

// @f4 0x140c9f710  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSoundHandle_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f710
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(HashMap_140c9f710* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BSSoundHandle(HashMap_140c9f710* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSSoundHandle_BSTScatterTableHeapAllocator(HashMap_140c9f710* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSSoundHandle_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BSSoundHandle(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSSoundHandle_BSTScatterTableHeapAllocator

// @f4 0x140c9f7a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct HashMap_140c9f7a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap_140c9f7a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(HashMap_140c9f7a0* map);

void BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap_140c9f7a0* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundCategory_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSSoundCategory_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSSoundCategory_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140c9f830  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSSoundCategory {
struct HashMap_140c9f830
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(HashMap_140c9f830* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SnapTransitionData(HashMap_140c9f830* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSSoundCategory(HashMap_140c9f830* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_SnapTransitionData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSSoundCategory

// @f4 0x140c9f8c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSScene {
struct HashMap_140c9f8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap_140c9f8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator(HashMap_140c9f8c0* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSScene(HashMap_140c9f8c0* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSScene_float_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSScene_float_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSScene

// @f4 0x140c9f950  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2 {
struct HashMap_140c9f950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(HashMap_140c9f950* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_DuckingMgmt(HashMap_140c9f950* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2(HashMap_140c9f950* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_Setting_TESAudio_TESAudio(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_DuckingMgmt(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_Setting_TESAudio_TESAudio_2

// @f4 0x140c9f9e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_4 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9f9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio(HashMap_140c9f9e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_ChildMarkerSet(HashMap_140c9f9e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESAudio_4(HashMap_140c9f9e0* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_ChildMarkerSet(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_4

// @f4 0x140c9fa70  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_5 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_2(HashMap_140c9fa70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESAudio_RepeaterData(HashMap_140c9fa70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESAudio_5(HashMap_140c9fa70* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_TESAudio_RepeaterData(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_5

// @f4 0x140c9fb00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_6 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140c9fb00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESAudio_3(HashMap_140c9fb00* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CategoryDuckingType(HashMap_140c9fb00* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_TESAudio_6(HashMap_140c9fb00* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESAudio_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CategoryDuckingType(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESAudio_6

// @f4 0x140c9fb90  game/audio/TESAudio.cpp:279
// Reasoned: six 16-bit slots at 0x10; sets one when the index is in range.
struct NonDialogSubCategory_SetCategoryAttenuation_Object
{
    void NonDialogSubCategory_SetCategoryAttenuation(int32_t index, uint16_t value);

    uint8_t  unk00[0x10];
    uint16_t slots[6]; // 0x10
};

void NonDialogSubCategory_SetCategoryAttenuation_Object::NonDialogSubCategory_SetCategoryAttenuation(int32_t index, uint16_t value)
{
    if (index < 6)
        slots[(uint32_t)index] = value;
}

// @f4 0x140c9fba0  game/audio/TESAudio.cpp:240
// Does nothing (an empty override or callback).
void NonDialogSubCategory_SetCategoryFrequency()
{
}

// @f4 0x140c9fbb0  game/audio/TESAudio.cpp:264
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonDialogSubCategory_SetCategoryMute(char* self, uint8_t abMuted, uint8_t abExclusive)
{
    if (abExclusive != 0) {
        *((self + 0x1E)) = abMuted;
        return;
    }
    *((self + 0x1F)) = abMuted;
}

// @f4 0x140c9fbc0  game/audio/TESAudio.cpp:246
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void NonDialogSubCategory_SetCategoryPaused(char* self, uint8_t abPaused, uint8_t abExclusive)
{
    if (abExclusive != 0) {
        *((self + 0x1C)) = abPaused;
        return;
    }
    *((self + 0x1D)) = abPaused;
}

// @f4 0x140c9fbd0  game/audio/TESAudio.cpp:239
// Does nothing (an empty override or callback).
void NonDialogSubCategory_SetCategoryVolume()
{
}

// @f4 0x140c9fbe0  game/audio/TESAudio.cpp:2133
// The state the setter stores into.
struct UnkState_140c9fbe0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
};

void TESAudio_VoiceCategoryMgmt_DuckingModeManager_SetCooldownMS(UnkState_140c9fbe0 *state, int32_t value)
{
    state->unk08 = value;
}

// @f4 0x140c9fbf0  bscore/bsstring.h:597
struct Object_141d306b0 {
    char unk00[0x88];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_char_128_FixedLengthMemoryManagementPol_SetLength(Object_141d306b0* object, unsigned long long width)
{
    object->width = (unsigned short)(width <= 0xffff ? width : 0xffff);
}

// @f4 0x140c9fc10  bscore/bsstring.h:600
// Reasoned: a 16-bit count at 0x8a, clamped.
struct BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength_Object
{
    void BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength(uint64_t count);

    uint8_t  unk00[0x8a];
    uint16_t count; // 0x8a
};

void BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength_Object::BSStringT_char_128_FixedLengthMemoryManagementPol_SetMaxLength(uint64_t value)
{
    count = (uint16_t)(value <= 0xFFFF ? value : 0xFFFF);
}

// @f4 0x140c9fc30  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_SetSize {
struct BGSMusicType;  // BGSMusicType

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BGSMusicType*, BSTSmallArrayHeapAllocator<16>>
struct BGSMusicTypePtrArraySmall16 : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSMusicTypePtrArraySmall16::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, sizeof(BGSMusicType*));
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, sizeof(BGSMusicType*));
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSMusicType_BSTSmallArrayHeapAllocator_16_SetSize

// @f4 0x140c9fe70  bscore/BSTArray.inl:1300
namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Swap {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Swap(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record16));
}
}   // namespace ns_BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_Swap

// @f4 0x140c9feb0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_TESAudio_SnapshotEntry_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_TESAudio_SnapshotEntry_16_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_TESAudio_SnapshotEntry_16_Swap

// @f4 0x140c9fed0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BGSHotloadCompletedEvent(void* array, uint32_t index, uint32_t count);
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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_BGSHotloadCompletedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink

// @f4 0x140ca0070  bscore/bstevent.h:166
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_MenuModeCounterChangedEvent(void* array, uint32_t index, uint32_t count);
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
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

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
            BSTArray_RemoveFast_MenuModeCounterChangedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_UnregisterSink

// @f4 0x140ca0210  game/audio/TESAudio.cpp:2138
namespace ns_TESAudio_VoiceCategoryMgmt_DuckingModeManager_Update {
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64(void);

extern bool TESAudio_DuckingMgmt_DialogueMenuDuckingQueued;

extern BSSpinLock TESAudio_DuckingMgmt_DuckingLock;

struct DuckingModeManager
{
    uint64_t CooldownStartTick;   // 00
    uint32_t CooldownMS;     // 08
    uint32_t DuckingType;        // 0C
    bool CurrentlyDucking;          // 10
    void Update(unsigned int force);
};

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
void TESAudio_DuckingMgmt_AddRemoveCategoryDucking(uint32_t mode, bool active);

void DuckingModeManager::Update(unsigned int aVoiceCount)
{
    bool active = aVoiceCount != 0;
    if (active) {
        if (CooldownStartTick != 0)
            CooldownStartTick = 0;
    } else {
        if (CooldownStartTick == 0) {
            CooldownStartTick = GetTickCount64();
            active = true;
        } else if (CurrentlyDucking) {
            uint64_t elapsed = GetTickCount64() - CooldownStartTick;
            if (elapsed < CooldownMS)
                active = true;
        }
    }

    if (CurrentlyDucking == active)
        return;

    if (active) {
        if (DuckingType == 2) {
            BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = true;
            BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
        } else {
            TESAudio_DuckingMgmt_AddRemoveCategoryDucking(DuckingType, true);
        }
    } else {
        uint32_t mode = DuckingType;
        if (mode == 2) {
            BSReadWriteLock_LockForWrite(&TESAudio_DuckingMgmt_DuckingLock);
            TESAudio_DuckingMgmt_DialogueMenuDuckingQueued = false;
            BSReadWriteLock_UnlockWrite(&TESAudio_DuckingMgmt_DuckingLock);
        }
        TESAudio_DuckingMgmt_AddRemoveCategoryDucking(mode, false);
    }
    CurrentlyDucking = active;
}
}   // namespace ns_TESAudio_VoiceCategoryMgmt_DuckingModeManager_Update

// @f4 0x140ca0310  game/audio/TESAudio.cpp:2461
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	float f8;
};

struct Object
{
	char pad00[0x20];
	unsigned short u20;
};

unsigned short BSAudioUtil_ClampAttenDecibels(float);

void TESAudio_DuckingMgmt_AttenInstancedIni_UpdateCachedVal(Object* apThis, Arg1* apArg1)
{
	float v0 = apArg1->f8 * -1.0f;
	unsigned short clampAttenDecibels = BSAudioUtil_ClampAttenDecibels(v0);
	unsigned __int64 v1 = clampAttenDecibels;
	apThis->u20 = (unsigned short)v1;
}

// @f4 0x140ca0340  game/audio/TESAudio.cpp:360

bool BSSoundHandle_Stop(BSSoundHandle* handle); // src: PC_PDB_2019 BSSoundHandle::Stop

// src: RTTI and the sound descriptor form's two virtual tables
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};

class BGSDefaultObjectManager;


class BGSDefaultObjectManager : public TESForm,
                               public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    // src: reasoned names for the default objects selected by the two health bands
    enum DefaultObject {
        kHeartbeatFast = 176,
        kHeartbeatSlow = 177
    };

    // src: reasoned name for the default form table
    TESForm* objects[kHeartbeatSlow + 1];
};

// src: PC_PDB_2019 sound handle lookup
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                        float frequencyShift, unsigned int flags,
                        BSISoundDescriptor::ExtraResolutionData* resolution);
};

BSAudioManager* BSAudioManager_QInstance(); // src: PC_PDB_2019 BSAudioManager::QPlatformInstance

namespace BSAudioUtil {
    unsigned short ClampFadeTimeMS(unsigned int fadeTimeMS); // src: PC_PDB_2019
}

// src: PC_PDB_2019 setting symbols
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow;
extern SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast;
extern SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS;

extern float flastHealthRatio; // src: PC_PDB_2019 flastHealthRatio

namespace {

// src: PC_PDB_2019 0x140ca0340
void UpdateHeartbeatSound(float afHealthRatio, BSSoundHandle& arHandle)
{
    if (!(afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f)) &&
        arHandle.IsPlaying()) {
        arHandle.FadeOutAndRelease(
            BSAudioUtil::ClampFadeTimeMS(static_cast<unsigned int>(iPlayerHealthHeartbeatFadeMS.uValue.i)));
    } else {
        BGSSoundDescriptorForm* sound = nullptr;
        if (afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f &&
            !(afHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f) &&
            (!(flastHealthRatio > fPlayerHealthHeartbeatFast.uValue.f &&
               !(flastHealthRatio > fPlayerHealthHeartbeatSlow.uValue.f)) || !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatSlow]);
        } else if (afHealthRatio > 0.0f && !(afHealthRatio > fPlayerHealthHeartbeatFast.uValue.f) &&
                   (!(flastHealthRatio > 0.0f && !(flastHealthRatio > fPlayerHealthHeartbeatFast.uValue.f)) ||
                    !arHandle.IsPlaying())) {
            sound = static_cast<BGSSoundDescriptorForm*>(
                BGSDefaultObjectManager::QInstance().objects[BGSDefaultObjectManager::kHeartbeatFast]);
        }

        if (sound) {
            BSSoundHandle_Stop(&arHandle);
            arHandle.Release(true);
            BSAudioManager_QInstance()->GetSoundHandle(arHandle, *sound, 0.0f, 0, nullptr);
            arHandle.bAssumeSuccess = true;
            arHandle.Play();
        }
    }

    flastHealthRatio = afHealthRatio;
}

} // namespace

// @f4 0x140ca0490  bscore/bsstring.h:779
struct BSString {
    uint8_t inlineBuf[0x80];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int BSString::Format(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x80;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}

// @f4 0x142a99640  game/audio/TESAudio.cpp:2449
extern int TESAudio_DuckingMgmt_InstancedIni_IILookupLock_uiLockCount;

void init_TESAudio_DuckingMgmt_InstancedIni_IILookupLock()
{
    TESAudio_DuckingMgmt_InstancedIni_IILookupLock_uiLockCount = 0;
}

// @f4 0x142a99650  game/audio/TESAudio.cpp:2450
namespace ns_init_TESAudio_DuckingMgmt_InstancedIni_IILookupMap {
void atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_DuckingMgmt_InstancedIni_IILookupMap()
{
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_InstancedIni_IILookupMap

// @f4 0x142a99660  bscore/bstsingleton.h:138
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

// @f4 0x142a996b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio

// @f4 0x142a996c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio

// @f4 0x142a996d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio

// @f4 0x142a996e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio

// @f4 0x142a996f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio

// @f4 0x142a99700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio

// @f4 0x142a99710  game/audio/TESAudio.cpp:1267
extern int AcousticChildLock_uiLockCount;

void init_AcousticChildLock()
{
    AcousticChildLock_uiLockCount = 0;
}

// @f4 0x142a99720  game/audio/TESAudio.cpp:1268
namespace ns_init_AcousticChildMarkerMap {
void atexit_AcousticChildMarkerMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_AcousticChildMarkerMap()
{
    atexit_atonexit(atexit_AcousticChildMarkerMap);
}
}   // namespace ns_init_AcousticChildMarkerMap

// @f4 0x142a99730  game/audio/TESAudio.cpp:2548
namespace ns_init_TESAudio_DuckingMgmt_ActiveDuckingTypes {
void atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_DuckingMgmt_ActiveDuckingTypes()
{
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_ActiveDuckingTypes

// @f4 0x142a99740  game/audio/TESAudio.cpp:857
extern int AllAudioPauseLock_uiLockCount;

void init_AllAudioPauseLock()
{
    AllAudioPauseLock_uiLockCount = 0;
}

// @f4 0x142a99750  game/audio/TESAudio.cpp:484
namespace ns_init_MenuModeHandler_AudioIgnoresMenu {
void atexit_MenuModeHandler_AudioIgnoresMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_AudioIgnoresMenu()
{
    atexit_atonexit(atexit_MenuModeHandler_AudioIgnoresMenu);
}
}   // namespace ns_init_MenuModeHandler_AudioIgnoresMenu

// @f4 0x142a99760  game/audio/TESAudio.cpp:779
namespace ns_init_AudioVolumeSettings {
extern unsigned char AudioVolumeSettings[];
void AudioPrefSetting_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_AudioVolumeSettings();

void init_AudioVolumeSettings()
{
    void* cur = AudioVolumeSettings;
    int cur2 = 7;
    do
    {
        AudioPrefSetting_ctor(cur);
        cur = (uint8_t*)cur + 0x50;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_atonexit(atexit_AudioVolumeSettings);
}
}   // namespace ns_init_AudioVolumeSettings

// @f4 0x142a997a0  game/audio/TESAudio.cpp:854
namespace ns_init_CatPrefApplier {
void atexit_CatPrefApplier();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CatPrefApplier is statically initialised with the `anonymous namespace'::CategoryPrefSettingApplier vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CategoryPrefSettingApplier object.
int RegisterExitDestructor_CategoryPrefSettingApplier()
{
    return atexit_atonexit(atexit_CatPrefApplier);
}
}   // namespace ns_init_CatPrefApplier

// @f4 0x142a997b0  game/audio/TESAudio.cpp:717
void atexit_CellSpaceListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CellSpaceListener is statically initialised with the `anonymous namespace'::CellAcousticSpaceListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellAcousticSpaceListener object.
int RegisterExitDestructor_CellAcousticSpaceListener()
{
    return atexit_atonexit(atexit_CellSpaceListener);
}

// @f4 0x142a997c0  game/audio/TESAudio.cpp:64
namespace ns_init_CurrentRegionSounds {
void atexit_CurrentRegionSounds();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_CurrentRegionSounds()
{
    atexit_atonexit(atexit_CurrentRegionSounds);
}
}   // namespace ns_init_CurrentRegionSounds

// @f4 0x142a997d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESAudio {
extern float DEG_1_TESAudio;
extern float real_41700000;
extern float DEG_15_TESAudio;

void init_DEG_15_TESAudio()
{
	DEG_15_TESAudio = real_41700000 * DEG_1_TESAudio;
}
}   // namespace ns_init_DEG_15_TESAudio

// @f4 0x142a997f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESAudio {
extern float DEG_TO_RAD_TESAudio;
extern float DEG_1_TESAudio;

void init_DEG_1_TESAudio()
{
    DEG_1_TESAudio = DEG_TO_RAD_TESAudio;
}
}   // namespace ns_init_DEG_1_TESAudio

// @f4 0x142a99810  game/audio/TESAudio.cpp:2553
namespace ns_init_TESAudio_DuckingMgmt_DialogueAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_DialogueAttenSettings[];
void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_DialogueAttenSettings();

void init_TESAudio_DuckingMgmt_DialogueAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_DialogueAttenSettings, "fDialogue", -12.0f, -12.0f, -12.0f, -12.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_DialogueAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_DialogueAttenSettings

// @f4 0x142a99850  game/audio/TESAudio.cpp:2547
namespace ns_init_TESAudio_DuckingMgmt_DuckingLock {
extern unsigned char TESAudio_DuckingMgmt_DuckingLock[];
void BSReadWriteLock_ctor(void*);

void init_TESAudio_DuckingMgmt_DuckingLock()
{
    BSReadWriteLock_ctor(TESAudio_DuckingMgmt_DuckingLock);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_DuckingLock

// @f4 0x142a99860  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESAudio[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESAudio()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESAudio, 0);
}

// @f4 0x142a99870  game/audio/TESAudio.cpp:2555
namespace ns_init_TESAudio_DuckingMgmt_HighlightAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_HighlightAttenSettings[];

void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_HighlightAttenSettings();

void init_TESAudio_DuckingMgmt_HighlightAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_HighlightAttenSettings, "fHighlight", -3.0f, 0.0f, -6.0f, 0.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_HighlightAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_HighlightAttenSettings

// @f4 0x142a998c0  game/audio/TESAudio.cpp:341
namespace ns_init_HighlightSpeech {
extern int HighlightSpeech_usAttenuation_4;
extern void* HighlightSpeech_usAttenuation_0;
void atexit_atonexit(void (*)());
void atexit_HighlightSpeech();

void init_HighlightSpeech()
{
    HighlightSpeech_usAttenuation_0 = 0;
    HighlightSpeech_usAttenuation_4 = 0;
    atexit_atonexit(atexit_HighlightSpeech);
}
}   // namespace ns_init_HighlightSpeech

// @f4 0x142a998e0  game/audio/TESAudio.cpp:2556
namespace ns_init_TESAudio_DuckingMgmt_HolotapeAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_HolotapeAttenSettings[];

void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings();

void init_TESAudio_DuckingMgmt_HolotapeAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_HolotapeAttenSettings, "fHolotape", -12.0f, 0.0f, -12.0f, -12.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_HolotapeAttenSettings

// @f4 0x142a99920  game/audio/TESAudio.cpp:912
namespace ns_init_InitialLoadListener {
void atexit_InitialLoadListener();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InitialLoadListener is statically initialised with the `anonymous namespace'::TESAudioInitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TESAudioInitialLoadListener object.
int RegisterExitDestructor_TESAudioInitialLoadListener()
{
    return atexit_atonexit(atexit_InitialLoadListener);
}
}   // namespace ns_init_InitialLoadListener

// @f4 0x142a99930  game/audio/TESAudio.cpp:2554
namespace ns_init_TESAudio_DuckingMgmt_InterestingAttenSettings {
extern unsigned char TESAudio_DuckingMgmt_InterestingAttenSettings[];

void TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(void*, const char*, float, float, float, float);
void atexit_atonexit(void (*)());
void atexit_TESAudio_DuckingMgmt_InterestingAttenSettings();

void init_TESAudio_DuckingMgmt_InterestingAttenSettings()
{
    TESAudio_DuckingMgmt_DuckingAttenSettings_ctor(TESAudio_DuckingMgmt_InterestingAttenSettings, "fInteresting", -6.0f, 0.0f, -6.0f, 0.0f);
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_InterestingAttenSettings);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_InterestingAttenSettings

// @f4 0x142a99970  game/audio/TESAudio.cpp:481
namespace ns_init_MenuModeHandler_MenuListener {
void atexit_MenuModeHandler_MenuListener();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MenuModeHandler_MenuListener()
{
    return atexit_atonexit(atexit_MenuModeHandler_MenuListener);
}
}   // namespace ns_init_MenuModeHandler_MenuListener

// @f4 0x142a99980  game/audio/TESAudio.cpp:342
namespace ns_init_NonHighlightSpeech {
extern int NonHighlightSpeech_usAttenuation_4;
extern void* NonHighlightSpeech_usAttenuation_0;
void atexit_atonexit(void (*)());
void atexit_NonHighlightSpeech();

void init_NonHighlightSpeech()
{
    NonHighlightSpeech_usAttenuation_0 = 0;
    NonHighlightSpeech_usAttenuation_4 = 0;
    atexit_atonexit(atexit_NonHighlightSpeech);
}
}   // namespace ns_init_NonHighlightSpeech

// @f4 0x142a999a0  game/audio/TESAudio.cpp:675
namespace ns_init_PlayerOPMMgr_OPMArray {
extern unsigned char PlayerOPMMgr_OPMArray[];
extern unsigned char PlayerOPMMgr_OPMArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_PlayerOPMMgr_OPMArray();

void init_PlayerOPMMgr_OPMArray()
{
    BSTArrayHeapAllocator_ctor(PlayerOPMMgr_OPMArray);
    BSTArrayBase_ctor(PlayerOPMMgr_OPMArray_iSize);
    atexit_atonexit(atexit_PlayerOPMMgr_OPMArray);
}
}   // namespace ns_init_PlayerOPMMgr_OPMArray

// @f4 0x142a999d0  game/audio/TESAudio.cpp:485
namespace ns_init_MenuModeHandler_PausableUICats {
void atexit_MenuModeHandler_PausableUICats();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_PausableUICats()
{
    atexit_atonexit(atexit_MenuModeHandler_PausableUICats);
}
}   // namespace ns_init_MenuModeHandler_PausableUICats

// @f4 0x142a999e0  game/audio/TESAudio.cpp:482
namespace ns_init_MenuModeHandler_PausesRadio {
void atexit_MenuModeHandler_PausesRadio();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_PausesRadio()
{
    atexit_atonexit(atexit_MenuModeHandler_PausesRadio);
}
}   // namespace ns_init_MenuModeHandler_PausesRadio

// @f4 0x142a999f0  game/audio/TESAudio.cpp:483
namespace ns_init_MenuModeHandler_PlayerIgnoresMenu {
void atexit_MenuModeHandler_PlayerIgnoresMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MenuModeHandler_PlayerIgnoresMenu()
{
    atexit_atonexit(atexit_MenuModeHandler_PlayerIgnoresMenu);
}
}   // namespace ns_init_MenuModeHandler_PlayerIgnoresMenu

// @f4 0x142a99a00  game/audio/TESAudio.cpp:2841
namespace ns_init_TESAudio_RepeaterMap {
void atexit_TESAudio_RepeaterMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_RepeaterMap()
{
    atexit_atonexit(atexit_TESAudio_RepeaterMap);
}
}   // namespace ns_init_TESAudio_RepeaterMap

// @f4 0x142a99a10  game/audio/TESAudio.cpp:1818
namespace ns_init_TESAudio_SnapQueue {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char TESAudio_SnapQueue[];
extern unsigned char TESAudio_SnapQueue_at_10[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TESAudio_SnapQueue();

void init_TESAudio_SnapQueue()
{
    BSTArrayHeapAllocator_ctor(TESAudio_SnapQueue);
    BSTArrayBase_ctor(TESAudio_SnapQueue_at_10);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = TESAudio_SnapQueue;
        BSTArrayBase_InitialReserve(TESAudio_SnapQueue_at_10, &tmp, 0, 0x10);
    }
    atexit_atonexit(atexit_TESAudio_SnapQueue);
}
}   // namespace ns_init_TESAudio_SnapQueue

// @f4 0x142a99a70  game/audio/TESAudio.cpp:1819
namespace ns_init_TESAudio_SnapTransitionM {
void atexit_TESAudio_SnapTransitionM();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_TESAudio_SnapTransitionM()
{
    atexit_atonexit(atexit_TESAudio_SnapTransitionM);
}
}   // namespace ns_init_TESAudio_SnapTransitionM

// @f4 0x142a99a80  game/audio/TESAudio.cpp:1817
extern int TESAudio_SnapshotLock_at_4;

void init_TESAudio_SnapshotLock()
{
    TESAudio_SnapshotLock_at_4 = 0;
}

// @f4 0x142a99a90  game/audio/TESAudio.cpp:107
extern int SpaceLock_uiLockCount;

void init_SpaceLock()
{
    SpaceLock_uiLockCount = 0;
}

// @f4 0x142a99aa0  game/audio/TESAudio.cpp:2176
namespace ns_init_TESAudio_VoiceCategoryMgmt_SpeakingA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char TESAudio_VoiceCategoryMgmt_SpeakingA[];
extern unsigned char TESAudio_VoiceCategoryMgmt_SpeakingA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TESAudio_VoiceCategoryMgmt_SpeakingA();

void init_TESAudio_VoiceCategoryMgmt_SpeakingA()
{
    BSTArrayHeapAllocator_ctor(TESAudio_VoiceCategoryMgmt_SpeakingA);
    BSTArrayBase_ctor(TESAudio_VoiceCategoryMgmt_SpeakingA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = TESAudio_VoiceCategoryMgmt_SpeakingA;
        BSTArrayBase_InitialReserve(TESAudio_VoiceCategoryMgmt_SpeakingA_iSize, &tmp, 8, 8);
    }
    atexit_atonexit(atexit_TESAudio_VoiceCategoryMgmt_SpeakingA);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_SpeakingA

// @f4 0x142a99b00  game/audio/TESAudio.cpp:2175
extern int TESAudio_VoiceCategoryMgmt_SpeechLock_uiLockCount;

void init_TESAudio_VoiceCategoryMgmt_SpeechLock()
{
    TESAudio_VoiceCategoryMgmt_SpeechLock_uiLockCount = 0;
}

// @f4 0x142a99b10  game/audio/TESAudio.cpp:712
namespace ns_init_PlayerOPMMgr_TheHotloadRefresher {
void atexit_PlayerOPMMgr_TheHotloadRefresher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object PlayerOPMMgr_TheHotloadRefresher is statically initialised with the `anonymous namespace'::PlayerOPMMgr::HotloadRefresher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerOPMMgr::HotloadRefresher object.
int RegisterExitDestructor_PlayerOPMMgr_HotloadRefresher()
{
    return atexit_atonexit(atexit_PlayerOPMMgr_TheHotloadRefresher);
}
}   // namespace ns_init_PlayerOPMMgr_TheHotloadRefresher

// @f4 0x142a99b20  game/audio/TESAudio.cpp:70
namespace ns_init_bRegionSoundsEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bRegionSoundsEnabled;   // INISetting "bRegionSoundsEnabled:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bRegionSoundsEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegionSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bRegionSoundsEnabled:Audio" (the key of the setting at bRegionSoundsEnabled)
void InitINISetting_bRegionSoundsEnabled_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bRegionSoundsEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bRegionSoundsEnabled);
}
}   // namespace ns_init_bRegionSoundsEnabled

// @f4 0x142a99b80  game/audio/TESAudio.cpp:79
namespace ns_init_fASFadeInTime {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fASFadeInTime;
void SettingDestructor_fASFadeInTime_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fASFadeInTime:Audio"
void InitINISetting_fASFadeInTime_Audio()
{
    INISettingCollection::Register(&fASFadeInTime, 1.5f);
    atexit_atonexit(SettingDestructor_fASFadeInTime_Audio);
}
}   // namespace ns_init_fASFadeInTime

// @f4 0x142a99db0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESAudio {
extern float fHk2BSScaleSC_TESAudio;
extern float fBS2HkScaleSC_TESAudio;

float init_bhkConvert_fBS2HkScaleSC_TESAudio()
{
    fBS2HkScaleSC_TESAudio = 1.0f / fHk2BSScaleSC_TESAudio;
    return 1.0f / fHk2BSScaleSC_TESAudio;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESAudio

// @f4 0x142a99f20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESAudio {
extern float DEG_15_TESAudio;
extern float fMaxAngleToConsiderForwardC_TESAudio;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESAudio()
{
    fMaxAngleToConsiderForwardC_TESAudio = DEG_15_TESAudio;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESAudio

// @f4 0x142a9a1e0  game/audio/TESAudio.cpp:87
namespace ns_init_fRegionLoopFadeInTime {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRegionLoopFadeInTime;
void SettingDestructor_fRegionLoopFadeInTime_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRegionLoopFadeInTime:Audio"
void InitINISetting_fRegionLoopFadeInTime_Audio()
{
    INISettingCollection::Register(&fRegionLoopFadeInTime, 6.0f);
    atexit_atonexit(SettingDestructor_fRegionLoopFadeInTime_Audio);
}
}   // namespace ns_init_fRegionLoopFadeInTime

// @f4 0x142a9a250  game/audio/TESAudio.cpp:88
namespace ns_init_fRegionLoopFadeOutTime {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fRegionLoopFadeOutTime;
void SettingDestructor_fRegionLoopFadeOutTime_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRegionLoopFadeOutTime:Audio"
void InitINISetting_fRegionLoopFadeOutTime_Audio()
{
    INISettingCollection::Register(&fRegionLoopFadeOutTime, 8.0f);
    atexit_atonexit(SettingDestructor_fRegionLoopFadeOutTime_Audio);
}
}   // namespace ns_init_fRegionLoopFadeOutTime

// @f4 0x142a9a410  game/audio/TESAudio.cpp:67
extern float fSecondsPerMillisecondC_TESAudio;
extern float real_43fa0000;
extern float fRegionUpdateTimeSecC;

void init_fRegionUpdateTimeSecC()
{
	fRegionUpdateTimeSecC = real_43fa0000 * fSecondsPerMillisecondC_TESAudio;
}

// @f4 0x142a9a4a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESAudio {
extern float DEG_1_TESAudio;
extern float fSmallAngleS_TESAudio;

void init_Movement_Constants_fSmallAngleS_TESAudio()
{
    fSmallAngleS_TESAudio = DEG_1_TESAudio;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESAudio

// @f4 0x142a9a4c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESAudio {
extern float DEG_1_TESAudio;
extern float fSmallAngleSpeedS_TESAudio;

void init_Movement_Constants_fSmallAngleSpeedS_TESAudio()
{
    fSmallAngleSpeedS_TESAudio = DEG_1_TESAudio;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESAudio

// @f4 0x142a9a550  game/audio/TESAudio.cpp:1816
namespace ns_init_TESAudio_fSnapshotTransitionSecsQuick {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESAudio_fSnapshotTransitionSecsQuick;
void SettingDestructor_fSnapshotTransitionSecsQuick_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSnapshotTransitionSecsQuick:Audio"
void InitINISetting_fSnapshotTransitionSecsQuick_Audio()
{
    INISettingCollection::Register(&TESAudio_fSnapshotTransitionSecsQuick, 0.125f);
    atexit_atonexit(SettingDestructor_fSnapshotTransitionSecsQuick_Audio);
}
}   // namespace ns_init_TESAudio_fSnapshotTransitionSecsQuick

// @f4 0x142a9a5c0  game/audio/TESAudio.cpp:2171
namespace ns_init_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs;
void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio"
void InitINISetting_fVoiceCategoryChangeFadeSecs_Audio()
{
    INISettingCollection::Register(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs, 1.0f);
    atexit_atonexit(SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs

// @f4 0x142a9a630  game/audio/TESAudio.cpp:111
extern int BSUntypedPointerHandle_21_5_hNull;
extern int hCurrentSpaceRef;

void init_hCurrentSpaceRef()
{
	hCurrentSpaceRef = BSUntypedPointerHandle_21_5_hNull;
}

// @f4 0x142a9a640  game/audio/TESAudio.cpp:102
namespace ns_init_uAudioThreadSleepTimeGameMode {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uAudioThreadSleepTimeGameMode;   // INISetting "uAudioThreadSleepTimeGameMode:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uAudioThreadSleepTimeGameMode();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeGameMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeGameMode:Audio" (the key of the setting at uAudioThreadSleepTimeGameMode)
void InitINISetting_uAudioThreadSleepTimeGameMode_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uAudioThreadSleepTimeGameMode);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uAudioThreadSleepTimeGameMode);
}
}   // namespace ns_init_uAudioThreadSleepTimeGameMode

// @f4 0x142a9a6a0  game/audio/TESAudio.cpp:101


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uAudioThreadSleepTimeMenuMode;   // INISetting "uAudioThreadSleepTimeMenuMode:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uAudioThreadSleepTimeMenuMode();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uAudioThreadSleepTimeMenuMode:Audio": registers it with the INISettingCollection.
// src: STRING "uAudioThreadSleepTimeMenuMode:Audio" (the key of the setting at uAudioThreadSleepTimeMenuMode)
void InitINISetting_uAudioThreadSleepTimeMenuMode_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uAudioThreadSleepTimeMenuMode);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uAudioThreadSleepTimeMenuMode);
}

// @f4 0x142a9a700  game/audio/TESAudio.cpp:76
namespace ns_init_uRegionSoundsAllowedPerUpdate {
// Static initializer: with the thread's context value temporarily set to 99, registers the descriptor at
// uRegionSoundsAllowedPerUpdate with the registry singleton, then queues its exit-time teardown.

extern __declspec(thread) int32_t etMemContextS;

struct Registry
{
	virtual void Unk00();
	virtual void Register(const void* a_descriptor);
};

extern Registry* SettingT_INISettingCollection_pCollection;


extern Descriptor uRegionSoundsAllowedPerUpdate;

void SettingT_INISettingCollection_InitCollection();
void atexit_uRegionSoundsAllowedPerUpdate();
int atexit_atonexit(void (*a_func)());

void init_uRegionSoundsAllowedPerUpdate()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&uRegionSoundsAllowedPerUpdate);
	etMemContextS = saved;
	atexit_atonexit(atexit_uRegionSoundsAllowedPerUpdate);
}
}   // namespace ns_init_uRegionSoundsAllowedPerUpdate

// @f4 0x142a9a760  game/audio/TESAudio.cpp:91
namespace ns_init_uWeaponSoundOverlapFadeMSecs {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting uWeaponSoundOverlapFadeMSecs;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INISettingCollection_InitCollection();
void atexit_uWeaponSoundOverlapFadeMSecs();
void atexit_atonexit(void (*cleanup)());

void init_uWeaponSoundOverlapFadeMSecs()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&uWeaponSoundOverlapFadeMSecs);
    *context = previous;
    return atexit_atonexit(atexit_uWeaponSoundOverlapFadeMSecs);
}
}   // namespace ns_init_uWeaponSoundOverlapFadeMSecs

// @f4 0x142a9a7c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESAudio {
extern float fBS2HkScaleSC_TESAudio;
extern float vBS2HkScaleSC_TESAudio;
extern float vBS2HkScaleSC_m128_f32_1_TESAudio;
extern float vBS2HkScaleSC_m128_f32_2_TESAudio;

void init_bhkConvert_vBS2HkScaleSC_TESAudio()
{
	vBS2HkScaleSC_TESAudio = fBS2HkScaleSC_TESAudio;
	vBS2HkScaleSC_m128_f32_1_TESAudio = fBS2HkScaleSC_TESAudio;
	vBS2HkScaleSC_m128_f32_2_TESAudio = fBS2HkScaleSC_TESAudio;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESAudio

// @f4 0x142a9a7f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESAudio {
extern float fHk2BSScaleSC_TESAudio;
extern float vHk2BSScaleSC_TESAudio;
extern float vHk2BSScaleSC_m128_f32_1_TESAudio;
extern float vHk2BSScaleSC_m128_f32_2_TESAudio;

void init_bhkConvert_vHk2BSScaleSC_TESAudio()
{
	vHk2BSScaleSC_TESAudio = fHk2BSScaleSC_TESAudio;
	vHk2BSScaleSC_m128_f32_1_TESAudio = fHk2BSScaleSC_TESAudio;
	vHk2BSScaleSC_m128_f32_2_TESAudio = fHk2BSScaleSC_TESAudio;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESAudio

// @f4 0x142bd6520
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

// @f4 0x142bd6580
namespace ns_atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_InstancedIni_IILookupMap_at_8;
void BSTScatterTableBase_dtor_DuckingMgmt(void *object);

void atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap() { BSTScatterTableBase_dtor_DuckingMgmt(&TESAudio_DuckingMgmt_InstancedIni_IILookupMap_at_8); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_InstancedIni_IILookupMap

// @f4 0x142bd6590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAudio

// @f4 0x142bd65a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESAudio

// @f4 0x142bd65b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAudio

// @f4 0x142bd65c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAudio

// @f4 0x142bd65d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESAudio

// @f4 0x142bd65e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESAudio

// @f4 0x142bd65f0
namespace ns_atexit_AcousticChildMarkerMap {
extern unsigned char AcousticChildMarkerMap_at_8[];
void BSTScatterTableBase_KillTable_BSPointerHandle_ChildMarkerSet(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_ChildMarkerSet(void*);
void BSTScatterTableKernel_NoOpFunctor_ChildMarkerSet();

void atexit_AcousticChildMarkerMap()
{
    BSTScatterTableBase_KillTable_BSPointerHandle_ChildMarkerSet(AcousticChildMarkerMap_at_8, BSTScatterTableKernel_NoOpFunctor_ChildMarkerSet, 1);
    BSTScatterTableKernel_dtor_ChildMarkerSet(AcousticChildMarkerMap_at_8);
}
}   // namespace ns_atexit_AcousticChildMarkerMap

// @f4 0x142bd6620
namespace ns_atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8;
void BSTScatterTableBase_dtor_CategoryDuckingType(void *object);

void atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes() { BSTScatterTableBase_dtor_CategoryDuckingType(&TESAudio_DuckingMgmt_ActiveDuckingTypes_at_8); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_ActiveDuckingTypes

// @f4 0x142bd6630
namespace ns_atexit_MenuModeHandler_AudioIgnoresMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_AudioIgnoresMenu_at_8;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *object);

void atexit_MenuModeHandler_AudioIgnoresMenu() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&MenuModeHandler_AudioIgnoresMenu_at_8); }
}   // namespace ns_atexit_MenuModeHandler_AudioIgnoresMenu

// @f4 0x142bd6640
namespace ns_atexit_AudioVolumeSettings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char INIPrefSettingCollection_vftable[];
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern unsigned char AllAudioPauseLock[];

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void Setting_dtor(void*);

struct VTable
{
    void* entry0;
    void* entry8;
    void (*Remove)(void*, void*);
};

struct SettingObj
{
    VTable** vtbl;
};

static inline INIPrefSettingCollection* ConstructCollection(void* mem, void* collectionVtbl)
{
    (*(void**)((uint8_t*)mem + 0x110)) = nullptr;
    (*(uint8_t*)((uint8_t*)mem + 8)) = 0;
    (*(void**)((uint8_t*)mem + 0x118)) = nullptr;
    (*(void**)((uint8_t*)mem + 0x120)) = nullptr;
    (&((SettingObj*)mem)->vtbl)[0] = (VTable**)collectionVtbl;
    return (INIPrefSettingCollection*)mem;
}

static inline void InitCollection(void* collectionVtbl)
{
    if (!SettingT_INIPrefSettingCollection_pCollection)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x128, 0, 0);
        SettingT_INIPrefSettingCollection_pCollection = mem ? ConstructCollection(mem, collectionVtbl) : nullptr;
    }
}

void atexit_AudioVolumeSettings()
{
    SettingObj* setting = (SettingObj*)AllAudioPauseLock;
    int i = 7;
    void* settingVtbl = SettingT_INIPrefSettingCollection_vftable;
    void* collectionVtbl = INIPrefSettingCollection_vftable;

    do
    {
        setting = (SettingObj*)((uint8_t*)setting - 0x50);
        (&((SettingObj*)((uint8_t*)setting + 0x18))->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl = *(VTable**)SettingT_INIPrefSettingCollection_pCollection;
        vtbl->Remove(SettingT_INIPrefSettingCollection_pCollection, (uint8_t*)setting + 0x18);
        Setting_dtor((uint8_t*)setting + 0x18);

        (&setting->vtbl)[0] = (VTable**)settingVtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);

        InitCollection(collectionVtbl);
        VTable* vtbl2 = *(VTable**)SettingT_INIPrefSettingCollection_pCollection;
        vtbl2->Remove(SettingT_INIPrefSettingCollection_pCollection, setting);
        Setting_dtor(setting);
    } while (--i >= 0);
}
}   // namespace ns_atexit_AudioVolumeSettings

// @f4 0x142bd67c0
namespace ns_atexit_CatPrefApplier {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_vftable_BGSSoundCategoryUtils;
extern void* CatPrefApplier;

void atexit_CatPrefApplier()
{
    CatPrefApplier = &BSTEventSink_vftable_BGSSoundCategoryUtils;
}
}   // namespace ns_atexit_CatPrefApplier

// @f4 0x142bd67d0
namespace ns_atexit_CellSpaceListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSActorCellEvent_vftable;
extern void* CellSpaceListener;

void atexit_CellSpaceListener()
{
    CellSpaceListener = &BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_CellSpaceListener

// @f4 0x142bd67e0
namespace ns_atexit_CurrentRegionSounds {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CurrentRegionSounds_at_8;
void BSTScatterTableBase_dtor_uint_BSSoundHandle(void *object);

void atexit_CurrentRegionSounds() { BSTScatterTableBase_dtor_uint_BSSoundHandle(&CurrentRegionSounds_at_8); }
}   // namespace ns_atexit_CurrentRegionSounds

// @f4 0x142bd67f0
namespace ns_atexit_TESAudio_DuckingMgmt_DialogueAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_DialogueAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_DialogueAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_DialogueAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_DialogueAttenSettings

// @f4 0x142bd6800
namespace ns_atexit_TESAudio_DuckingMgmt_HighlightAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_HighlightAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_HighlightAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_HighlightAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_HighlightAttenSettings

// @f4 0x142bd6810
namespace ns_atexit_HighlightSpeech {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSISoundCategory_vftable;
extern void* HighlightSpeech;

void atexit_HighlightSpeech()
{
    HighlightSpeech = &BSISoundCategory_vftable;
}
}   // namespace ns_atexit_HighlightSpeech

// @f4 0x142bd6820
namespace ns_atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_HolotapeAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_HolotapeAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_HolotapeAttenSettings

// @f4 0x142bd6830
namespace ns_atexit_InitialLoadListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern void* InitialLoadListener;

void atexit_InitialLoadListener()
{
    InitialLoadListener = &BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_InitialLoadListener

// @f4 0x142bd6840
namespace ns_atexit_TESAudio_DuckingMgmt_InterestingAttenSettings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESAudio_DuckingMgmt_InterestingAttenSettings;
void TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(void *object);

void atexit_TESAudio_DuckingMgmt_InterestingAttenSettings() { TESAudio_DuckingMgmt_DuckingAttenSettings_dtor(&TESAudio_DuckingMgmt_InterestingAttenSettings); }
}   // namespace ns_atexit_TESAudio_DuckingMgmt_InterestingAttenSettings

// @f4 0x142bd6850
namespace ns_atexit_MenuModeHandler_MenuListener {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MenuModeCounterChangedEvent_vftable;
extern void* MenuModeHandler_MenuListener;

void atexit_MenuModeHandler_MenuListener()
{
    MenuModeHandler_MenuListener = &BSTEventSink_MenuModeCounterChangedEvent_vftable;
}
}   // namespace ns_atexit_MenuModeHandler_MenuListener

// @f4 0x142bd6860
namespace ns_atexit_NonHighlightSpeech {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSISoundCategory_vftable;
extern void* NonHighlightSpeech;

void atexit_NonHighlightSpeech()
{
    NonHighlightSpeech = &BSISoundCategory_vftable;
}
}   // namespace ns_atexit_NonHighlightSpeech

// @f4 0x142bd6870
namespace ns_atexit_PlayerOPMMgr_OPMArray {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray PlayerOPMMgr_OPMArray;
void BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_PlayerOPMMgr_OPMArray()
{
    if (PlayerOPMMgr_OPMArray.heap.data) {
        BSTArray_BSISoundOutputModel_BSTArrayHeapAllocator_DestructItems(&PlayerOPMMgr_OPMArray, 0, PlayerOPMMgr_OPMArray.base.size);
        PlayerOPMMgr_OPMArray.heap.Deallocate();
        PlayerOPMMgr_OPMArray.base.size = 0;
    }
    BSTArrayBase_dtor(&PlayerOPMMgr_OPMArray.base);
    BSTArrayHeapAllocator_dtor(&PlayerOPMMgr_OPMArray.heap);
}
}   // namespace ns_atexit_PlayerOPMMgr_OPMArray

// @f4 0x142bd68d0
namespace ns_atexit_MenuModeHandler_PausableUICats {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_PausableUICats_at_8;
void BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(void *object);

void atexit_MenuModeHandler_PausableUICats() { BSTScatterTableBase_dtor_BGSSoundCategory_BSTSetKeyValuePolicy(&MenuModeHandler_PausableUICats_at_8); }
}   // namespace ns_atexit_MenuModeHandler_PausableUICats

// @f4 0x142bd68e0
namespace ns_atexit_MenuModeHandler_PausesRadio {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_PausesRadio_at_8;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *object);

void atexit_MenuModeHandler_PausesRadio() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&MenuModeHandler_PausesRadio_at_8); }
}   // namespace ns_atexit_MenuModeHandler_PausesRadio

// @f4 0x142bd68f0
namespace ns_atexit_MenuModeHandler_PlayerIgnoresMenu {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuModeHandler_PlayerIgnoresMenu_at_8;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *object);

void atexit_MenuModeHandler_PlayerIgnoresMenu() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&MenuModeHandler_PlayerIgnoresMenu_at_8); }
}   // namespace ns_atexit_MenuModeHandler_PlayerIgnoresMenu

// @f4 0x142bd6900
namespace ns_atexit_TESAudio_RepeaterMap {
extern unsigned char TESAudio_UpdateRepeaterRefs_data[];
void BSTScatterTableBase_KillTable_TESAudio_RepeaterData(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_RepeaterData(void*);
void BSTScatterTableKernel_NoOpFunctor_TESAudio_RepeaterData();

void atexit_TESAudio_RepeaterMap()
{
    BSTScatterTableBase_KillTable_TESAudio_RepeaterData(TESAudio_UpdateRepeaterRefs_data, BSTScatterTableKernel_NoOpFunctor_TESAudio_RepeaterData, 1);
    BSTScatterTableKernel_dtor_RepeaterData(TESAudio_UpdateRepeaterRefs_data);
}
}   // namespace ns_atexit_TESAudio_RepeaterMap

// @f4 0x142bd6930
namespace ns_atexit_TESAudio_SnapQueue {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray TESAudio_SnapQueue;
void BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_TESAudio_SnapQueue()
{
    if (TESAudio_SnapQueue.heap.data) {
        BSTArray_TESAudio_SnapshotEntry_BSTArrayHeapAllocator_DestructItems(&TESAudio_SnapQueue, 0, TESAudio_SnapQueue.base.size);
        TESAudio_SnapQueue.heap.Deallocate();
        TESAudio_SnapQueue.base.size = 0;
    }
    BSTArrayBase_dtor(&TESAudio_SnapQueue.base);
    BSTArrayHeapAllocator_dtor(&TESAudio_SnapQueue.heap);
}
}   // namespace ns_atexit_TESAudio_SnapQueue

// @f4 0x142bd6990
namespace ns_atexit_TESAudio_SnapTransitionM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char lambda_b8533e12_operator_call_data;
void BSTScatterTableBase_dtor_SnapTransitionData(void *object);

void atexit_TESAudio_SnapTransitionM() { BSTScatterTableBase_dtor_SnapTransitionData(&lambda_b8533e12_operator_call_data); }
}   // namespace ns_atexit_TESAudio_SnapTransitionM

// @f4 0x142bd69a0
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_SpeakingA {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Shared state with an intrusive count in its first field; torn down by TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor.
struct SharedState
{
    volatile long refCount;
};

void TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor(SharedState* state);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Counted pointer to a shared state.
struct SharedStatePointer
{
    SharedState* state;

    ~SharedStatePointer()
    {
        SharedState* held = state;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
        {
            TESAudio_VoiceCategoryMgmt_SpeechEntry_dtor(held);
            GameHeapFree(held);
        }
    }
};

// BSTArray<SharedStatePointer>.
struct SharedStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    SharedStatePointer* items() const { return static_cast<SharedStatePointer*>(data); }
};

extern SharedStateArray TESAudio_VoiceCategoryMgmt_SpeakingA;

// Exit-time destructor of the global array: releases every element, frees the block, then runs the base destructors.
void atexit_TESAudio_VoiceCategoryMgmt_SpeakingA()
{
    if (TESAudio_VoiceCategoryMgmt_SpeakingA.data)
    {
        SharedStatePointer* elements = TESAudio_VoiceCategoryMgmt_SpeakingA.items();
        uint32_t count = TESAudio_VoiceCategoryMgmt_SpeakingA.size;
        for (uint32_t index = 0; index < count; ++index)
            elements[index].~SharedStatePointer();
        TESAudio_VoiceCategoryMgmt_SpeakingA.Deallocate();
        TESAudio_VoiceCategoryMgmt_SpeakingA.size = 0;
    }
    BSTArrayBase_dtor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
    BSTArrayHeapAllocator_dtor(&TESAudio_VoiceCategoryMgmt_SpeakingA);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_SpeakingA

// @f4 0x142bd6a60
namespace ns_atexit_PlayerOPMMgr_TheHotloadRefresher {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BGSHotloadCompletedEvent_vftable;
extern void* PlayerOPMMgr_TheHotloadRefresher;

void atexit_PlayerOPMMgr_TheHotloadRefresher()
{
    PlayerOPMMgr_TheHotloadRefresher = &BSTEventSink_BGSHotloadCompletedEvent_vftable;
}
}   // namespace ns_atexit_PlayerOPMMgr_TheHotloadRefresher

// @f4 0x142bd6a70
namespace ns_atexit_bRegionSoundsEnabled {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "bRegionSoundsEnabled:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *bRegionSoundsEnabled;

void SettingDestructor_bRegionSoundsEnabled_Audio()
{
    bRegionSoundsEnabled = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bRegionSoundsEnabled);

    Setting_dtor(&bRegionSoundsEnabled);
}
}   // namespace ns_atexit_bRegionSoundsEnabled

// @f4 0x142bd6ab0
namespace ns_atexit_fASFadeInTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASFadeInTime;

void SettingDestructor_fASFadeInTime_Audio()
{
    fASFadeInTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASFadeInTime);

    Setting_dtor(&fASFadeInTime);
}
}   // namespace ns_atexit_fASFadeInTime

// @f4 0x142bd6af0
namespace ns_atexit_fASFadeOutTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASFadeOutTime;

void SettingDestructor_fASFadeOutTime_Audio()
{
    fASFadeOutTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASFadeOutTime);

    Setting_dtor(&fASFadeOutTime);
}
}   // namespace ns_atexit_fASFadeOutTime

// @f4 0x142bd6b30
namespace ns_atexit_fASWeatherFadeInSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASWeatherFadeInSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASWeatherFadeInSecs;

void SettingDestructor_fASWeatherFadeInSecs_Audio()
{
    fASWeatherFadeInSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASWeatherFadeInSecs);

    Setting_dtor(&fASWeatherFadeInSecs);
}
}   // namespace ns_atexit_fASWeatherFadeInSecs

// @f4 0x142bd6b70
namespace ns_atexit_fASWeatherFadeOutSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fASWeatherFadeOutSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fASWeatherFadeOutSecs;

void SettingDestructor_fASWeatherFadeOutSecs_Audio()
{
    fASWeatherFadeOutSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fASWeatherFadeOutSecs);

    Setting_dtor(&fASWeatherFadeOutSecs);
}
}   // namespace ns_atexit_fASWeatherFadeOutSecs

// @f4 0x142bd6bb0
namespace ns_atexit_TESAudio_fAudioMasterVolume {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fAudioMasterVolume:AudioMenu" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fAudioMasterVolume;

void SettingDestructor_fAudioMasterVolume_AudioMenu()
{
    TESAudio_fAudioMasterVolume = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&TESAudio_fAudioMasterVolume);

    Setting_dtor(&TESAudio_fAudioMasterVolume);
}
}   // namespace ns_atexit_TESAudio_fAudioMasterVolume

// @f4 0x142bd6bf0
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fDialogueDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs;

void SettingDestructor_fDialogueDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs

// @f4 0x142bd6c30
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fInterestingDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs;

void SettingDestructor_fInterestingDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs

// @f4 0x142bd6c70
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fInterestingHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius;

void SettingDestructor_fInterestingHighlightRadius_Audio()
{
    TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius

// @f4 0x142bd6cb0
namespace ns_atexit_fMenuModeFadeInTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fMenuModeFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fMenuModeFadeInTime;

void SettingDestructor_fMenuModeFadeInTime_Audio()
{
    fMenuModeFadeInTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fMenuModeFadeInTime);

    Setting_dtor(&fMenuModeFadeInTime);
}
}   // namespace ns_atexit_fMenuModeFadeInTime

// @f4 0x142bd6cf0
namespace ns_atexit_fMenuModeFadeOutTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fMenuModeFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fMenuModeFadeOutTime;

void SettingDestructor_fMenuModeFadeOutTime_Audio()
{
    fMenuModeFadeOutTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fMenuModeFadeOutTime);

    Setting_dtor(&fMenuModeFadeOutTime);
}
}   // namespace ns_atexit_fMenuModeFadeOutTime

// @f4 0x142bd6d30
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNearbyDuckingCooldownSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs;

void SettingDestructor_fNearbyDuckingCooldownSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs

// @f4 0x142bd6d70
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNearbyHighlightRadius:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius;

void SettingDestructor_fNearbyHighlightRadius_Audio()
{
    TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius

// @f4 0x142bd6db0
namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNonDialogVoiceDuckingFadeIn:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn;

void SettingDestructor_fNonDialogVoiceDuckingFadeIn_Audio()
{
    TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);

    Setting_dtor(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);
}
}   // namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn

// @f4 0x142bd6df0
namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fNonDialogVoiceDuckingFadeOut:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut;

void SettingDestructor_fNonDialogVoiceDuckingFadeOut_Audio()
{
    TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);

    Setting_dtor(&TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);
}
}   // namespace ns_atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut

// @f4 0x142bd6e30
namespace ns_atexit_fRegionLoopFadeInTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionLoopFadeInTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionLoopFadeInTime;

void SettingDestructor_fRegionLoopFadeInTime_Audio()
{
    fRegionLoopFadeInTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionLoopFadeInTime);

    Setting_dtor(&fRegionLoopFadeInTime);
}
}   // namespace ns_atexit_fRegionLoopFadeInTime

// @f4 0x142bd6e70
namespace ns_atexit_fRegionLoopFadeOutTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionLoopFadeOutTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionLoopFadeOutTime;

void SettingDestructor_fRegionLoopFadeOutTime_Audio()
{
    fRegionLoopFadeOutTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionLoopFadeOutTime);

    Setting_dtor(&fRegionLoopFadeOutTime);
}
}   // namespace ns_atexit_fRegionLoopFadeOutTime

// @f4 0x142bd6eb0
namespace ns_atexit_fRegionSoundPlacementBase {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionRandomSoundPlacementBase:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionSoundPlacementBase;

void SettingDestructor_fRegionRandomSoundPlacementBase_Audio()
{
    fRegionSoundPlacementBase = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionSoundPlacementBase);

    Setting_dtor(&fRegionSoundPlacementBase);
}
}   // namespace ns_atexit_fRegionSoundPlacementBase

// @f4 0x142bd6ef0
namespace ns_atexit_fRegionSoundPlacementRandomOffset {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionSoundPlacementRandomOffset;

void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio()
{
    fRegionSoundPlacementRandomOffset = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionSoundPlacementRandomOffset);

    Setting_dtor(&fRegionSoundPlacementRandomOffset);
}
}   // namespace ns_atexit_fRegionSoundPlacementRandomOffset

// @f4 0x142bd6f30
namespace ns_atexit_fRegionSoundPlacementZOffset {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fRegionSoundPlacementZOffset:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fRegionSoundPlacementZOffset;

void SettingDestructor_fRegionSoundPlacementZOffset_Audio()
{
    fRegionSoundPlacementZOffset = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fRegionSoundPlacementZOffset);

    Setting_dtor(&fRegionSoundPlacementZOffset);
}
}   // namespace ns_atexit_fRegionSoundPlacementZOffset

// @f4 0x142bd6f70
namespace ns_atexit_fReverbTransitionTime {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fReverbTransitionTime:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fReverbTransitionTime;

void SettingDestructor_fReverbTransitionTime_Audio()
{
    fReverbTransitionTime = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fReverbTransitionTime);

    Setting_dtor(&fReverbTransitionTime);
}
}   // namespace ns_atexit_fReverbTransitionTime

// @f4 0x142bd6fb0
namespace ns_atexit_TESAudio_fSnapshotTransitionSecsDefault {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSnapshotTransitionSecsDefault:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fSnapshotTransitionSecsDefault;

void SettingDestructor_fSnapshotTransitionSecsDefault_Audio()
{
    TESAudio_fSnapshotTransitionSecsDefault = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_fSnapshotTransitionSecsDefault);

    Setting_dtor(&TESAudio_fSnapshotTransitionSecsDefault);
}
}   // namespace ns_atexit_TESAudio_fSnapshotTransitionSecsDefault

// @f4 0x142bd6ff0
namespace ns_atexit_TESAudio_fSnapshotTransitionSecsQuick {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fSnapshotTransitionSecsQuick:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_fSnapshotTransitionSecsQuick;

void SettingDestructor_fSnapshotTransitionSecsQuick_Audio()
{
    TESAudio_fSnapshotTransitionSecsQuick = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_fSnapshotTransitionSecsQuick);

    Setting_dtor(&TESAudio_fSnapshotTransitionSecsQuick);
}
}   // namespace ns_atexit_TESAudio_fSnapshotTransitionSecsQuick

// @f4 0x142bd7030
namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fVoiceCategoryChangeFadeSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs;

void SettingDestructor_fVoiceCategoryChangeFadeSecs_Audio()
{
    TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs);

    Setting_dtor(&TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs);
}
}   // namespace ns_atexit_TESAudio_VoiceCategoryMgmt_fVoiceCategoryChangeFadeSecs

// @f4 0x142bd7070
namespace ns_atexit_BSTSingletonImplicit_instance_BGSPlayerMusicChanger {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSTEventSink_BGSActorCellEvent_vftable[];
extern unsigned char BSTEventSink_BGSActorDeathEvent_vftable[];
extern void* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance;
extern void* instance_at_8_TESAudio;

void* atexit_BSTSingletonImplicit_instance_BGSPlayerMusicChanger()
{
    instance_at_8_TESAudio = BSTEventSink_BGSActorDeathEvent_vftable;
    BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance_instance = BSTEventSink_BGSActorCellEvent_vftable;
    return BSTEventSink_BGSActorCellEvent_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSPlayerMusicChanger

// @f4 0x142bd7090
namespace ns_atexit_uAudioThreadSleepTimeGameMode {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uAudioThreadSleepTimeGameMode:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uAudioThreadSleepTimeGameMode;

void SettingDestructor_uAudioThreadSleepTimeGameMode_Audio()
{
    uAudioThreadSleepTimeGameMode = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uAudioThreadSleepTimeGameMode);

    Setting_dtor(&uAudioThreadSleepTimeGameMode);
}
}   // namespace ns_atexit_uAudioThreadSleepTimeGameMode

// @f4 0x142bd70d0
namespace ns_atexit_uAudioThreadSleepTimeMenuMode {
struct IniSetting
{
    const void* const* dispatch;
};

struct IniSettingCollection;

struct IniSettingCollectionDispatch
{
    void (*otherMethods[2])();
    void (*remove)(IniSettingCollection* collection, IniSetting* setting);
};

struct IniSettingCollection
{
    const IniSettingCollectionDispatch* dispatch;
};

extern const void* const SettingT_INISettingCollection_vftable[];
extern IniSetting uAudioThreadSleepTimeMenuMode;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(IniSetting* setting);

void atexit_uAudioThreadSleepTimeMenuMode()
{
    uAudioThreadSleepTimeMenuMode.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    IniSettingCollection* collection = SettingT_INISettingCollection_pCollection;
    collection->dispatch->remove(collection, &uAudioThreadSleepTimeMenuMode);
    Setting_dtor(&uAudioThreadSleepTimeMenuMode);
}
}   // namespace ns_atexit_uAudioThreadSleepTimeMenuMode

// @f4 0x142bd7110
namespace ns_atexit_uRegionSoundsAllowedPerUpdate {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uRegionSoundsAllowedPerUpdate:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uRegionSoundsAllowedPerUpdate;

void SettingDestructor_uRegionSoundsAllowedPerUpdate_Audio()
{
    uRegionSoundsAllowedPerUpdate = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uRegionSoundsAllowedPerUpdate);

    Setting_dtor(&uRegionSoundsAllowedPerUpdate);
}
}   // namespace ns_atexit_uRegionSoundsAllowedPerUpdate

// @f4 0x142bd7150
namespace ns_atexit_uWeaponSoundOverlapFadeMSecs {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "uWeaponSoundOverlapFadeMSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *uWeaponSoundOverlapFadeMSecs;

void SettingDestructor_uWeaponSoundOverlapFadeMSecs_Audio()
{
    uWeaponSoundOverlapFadeMSecs = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&uWeaponSoundOverlapFadeMSecs);

    Setting_dtor(&uWeaponSoundOverlapFadeMSecs);
}
}   // namespace ns_atexit_uWeaponSoundOverlapFadeMSecs
