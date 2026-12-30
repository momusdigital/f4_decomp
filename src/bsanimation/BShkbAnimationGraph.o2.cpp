// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <new>
#include <cstdint>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSIRagdollDriver.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/ChainTarget.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HashNode.h"
#include "shared/HkReferencedObject.h"
#include "shared/KeyReference.h"
#include "shared/Member8_Object.h"
#include "shared/Position.h"
#include "shared/RefBase.h"
#include "shared/SharedObject.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/FixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "NiAVObject.h"
#include "shared/hkbVariableValue.h"
#include "shared/hkbVariableBounds.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/HashTable.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"
#include "types/hkbEventInfo.h"
#include "types/hkbEventPayload.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "enums/BSContainer.h"

// @f4 0x141636e10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedDirectAtModifierData {
struct ValueHandle;

struct MapEntry
{
    uint64_t Name_HeapTypeBits;
    uint64_t unk08;
    uint64_t unk10[16];
    MapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSTScatterTableKernel_NoOpFunctor_SavedDirectAtModifierData(MapEntry* entry, uint64_t* value);
void BSFixedString_dtor(ValueHandle*);

void BSTScatterTableBase_dtor_SavedDirectAtModifierData(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_SavedDirectAtModifierData(entry, &entry->unk08);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SavedDirectAtModifierData

// @f4 0x141636ec0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedLayerGeneratorData {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_SavedLayerGeneratorData(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_SavedLayerGeneratorData(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_SavedLayerGeneratorData(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_SavedLayerGeneratorData

// @f4 0x141636f70  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedManualSelectorGeneratorData {
struct ValueHandle;

// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void BSFixedString_dtor(ValueHandle* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_SavedManualSelectorGeneratorData(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_SavedManualSelectorGeneratorData(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_SavedManualSelectorGeneratorData(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SavedManualSelectorGeneratorData

// @f4 0x141637030  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedPoseMatchingGenData {
struct ValueHandle;

struct HashEntry
{
    void* key;
    void* value;
    void* unk10;
    void* unk18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* m_meta;
    void* allocator;
    HashEntry* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_SavedPoseMatchingGenData(HashEntry* entry, void** value);
void BSFixedString_dtor(ValueHandle*);
void ScrapHeap_Deallocate(void* allocator, void* buckets);

void BSTScatterTableBase_dtor_SavedPoseMatchingGenData(HashTable* table)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->next != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_SavedPoseMatchingGenData(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->buckets);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SavedPoseMatchingGenData

// @f4 0x1416370d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedStateMachineData {
// Destroys BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
// BSTScatterTableDefaultKVStorage> >, 8> > via its destructor. // src: PC_PDB_2019 0x1416370d0

struct BSFixedString {
	const char* pData;
	~BSFixedString();
};

struct SavedStateMachineData {
	BSFixedString first;
	unsigned char pad[0x18];
	BSFixedString ActiveStateName;
};

struct ScatterEntry {
	BSFixedString Key;
	SavedStateMachineData Value;
};

struct ScatterTable {
	unsigned char pad0[4];
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	unsigned char pad1[8];
	void* pThreadScrapHeap;
	ScatterEntry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_SavedStateMachineData(const BSFixedString& key, const SavedStateMachineData& value);
void ScrapHeap_Deallocate(void* heap, void* memory);

void BSTScatterTableBase_dtor_SavedStateMachineData(ScatterTable* self)
{
	ScatterEntry* pTable = self->pTable;
	if (pTable != nullptr)
	{
		unsigned int uiSize = self->uiSize;
		if (uiSize != 0)
		{
			SavedStateMachineData* pValue = &pTable->Value;
			do
			{
				--uiSize;
				if (pValue->ActiveStateName.pData != nullptr)
				{
					BSTScatterTableKernel_NoOpFunctor_SavedStateMachineData(pTable->Key, *pValue);
					pValue->ActiveStateName.pData = nullptr;
					pValue->first.~BSFixedString();
					pTable->Key.~BSFixedString();
				}
				++pTable;
				pValue = reinterpret_cast<SavedStateMachineData*>(reinterpret_cast<char*>(pValue) + sizeof(ScatterEntry));
			} while (uiSize != 0);
		}
		ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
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
}   // namespace ns_BSTScatterTableBase_dtor_SavedStateMachineData

// @f4 0x141637190  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedSyncClipGenData {
namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

namespace BShkbUtils {
struct SavedSyncClipGenData {
    uint8_t data[0x98];
};
}

struct ScrapHeap {
    void Deallocate(void* apMem);
};


template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int uiMinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    typename Traits::entry_type* pSentinel;
};

void BSTScatterTableKernel_NoOpFunctor_SavedSyncClipGenData(BSFixedString* apKey, BShkbUtils::SavedSyncClipGenData* apValue);

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableTraits<
    BSFixedString,
    BShkbUtils::SavedSyncClipGenData,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >,
    8> SavedSyncClipGenDataTraits;

// src: PC_PDB_2019 0x141637190
template <>
BSTScatterTableBase<SavedSyncClipGenDataTraits>::~BSTScatterTableBase() {
    BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage>* pEntries = this->pTable;
    if (pEntries) {
        uint32_t uiCount = this->uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntries->pNext) {
                BSTScatterTableKernel_NoOpFunctor_SavedSyncClipGenData(&pEntries->key, &pEntries->value);
                pEntries->pNext = 0;
                pEntries->key.~BSFixedString();
            }
            ++pEntries;
        }
        this->pScrapHeap->Deallocate(this->pTable);
        this->uiSize = 0;
        this->uiFreeCount = 0;
        this->pTable = 0;
        this->uiFreeOffset = 0;
        return;
    }
    this->uiSize = 0;
    this->uiFreeCount = 0;
    this->uiFreeOffset = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_SavedSyncClipGenData

// @f4 0x141637240  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_SavedTweenerModifierData {
// BSTScatterTableBase destructor for the SavedTweenerModifierData map. // src: PDB 1.10.155

struct TweenerEntry;

struct ScrapHeap;

struct TweenerEntry
{
    void* Key;            // BSFixedString // src: PDB 1.10.155
    char Value[0x68];     // SavedTweenerModifierData
    TweenerEntry* pNext;  // offset 0x70
};

struct TweenerTable
{
    char gap0;                      // offset 0 // src: PDB 1.10.155
    unsigned int uiSize;            // 4
    unsigned int uiFree;            // 8
    unsigned int uiLastFree;        // 0xc
    void* pTerminator;              // 0x10
    ScrapHeap* pThreadScrapHeap;    // 0x18
    TweenerEntry* pTable;           // 0x20
};

void BSTScatterTableKernel_NoOpFunctor_SavedTweenerModifierData(void* aKey, void* aValue); // NoOpFunctor
void ScrapHeap_Deallocate(ScrapHeap* aHeap, void* aTable); // ScrapHeap::Deallocate
void BSFixedString_dtor(void* aString); // BSFixedString destructor

void BSTScatterTableBase_dtor_SavedTweenerModifierData(TweenerTable* thisTable)
{
    TweenerEntry* pTable = thisTable->pTable;
    if (pTable != nullptr)
    {
        for (unsigned int i = thisTable->uiSize; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_SavedTweenerModifierData(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        ScrapHeap_Deallocate(thisTable->pThreadScrapHeap, thisTable->pTable);
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->pTable = nullptr;
        thisTable->uiLastFree = 0;
    }
    else
    {
        thisTable->uiSize = 0;
        thisTable->uiFree = 0;
        thisTable->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_SavedTweenerModifierData

// @f4 0x1416372e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator {
struct Entry
{
    const char* key;
    void* value;
    Entry* next;
};

struct EntryPool;
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool_BSTScatterTableScrapAllocator(Entry* entry, void** value);
void BSFixedString_dtor(const char** key);
void ScrapHeap_Deallocate(EntryPool* pool, Entry* entries);

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;
    EntryPool* pool;
    Entry* entries;
};

void BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool_BSTScatterTableScrapAllocator(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->pool, table->entries);
        table->capacity = table->freeCount = 0;
        table->entries = 0;
        table->nextProbe = 0;
    }
    else
    {
        table->capacity = table->freeCount = 0;
        table->nextProbe = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_bool_BSTScatterTableScrapAllocator

// @f4 0x1416373b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_ClipGeneratorSaveData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_ClipGeneratorSaveData(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_ClipGeneratorSaveData

// @f4 0x1416373f0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SavedLookAtModifierData {
struct ValueHandle;

struct ArrayBlock {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
    uint32_t unk1c;
};

struct Owner {
    void* unk00;
    void* unk08;
    void* unk10;
    ArrayBlock first;
    ArrayBlock second;
};

void BSScrapArrayAllocator_Deallocate(ArrayBlock* block);
void BSTArrayBase_dtor(uint32_t* count);
void BSFixedString_dtor(ValueHandle*);

static inline void ClearArray(ArrayBlock* block)
{
    if (block->data)
    {
        BSScrapArrayAllocator_Deallocate(block);
        block->size = 0;
    }
}

void BSTScatterTableDefaultKVStorage_dtor_SavedLookAtModifierData(Owner* owner)
{
    ArrayBlock* block = &owner->second;
    ClearArray(block);
    BSTArrayBase_dtor(&block->size);
    block = &owner->first;
    ClearArray(block);
    BSTArrayBase_dtor(&block->size);
    BSFixedString_dtor((ValueHandle*)owner);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SavedLookAtModifierData

// @f4 0x141637450
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SavedManualSelectorGeneratorData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_SavedManualSelectorGeneratorData(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SavedManualSelectorGeneratorData

// @f4 0x141637480
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SavedStateMachineData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_SavedStateMachineData(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SavedStateMachineData

// @f4 0x141637500  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_ClipGeneratorSaveData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_ClipGeneratorSaveData(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_ClipGeneratorSaveData

// @f4 0x1416375c0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SavedManualSelectorGeneratorData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_SavedManualSelectorGeneratorData(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_SavedManualSelectorGeneratorData

// @f4 0x141637600  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SavedStateMachineData {
void BSFixedString_dtor(void* object);

struct Object {
    void* unk00;      // 00
    char member[0x20]; // 08
    void* pointer;    // 28
};

// src: reasoned; clears the +0x28 pointer, then BSFixedString_dtor on the +8 member and on the object. Name unknown.
void BSTScatterTableEntry_dtor_SavedStateMachineData(Object* object)
{
    object->pointer = 0;
    BSFixedString_dtor(object->member);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableEntry_dtor_SavedStateMachineData

// @f4 0x1416378f0
namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor {
// BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_dtor

// @f4 0x141637940
namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor {
struct Obj
{
    char pad[0x10];
    char sub[1];            // 0x10

    void BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor();
};

void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(Obj* self, bool flag);
void BSTArrayBase_dtor(void* sub);

void Obj::BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor()
{
    BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(this, true);
    BSTArrayBase_dtor(sub);
}
}   // namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_dtor

// @f4 0x141637970
namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_dtor

// @f4 0x1416379b0
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor {
struct BSFixedString;
void BSFixedString_dtor(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    void* data;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();


// A plain element of the arrays.
struct Element {
    uint64_t unk00;
};

// A scrap-heap array of plain elements, laid out as the engine's dynamic array.
struct ScrapElementArray : BSScrapArrayAllocator, BSTArrayBase {
    ~ScrapElementArray() throw()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct NamedArrays {
    void BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor();

    BSFixedString name;
    uint64_t unk08;
    uint64_t unk10;
    ScrapElementArray first;
    ScrapElementArray second;
};

// Destroys the record: its two arrays, then its name.
void NamedArrays::BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor()
{
    this->~NamedArrays();
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_dtor

// @f4 0x141637a10
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_dtor

// @f4 0x141637a40
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_dtor

// @f4 0x141637a80  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_short_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_short_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_dtor

// @f4 0x141637ae0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_float_hkContainerHeapAllocator_dtor_BShkbAnimationGraph {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_float_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_dtor_BShkbAnimationGraph

// @f4 0x141637b40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkbAnimationBindingWithTriggers_hkContainerHeapAllocator_dtor

// @f4 0x141637ba0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaSkeleton_LocalFrameOnBone_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}


struct Entry
{
    hkReferencedObject* object;
    unsigned long long value;
};

struct EntryArray
{
    Entry* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkaSkeleton_LocalFrameOnBone_hkContainerHeapAllocator_dtor(EntryArray* array)
{
    Entry* data = array->m_data;
    for (long long i = array->m_size - 1; i >= 0; --i)
    {
        hkReferencedObject* object = data[i].object;
        if (object)
        {
            object->removeReference();
        }
        data[i].object = 0;
    }
    array->m_size = 0;
    if (array->m_capacityAndFlags >= 0)
    {
        getAllocator().bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * 16);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkaSkeleton_LocalFrameOnBone_hkContainerHeapAllocator_dtor

// @f4 0x141637c70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor {

extern uint8_t hkContainerHeapAllocator_s_alloc[];

__forceinline hkMemoryAllocator* GetHeapAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

struct Partition;
void hkStringPtr_dtor(Partition* element);

struct Partition {
    __forceinline ~Partition() {
        hkStringPtr_dtor(this);
    }

    uint8_t unk00[0x10];
};

struct ElementArray {
    void hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor();

    Partition* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// Destroys every element and frees the storage.
void ElementArray::hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor() {
    Partition* items = data;
    for (int32_t i = size - 1; i >= 0; --i) {
        items[i].~Partition();
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        GetHeapAllocator()->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Partition)));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_dtor

// @f4 0x141637cf0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_dtor {
// An object whose reference count lives in the low half of the word at +8.
struct hkReferencedObject {
    virtual void Unk00();
    virtual void Unk08();
    virtual void getClassType();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct hkMemoryAllocator {
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* block, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray {
    hkReferencedObject** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    hkReferencedObject** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        hkReferencedObject*& slot = items[i];
        hkReferencedObject* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_dtor

// @f4 0x141637dc0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_dtor {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkQsTransformf_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_dtor

// @f4 0x141637e20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* element) throw();

struct hkArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_hkStringPtr_hkContainerHeapAllocator_dtor();

    void** m_data;                  // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
};

void hkArray::hkArray_hkStringPtr_hkContainerHeapAllocator_dtor()
{
    void** data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        hkStringPtr_dtor(&data[i]);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_dtor

// @f4 0x141637ea0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_dtor {

class hkaBone
{
public:
	hkStringPtr m_name;
	unsigned int m_lockTranslation;
	unsigned int m_pad;
};

class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
	~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = this->m_data;
	for (int i = this->m_size - 1; i >= 0; --i)
		pData[i].~T();
	this->m_size = 0;
	if (this->m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(this->m_data, (this->m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	this->m_data = 0;
	this->m_capacityAndFlags = 0x80000000;
}

template class hkArray<hkaBone, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_dtor

// @f4 0x141638060  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_CachedBodyInitData_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap638060
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap638060* a_heap, void* a_block, int a_size);

// A block of 96-byte elements taken from the scrap heap: data at +0, element count at +8.
struct ScrapBlock638060
{
	void*  m_data;   // 00
	int    m_count;  // 08

	void hkLocalBuffer_CachedBodyInitData_dtor();
};

// Gives the block back: when it is the newest block on the thread's scrap stack, the top just moves back down to it;
// otherwise the heap's general free takes it.
void ScrapBlock638060::hkLocalBuffer_CachedBodyInitData_dtor()
{
	void* block = m_data;
	int size = (m_count * 96 + 0x7f) & ~0x7f;
	ScrapHeap638060* heap = static_cast<ScrapHeap638060*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(block) + aligned == heap->m_top && heap->m_floor != block) {
		heap->m_top = static_cast<char*>(block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkLocalBuffer_CachedBodyInitData_dtor

// @f4 0x1416380d0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_dtor {
// src: Havok (hkLocalBuffer<T>::~hkLocalBuffer -> hkDeallocateStack): returns the buffer to the thread's LIFO allocator; frees in place when it is the
// last block of the current slab, otherwise hands it to hkLifoAllocator::slowBlockFree (hkLifoAllocator_slowBlockFree).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)



template <class T>
void LocalHkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

struct Element
{
    char data[0x6];
};

// src: Havok (hkLocalBuffer<T>, a scratch buffer taken from the thread's LIFO allocator)
template <class T>
class LocalHkLocalBuffer
{
public:
    ~LocalHkLocalBuffer() { LocalHkDeallocateStack(m_p, m_size); }

    T* m_p;       // 00
    int m_size;   // 08
};

template class LocalHkLocalBuffer<Element>;
}   // namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_dtor

// @f4 0x141638140  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkbCharacter {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkbCharacter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkbCharacter

// @f4 0x141638170  Havok/common/base/container/queue/hkqueue.inl:34
namespace ns_hkQueue_hkbEvent_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkQueue_hkbEvent_dtor_Struct {
    void* data;
    uint32_t count;
};

extern "C" void hkQueue_hkbEvent_dtor(hkQueue_hkbEvent_dtor_Struct* self)
{
    uint32_t count = self->count;
    if (count == 0) {
        return;
    }
    void* data = self->data;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, data, count * 24);
}
}   // namespace ns_hkQueue_hkbEvent_dtor

// @f4 0x1416381c0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkaSkeleton_dtor_BShkbAnimationGraph {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_dtor_BShkbAnimationGraph

// @f4 0x141638220  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbAssetBundle_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAssetBundle_dtor

// @f4 0x141638280  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbBehaviorGraph_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_dtor

// @f4 0x1416382e0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbEventPayload_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_dtor

// @f4 0x141638340  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbFootIkDriverInfo_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriverInfo_dtor

// @f4 0x1416383d0  bsanimation/BShkbAnimationGraph.cpp:239
namespace ns_BShkbAutoScrapTracks_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BShkbAutoScrapTracks {
    void* pScrapTracks;
    uint8_t bBorrowedMemory;
};

extern "C" void BShkbAutoScrapTracks_dtor(BShkbAutoScrapTracks* self)
{
    if (self->bBorrowedMemory == 0) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mgr = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(mgr, self->pScrapTracks);
        self->pScrapTracks = nullptr;
        return;
    }
    self->pScrapTracks = nullptr;
}
}   // namespace ns_BShkbAutoScrapTracks_dtor

// @f4 0x141638450
struct DataToSave;

struct Member40_Object
{
	char data[0x40];
};

struct Member80_Object
{
	char data[0x40];
};

struct Memberc0_Object
{
	char data[0x40];
};

struct Member100_Object
{
	char data[0x40];
};

struct Member140_Object
{
	char data[0x40];
};

struct Member180_Object
{
	char data[0x40];
};

struct Member1c0_Object
{
	char data[0x40];
};

struct Member200_Object
{
	char data[0x40];
};

struct Member240_Object
{
	char data[0x40];
};

struct Member280_Object
{
	char data[0x40];
};

struct Member2c0_Object
{
	char data[0x40];
};

struct Member300_Object
{
	char data[0x40];
};

struct Member340_Object
{
	char data[0x40];
};

struct Member380_Object
{
	char data[0x40];
};

struct Member3c0_Object
{
	char data[0x40];
};

struct Member400_Object
{
	char data[0x40];
};

struct Member440_Object
{
	char data[0x8];
};

struct DataToSave
{
	char pad00[0x40];
	Member40_Object ClipData;
	Member80_Object GamebryoSequenceData;
	Memberc0_Object EventDrivenModifierData;
	Member100_Object ActiveTransitionDataA;
	Member140_Object IntervalTransitionDataA;
	Member180_Object TimerModifierData;
	Member1c0_Object LimbIKModifierData;
	Member200_Object LookAtModifierData;
	Member240_Object PassByTargetTriggerModifierData;
	Member280_Object TweenerModifierData;
	Member2c0_Object SyncClipGeneratorData;
	Member300_Object PoseMatchGeneratorData;
	Member340_Object DirectAtModifierData;
	Member380_Object LayerGeneratorData;
	Member3c0_Object LayerData;
	Member400_Object LimbCycleModifierData;
	Member440_Object ManualSelectorGeneratorData;
};

void BSTObjectArena_dtor_SavedManualSelectorGeneratorData(void*);
void BSTObjectArena_dtor_short(void*);
void BSTObjectArena_dtor_SavedLayerData(void*);
void BSTObjectArena_dtor_SavedLayerGeneratorData(void*);
void BSTObjectArena_dtor_SavedDirectAtModifierData(void*);
void BSTObjectArena_dtor_SavedPoseMatchingGenData(void*);
void BSTObjectArena_dtor_SavedSyncClipGenData(void*);
void BSTObjectArena_dtor_SavedTweenerModifierData(void*);
void BSTObjectArena_dtor_BSFixedString_bool(void*);
void BSTObjectArena_dtor_SavedLookAtModifierData(void*);
void BSTObjectArena_dtor_BSFixedString_float(void*);
void BSTObjectArena_dtor_SavedIntervalTransitionInfo(void*);
void BSTObjectArena_dtor_SavedActiveTransitionInfo(void*);
void BSTObjectArena_dtor_ClipGeneratorSaveData(void*);
void BSTObjectArena_dtor_SavedStateMachineData(DataToSave*);

void BShkbUtils_DataToSave_dtor(DataToSave* apThis)
{
	BSTObjectArena_dtor_SavedManualSelectorGeneratorData(&apThis->ManualSelectorGeneratorData);
	BSTObjectArena_dtor_short(&apThis->LimbCycleModifierData);
	BSTObjectArena_dtor_SavedLayerData(&apThis->LayerData);
	BSTObjectArena_dtor_SavedLayerGeneratorData(&apThis->LayerGeneratorData);
	BSTObjectArena_dtor_SavedDirectAtModifierData(&apThis->DirectAtModifierData);
	BSTObjectArena_dtor_SavedPoseMatchingGenData(&apThis->PoseMatchGeneratorData);
	BSTObjectArena_dtor_SavedSyncClipGenData(&apThis->SyncClipGeneratorData);
	BSTObjectArena_dtor_SavedTweenerModifierData(&apThis->TweenerModifierData);
	BSTObjectArena_dtor_BSFixedString_bool(&apThis->PassByTargetTriggerModifierData);
	BSTObjectArena_dtor_SavedLookAtModifierData(&apThis->LookAtModifierData);
	BSTObjectArena_dtor_BSFixedString_float(&apThis->LimbIKModifierData);
	BSTObjectArena_dtor_BSFixedString_float(&apThis->TimerModifierData);
	BSTObjectArena_dtor_SavedIntervalTransitionInfo(&apThis->IntervalTransitionDataA);
	BSTObjectArena_dtor_SavedActiveTransitionInfo(&apThis->ActiveTransitionDataA);
	BSTObjectArena_dtor_BSFixedString_bool(&apThis->EventDrivenModifierData);
	BSTObjectArena_dtor_BSFixedString_float(&apThis->GamebryoSequenceData);
	BSTObjectArena_dtor_ClipGeneratorSaveData(&apThis->ClipData);
	BSTObjectArena_dtor_SavedStateMachineData(apThis);
}

// @f4 0x1416385e0
extern "C" {
    void BSTBTreePolicy_dtor_hkbNode(void* param);
    void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(void* param);
}

void BShkbUtils_GraphTraverser_dtor(void* self) {
    BSTBTreePolicy_dtor_hkbNode((uint8_t*)self + 0x40);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(self);
}

// @f4 0x141638600
namespace ns_hkaSkeleton_LocalFrameOnBone_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_dtor

// @f4 0x141638660
namespace ns_NonTransControllerTargetFinder_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_NonTransControllerTargetFinder_dtor

// @f4 0x1416386c0
namespace ns_hkbGeneratorOutput_OutputSetup_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

class Allocator;
extern Allocator hkContainerHeapAllocator_s_alloc;

// An object whose buffer of values starts after three words.
struct OutputSetup {
    void* unk00;
    void* unk08;
    void* unk10;
    void* m_enabledTracks_m_storage_m_words_m_data;
    uint32_t m_enabledTracks_m_storage_m_words_m_size;
    int32_t m_enabledTracks_m_storage_m_words_m_capacityAndFlags;
};

// Frees the buffer's block and marks the buffer empty.
void hkbGeneratorOutput_OutputSetup_dtor(OutputSetup* buffer)
{
    int32_t count = buffer->m_enabledTracks_m_storage_m_words_m_capacityAndFlags;
    buffer->m_enabledTracks_m_storage_m_words_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->m_enabledTracks_m_storage_m_words_m_data, bytes);
    }
    buffer->m_enabledTracks_m_storage_m_words_m_data = 0;
    buffer->m_enabledTracks_m_storage_m_words_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkbGeneratorOutput_OutputSetup_dtor

// @f4 0x141638770
namespace ns_BShkbUtils_SavedActiveTransitionInfo_dtor {
void BSFixedString_dtor(void* object);

struct SavedActiveTransitionInfo {
    void* StateMachineTransitionHeldIdentifier;       // 00
    char a[0x10];      // 08
    char b[0x10];      // 18
    char c[8];         // 28
    char d[8];         // 30
};

// src: reasoned; BSFixedString_dtor on the members at +0x30, +0x28, +0x18 and +8 (a destructor-like teardown). Name unknown.
void BShkbUtils_SavedActiveTransitionInfo_dtor(SavedActiveTransitionInfo* object)
{
    BSFixedString_dtor(object->d);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_dtor

// @f4 0x1416387b0
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_dtor {
struct SavedIntervalTransitionInfo {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(SavedIntervalTransitionInfo* obj);

void BShkbUtils_SavedIntervalTransitionInfo_dtor(SavedIntervalTransitionInfo* obj)
{
    BSFixedString_dtor(reinterpret_cast<SavedIntervalTransitionInfo*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_dtor

// @f4 0x1416387e0
namespace ns_BShkbUtils_SavedLookAtModifierData_dtor {

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSScrapArray of any element type.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    ~ScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// Pair of scrap arrays after a 16-byte header.
struct SavedLookAtModifierData
{
    uint8_t header[0x10];
    ScrapArray first;   // 0x10
    ScrapArray second;  // 0x30

    void BShkbUtils_SavedLookAtModifierData_dtor();
};

// Destructor: destroys both arrays, last member first.
void SavedLookAtModifierData::BShkbUtils_SavedLookAtModifierData_dtor()
{
    second.~ScrapArray();
    first.~ScrapArray();
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_dtor

// @f4 0x1416388a0
namespace ns_hkaSkeleton_dtor {

// src: RTTI and allocator interface
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void bufFree(void* block, int bytes) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// src: string pointer layout and shared cleanup routine
struct HavokString;
void hkStringPtr_dtor(HavokString* string) throw();

struct HavokString {
    ~HavokString() throw() { hkStringPtr_dtor(this); }

    const char* text;
};

// src: member layout and string cleanup
struct HavokNamedEntry {
    HavokString name;
    uintptr_t value;
};

// src: reference cleanup and entry stride
struct HavokReferenceEntry {
    ~HavokReferenceEntry() throw() {
        if (object) {
            object->removeReference();
        }
        object = nullptr;
    }

    hkReferencedObject* object;
    uintptr_t value;
};

// src: element stride and lack of element cleanup
struct HavokDataEntry {
    uint64_t words[6];
};

// src: Havok array layout and capacity flags
template <class T>
struct HavokArray {
    T* data;
    int size;
    int capacityAndFlags;

    __forceinline ~HavokArray() throw() {
        destroyElements(data, size);
        deallocate(hkContainerHeapAllocator_s_alloc);
    }

    static __forceinline void destroyElements(T* data, int size) {
        for (int index = size - 1; index >= 0; --index) {
            data[index].~T();
        }
    }

    __forceinline void deallocate(hkMemoryAllocator& allocator) throw() {
        const int flags = capacityAndFlags;
        size = 0;
        if (flags >= 0) {
            allocator.bufFree(data, (flags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        data = nullptr;
        capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

// src: array members released by the destructor
class HavokArrayOwner {
public:
    ~HavokArrayOwner() throw();

    hkBaseObject base;
    uint32_t referenceState;
    HavokString name;
    HavokArray<uint16_t> indices;
    HavokArray<HavokNamedEntry> namedValues;
    HavokArray<HavokDataEntry> dataEntries;
    HavokArray<uint32_t> values;
    HavokArray<HavokString> strings;
    HavokArray<HavokReferenceEntry> references;
    HavokArray<HavokNamedEntry> namedEntries;
};

// src: releases the owner's arrays in reverse member order
HavokArrayOwner::~HavokArrayOwner() throw() {}
}   // namespace ns_hkaSkeleton_dtor

// @f4 0x141638b60
namespace ns_hkbEventQueue_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);

extern unsigned hkMemoryRouter_s_memoryRouter;

// src: PDB 1.10.155 hkMemoryAllocator
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, unsigned int numBytes);
};

// src: PDB 1.10.155 hkMemoryRouter
struct Router
{
    hkMemoryAllocator* m_allocators[12];
};


struct hkbEventQueue
{
    hkbEvent* m_queue_m_data;
    int m_queue_m_capacity;
    int m_queue_m_head;
    int m_queue_m_tail;
    int m_queue_m_elementsInUse;
};

// hkbEventQueue::~hkbEventQueue  // src: PDB 1.10.155
void hkbEventQueue_dtor(hkbEventQueue* queue)
{
    int capacity = queue->m_queue_m_capacity;
    if (capacity != 0)
    {
        hkbEvent* data = queue->m_queue_m_data;
        Router* router = (Router*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->m_allocators[11]->blockFree(data, (unsigned int)(24 * capacity));
    }
}
}   // namespace ns_hkbEventQueue_dtor

// @f4 0x141638bb0  Havok/behavior/behavior/generator/hkbGeneratorOutput.inl:157
namespace ns_hkbGeneratorOutput_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void hkMemoryRouter_easyFree(void* allocator, void* memory);


// src: Windows import (TlsGetValue); returns an owned buffer to this thread allocator (hkMemoryRouter_easyFree). Name unknown.
void hkbGeneratorOutput_dtor(const hkbGeneratorOutput* buffer)
{
    if (buffer->m_deleteTracks) {
        void* memory = buffer->m_tracks;
        ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryRouter_easyFree(context->allocator, memory);
    }
}
}   // namespace ns_hkbGeneratorOutput_dtor

// @f4 0x141638bf0
namespace ns_hkbStringEventPayload_dtor {
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void* apThis);

void hkbStringEventPayload_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}
}   // namespace ns_hkbStringEventPayload_dtor

// @f4 0x141638c20
namespace ns_hkbSymbolLinker_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct hkbSymbolLinker {
    void** m_idToNameMap_m_data;
    uint32_t m_idToNameMap_m_size;
    uint32_t m_idToNameMap_m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* p);
void hkStringPtr_dtor(void** p);

void hkbSymbolLinker_dtor(hkbSymbolLinker* array)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(reinterpret_cast<uint8_t*>(array) + 0x10);

    void** items = array->m_idToNameMap_m_data;
    for (int index = (int)array->m_idToNameMap_m_size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->m_idToNameMap_m_capacityAndFlags;
    array->m_idToNameMap_m_size = 0;
    if ((int)capacity >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(array->m_idToNameMap_m_data, (capacity & 0x3fffffff) * 8);
    }
    array->m_idToNameMap_m_data = 0;
    array->m_idToNameMap_m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkbSymbolLinker_dtor

// @f4 0x141638cc0  Havok/common/base/object/HkReferencedObject.h:29
namespace ns_hkReferencedObject_operator_new_BShkbAnimationGraph {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkReferencedObject_operator_new_BShkbAnimationGraph(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkReferencedObject_operator_new_BShkbAnimationGraph

// @f4 0x141638cf0  Havok/animation/animation/rig/hkaSkeleton.h:36
namespace ns_hkaSkeleton_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkaSkeleton_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkaSkeleton_operator_new

// @f4 0x141638d20  Havok/animation/animation/mapper/hkaSkeletonMapper.h:27
namespace ns_hkaSkeletonMapper_operator_new {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void blockAlloc(uint32_t operation);
};

struct ThreadContext
{
    uint8_t threadState[0x58];
    hkMemoryAllocator* service;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaSkeletonMapper_operator_new(uint64_t nbytes)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->service->blockAlloc(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkaSkeletonMapper_operator_new

// @f4 0x141638d50  Havok/behavior/behavior/character/hkbAnimationBindingSet.h:61
namespace ns_hkbAnimationBindingSet_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbAnimationBindingSet_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbAnimationBindingSet_operator_new

// @f4 0x141638d80  Havok/behavior/behavior/character/hkbCharacterSetup.h:33
namespace ns_hkbCharacterSetup_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbCharacterSetup_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbCharacterSetup_operator_new

// @f4 0x141638db0  Havok/behavior/behavior/generator/hkbGeneratorOutput.h:21
namespace ns_hkbGeneratorOutput_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkbGeneratorOutput_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkbGeneratorOutput_operator_new

// @f4 0x141638de0  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.h:27
namespace ns_hkbRagdollInterface_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbRagdollInterface_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbRagdollInterface_operator_new

// @f4 0x141638e10  Havok/behavior/behavior/event/hkbEventPayload.h:97
namespace ns_hkbStringEventPayload_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbStringEventPayload_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbStringEventPayload_operator_new

// @f4 0x141638e40  bshavok/hknpSafeEaseConstraintsAction.h:30
namespace ns_hknpSafeEaseConstraintsAction_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpSafeEaseConstraintsAction_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpSafeEaseConstraintsAction_operator_new

// @f4 0x141638e90  bsanimation/BShkbAnimationGraph.h:114
namespace ns_BShkbAnimationGraph_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BShkbAnimationGraph_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BShkbAnimationGraph_operator_delete

// @f4 0x141638ed0  Havok/animation/animation/rig/hkaSkeleton.h:42
namespace ns_hkaSkeleton_LocalFrameOnBone_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaSkeleton_LocalFrameOnBone_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_operator_delete

// @f4 0x141638f10  Havok/animation/animation/rig/hkaSkeleton.h:59
namespace ns_hkaSkeleton_Partition_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaSkeleton_Partition_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkaSkeleton_Partition_operator_delete

// @f4 0x141638f50  Havok/common/base/container/string/hkStringPtr.h:27
namespace ns_hkStringPtr_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkStringPtr_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hkStringPtr_operator_delete

// @f4 0x141638f90  Havok/animation/animation/rig/hkaBone.h:20
namespace ns_hkaBone_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaBone_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkaBone_operator_delete

// @f4 0x141638fd0  Havok/animation/animation/rig/hkaSkeleton.h:36
namespace ns_hkaSkeleton_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaSkeleton_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkaSkeleton_operator_delete

// @f4 0x141639020  Havok/behavior/behavior/character/hkbAnimationBindingSet.h:61
namespace ns_hkbAnimationBindingSet_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbAnimationBindingSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbAnimationBindingSet_operator_delete

// @f4 0x141639070  Havok/behavior/behavior/event/hkbEventPayload.h:37
namespace ns_hkbEventPayload_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbEventPayload_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbEventPayload_operator_delete

// @f4 0x1416390c0  Havok/behavior/behavior/generator/hkbGeneratorOutput.h:21
namespace ns_hkbGeneratorOutput_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbGeneratorOutput_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkbGeneratorOutput_operator_delete

// @f4 0x141639100  Havok/behavior/behavior/event/hkbEventPayload.h:97
namespace ns_hkbStringEventPayload_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbStringEventPayload_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbStringEventPayload_operator_delete

// @f4 0x141639160  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BShkbGlobalTransitionData {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned (Havok hkRefPtr)
struct LocalHkRefPtr {
    LocalHkRefPtr& operator=(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr assignment from a pointer: takes the new reference, then drops the old one)
LocalHkRefPtr& LocalHkRefPtr::operator=(hkReferencedObject* pointer)
{
    hkReferencedObject* old = object;
    if (pointer != old) {
        if (pointer)
            pointer->addReference();
        object = pointer;
        if (old)
            old->removeReference();
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BShkbGlobalTransitionData

// @f4 0x1416391f0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_hkbBehaviorGraph {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned (Havok hkRefPtr)
struct LocalHkRefPtr {
    LocalHkRefPtr& operator=(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy assignment: takes the new reference, then drops the old one)
LocalHkRefPtr& LocalHkRefPtr::operator=(const LocalHkRefPtr& other)
{
    hkReferencedObject* pointer = other.object;
    hkReferencedObject* old = object;
    if (pointer != old) {
        if (pointer)
            pointer->addReference();
        object = pointer;
        if (old)
            old->removeReference();
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_hkbBehaviorGraph

// @f4 0x141639280  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_short_hkContainerHeapAllocator_operator_assign {
// Independently reviewed target: two-byte loads/stores, signed division by 2 and shared allocator bindings; source family task-0842.
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target unsigned-short stride 2 and global allocator.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Array {unsigned short* data;int count,capacity;Array& hkArray_short_hkContainerHeapAllocator_operator_assign(const Array&);};
Array& Array::hkArray_short_hkContainerHeapAllocator_operator_assign(const Array& a){if((capacity&0x3fffffff)<a.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=a.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<unsigned short>(n);capacity=n;}int n=a.count;count=n;unsigned short* d=data;const unsigned short* source=a.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_operator_assign

// @f4 0x141639ab0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkaSkeleton_operator_assign_BShkbAnimationGraph(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141639b40  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkbBehaviorGraph_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141639bd0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkbProjectData_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141639c60
namespace ns_BShkbUtils_ClipGeneratorSaveData_operator_assign {
void BSFixedString_operator_assign(void*, void*);

void* BShkbUtils_ClipGeneratorSaveData_operator_assign(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_operator_assign

// @f4 0x141639c90
void BSTSmartPointer_operator_assign_hkbBehaviorGraph(void* apThis);

void* LoadedBehavior_operator_assign(void* apThis)
{
	BSTSmartPointer_operator_assign_hkbBehaviorGraph(apThis);
	return apThis;
}

// @f4 0x141639cb0
namespace ns_hkaSkeleton_LocalFrameOnBone_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkaSkeleton_LocalFrameOnBone_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_operator_assign

// @f4 0x141639e40
namespace ns_hkaSkeleton_Partition_operator_assign {
extern "C" void hkStringPtr_operator_assign(void* self, void* other);

struct hkaSkeleton_Partition_ctor_BShkbAnimationGraph_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" hkaSkeleton_Partition_ctor_BShkbAnimationGraph_Struct* hkaSkeleton_Partition_operator_assign(hkaSkeleton_Partition_ctor_BShkbAnimationGraph_Struct* self, hkaSkeleton_Partition_ctor_BShkbAnimationGraph_Struct* other)
{
    hkStringPtr_operator_assign(self, other);
    self->unk08 = other->unk08;
    self->unk0a = other->unk0a;
    return self;
}
}   // namespace ns_hkaSkeleton_Partition_operator_assign

// @f4 0x141639e80  bsanimation/BShkbSaveLoadUtils.h:185
namespace ns_BShkbUtils_SavedLookAtModifierData_operator_assign {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member10_Object
{
	char data[0x20];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
	Member30_Object k30;
};

void BSTArray_CopyTo_BShkbUtils(void*, void*);

Object* BShkbUtils_SavedLookAtModifierData_operator_assign(Object* apThis, Arg1* arSaved)
{
	apThis->u0 = (unsigned char)arSaved->u0;
	apThis->u1 = (unsigned char)arSaved->u1;
	apThis->u2 = (unsigned char)arSaved->u2;
	apThis->u4 = arSaved->u4;
	apThis->u8 = (unsigned char)arSaved->u8;
	BSTArray_CopyTo_BShkbUtils(&arSaved->k10, &apThis->k10);
	BSTArray_CopyTo_BShkbUtils(&arSaved->k30, &apThis->k30);
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_operator_assign

// @f4 0x141639ee0
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
};

struct Object
{
	char pad00[0x8];
	unsigned short u8;
	unsigned short ua;
	unsigned short uc;
};

void BSFixedString_operator_assign();

Object* BShkbUtils_SavedManualSelectorGeneratorData_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign();
	apThis->u8 = (unsigned short)apArg1->u8;
	apThis->ua = (unsigned short)apArg1->ua;
	apThis->uc = (unsigned short)apArg1->uc;
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_operator_assign

// @f4 0x141639f20
namespace ns_BShkbUtils_SavedStateMachineData_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	unsigned short u16;
	unsigned short u18;
	unsigned short u1a;
};

void BSFixedString_operator_assign();

Object* BShkbUtils_SavedStateMachineData_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedString_operator_assign();
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned short)apArg1->u14;
	apThis->u16 = (unsigned short)apArg1->u16;
	apThis->u18 = (unsigned short)apArg1->u18;
	apThis->u1a = (unsigned short)apArg1->u1a;
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_operator_assign

// @f4 0x141639f80  Havok/animation/animation/rig/hkaBone.h:29
namespace ns_hkaBone_operator_assign {
uint64_t hkStringPtr_operator_assign();

uint64_t hkaBone_operator_assign(uint64_t arg1, uint64_t other)
{
    if (arg1 == other) {
        return arg1;
    }
    hkStringPtr_operator_assign();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(other + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return arg1;
}
}   // namespace ns_hkaBone_operator_assign

// @f4 0x14163a2f0  bscore/BSTArray.inl:462
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index {
// BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index: returns the element at an index of a small array whose elements sit in place while the high bit of
// its first word is set, and in a heap block otherwise. A private stand-in (the layout of BSTSmallArray after CommonLibF4
// BSTArray.h, with an 8-byte element) until include/ has it.

struct SmallArray
{
    void*& BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index(uint32_t index);

    void** GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;   // high bit: the elements are stored in place
    uint8_t unknown004[4];
    union
    {
        void** heap;
        void* local[1];
    };
};

void*& SmallArray::BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index(uint32_t aiIndex)
{
    return GetData()[aiIndex];
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_operator_index

// @f4 0x14163a310  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_PushedSpeedContourInfo {
// src: reasoned; a 24-byte element
struct Element {
    void* unk[3];
};

// src: reasoned layout: a small array with inline storage (bit 31 of the header says inline)
struct SmallArray {
    unsigned int header;         // 00
    unsigned int unk04;          // 04
    Element* heap;     // 08 (or the first inline element)
};

// src: reasoned; address of element i, inline or on the heap. Name unknown.
Element* BSTArray_operator_index_PushedSpeedContourInfo(SmallArray* array, unsigned int aiIndex)
{
    Element* data = (array->header & 0x80000000) ? (Element*)&array->heap : array->heap;
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_PushedSpeedContourInfo

// @f4 0x14163a330  bscore/BSTArray.inl:462
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride48(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}

// @f4 0x14163a340  bscore/BSTArray.inl:462
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}

// @f4 0x14163a350  bscore/BSTArray.inl:462
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8StrideFC(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0xfc;
}

// @f4 0x14163a360  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_BShkbAnimationGraph {
// BSTArray_operator_index_BShkbAnimationGraph: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BShkbAnimationGraph(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BShkbAnimationGraph(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph

// @f4 0x14163a370  bscore/BSTArray.inl:471
namespace ns_BSTArray_operator_index_BShkbAnimationGraph_2 {
// BSTArray_operator_index_BShkbAnimationGraph_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_operator_index_BShkbAnimationGraph_2(uint32_t a_index);
};

uint64_t* Object::BSTArray_operator_index_BShkbAnimationGraph_2(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a380  bscore/BSTArray.inl:462
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph

// @f4 0x14163a390  bscore/BSTArray.inl:471
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2 {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object
{
    Item* BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2(uint32_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a3a0  Havok/common/base/container/array/hkarray.inl:20
// A run of 16-bit values that starts at the pointer at +0x0, indexed by a signed slot number.
struct ShortRun
{
	unsigned short* m_values;  // 00

	unsigned short* hkArrayBase_short_operator_index(int a_index);
};

// Address of value a_index.
unsigned short* ShortRun::hkArrayBase_short_operator_index(int a_index)
{
	return &m_values[a_index];
}

// @f4 0x14163a3b0  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkbNodeInfo_operator_index {
struct Object
{
    uint64_t* hkArrayBase_hkbNodeInfo_operator_index(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object::hkArrayBase_hkbNodeInfo_operator_index(int32_t i) const
{
    return &items[i];
}
}   // namespace ns_hkArrayBase_hkbNodeInfo_operator_index

// @f4 0x14163a3c0  Havok/common/base/container/array/hkarray.inl:13
namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_operator_index {
// src: reasoned; an 80-byte element
struct Element {
    char data[0x50];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* hkArrayBase_hkbFootIkDriverInfo_Leg_operator_index(const Array* array, int i)
{
    return &array->elements[i];
}
}   // namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_operator_index

// @f4 0x14163a3d0  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index {
// One 0x40-byte entry of the run below (its contents are not known here).
struct Entry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// A run of 0x40-byte entries that starts at the pointer at +0x0, indexed by a signed entry number.
struct EntryRun
{
	Entry* m_entries;  // 00

	Entry* hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index(int a_index);
};

// Address of entry a_index.
Entry* EntryRun::hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index(int i)
{
	return &m_entries[i];
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_operator_index

// @f4 0x14163a3e0  Havok/common/base/container/array/hkarray.inl:13
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_operator_index {
struct Object
{
    uint64_t* hkArrayBase_hkRefPtr_hkReferencedObject_operator_index(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object::hkArrayBase_hkRefPtr_hkReferencedObject_operator_index(int32_t i) const
{
    return &items[i];
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_operator_index

// @f4 0x14163a3f0  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkQsTransformf_operator_index {
// src: reasoned; a 48-byte element
struct Element {
    char data[0x30];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* hkArrayBase_hkQsTransformf_operator_index(const Array* array, int i)
{
    return &array->elements[i];
}
}   // namespace ns_hkArrayBase_hkQsTransformf_operator_index

// @f4 0x14163a400  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkStringPtr_operator_index {
struct Object
{
    uint64_t* hkArrayBase_hkStringPtr_operator_index(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object::hkArrayBase_hkStringPtr_operator_index(int32_t i) const
{
    return &items[i];
}
}   // namespace ns_hkArrayBase_hkStringPtr_operator_index

// @f4 0x14163a410  Havok/common/base/container/array/hkarray.inl:13
namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph {
// One 0x10-byte item of the run below (its contents are not known here).
struct Item
{
	void* unk00;
	void* unk08;
};

// A run of 0x10-byte items that starts at the pointer at +0x0, indexed by a signed item number.
struct ItemRun
{
	Item* m_items;  // 00

	Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph(int a_index);
	const Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2(int a_index) const;
};

// Address of item a_index.
Item* ItemRun::hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph(int i)
{
	return &m_items[i];
}
}   // namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph

// @f4 0x14163a420  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2 {
// One 0x10-byte item of the run below (its contents are not known here).
struct Item
{
	void* unk00;
	void* unk08;
};

// A run of 0x10-byte items that starts at the pointer at +0x0, indexed by a signed item number.
struct ItemRun
{
	Item* m_items;  // 00

	Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph(int a_index);
	const Item* hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2(int a_index) const;
};

// Address of item a_index (const overload).
const Item* ItemRun::hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2(int i) const
{
	return &m_items[i];
}
}   // namespace ns_hkArrayBase_hkaBone_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a430  Havok/common/base/container/array/hkarray.inl:13
namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph {
struct Object
{
    uint32_t* hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph(int32_t i) const
{
    return &items[i];
}
}   // namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph

// @f4 0x14163a440  Havok/common/base/container/array/hkarray.inl:20
namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2 {
struct Object
{
    uint32_t* hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2(int32_t i) const
{
    return &items[i];
}
}   // namespace ns_hkArrayBase_hkbVariableValue_operator_index_BShkbAnimationGraph_2

// @f4 0x14163a450  Havok/common/base/container/localarray/hklocalbuffer.h:89
namespace ns_hkFixedArray_CachedBodyInitData_operator_index {
// src: reasoned; a 96-byte element
struct Element {
    char data[0x60];
};

struct Array {
    Element* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element* hkFixedArray_CachedBodyInitData_operator_index(const Array* array, int i)
{
    return &array->elements[i];
}
}   // namespace ns_hkFixedArray_CachedBodyInitData_operator_index

// @f4 0x14163a460  Havok/common/base/types/hkBaseTypes.h:883
__int64 hkPadSpu_operator_anonymous_namespace_CachedBodyInitData_ptr64(const __int64* value)
{
    return *value;
}

// @f4 0x14163a470  Havok/common/base/types/hkBaseTypes.h:883
__int64 hkPadSpu_operator_hkbGeneratorOutputUtils_TrackInfo_ptr64(const __int64* value)
{
    return *value;
}

// @f4 0x14163a480  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkaSkeleton_operator_cast_hkaSkeleton(const __int64* value)
{
    return *value;
}

// @f4 0x14163a490  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkaSkeletonMapper_operator_cast_hkaSkeletonMapper(const __int64* value)
{
    return *value;
}

// @f4 0x14163a4a0  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbAnimationBindingSet_operator_cast_hkbAnimationBindingSet(const __int64* value)
{
    return *value;
}

// @f4 0x14163a4b0  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbCharacterStringData_operator_cast_hkbCharacterStringData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a4c0  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbHandIkDriver_operator_cast_hkbHandIkDriver(const __int64* value)
{
    return *value;
}

// @f4 0x14163a4d0  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbHandIkDriverInfo_operator_cast_hkbHandIkDriverInfo(const __int64* value)
{
    return *value;
}

// @f4 0x14163a4e0  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbRagdollDriver_operator_cast_hkbRagdollDriver(const __int64* value)
{
    return *value;
}

// @f4 0x14163a4f0  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbSymbolIdMap_operator_cast_hkbSymbolIdMap(const __int64* value)
{
    return *value;
}

// @f4 0x14163a500  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hkbnpPhysicsInterface_operator_cast_hkbnpPhysicsInterface(const __int64* value)
{
    return *value;
}

// @f4 0x14163a510  Havok/common/base/types/hkrefptr.inl:157
__int64 hkRefPtr_hknpPhysicsSystem_operator_cast_hknpPhysicsSystem(const __int64* value)
{
    return *value;
}

// @f4 0x14163a520  Havok/common/base/types/hkrefptr.inl:133
__int64 hkRefPtr_hkaSkeletonMapper_operator_arrow(const __int64* value)
{
    return *value;
}

// @f4 0x14163a530  Havok/common/base/types/hkrefptr.inl:133
__int64 hkRefPtr_hkbBehaviorGraph_operator_arrow(const __int64* value)
{
    return *value;
}

// @f4 0x14163a540  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_ClipGeneratorSaveData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a550  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedLookAtModifierData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a560  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedPoseMatchingGenData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a570  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedStateMachineData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a580  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedSyncClipGenData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a590  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedTweenerModifierData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a5a0  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_BSTTuple_BSFixedString(const __int64* value)
{
    return *value;
}

// @f4 0x14163a5b0  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_bool(const __int64* value)
{
    return *value;
}

// @f4 0x14163a5c0  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedActiveTransitionInfo(const __int64* value)
{
    return *value;
}

// @f4 0x14163a5d0  bscore/BSTObjectArena.h:511
__int64 BSTObjectArena_Iterator_operator_arrow_SavedIntervalTransitionInfo(const __int64* value)
{
    return *value;
}

// @f4 0x14163a5e0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_operator_mul_BShkbUtils(const __int64* value)
{
    return *value;
}

// @f4 0x14163a5f0  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x14163a600  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x14163a610  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_BShkNonTransformController_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x14163a620  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x14163a630  bssystem/BSTSmartPointer.h:253
__int64 BSTSmartPointer_operator_mul_hkbBehaviorGraph(const __int64* value)
{
    return *value;
}

// @f4 0x14163a640  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_short(const __int64* value)
{
    return *value;
}

// @f4 0x14163a650  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_SavedDirectAtModifierData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a660  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_SavedLayerGeneratorData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a670  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_SavedManualSelectorGeneratorData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a680  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_LoadedBehavior(const __int64* value)
{
    return *value;
}

// @f4 0x14163a690  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_SavedLayerData(const __int64* value)
{
    return *value;
}

// @f4 0x14163a6a0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_operator_inc_BShkbUtils {
struct Object
{
    Object& BSTArrayConstIterator_operator_inc_BShkbUtils();

    uint64_t value; // 0x00
};

// Advances the value by 0xfc and returns the object.
Object& Object::BSTArrayConstIterator_operator_inc_BShkbUtils()
{
    value += 0xfc;
    return *this;
}
}   // namespace ns_BSTArrayConstIterator_operator_inc_BShkbUtils

// @f4 0x14163a6b0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_BSMovementDataChangedEvent_operator_inc

// @f4 0x14163a6c0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BSTEventSink_BSTransformDeltaEvent_operator_inc

// @f4 0x14163a6d0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BShkNonTransformController_operator_inc {
struct Object {
    uintptr_t value;
};

uintptr_t BSTArrayIterator_BShkNonTransformController_operator_inc(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_BShkNonTransformController_operator_inc

// @f4 0x14163a6e0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_inc {
struct Obj {
    unsigned __int64 m_value;
};
Obj* BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_inc(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace ns_BSTArrayIterator_BShkbAnimationGraph_PushedSpeedContourInfo_operator_inc

// @f4 0x14163a6f0  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_int {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_int(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_int

// @f4 0x14163a710  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy10ToBoundary200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x10;
    const uintptr_t end = chunk + 0x200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a740  bscore/BSTObjectArena.h:491
// BSTObjectArena_Iterator_operator_inc_ClipGeneratorSaveData: advances a chunked-list iterator by one 24-byte entry, moving to the next
// chunk (32 entries each, link at the end) when the current one is used up.

struct EntryChunk
{
    char entries[0x300];
    EntryChunk* next;
};

struct ChunkIterator
{
    ChunkIterator* BSTObjectArena_Iterator_operator_inc_ClipGeneratorSaveData();

    char* current;
    EntryChunk* chunk;
};

ChunkIterator* ChunkIterator::BSTObjectArena_Iterator_operator_inc_ClipGeneratorSaveData()
{
    current += 0x18;
    EntryChunk** link = &chunk->next;
    if (current >= reinterpret_cast<char*>(link)) {
        chunk = *link;
        if (chunk) {
            current = chunk->entries;
        }
    }
    return this;
}

// @f4 0x14163a770  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy90ToBoundary1200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x90;
    const uintptr_t end = chunk + 0x1200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a7a0  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData {
struct BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData(BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData

// @f4 0x14163a7d0  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy58ToBoundaryB00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x58;
    const uintptr_t end = chunk + 0xb00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a800  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_SavedManualSelectorGeneratorData {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_SavedManualSelectorGeneratorData

// @f4 0x14163a830  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy20ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x20;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a860  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy28ToBoundary500(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x28;
    const uintptr_t end = chunk + 0x500;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a890  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByA0ToBoundary1400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xa0;
    const uintptr_t end = chunk + 0x1400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a8c0  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy70ToBoundaryE00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x70;
    const uintptr_t end = chunk + 0xe00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a8f0  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_BSTTuple_BSFixedString {
struct BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* BSTObjectArena_Iterator_operator_inc_BSTTuple_BSFixedString(BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_BSTTuple_BSFixedString

// @f4 0x14163a920  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_bool {
struct BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* BSTObjectArena_Iterator_operator_inc_bool(BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_bool

// @f4 0x14163a950  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a980  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy48ToBoundary900(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x48;
    const uintptr_t end = chunk + 0x900;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x14163a9b0  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_SavedIntervalTransitionInfo {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_SavedIntervalTransitionInfo

// @f4 0x14163a9e0  bscore/BSTObjectArena.h:491
namespace ns_BSTObjectArena_Iterator_operator_inc_SavedLayerData {
struct BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* BSTObjectArena_Iterator_operator_inc_SavedLayerData(BSTObjectArena_Iterator_operator_inc_SavedLayerGeneratorData_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);


    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }


    void* loaded_val = *reinterpret_cast<void**>(search_addr);


    self->unk08 = loaded_val;

    if (loaded_val == nullptr)
    {
        return self;
    }


    self->unk00 = loaded_val;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_inc_SavedLayerData

// @f4 0x14163aa10  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_BSTTuple {
// src: reasoned; a two-word key
struct Key {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned; true when both words of the two keys are equal (an equality functor). Name unknown.
bool ArrayEqualFunctor_operator_call_BSTTuple(void* unused, const Key* arOne, const Key* arTwo)
{
    return arOne->first == arTwo->first && arOne->second == arTwo->second;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BSTTuple

// @f4 0x14163aa30  bscore/bstarrayalg.h:184
bool ArrayEqualFunctor_operator_call_BSTSmartPointer(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}

// @f4 0x14163aa40  bscore/bstbtree.h:113
// src: reasoned - constant getter
int BSTBTreePolicy_NoOpFunctor_operator_call_hkbNode()
{
    return 1;
}

// @f4 0x14163aa50  bsanimation/BShkbAnimationGraph.cpp:3342
class Visitor {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* value);
};

// src: reasoned; passes the held value to slot 2 of the visitor when there is one; returns 1. Name unknown.
int NonTransControllerSyncFunctor_operator_call(void* const* value, Visitor* visitor)
{
    if (visitor) {
        visitor->Slot02(*value);
    }
    return 1;
}

// @f4 0x14163aa80  bsanimation/BShkbAnimationGraph.cpp:3407
namespace ns_NonTransControllerTargetFinder_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}


class hkaSkeleton
{
public:
    char pad00[0x58];
    hkStringPtr* m_floatSlots;          // 0x58 (hkArray<hkStringPtr> data)
};



class BShkNonTransformController
{
public:
    class ConstructionInfo
    {
    public:
        explicit ConstructionInfo(const hkStringPtr& arName) : pName(&arName)
        {
            ParseName();
        }

        const hkStringPtr* pName;       // 0x00
        NiAVObject* pRoot;              // 0x08
        char pad10[0x44];
        char Params[0x4c];              // 0x54

    protected:
        void ParseName();
    };

    virtual void v0();
    virtual void v1();
    virtual void Sync();
    virtual void Init(char* apParams, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x08
    NiRefObject* spTarget;                     // 0x10
};

class NonTransControllerTargetFinder
{
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController);

    hkRefPtr<const hkaSkeleton> pSkeleton;  // 0x00
    NiAVObject* pRoot;                      // 0x08
    unsigned int uiFloatSlots;              // 0x10
};

// src: PC_PDB_2019 0x14163aa80
BSContainer::ForEachResult NonTransControllerTargetFinder::operator()(BShkNonTransformController* apController)
{
    if (apController && (unsigned int)(int)apController->uiSource < uiFloatSlots)
    {
        BShkNonTransformController::ConstructionInfo cinfo(pSkeleton->m_floatSlots[(int)apController->uiSource]);
        cinfo.pRoot = pRoot;
        apController->Init(cinfo.Params, cinfo.pRoot);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_NonTransControllerTargetFinder_operator_call

// @f4 0x14163aaf0  bsanimation/BShkbAnimationGraph.cpp:1713
namespace ns_BShkbAnimationGraphInternal_PublishChannelsFunctor_operator_call {
uint64_t BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(uint64_t);
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint32_t BShkbAnimationGraphInternal_PublishChannelsFunctor_operator_call(uint64_t arg1, uint64_t arKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(value1);
    if (callResult1 == 0) {
        return BSContainer::Continue;
    }
    BSFixedString_ctor_2(callResult1, arKey);
    return BSContainer::Continue;
}
}   // namespace ns_BShkbAnimationGraphInternal_PublishChannelsFunctor_operator_call

// @f4 0x14163ab20  bsanimation/BShkbAnimationGraph.cpp:2269
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_SaveVariablesFunctor_operator_call {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace BSContainer {
enum ForEachResult : int { kStop = 0, kContinue = 1 };
}

struct hkbRoleAttribute {
    enum Role : int;
    enum RoleFlags : int;
    hkEnum<Role, hkInt16> m_role;
    hkFlags<RoleFlags, hkInt16> m_flags;
};

class hkbVariableInfo {
public:
    enum VariableType { VARIABLE_TYPE_POINTER = 5 };
    hkbRoleAttribute m_role;
    hkEnum<VariableType, hkInt8> m_type;
};


class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;

    // The signed word index stays pointer-sized through both array reads.
    hkInt32 getWord(hkLong index) const {
        return m_wordVariableValues.begin()[index].m_value;
    }

    const hkVector4f& getQuad(hkLong index) const {
        return m_quadVariableValues[getWord(index)];
    }
};

class hkbBehaviorGraphData : public hkReferencedObject {
public:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<hkbEventInfo> m_eventInfos;
    hkArray<hkbVariableBounds> m_variableBounds;
    hkbVariableValueSet* m_variableInitialValues;
};

class hkbBehaviorGraph {
public:
    char generatorState[0xc8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    char nodeAndSymbolMaps[0x40];
    hkbVariableValueSet* m_variableValueSet;
};

class IAnimationStreamWrite {
public:
    virtual ~IAnimationStreamWrite();
    // The first three stream operations are unused here.
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool WriteImpl(const char* const& value) = 0;
    virtual bool WriteImpl(const hkUint64& value) = 0;
    virtual bool WriteImpl(const hkUint32& value) = 0;
    virtual bool WriteImpl(const hkInt32& value) = 0;
    virtual bool WriteImpl(const hkUint16& value) = 0;
    virtual bool WriteImpl(const hkInt16& value) = 0;
    virtual bool WriteImpl(const hkUint8& value) = 0;
    virtual bool WriteImpl(const bool& value) = 0;
    virtual bool WriteImpl(const float& value) = 0;
    virtual bool WriteImpl(const hkQuaternionf& value) = 0;
    virtual bool WriteImpl(const hkVector4f& value) = 0;

    template<class T> bool Write(T value) { return WriteImpl(value); }
    bool Write(const BSFixedString& name) { return Write(name.QString()); }
};

extern bool bAlwaysSaveAllInfoS_uValue_str;
extern const __m128 xmm_3a83126f3a83126f3a83126f3a83126f;

namespace {
struct SaveVariablesFunctor {
    hkbBehaviorGraph* pGraph;
    IAnimationStreamWrite* pStream;
    BSContainer::ForEachResult operator()(const BSFixedString& arVariableName, int aiVariableIndex) const;
};
}

// src: PC_PDB_2019 0x14163ab20
BSContainer::ForEachResult SaveVariablesFunctor::operator()(
    const BSFixedString& arVariableName, int aiVariableIndex) const {
    hkbBehaviorGraph* graph = pGraph;
    hkbBehaviorGraphData* data = graph->m_data;
    const hkLong index = aiVariableIndex;

    // Q14: Keep the record position in 16-bit words across the name write.
    const hkLong wordsPerInfo = sizeof(hkbVariableInfo) / sizeof(hkInt16);
    const hkLong infoWord = index * wordsPerInfo;
    const hkbVariableInfo& info = *hkAddByteOffsetConst(
        data->m_variableInfos.begin(), infoWord * sizeof(hkInt16));
    if (info.m_type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        if (graph->m_variableValueSet->getWord(index) ==
                data->m_variableInitialValues->getWord(index) && !bAlwaysSaveAllInfoS_uValue_str)
            return BSContainer::kContinue;
    } else if (info.m_type > hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        const hkVector4f& initial = data->m_variableInitialValues->getQuad(index);
        const hkbVariableValueSet* current = graph->m_variableValueSet;
        if (!current->getQuad(index).allEqual<4>(initial,
                hkSimdFloat32::convert(xmm_3a83126f3a83126f3a83126f3a83126f)) && !bAlwaysSaveAllInfoS_uValue_str)
            return BSContainer::kContinue;
    } else {
        return BSContainer::kContinue;
    }

    pStream->Write(arVariableName);
    const hkbVariableInfo& savedInfo = *hkAddByteOffsetConst(
        pGraph->m_data->m_variableInfos.begin(), infoWord * sizeof(hkInt16));
    if (savedInfo.m_type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
        pStream->Write(true);
        pStream->Write(pGraph->m_variableValueSet->getWord(aiVariableIndex));
    } else {
        pStream->Write(false);
        pStream->WriteImpl(pGraph->m_variableValueSet->getQuad(aiVariableIndex));
    }
    return BSContainer::kContinue;
}
}   // namespace ns_SaveVariablesFunctor_operator_call
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14163ace0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraphLoadScrapper {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraphLoadScrapper(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraphLoadScrapper(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BShkbAnimationGraphLoadScrapper

// @f4 0x14163ad30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_short_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_short_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_short_BSTScatterTableDefaultKVStorage

// @f4 0x14163ad80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_short {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_short(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_short

// @f4 0x14163ade0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph {
// Stand-in for the class this method belongs to; field10 sits at offset 0x10.
struct SomeClass {
    uint64_t unk00;    // 0x00
    uint64_t unk08;    // 0x08
    uint64_t field10;  // 0x10

    SomeClass* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph(int arg2);
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(SomeClass* self);
void MemoryManager_UpdateInitState(uint32_t* a, uint32_t* b);
void MemoryManager_Deallocate(uint32_t* a, SomeClass* self, int c);

// Resets field10, runs a base init, then - when arg2 is odd - refreshes the global
// state and notifies the global object, returning this.
SomeClass* SomeClass::BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph(int arg2) {
    this->field10 = 0;
    BSFixedString_dtor(this);
    if (arg2 & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph

// @f4 0x14163ae40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ClipGeneratorSaveData {
struct MemoryManager;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(void* str);  // BSFixedString::~BSFixedString
void MemoryManager_UpdateInitState(void* mgr, unsigned int* pFence);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* mgr, void* ptr, int zero);  // MemoryManager::Deallocate

void* BSTScatterTableEntry_scalar_deleting_dtor_ClipGeneratorSaveData(void* entry, int flags)  // src: PDB 1.10.155
{
    *(void**)((uintptr_t)entry + 0x18) = nullptr;
    BSFixedString_dtor((void*)((uintptr_t)entry + 8));
    BSFixedString_dtor(entry);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, 0);
    }
    return entry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ClipGeneratorSaveData

// @f4 0x14163aeb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedDirectAtModifierData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_SavedDirectAtModifierData(Cls* self, uint32_t flags)
{
    self->ptr90 = nullptr;
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedDirectAtModifierData

// @f4 0x14163af10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedLayerGeneratorData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_SavedLayerGeneratorData(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedLayerGeneratorData

// @f4 0x14163af70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedLookAtModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_SavedLookAtModifierData(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_SavedLookAtModifierData(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_SavedLookAtModifierData(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedLookAtModifierData

// @f4 0x14163afd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedManualSelectorGeneratorData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_SavedManualSelectorGeneratorData(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedManualSelectorGeneratorData

// @f4 0x14163b040
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedPoseMatchingGenData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint8_t state[0x18];
};

struct HandleOwner : HandleState
{
    void* owner;

    HandleOwner* BSTScatterTableEntry_scalar_deleting_dtor_SavedPoseMatchingGenData(uint32_t deleteFlags);
};

void BSFixedString_dtor(HandleState* state);

HandleOwner* HandleOwner::BSTScatterTableEntry_scalar_deleting_dtor_SavedPoseMatchingGenData(uint32_t deleteFlags)
{
    owner = 0;
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedPoseMatchingGenData

// @f4 0x14163b0a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedStateMachineData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    void* m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_SavedStateMachineData(Object* apArg1, int apArg2)
{
    apArg1->m28 = 0;
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedStateMachineData

// @f4 0x14163b110
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedSyncClipGenData {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(Object*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_SavedSyncClipGenData(Object* apArg1, int apArg2)
{
    apArg1->ma0 = 0;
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedSyncClipGenData

// @f4 0x14163b170
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedTweenerModifierData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_SavedTweenerModifierData(Cls* self, uint32_t flags)
{
    self->ptr70 = nullptr;
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SavedTweenerModifierData

// @f4 0x14163b1d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_bool(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_bool

// @f4 0x14163b230
namespace ns_BSTTuple_BSFixedString_short_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_short_scalar_deleting_dtor(void* apArg1, int apArg2)
{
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
}   // namespace ns_BSTTuple_BSFixedString_short_scalar_deleting_dtor

// @f4 0x14163b290
namespace ns_BSTTuple_scalar_deleting_dtor_ClipGeneratorSaveData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTTuple_scalar_deleting_dtor_ClipGeneratorSaveData(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_ClipGeneratorSaveData

// @f4 0x14163b300
namespace ns_BSTTuple_scalar_deleting_dtor_SavedDirectAtModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_SavedDirectAtModifierData(void* apArg1, int apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedDirectAtModifierData

// @f4 0x14163b360
namespace ns_BSTTuple_scalar_deleting_dtor_SavedLayerGeneratorData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_SavedLayerGeneratorData(void* apArg1, int apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedLayerGeneratorData

// @f4 0x14163b3c0
namespace ns_BSTTuple_scalar_deleting_dtor_SavedLookAtModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);


struct BSFixedString {
    ~BSFixedString();
    void* pData;
};

struct Array {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct Object {
    BSFixedString string;
    uint64_t unk08;
    uint64_t unk10;
    Array array2;
    Array array1;

    void* BSTTuple_scalar_deleting_dtor_SavedLookAtModifierData(uint32_t flags);
};

void* Object::BSTTuple_scalar_deleting_dtor_SavedLookAtModifierData(uint32_t flags)
{
    array1.Destroy();
    array2.Destroy();
    string.~BSFixedString();

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedLookAtModifierData

// @f4 0x14163b470
namespace ns_BSTTuple_scalar_deleting_dtor_SavedManualSelectorGeneratorData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTTuple_scalar_deleting_dtor_SavedManualSelectorGeneratorData(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedManualSelectorGeneratorData

// @f4 0x14163b4e0
namespace ns_BSTTuple_scalar_deleting_dtor_SavedPoseMatchingGenData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_SavedPoseMatchingGenData(void* apArg1, int apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedPoseMatchingGenData

// @f4 0x14163b540
namespace ns_BSTTuple_scalar_deleting_dtor_SavedStateMachineData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTTuple_scalar_deleting_dtor_SavedStateMachineData(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedStateMachineData

// @f4 0x14163b5b0
namespace ns_BSTTuple_scalar_deleting_dtor_SavedSyncClipGenData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_SavedSyncClipGenData(void* apArg1, int apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedSyncClipGenData

// @f4 0x14163b610
namespace ns_BSTTuple_scalar_deleting_dtor_SavedTweenerModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_SavedTweenerModifierData(void* apArg1, int apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_SavedTweenerModifierData

// @f4 0x14163b670
class Shared
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((uint16_t)desired == 0)
				Destroy();
		}
	}
};

struct Handle
{
	Shared* ptr;

	Handle* hkRefPtr_hkbAssetBundle_scalar_deleting_dtor();
};

Handle* Handle::hkRefPtr_hkbAssetBundle_scalar_deleting_dtor()
{
	if (ptr)
		ptr->Release();
	ptr = 0;
	return this;
}

// @f4 0x14163b6e0
namespace ns_hkRefPtr_hkbEventPayload_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_scalar_deleting_dtor

// @f4 0x14163b750
namespace ns_BSAnimationGraphLoadScrapper_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* BSAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::BSAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSAnimationGraphLoadScrapper_scalar_deleting_dtor

// @f4 0x14163b7a0
namespace ns_BSFlattenedBoneRef_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSFlattenedBoneRef_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSFlattenedBoneRef_scalar_deleting_dtor

// @f4 0x14163b810
namespace ns_BSIRagdollDriver_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSIRagdollDriver, vtable slot 0 is its scalar deleting destructor)
class BSIRagdollDriver
{
public:
	virtual ~BSIRagdollDriver() {}

	void* BSIRagdollDriver_scalar_deleting_dtor(unsigned int flags);
};

void* BSIRagdollDriver::BSIRagdollDriver_scalar_deleting_dtor(unsigned int flags)
{
	this->BSIRagdollDriver::~BSIRagdollDriver();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSIRagdollDriver_scalar_deleting_dtor

// @f4 0x14163b860
namespace ns_BShkbAnimationGraph_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BShkbAnimationGraph_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BShkbAnimationGraph_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BShkbAnimationGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BShkbAnimationGraph_scalar_deleting_dtor

// @f4 0x14163b8c0
namespace ns_BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor

// @f4 0x14163b910
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_hkbNode {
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

// Heap object with nothing to tear down.
struct PlainHeapObject
{
    PlainHeapObject* BSTScrapSet_Entry_scalar_deleting_dtor_hkbNode(uint32_t flags);
};

// Deleting destructor: frees the object when asked to.
PlainHeapObject* PlainHeapObject::BSTScrapSet_Entry_scalar_deleting_dtor_hkbNode(uint32_t flags)
{
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_hkbNode

// @f4 0x14163b960
namespace ns_GraphPhysicsStepListener_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GraphPhysicsStepListener_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GraphPhysicsStepListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GraphPhysicsStepListener_dtor(apArg1, apArg2);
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
}   // namespace ns_GraphPhysicsStepListener_scalar_deleting_dtor

// @f4 0x14163b9c0
namespace ns_hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor {
struct hkLocalFrame {
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void Free(void*, unsigned __int64); };
struct TlsBlock { char pad[0x58]; hkMemoryAllocator* heap; };
extern DWORD hkMemoryRouter_s_memoryRouter;
struct LocalFrameOnBone {
    hkLocalFrame* m_localFrame; void* other;
    LocalFrameOnBone* hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor(unsigned int flags);
};
LocalFrameOnBone* LocalFrameOnBone::hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor(unsigned int flags) {
    hkLocalFrame* r = m_localFrame;
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
    m_localFrame = 0;
    if (flags & 1) {
        ((TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->Free(this, 0x10);
    }
    return this;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor

// @f4 0x14163ba50
namespace ns_hkaSkeleton_Partition_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkaSkeleton_Partition_scalar_deleting_dtor(void* p, uint32_t flags) {
    hkStringPtr_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace ns_hkaSkeleton_Partition_scalar_deleting_dtor

// @f4 0x14163baa0
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_dtor

// @f4 0x14163bb00
namespace ns_BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_dtor {
struct SavedActiveTransitionInfo;

struct SavedActiveTransitionInfo
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_dtor(SavedActiveTransitionInfo* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_dtor

// @f4 0x14163bb80
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_dtor

// @f4 0x14163bbf0
namespace ns_BShkbUtils_SavedLayerData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BShkbUtils_SavedLayerData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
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
}   // namespace ns_BShkbUtils_SavedLayerData_scalar_deleting_dtor

// @f4 0x14163bc50
namespace ns_SynchronizedClipNameVisitor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSAnimGraphVisit_BShkbVisitor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SynchronizedClipNameVisitor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(apArg1, apArg2);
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
}   // namespace ns_SynchronizedClipNameVisitor_scalar_deleting_dtor

// @f4 0x14163bcb0
namespace ns_bhkIWorldStepListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (bhkIWorldStepListener, vtable slot 0 is its scalar deleting destructor)
class bhkIWorldStepListener
{
public:
	virtual ~bhkIWorldStepListener() {}

	void* bhkIWorldStepListener_scalar_deleting_dtor(unsigned int flags);
};

void* bhkIWorldStepListener::bhkIWorldStepListener_scalar_deleting_dtor(unsigned int flags)
{
	this->bhkIWorldStepListener::~bhkIWorldStepListener();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_bhkIWorldStepListener_scalar_deleting_dtor

// @f4 0x14163bd00
namespace ns_hkBSFinishGraphPhysicsUpdateTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBSFinishGraphPhysicsUpdateTask_scalar_deleting_dtor

// @f4 0x14163bd60
namespace ns_hkStringPtr_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor();

struct hkMemoryAllocator {
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    hkMemoryAllocator* reporter;
};

void* hkStringPtr_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->blockFree(object, 8);
    }
    return object;
}
}   // namespace ns_hkStringPtr_scalar_deleting_dtor

// @f4 0x14163bdb0
namespace ns_hkaBone_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkaBone_scalar_deleting_dtor

// @f4 0x14163be00
namespace ns_hkaSkeleton_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeleton_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaSkeleton_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaSkeleton_scalar_deleting_dtor

// @f4 0x14163be60
namespace ns_hkbAnimationBindingSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAnimationBindingSet_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbAnimationBindingSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAnimationBindingSet_scalar_deleting_dtor

// @f4 0x14163bec0
namespace ns_hkbEventPayload_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEventPayload_scalar_deleting_dtor

// @f4 0x14163bf20
namespace ns_hkbGeneratorOutput_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock
{
    uint8_t unk00[0x58];
    void* unk58;
};


void hkMemoryRouter_easyFree(void* context, void* value);

hkbGeneratorOutput* hkbGeneratorOutput_scalar_deleting_dtor(hkbGeneratorOutput* object, int flags)
{
    if (object->m_deleteTracks)
    {
        void* value = object->m_tracks;
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(tls->unk58, value);
    }

    if (flags & 1)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void** vtable = *(void***)tls->unk58;
        ((void (*)(void*, hkbGeneratorOutput*, int))vtable[2])(tls->unk58, object, 0x10);
    }

    return object;
}
}   // namespace ns_hkbGeneratorOutput_scalar_deleting_dtor

// @f4 0x14163bf90
namespace ns_hkbStringEventPayload_scalar_deleting_dtor {
struct hkbStringEventPayload;
struct Object2;
struct hkMemoryAllocator;

struct hkbStringEventPayload
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbStringEventPayload_scalar_deleting_dtor(hkbStringEventPayload* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkbStringEventPayload_scalar_deleting_dtor

// @f4 0x14163c060  bscore/BSTArray.inl:584
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Add {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BShkNonTransformController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BShkNonTransformControllerPtrArray::Add(BShkNonTransformController* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BShkNonTransformController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BShkNonTransformController**>(data)[index]) BShkNonTransformController*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Add

// @f4 0x14163c0c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add {
struct Functor {
    void* m_o0;
    void* m_o8;
};

struct Obj {
    uint32_t m_o0;
    uint32_t m_o4;
    void* m_o8;
    uint64_t m_o10;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void LoadedBehavior_ctor_BSLoadedBehavior_2(void*, const void*);

uint32_t BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add(Obj* pThis, const void* aValue) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != (uint32_t)-1) {
        void** arr = (pThis->m_o0 & 0x80000000) ? (void**)&pThis->m_o8 : (void**)pThis->m_o8;
        void* slot = &arr[idx];
        if (slot) {
            LoadedBehavior_ctor_BSLoadedBehavior_2(slot, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x14163c150  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PushedSpeedContourInfo {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void __fastcall BSFixedString_ctor_2(void* a1, void* a2);

struct Functor {
    void* vftable;
    void* allocator;
};

uint32_t __fastcall BSTArray_Add_PushedSpeedContourInfo(char* self, char* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.allocator = self;
    uint32_t cap = *reinterpret_cast<uint32_t*>(self) & 0x7FFFFFFF;
    uint32_t idx = BSTArrayBase_AddUninitialized(self + 0x20, &functor, cap, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(self) & 0x80000000) ? (self + 8) : *reinterpret_cast<char**>(self + 8);
        char* elem = base + static_cast<size_t>(idx) * 0x18;
        if (elem) {
            *reinterpret_cast<uint64_t*>(elem) = *reinterpret_cast<uint64_t*>(aValue);
            BSFixedString_ctor_2(elem + 8, aValue + 8);
            *(elem + 0x10) = *(aValue + 0x10);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_PushedSpeedContourInfo

// @f4 0x14163c1f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BSFixedString_ctor_2(void* a1, const void* a2);

struct Functor {
    void* vftable;
    void* m_o8;
    Functor(void* a) : vftable(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), m_o8(a) {}
    ~Functor() { vftable = &BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct SavedLayerData {
    uint64_t LayersGeneratorName;
    uint32_t OnFraction;
    uint8_t FadingState;
};

struct Obj {
    uint64_t m_o0;
    SavedLayerData* m_o8;
    uint32_t m_o10;

    uint32_t BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add(const SavedLayerData* src);
};

uint32_t Obj::BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add(const SavedLayerData* aValue) {
    uint32_t idx;
    {
        Functor f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x18, &f, m_o10, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        SavedLayerData* dst = reinterpret_cast<SavedLayerData*>(reinterpret_cast<char*>(m_o8) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            BSFixedString_ctor_2(dst, aValue);
            dst->OnFraction = aValue->OnFraction;
            dst->FadingState = aValue->FadingState;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add

// @f4 0x14163c2a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SavedLookAtModifierBoneData {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems_SavedLookAtModifierBoneData(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_SavedLookAtModifierBoneData(uint64_t self, uint64_t aValue)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(self));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((self + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xfc));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_SavedLookAtModifierBoneData(self, callResult571, 1, aValue);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_Add_SavedLookAtModifierBoneData

// @f4 0x14163c310  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTSmartPointer_BShkbAnimationGraph {

// The runtime havok animation graph.  src: PDB 1.10.155 (BShkbAnimationGraph : BSIRagdollDriver, BSIntrusiveRefCounted, ...)
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted
{
};

// Reference policy of BSTSmartPointer: acquiring a reference bumps the pointee's count.  src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void Acquire(T* a_ptr)
    {
        _InterlockedIncrement(&a_ptr->uiRefCount);
    }
};

// The engine's intrusive smart pointer.  src: PDB 1.10.155
template <class T, template <class> class TAllocator>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        pPtr = a_rhs.pPtr;
        if (a_rhs.pPtr != nullptr)
        {
            TAllocator<T>::Acquire(a_rhs.pPtr);
        }
        return *this;
    }

    T* pPtr;
};

// The engine's dynamic array: the allocator (element buffer, capacity) first, then the size.  src: PDB 1.10.155 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& aValue);
};

// BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::Add: appends one element as uninitialized storage and copy-assigns the
// value into the new slot.  src: PDB 1.10.155
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& aValue)
{
    unsigned int iAllocSize = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> arFunctor(this);
    uint32_t result = this->AddUninitialized(arFunctor, iAllocSize, sizeof(T));
    if (result != UINT32_MAX)
    {
        T* pResult = (T*)this->data + result;
        if (pResult != nullptr)
        {
            *pResult = aValue;
        }
    }
    return result;
}

template class BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_Add_BSTSmartPointer_BShkbAnimationGraph

// @f4 0x14163c380  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSAnimationDBData_BShkbHkxDB {
struct Owned {
    __forceinline Owned(Owned& other) {
        void* moved = other.object;
        other.object = 0;
        object = moved;
    }
    void* object;
};

struct OwnedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_RHandleType_BSAnimationDBData(Owned& value);
};

// Moves value onto the end of the array.
uint32_t OwnedArray::BSTArray_Add_RHandleType_BSAnimationDBData(Owned& aValue) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Owned));
    if (index != 0xffffffff) {
        new (&static_cast<Owned*>(data)[index]) Owned(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSAnimationDBData_BShkbHkxDB

// @f4 0x14163c3f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add {
// src: PDB 1.10.155




template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? storage.local : storage.heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::Add(const hkRefPtr<hkbEventPayload>& aValue) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(hkRefPtr<hkbEventPayload>));
    if (idx != 0xffffffffu) {
        ::new (static_cast<hkRefPtr<hkbEventPayload>*>(GetData()) + idx) hkRefPtr<hkbEventPayload>(aValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x14163c4a0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString {
extern "C" void* BSTObjectArena_Reserve_BSTTuple_BSFixedString(void* self);
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_BSTTuple_BSFixedString(Cls* self, void* arElem)
{
    void* p = BSTObjectArena_Reserve_BSTTuple_BSFixedString(self);
    if (p != nullptr) {
        BSFixedString_ctor_2(p, arElem);
        BSFixedString_ctor_2(static_cast<uint8_t*>(p) + 8, static_cast<uint8_t*>(arElem) + 8);
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString

// @f4 0x14163c690  bscore/BSTArray.inl:714
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_AddN {
// A 3x4 transform stored as three aligned rows.
struct __declspec(align(16)) DeferredMove {
    __m128 rows[3];
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> TransformAllocator;

// A growable array of transforms with room for the number of live elements.
struct TransformArray : BSTArrayHeapAllocator {
    uint32_t count;
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, TransformAllocator* allocator, uint32_t capacity, uint32_t requested,
                   uint32_t elementSize);

// Appends copies of the transform, returning the index of the first one, or -1 when growing fails.
uint32_t BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_AddN(TransformArray* array, const DeferredMove* aValue, uint32_t aiHowMany)
{
    uint32_t firstIndex = array->count;
    TransformAllocator allocator(array);
    if (!BSTArrayBase_SetAllocSize(&array->count, &allocator, array->capacity, firstIndex + aiHowMany, sizeof(DeferredMove)))
        return static_cast<uint32_t>(-1);

    DeferredMove* destination = static_cast<DeferredMove*>(array->data) + array->count;
    if (aiHowMany)
    {
        size_t remaining = aiHowMany;
        do
        {
            new (destination) DeferredMove(*aValue);
            ++destination;
            --remaining;
        } while (remaining);
    }
    array->count += aiHowMany;
    return firstIndex;
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_AddN

// @f4 0x14163c750  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BShkNonTransformController {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkNonTransformControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BShkNonTransformController*));
}
}   // namespace ns_BSTArray_AddUninitialized_BShkNonTransformController

// @f4 0x14163c790  bscore/BSTArray.inl:731
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_AddUninitialized {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x14163c7d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PushedSpeedContourInfo {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_PushedSpeedContourInfo();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_PushedSpeedContourInfo()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_PushedSpeedContourInfo

// @f4 0x14163c810  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SavedLayerData {
struct BShkbUtils_SavedLayerData;  // BShkbUtils::SavedLayerData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLayerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLayerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SavedLayerData

// @f4 0x14163c850  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SavedLookAtModifierBoneData {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SavedLookAtModifierBoneData

// @f4 0x14163c890  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BShkbAnimationGraph {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTSmartPointer_BShkbAnimationGraph

// @f4 0x14163c8d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSAnimationDBData {
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSAnimationDBData

// @f4 0x14163c910  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hkbEventPayload {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized_hkRefPtr(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_hkbEventPayload

// @f4 0x14163c950  bsanimation/BShkbAnimationGraph.cpp:348
namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_FinishImpl {
// src: PC_PDB_2019 0x14163c950

extern uint32_t hkMonitorStream_m_instance;
extern void* (*imp_TlsGetValue)(uint32_t tlsIndex);
extern uint8_t str_TtGraphPhysicsStepListener_AfterWholePhy_2;
extern uint8_t str_Et;

struct CharacterState
{
    uint8_t unk00[0x1e];
    uint8_t animated;
};

struct AnimationGraph
{
    virtual void Release(int flags) = 0;

    long refCount;
    uint8_t unk0c[0x1fc];
    CharacterState* character;
};

struct hkQsTransformf
{
    uint8_t unk00[0x30];
};

void BShkbAnimationGraph_MoveCharacter(AnimationGraph* graph, const hkQsTransformf& transform);

struct ProfileEntry
{
    void* marker;
    uint32_t timestamp;
    uint32_t unk0c;
};

struct ThreadLog
{
    uint64_t unk00;
    ProfileEntry* current;
    uint64_t unk10;
    ProfileEntry* end;
};

static inline void PushProfileEntry(ThreadLog* log, void* marker)
{
    ProfileEntry* entry = log->current;
    if (entry < log->end)
    {
        entry->marker = marker;
        uint32_t* ts = &entry->timestamp;
        *ts = static_cast<uint32_t>(__rdtsc());
        log->current = entry + 1;
    }
}

static inline void ReleaseGraph(AnimationGraph* graph)
{
    if (_InterlockedDecrement(&graph->refCount) == 0)
        graph->Release(1);
}

struct GraphPhysicsStepListener
{
    uint8_t unk00[0x10];
    uint32_t uiCurrIndex;
    AnimationGraph* activeGraphs[1];
    uint8_t unk20[0xe8];
    BSTArrayHeapAllocator pendingGraphs;
    uint32_t GraphOverflowA_iSize;
    uint8_t unk11c[0xc];
    hkQsTransformf* DeferredMovesA_pBuffer;
    uint8_t unk130[8];
    uint32_t DeferredMovesA_iSize;
    void AfterWholePhysicsUpdate_FinishImpl();
};

void GraphPhysicsStepListener::AfterWholePhysicsUpdate_FinishImpl()
{
    ThreadLog* log = static_cast<ThreadLog*>(imp_TlsGetValue(hkMonitorStream_m_instance));
    PushProfileEntry(log, &str_TtGraphPhysicsStepListener_AfterWholePhy_2);

    uint32_t pendingCount = GraphOverflowA_iSize;

    for (uint32_t index = 0; index < uiCurrIndex; ++index)
    {
        AnimationGraph* graph = activeGraphs[index];
        BShkbAnimationGraph_MoveCharacter(graph, DeferredMovesA_pBuffer[index]);
        graph->character->animated = 0;
        AnimationGraph* stored = activeGraphs[index];
        if (stored != 0)
        {
            activeGraphs[index] = 0;
            ReleaseGraph(stored);
        }
    }

    for (uint32_t index = 0; index < pendingCount; ++index)
    {
        AnimationGraph* graph = static_cast<AnimationGraph**>(pendingGraphs.data)[index];
        BShkbAnimationGraph_MoveCharacter(graph, DeferredMovesA_pBuffer[uiCurrIndex + index]);
        graph->character->animated = 0;
    }

    (&uiCurrIndex)[0] = 0;

    if (pendingGraphs.data != 0)
    {
        AnimationGraph** slots = static_cast<AnimationGraph**>(pendingGraphs.data);
        uint32_t count = GraphOverflowA_iSize;
        if (count != 0)
        {
            for (size_t remaining = count; remaining != 0; --remaining)
            {
                AnimationGraph* graph = *slots;
                if (graph != 0)
                    ReleaseGraph(graph);
                ++slots;
            }
        }
        pendingGraphs.Deallocate();
        GraphOverflowA_iSize = 0;
    }

    if (DeferredMovesA_pBuffer != 0)
        DeferredMovesA_iSize = 0;

    PushProfileEntry(log, &str_Et);
}
}   // namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_FinishImpl

// @f4 0x14163cb10  bsanimation/BShkbAnimationGraph.cpp:321
namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_GenerateGraphImpl {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) throw() {
    if (m_end < m_capacityMinus16) {
      TimerCommand *entry = m_end;
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

extern const char str_TtGraphPhysicsStepListener_AfterWholePhy[];
extern const hkVector4f g_vectorfConstants_32_m128_f32_0, g_vectorfConstants_3_m128_f32_0;
class BShkbAnimationGraph {
public:
  struct DeferredMove {
    hkVector4f translation, rotation, scale;
  };
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  unsigned AddN(const T &, unsigned);
  T *begin() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
namespace {
class hkBSFinishGraphPhysicsUpdateTask : public hkReferencedObject {
  BShkbAnimationGraph *m_graph;
  BShkbAnimationGraph::DeferredMove *m_move;

public:
  hkBSFinishGraphPhysicsUpdateTask(BShkbAnimationGraph *graph,
                                   BShkbAnimationGraph::DeferredMove *move)
      : m_graph(graph), m_move(move) {}
  virtual void process();
};
} // namespace
struct hkTaskGraph {
  struct Task {
    hkRefPtr<hkReferencedObject> m_task;
    int m_multiplicity;
  };
  hkArray<Task> m_tasks;
};
class GraphPhysicsStepListener {
  void *m_world;
  unsigned m_numGraphs;
  BShkbAnimationGraph *m_graphs[30];
  BSTArray<BShkbAnimationGraph *, BSTArrayHeapAllocator> m_otherGraphs;
  void *m_graphState;
  BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
      m_deferredMoves;

public:
  virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
};
// src: PC_PDB_2019 0x14163cb10
void GraphPhysicsStepListener::AfterWholePhysicsUpdate_GenerateGraphImpl(
    int aiNumThreads, hkTaskGraph *apTaskGraphOut) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer(str_TtGraphPhysicsStepListener_AfterWholePhy);
  unsigned count = m_otherGraphs.size;
  BShkbAnimationGraph::DeferredMove identityMove;
  identityMove.translation.setZero();
  identityMove.rotation = g_vectorfConstants_32_m128_f32_0;
  identityMove.scale = g_vectorfConstants_3_m128_f32_0;
  m_deferredMoves.AddN(identityMove, m_numGraphs + count);
  for (unsigned i = 0; i < m_numGraphs; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_graphs[i], m_deferredMoves.begin() + i);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  for (unsigned i = 0; i < count; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_otherGraphs[i], &m_deferredMoves[m_numGraphs + i]);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  stream.timer(str_Et);
}
}   // namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_GenerateGraphImpl

// @f4 0x14163d020  bsanimation/BShkbAnimationGraph.cpp:300
extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
void BShkbAnimationGraph_BeforeWholePhysicsUpdate(void*, void*);
extern unsigned long hkMonitorStream_m_instance;
}

struct MonitorEntry {
    const char* name;
    uint32_t time;
    uint32_t pad;
};

struct MonitorStream {
    void* pad0;
    MonitorEntry* cur;
    void* pad10;
    MonitorEntry* end;
};

struct PhysicsStepListener {
    uint8_t pad0[0x10];
    uint32_t inlineCount;
    uint32_t pad14;
    void* inlineArr[30];
    void** extraArr;
    uint32_t extraCap;
    uint32_t pad114;
    uint32_t extraCount;
};

extern "C" void GraphPhysicsStepListener_BeforeWholePhysicsUpdate_GenerateGraphImpl(PhysicsStepListener* self, int aiNumThreads, void* apTaskGraphOut) {
    (void)aiNumThreads; (void)apTaskGraphOut;
    MonitorStream* stream = (MonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "TtGraphPhysicsStepListener-BeforeWholePhysicsUpdate";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }

    if (self->inlineCount != 0) {
        char buf[0x8000];
        void* aligned = (void*)(((uintptr_t)buf + 15) & ~(uintptr_t)15);
        for (uint32_t i = 0; i < self->inlineCount; ++i) {
            BShkbAnimationGraph_BeforeWholePhysicsUpdate(self->inlineArr[i], aligned);
        }
        uint32_t extra = self->extraCount;
        for (uint32_t i = 0; i < extra; ++i) {
            BShkbAnimationGraph_BeforeWholePhysicsUpdate(self->extraArr[i], aligned);
        }
    }

    if (stream->cur < stream->end) {
        MonitorEntry* e = stream->cur;
        e->name = "Et";
        e->time = (uint32_t)__rdtsc();
        stream->cur = e + 1;
    }
}

// @f4 0x14163d140  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_short {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_short();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_short() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_short

// @f4 0x14163d1b0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_ClipGeneratorSaveData {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_ClipGeneratorSaveData

// @f4 0x14163d220  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_SavedDirectAtModifierData {
struct Page
{
    unsigned char data[0x1200];
    Page* next;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x1200 && page->next)
            where = page->next->data;
        return where;
    }

    Position* BSTObjectArena_Begin_SavedDirectAtModifierData(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::BSTObjectArena_Begin_SavedDirectAtModifierData(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_SavedDirectAtModifierData

// @f4 0x14163d290  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_SavedLayerGeneratorData {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_SavedLayerGeneratorData();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_SavedLayerGeneratorData() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_SavedLayerGeneratorData

// @f4 0x14163d300  bscore/BSTObjectArena.h:554
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryB00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xb00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xb00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x14163d370  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_SavedManualSelectorGeneratorData {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary300(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_SavedManualSelectorGeneratorData

// @f4 0x14163d3e0  bscore/BSTObjectArena.h:554
struct StreamChunk
{
    uint8_t payload[1024];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin_SavedPoseMatchingGenData() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin_SavedPoseMatchingGenData() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}

// @f4 0x14163d450  bscore/BSTObjectArena.h:554
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary500(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x500) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x500);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x14163d4c0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_SavedSyncClipGenData {
struct Page {
    uint64_t items[0x280];
    Page* next;
};

struct Iter {
    uint64_t* cur;
    Page* page;
    Iter(uint64_t* c, Page* p) : cur(c), page(p) {}
};

struct ChunkQ {
    uint64_t alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* tailEnd;
    uint64_t* headPtr;

    uint64_t* EndPtr() const {
        uint64_t* e = tailEnd;
        if (tail && e >= tail->items + 0x280 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const;
};

// Returns the start iterator of a chunked pointer queue, stepping across full pages.
// src: reasoned name
Iter ChunkQ::Begin() const {
    return (headPtr == tailEnd)
        ? Iter(EndPtr(), NULL)
        : Iter(head ? headPtr : NULL, head);
}
}   // namespace ns_BSTObjectArena_Begin_SavedSyncClipGenData

// @f4 0x14163d530  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_SavedTweenerModifierData {
struct Page
{
    uint8_t unk000[0xE00];
    void**  overflow; // 0xE00
};

struct Position
{
    Position(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container
{
    Position BSTObjectArena_Begin_SavedTweenerModifierData();
    void** Start()
    {
        void** item = first;
        if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
        {
            item = page->overflow;
        }
        return item;
    }

    uint64_t        unk00;
    void*           owner;  // 0x08
    uint64_t        unk10;
    Page* page;   // 0x18
    uint64_t        unk20;
    void**          first;  // 0x28
    void**          last;   // 0x30
};

// Returns the position after the last item; for an empty container that is the start of the storage in use.
Position Container::BSTObjectArena_Begin_SavedTweenerModifierData()
{
    return last == first ? Position(Start(), NULL) : Position(owner ? last : NULL, owner);
}
}   // namespace ns_BSTObjectArena_Begin_SavedTweenerModifierData

// @f4 0x14163d5a0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSTTuple_BSFixedString {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BSTTuple_BSFixedString();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BSTTuple_BSFixedString() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BSTTuple_BSFixedString

// @f4 0x14163d610  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSFixedString_bool {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_bool();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_bool() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BSFixedString_bool

// @f4 0x14163d680  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x14163d6f0  bscore/BSTObjectArena.h:554
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary900(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x900) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x900);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x14163d760  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_SavedIntervalTransitionInfo {
struct Entry;
struct EntryPage
{
    unsigned char payload[0x300];
    Entry* next;
};

struct EntryIterator
{
    Entry* entry;
    const void* owner;

    EntryIterator(Entry* current, const void* container)
        : entry(current), owner(container)
    {}
};

struct EntryRange
{
    void* pagePool;
    const void* owner;
    EntryPage* firstPage;
    EntryPage* lastPage;
    Entry* firstEntry;
    Entry* boundary;
    Entry* current;
};

inline Entry* NormalizeBoundary(Entry* entry, const EntryPage* page)
{
    if (page && entry >= static_cast<const void*>(&page->next))
    {
        Entry* continuation = page->next;
        if (continuation)
            entry = continuation;
    }
    return entry;
}

struct EntryCursor
{
    EntryRange range;

    EntryIterator BSTObjectArena_Begin_SavedIntervalTransitionInfo() const;
};

EntryIterator EntryCursor::BSTObjectArena_Begin_SavedIntervalTransitionInfo() const
{
    Entry* current = range.current;
    Entry* boundary = range.boundary;
    return current == boundary
        ? EntryIterator(NormalizeBoundary(boundary, range.lastPage), 0)
        : EntryIterator(range.owner ? current : 0, range.owner);
}
}   // namespace ns_BSTObjectArena_Begin_SavedIntervalTransitionInfo

// @f4 0x14163d7d0  bscore/BSTObjectArena.h:554
struct ChunkOwner;

// A 0x200-byte chunk followed by the link to the next chunk.
struct Chunk
{
    uint8_t bytes[0x200];
    uint8_t* next;  // 0x200
};

// Position in a chunked buffer: the byte pointer and the owner it walks.
struct ChunkPosition
{
    uint8_t* pointer;
    ChunkOwner* owner;  // 0x08

    ChunkPosition(uint8_t* p, ChunkOwner* o) : pointer(p), owner(o) {}
};

// Reader over a chunked buffer.
struct ChunkReader
{
    void* vtable;
    ChunkOwner* owner;  // 0x08
    uint8_t pad10[8];
    Chunk* chunk;       // 0x18
    uint8_t pad20[8];
    uint8_t* cursor;    // 0x28
    uint8_t* end;       // 0x30

    // The cursor, moved on to the next chunk when it sits at the end of a full one.
    uint8_t* ReadPointer() const
    {
        uint8_t* pointer = cursor;
        if (chunk && pointer >= reinterpret_cast<uint8_t*>(&chunk->next) && chunk->next)
            pointer = chunk->next;
        return pointer;
    }

    ChunkPosition BSTObjectArena_Begin_SavedLayerData() const;
};

// Current read position: at the end of a full chunk it moves on to the next chunk.
ChunkPosition ChunkReader::BSTObjectArena_Begin_SavedLayerData() const
{
    return end == cursor ? ChunkPosition(ReadPointer(), 0) : ChunkPosition(owner ? end : 0, owner);
}

// @f4 0x14163d880  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_BSMovementDataChangedEvent {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMovementDataChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x14163d8b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSSubGraphActivationUpdate {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSSubGraphActivationUpdate

// @f4 0x14163d8e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTransformDeltaEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14163d910  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Clear {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkNonTransformControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Clear

// @f4 0x14163d940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PushediStateInfo {
// BSTArray_Clear_PushediStateInfo: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray {
    void BSTArray_Clear_PushediStateInfo(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_Clear_PushediStateInfo(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PushediStateInfo

// @f4 0x14163d980  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_Clear {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBoneLODSettingArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_Clear

// @f4 0x14163d9b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_Clear {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BShkbAnimationGraph_DeferredMoveArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_Clear

// @f4 0x14163d9e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PushedSpeedContourInfo {
struct Elem
{
    uint64_t pad00;
    BSFixedString_dtor_ name;
    uint64_t pad10;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    Elem* storage;
    char pad10[0x20 - 0x10];
    uint32_t size;

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_Clear_PushedSpeedContourInfo(bool freeMemory) throw();
};

void SmallArray::BSTArray_Clear_PushedSpeedContourInfo(bool abFreeMemory) throw()
{
    uint32_t local = flags >> 31;
    Elem* first = local ? (Elem*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        Elem* it = local ? (Elem*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].name.~BSFixedString_dtor_();
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PushedSpeedContourInfo

// @f4 0x14163da70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SavedActiveTransitionInfo {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_SavedActiveTransitionInfo(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = *(int64_t *)(self + 8) + 0x28;
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -0x10));
        BSFixedString_dtor((uint64_t)(value1 + -0x20));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_SavedActiveTransitionInfo

// @f4 0x14163db00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SavedIntervalTransitionInfo {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_Clear_SavedIntervalTransitionInfo(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(self + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x18;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_SavedIntervalTransitionInfo

// @f4 0x14163db80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear {
struct ScrapHeap;


struct NamedEntry
{
    FixedString name;
    void* value;
};

struct NamedEntryArray;
void BSFixedString_dtor(FixedString* string);
void BSScrapArrayAllocator_Deallocate(NamedEntryArray* array);

struct NamedEntryArray
{
    ScrapHeap* heap;
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear(bool releaseStorage);
};

void NamedEntryArray::BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    NamedEntry* entry = entries;
    if (entry)
    {
        const uint32_t entryCount = count;
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                BSFixedString_dtor(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Clear

// @f4 0x14163dbf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SavedLookAtModifierBoneData {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_SavedLookAtModifierBoneData(bool enable);
};

void NiCamera::BSTArray_Clear_SavedLookAtModifierBoneData(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_SavedLookAtModifierBoneData

// @f4 0x14163dc20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_BShkbAnimationGraph {
struct BShkbAnimationGraph {
    virtual void DeleteThis(uint32_t flags);
    uint32_t uiRefCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_BSTSmartPointer_BShkbAnimationGraph(RefCountedArray* array, bool abFreeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            BShkbAnimationGraph** entry = static_cast<BShkbAnimationGraph**>(array->allocator.data);
            do {
                BShkbAnimationGraph* object = *entry;
                if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (abFreeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_BShkbAnimationGraph

// @f4 0x14163dca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear {
// hkRefPtr base: Havok ref-counted pointer wrapper  // src: PDB 1.10.155
struct hkRefPtrBase
{
    void* pPtr;                             // 0x00
    union
    {
        long m_memSizeAndRefCount;  // 0x08
        struct
        {
            unsigned short m_referenceCount; // 0x08
            unsigned short m_memSize;        // 0x0a
        };
    };
};

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArrayHeapAllocator<8>  // src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator_8
{
    SmallArrayCore Core;
};

// BSTArray<hkRefPtr<hkbEventPayload>,BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct BSTArray_hkRefPtr_hkbEventPayload : BSTSmallArrayHeapAllocator_8, BSTArrayBase
{
};

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

// BSTArray<hkRefPtr<hkbEventPayload>,BSTSmallArrayHeapAllocator<8> >::Clear  // src: PDB 1.10.155
void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(BSTArray_hkRefPtr_hkbEventPayload* this_, bool abFreeMemory)
{
    SmallArrayBuffer* p_Buffer = &this_->Core.Buffer;
    unsigned int uiUsingInternalBuffer = this_->Core.uiUsingInternalBuffer;
    void* pExternal = &this_->Core.Buffer;
    if (this_->Core.uiUsingInternalBuffer == 0)
        pExternal = p_Buffer->pExternal;
    if (pExternal != nullptr)
    {
        unsigned int iSize = this_->size;
        if (uiUsingInternalBuffer == 0)
            p_Buffer = (SmallArrayBuffer*)p_Buffer->pExternal;
        if (iSize != 0)
        {
            __int64 i = iSize;
            do
            {
                hkRefPtrBase* pRef = (hkRefPtrBase*)p_Buffer->pExternal;
                if (pRef != nullptr && pRef->m_memSize != 0)
                {
                    long previous;
                    long updated;
                    do
                    {
                        previous = pRef->m_memSizeAndRefCount;
                        updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                    } while (_InterlockedCompareExchange(&pRef->m_memSizeAndRefCount, updated, previous) != previous);
                    if ((unsigned short)updated == 0)
                        ((void(__fastcall**)(hkRefPtrBase*))pRef->pPtr)[3](pRef);
                }
                p_Buffer->pExternal = nullptr;
                ++p_Buffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this_);
        this_->size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x14163dd70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem16* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem16* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_Clear

// @f4 0x14163ddf0  bscore/BSTObjectArena.h:367
struct QueueBlock {
    void* items[32];
    QueueBlock* next;
};

struct BlockQueue {
    void* allocator;
    QueueBlock* head;
    QueueBlock** tail;
    QueueBlock* writeBlock;
    QueueBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);

    void RecycleBlock(QueueBlock*& block, bool freeMemory)
    {
        if (freeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(block);
        } else {
            block->next = freeBlocks;
            freeBlocks = block;
        }
    }

    void PopHeadBlock(bool freeMemory)
    {
        QueueBlock* next = head->next;
        if (head == writeBlock) {
            writeCursor = 0;
            readCursor = 0;
            tail = &head;
            writeBlock = 0;
        } else {
            readCursor = reinterpret_cast<void**>(next);
        }
        RecycleBlock(head, freeMemory);
        head = next;
    }

    void PopFront(bool freeMemory)
    {
        QueueBlock* block = head;
        ++readCursor;
        if (readCursor >= block->items + 32)
            PopHeadBlock(freeMemory);
        --count;
    }

    void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Clear(bool freeMemory);
};

// Empties the queue: pops every queued item, releases the remaining blocks, resets the cursors and, when asked,
// returns the spare blocks to the allocator.
void BlockQueue::BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Clear(bool freeMemory)
{
    while (count)
        PopFront(freeMemory);
    while (head)
        PopHeadBlock(freeMemory);
    writeBlock = 0;
    writeCursor = 0;
    readCursor = 0;
    tail = &head;
    if (freeMemory) {
        while (freeBlocks) {
            QueueBlock* next = freeBlocks->next;
            BSTObjectArenaScrapAlloc_Deallocate(freeBlocks);
            freeBlocks = next;
        }
    }
}

// @f4 0x14163df40  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_short {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string entries and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_short

// @f4 0x14163e090  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_ClipGeneratorSaveData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ClipGeneratorSaveData

// @f4 0x14163e1f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedDirectAtModifierData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint8_t unk08[0x88];

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 144-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedDirectAtModifierData

// @f4 0x14163e340  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedLayerGeneratorData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint64_t unk08;

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedLayerGeneratorData

// @f4 0x14163e490  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedLookAtModifierData {
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>,
//                BSTObjectArenaScrapAlloc, 32>  // src: PDB 1.10.155

class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pScrapHeap;
    void BSTObjectArenaScrapAlloc_Deallocate(void* pPage);
};

struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    struct Page
    {
        char cBuffer[0xB00];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void Clear(bool abFreeMemory);
};

void BSTObjectArena_ClearFront_SavedLookAtModifierData(BSTObjectArena* pArena, bool abFreeMemory);

// Drops the live elements, then walks the used pages and the free list,
// returning the pages to the free list or to the scrap allocator.
void BSTObjectArena::Clear(bool abFreeMemory)
{
    while (this->Size != 0)
        BSTObjectArena_ClearFront_SavedLookAtModifierData(this, abFreeMemory);

    while (this->pHead != nullptr)
    {
        Page* next = this->pHead->pNext;
        if (this->pHead == this->pCurr)
        {
            this->pCurrAddPos = nullptr;
            this->pCurrHeadPos = nullptr;
            this->ppTail = &this->pHead;
            this->pCurr = nullptr;
        }
        else
        {
            this->pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory)
        {
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pHead);
        }
        else
        {
            this->pHead->pNext = this->pAvail;
            this->pAvail = this->pHead;
        }
        this->pHead = next;
    }

    this->pCurr = nullptr;
    this->pCurrAddPos = nullptr;
    this->pCurrHeadPos = nullptr;
    this->ppTail = &this->pHead;

    if (abFreeMemory && this->pAvail != nullptr)
    {
        do
        {
            Page* pNext = this->pAvail->pNext;
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pAvail);
            this->pAvail = pNext;
        } while (this->pAvail != nullptr);
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedLookAtModifierData

// @f4 0x14163e590  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedManualSelectorGeneratorData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(abFreeMemory); --count; }
    while (head != NULL) { PopFront(abFreeMemory); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedManualSelectorGeneratorData

// @f4 0x14163e6f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedPoseMatchingGenData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t str[2];
    uint64_t pad10[2];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued 32-byte string entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedPoseMatchingGenData

// @f4 0x14163e840  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedStateMachineData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued 40-byte string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedStateMachineData

// @f4 0x14163e9a0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedSyncClipGenData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint8_t unk08[0x98];

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 160-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedSyncClipGenData

// @f4 0x14163eaf0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedTweenerModifierData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint8_t unk08[0x68];

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 112-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedTweenerModifierData

// @f4 0x14163ec40  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Str {
    void* ptr;

    ~Str() {
        BSFixedString_dtor(this);
    }
};

struct Item {
    Str s00;
    Str s08;
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining string-pair items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph

// @f4 0x14163eda0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2 {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr str; uint8_t pad[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(abFreeMemory); --count; }
    while (head != NULL) { PopFront(abFreeMemory); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2

// @f4 0x14163eef0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct hkReferencedObject {
    virtual void v0() {}
    virtual void v1() {}
    virtual void getClassType() {}
    virtual void ReleaseThis() = 0;
    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t lowRef;
            uint16_t highRef;
        };
    };
    void DecRef() {
        if (highRef == 0) return;
        long oldVal;
        long newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & ~0xffffL) | ((oldVal - 1) & 0xffffL);
        } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ReleaseThis();
        }
    }
};

struct SmartPtr {
    hkReferencedObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};

struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Releases queued reference-counted pointers and frees or recycles pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(abFreeMemory); --count; }
    while (head != NULL) { PopFront(abFreeMemory); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14163f1f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedIntervalTransitionInfo {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) { curItem->~Item(); ++curItem; if (curItem >= &head->items[32]) PopFront(abFreeMemory); --count; }
    while (head != NULL) { PopFront(abFreeMemory); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedIntervalTransitionInfo

// @f4 0x14163f350  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_SavedLayerData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_SavedLayerData

// @f4 0x14163f4a0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ClearFront {
struct FreeListPage
{
    void* slots[32];
    FreeListPage* next;
};

struct PagedFreeList
{
    void* allocator;
    FreeListPage* head;
    FreeListPage** tailLink;
    FreeListPage* lastPage;
    FreeListPage* recycledPages;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(PagedFreeList* list, FreeListPage* page);

void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ClearFront(PagedFreeList* list, bool abFreeMemory)
{
    ++list->readCursor;
    FreeListPage*& head = list->head;
    FreeListPage* page = head;
    FreeListPage** nextLink = &page->next;
    if (reinterpret_cast<uintptr_t>(list->readCursor) >= reinterpret_cast<uintptr_t>(nextLink)) {
        FreeListPage* next = *nextLink;
        if (page == list->lastPage) {
            list->tailLink = &head;
            list->writeCursor = 0;
            list->readCursor = 0;
            list->lastPage = 0;
        } else {
            list->readCursor = next->slots;
        }

        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(list, page);
        } else {
            *nextLink = list->recycledPages;
            list->recycledPages = head;
        }
        head = next;
    }
    --list->count;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14163f530  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_short {
struct BlockQueueStorage
{
    void* owner;
    char* block;
    void* blockMap;
    void* allocator;
    void* endBlock;
    void* endEntry;
    char* cursor;
    unsigned int count;
};

extern void BSFixedString_dtor(void* entry);
extern void BSTObjectArena_RemoveHeadPage_short(BlockQueueStorage* queue, unsigned char releaseBlock);

// src: reasoned name; destroys a sixteen-byte queue entry and advances across block boundaries.
void DestroyAndAdvanceQueueEntry(BlockQueueStorage* queue, unsigned char abFreeMemory)
{
    BSFixedString_dtor(queue->cursor);
    queue->cursor += 16;
    if (queue->cursor >= queue->block + 512)
        BSTObjectArena_RemoveHeadPage_short(queue, abFreeMemory);
    --queue->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_short

// @f4 0x14163f580  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_ClipGeneratorSaveData {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_ClipGeneratorSaveData(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_ClipGeneratorSaveData(Pool* pool, bool abFreeMemory) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_ClipGeneratorSaveData(pool, abFreeMemory);
    }
    --pool->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_ClipGeneratorSaveData

// @f4 0x14163f5e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedDirectAtModifierData {
struct Element
{
    BSFixedString_dtor_ name;
    char pad[0x88];
};

class Pool
{
public:
    void BSTObjectArena_ClearFront_SavedDirectAtModifierData(uint8_t flag);

    char pad00[8];
    char* base;                         // 0x08
    char pad10[0x20];
    Element* current;         // 0x30
    uint32_t count;                     // 0x38
};

void BSTObjectArena_RemoveHeadPage_SavedDirectAtModifierData(Pool* pool, uint8_t flag);

void Pool::BSTObjectArena_ClearFront_SavedDirectAtModifierData(uint8_t abFreeMemory)
{
    current->name.~BSFixedString_dtor_();
    ++current;
    if ((char*)current >= base + 0x1200)
        BSTObjectArena_RemoveHeadPage_SavedDirectAtModifierData(this, abFreeMemory);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedDirectAtModifierData

// @f4 0x14163f630  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedLayerGeneratorData {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_SavedLayerGeneratorData(Object* object, bool flag);

void BSTObjectArena_ClearFront_SavedLayerGeneratorData(Object* object, bool abFreeMemory)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_SavedLayerGeneratorData(object, abFreeMemory);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedLayerGeneratorData

// @f4 0x14163f680  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedLookAtModifierData {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;                 // 0x18

    void Clear() throw()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct Entry {
    BSFixedString name;                // 0x00
    uint8_t pad08[0x10];
    ScrapArray first;        // 0x18
    ScrapArray second;       // 0x38

    void Destroy() throw()
    {
        second.Clear();
        first.Clear();
        name.~BSFixedString();
    }
};

struct Pool {
    uint8_t pad00[8];
    uint8_t* block;                    // 0x08
    uint8_t pad10[0x20];
    Entry* head;             // 0x30
    int32_t count;                     // 0x38

    void BSTObjectArena_ClearFront_SavedLookAtModifierData(bool freeMemory);
};

void BSTObjectArena_RemoveHeadPage_SavedLookAtModifierData(Pool* pool, bool freeMemory) throw();

void Pool::BSTObjectArena_ClearFront_SavedLookAtModifierData(bool abFreeMemory)
{
    head->Destroy();
    head = (Entry*)((uint8_t*)head + sizeof(Entry));
    if ((uint8_t*)head >= block + 0xb00)
        BSTObjectArena_RemoveHeadPage_SavedLookAtModifierData(this, abFreeMemory);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedLookAtModifierData

// @f4 0x14163f720  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedManualSelectorGeneratorData {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_SavedManualSelectorGeneratorData(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_SavedManualSelectorGeneratorData(Pool* pool, bool abFreeMemory) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_SavedManualSelectorGeneratorData(pool, abFreeMemory);
    }
    --pool->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedManualSelectorGeneratorData

// @f4 0x14163f780  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedPoseMatchingGenData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_SavedPoseMatchingGenData(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    int32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_SavedPoseMatchingGenData(Cls* self, uint8_t abFreeMemory)
{
    BSFixedString_dtor(self->unk30);
    void* rax = self->unk08;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x20;
    rax = static_cast<uint8_t*>(rax) + 0x400;
    if (self->unk30 >= rax) {
        BSTObjectArena_RemoveHeadPage_SavedPoseMatchingGenData(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedPoseMatchingGenData

// @f4 0x14163f7d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedStateMachineData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_SavedStateMachineData(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_SavedStateMachineData(Cls* self, uint8_t abFreeMemory)
{
    uint64_t rbx = self->unk30;
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
    BSFixedString_dtor(reinterpret_cast<void*>(rbx));
    uint64_t rax = self->unk08 + 0x500;
    self->unk30 += 0x28;
    if (self->unk30 >= rax) {
        BSTObjectArena_RemoveHeadPage_SavedStateMachineData(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedStateMachineData

// @f4 0x14163f830  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedSyncClipGenData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_SavedSyncClipGenData(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_SavedSyncClipGenData(Cls* self, uint8_t abFreeMemory)
{
    BSFixedString_dtor(reinterpret_cast<void*>(self->unk30));
    uint64_t limit = self->unk08 + 0x1400;
    self->unk30 += 0xa0;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_SavedSyncClipGenData(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedSyncClipGenData

// @f4 0x14163f880  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedTweenerModifierData {
// Destroys one BSFixedString in place.
void BSFixedString_dtor(void* a_item);
// Drops the arena's head page, recycling or freeing it.
void BSTObjectArena_RemoveHeadPage_SavedTweenerModifierData(void* a_arena, bool a_freeMemory);

// Arena of BSTTuple<BSFixedString, SavedTweenerModifierData>, 32 items per page
//   // src: PDB 1.10.155
namespace saved
{
	// One page: 32 items followed by the link to the next page.
	struct Page
	{
		unsigned char items[0x70 * 32];  // 0x000
		Page* next;                      // 0xE00
	};

	struct Arena
	{
		void* scrapHeap;   // 0x00
		Page* head;        // 0x08
		Page** headLink;   // 0x10
		Page* tail;        // 0x18
		Page* freeList;    // 0x20
		unsigned char* end;  // 0x28
		unsigned char* begin; // 0x30
		uint32_t size;     // 0x38
	};
}

// Arena<...>::ClearFront(bool)  // src: PDB 1.10.155
void BSTObjectArena_ClearFront_SavedTweenerModifierData(saved::Arena* a_arena, bool abFreeMemory)
{
	BSFixedString_dtor(a_arena->begin);
	saved::Page* head = a_arena->head;
	a_arena->begin += 0x70;
	if (a_arena->begin >= reinterpret_cast<unsigned char*>(&head->next))
		BSTObjectArena_RemoveHeadPage_SavedTweenerModifierData(a_arena, abFreeMemory);
	--a_arena->size;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedTweenerModifierData

// @f4 0x14163f8d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph(uint64_t self, uint8_t abFreeMemory)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    BSFixedString_dtor(value1 + 0x8);
    BSFixedString_dtor(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) + 16);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value6 < (value4 + 0x200))) {
        BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph

// @f4 0x14163f930  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2(Object* object, bool flag);

void BSTObjectArena_ClearFront_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2(Object* object, bool abFreeMemory)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2(object, abFreeMemory);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple_BSFixedString_BSTObjectArenaScrapAlloc_BShkbAnimationGraph_2

// @f4 0x14163f980  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ClearFront {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object*, int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ClearFront(Object* apArg1, unsigned char abFreeMemory)
{
    if (apArg1->m30->m0 != 0)
    {
        HkRemoveReference(apArg1->m30->m0);
    }
    Object3* value = apArg1->m8;
    (*(__int64*)&apArg1->m30) += 8;
    if (apArg1->m30 >= (void*)&value->m100)
    {
        BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(apArg1, abFreeMemory);
    }
    --apArg1->m38;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14163fa10  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedActiveTransitionInfo {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_SavedActiveTransitionInfo(uint64_t, uint32_t);

void BSTObjectArena_ClearFront_SavedActiveTransitionInfo(uint64_t self, uint8_t abFreeMemory)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    BSFixedString_dtor(value1 + 0x30);
    BSFixedString_dtor(value1 + 0x28);
    BSFixedString_dtor(value1 + 0x18);
    BSFixedString_dtor(value1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) + 0x48);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value8 < (value6 + 0x900))) {
        BSTObjectArena_RemoveHeadPage_SavedActiveTransitionInfo(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(self + 0x38) = (*reinterpret_cast<const uint32_t*>(self + 0x38) - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedActiveTransitionInfo

// @f4 0x14163fa90  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedIntervalTransitionInfo {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void BSFixedString_dtor(void* object);
void BSTObjectArena_RemoveHeadPage_SavedIntervalTransitionInfo(Pool* pool, bool flag);

void BSTObjectArena_ClearFront_SavedIntervalTransitionInfo(Pool* pool, bool abFreeMemory) {
    Slot* slot = pool->cursor;
    BSFixedString_dtor(&slot->field_8);
    BSFixedString_dtor(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        BSTObjectArena_RemoveHeadPage_SavedIntervalTransitionInfo(pool, abFreeMemory);
    }
    --pool->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedIntervalTransitionInfo

// @f4 0x14163faf0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_SavedLayerData {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_SavedLayerData(Object* object, bool flag);

void BSTObjectArena_ClearFront_SavedLayerData(Object* object, bool abFreeMemory)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_SavedLayerData(object, abFreeMemory);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_SavedLayerData

// @f4 0x14163fb40  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_hkbNode {
extern void BSTBTreePolicy_ClearNode_hkbNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_hkbNode(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_hkbNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_hkbNode

// @f4 0x14163fba0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_LoadedBehavior {
void LoadedBehavior_ctor_BSLoadedBehavior(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructDefaultItems_LoadedBehavior(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            LoadedBehavior_ctor_BSLoadedBehavior(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_LoadedBehavior

// @f4 0x14163fc00  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SavedActiveTransitionInfo {
struct Record
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int32_t unk38;
    int32_t unk3c;
    int16_t unk40;
    uint16_t unk42;
    int16_t unk44;
    int16_t unk46;
};

struct Table
{
    void* unk00;
    Record* records;
};

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(uint64_t* value);
void BSFixedString_ctor(void*);

void BSTArray_ConstructDefaultItems_SavedActiveTransitionInfo(Table* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    Record* record = table->records + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (record != 0)
        {
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&record->unk00);
            BSFixedString_ctor((void*)&record->unk08);
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&record->unk10);
            BSFixedString_ctor((void*)&record->unk18);
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&record->unk20);
            BSFixedString_ctor((void*)&record->unk28);
            BSFixedString_ctor((void*)&record->unk30);
            record->unk38 = -1;
            record->unk3c = 0;
            record->unk40 = -1;
            record->unk42 = 0xffff;
            record->unk44 = -1;
            record->unk46 = 0;
        }
        ++record;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SavedActiveTransitionInfo

// @f4 0x14163fcc0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SavedIntervalTransitionInfo {
void BSFixedString_ctor(void* object);

struct Pair
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct PairArray
{
    uint64_t unk00;
    Pair* data;
};

void BSTArray_ConstructDefaultItems_SavedIntervalTransitionInfo(PairArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Pair* pair = &array->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (pair != 0)
        {
            BSFixedString_ctor(pair);
            BSFixedString_ctor(&pair->unk08);
        }
        ++pair;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SavedIntervalTransitionInfo

// @f4 0x14163fef0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_short {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSTScatterTableKernel_ConstructEntry_short_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_short(BSTScatterTableKernel_ConstructEntry_short_Struct* apEntry, uint64_t apNext, const void* aKey, const uint16_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    uint16_t v = *aValue;
    apEntry->unk10 = apNext;
    apEntry->unk08 = v;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_short

// @f4 0x14163ff40  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_float_BSTScatterTableScrapAllocator {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_float_BSTScatterTableScrapAllocator(BSFixedString* apEntry, void* apNext, const void* aKey, uint32_t* aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    uint32_t value = *aValue;
    apEntry->unk10 = apNext;
    apEntry->unk08 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_float_BSTScatterTableScrapAllocator

// @f4 0x14163ff80  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSAnimationGraphLoadScrapper {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSAnimationGraphLoadScrapper(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSAnimationGraphLoadScrapper

// @f4 0x14163ffd0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData {
class BSFixedString { public: BSFixedString(const BSFixedString& o) throw(); void* pData; };
namespace BShkbUtils { struct ClipGeneratorSaveData { BSFixedString Name; int Value; }; }
struct BSTScatterTableEntry
{
    BSFixedString key;
    BShkbUtils::ClipGeneratorSaveData value;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const BSFixedString& k, const BShkbUtils::ClipGeneratorSaveData& v, BSTScatterTableEntry* n) : key(k), value(v), pNext(n) {}
};
struct Kernel
{
    static void BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue);
};
// src: PC_PDB_2019 0x14163ffd0
void Kernel::BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
{
    new (apEntry) BSTScatterTableEntry(aKey, aValue, apNext);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData

// @f4 0x141640030  bscore/BSTScatterTable.h:209
uint64_t BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData(uint64_t, uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_SavedDirectAtModifierData(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData(apEntry, aKey, aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x90) = apNext;
    }
}

// @f4 0x141640070  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_SavedLayerGeneratorData {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_SavedLayerGeneratorData(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_SavedLayerGeneratorData

// @f4 0x1416400d0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_SavedManualSelectorGeneratorData {
// src: PC_PDB_2019 0x1416400d0
namespace BShkbUtils
{
	// src: PC_PDB_2019 0x1416400d0
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;
		short CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}

void BSFixedString_ctor_2(BSFixedString* apDest, const BSFixedString& arSource);

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry : public TStorage
{
	TKey Key;
	TValue Value;
	BSTScatterTableEntry* pNext;
};


template <class TKey, class TValue, class TStorage, class THashPolicy, class TScrapAllocator>
struct BSTScatterTableTraits
{
};

template <class TTraits, int N>
struct BSTScatterTableKernel
{
	typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> EntryType;

	static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const BSFixedString& aKey, const BShkbUtils::SavedManualSelectorGeneratorData& aValue)
	{
		if (!apEntry)
			return;

		BShkbUtils::SavedManualSelectorGeneratorData& rValue = apEntry->Value;
		BSFixedString_ctor_2(&apEntry->Key, aKey);
		BSFixedString_ctor_2(&rValue.CurrentGeneratorName, aValue.CurrentGeneratorName);
		rValue.CurrentGeneratorIndex = aValue.CurrentGeneratorIndex;
		rValue.ActiveTransitionInfoArrayIndex = aValue.ActiveTransitionInfoArrayIndex;
		rValue.NumActiveTransitions = aValue.NumActiveTransitions;
		apEntry->pNext = apNext;
	}
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> > > BShkbManualSelectorTraits;

template struct BSTScatterTableKernel<BShkbManualSelectorTraits, 8>;
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_SavedManualSelectorGeneratorData

// @f4 0x1416401b0  bscore/BSTScatterTable.h:209
struct ConfiguredObject
{
    uint8_t unk00[0xa0];
    void* unkA0;
};

void BSTScatterTableDefaultKVStorage_ctor_SavedSyncClipGenData(ConfiguredObject* object, void* a, void* b);

void BSTScatterTableKernel_ConstructEntry_SavedSyncClipGenData(ConfiguredObject* object, void* first, void* second, void* third)
{
    if (object == 0)
        return;
    BSTScatterTableDefaultKVStorage_ctor_SavedSyncClipGenData(object, second, third);
    object->unkA0 = first;
}

// @f4 0x1416401f0  bscore/BSTScatterTable.h:209
uint64_t BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData(uint64_t, uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_SavedTweenerModifierData(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData(apEntry, aKey, aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x70) = apNext;
    }
}

// @f4 0x141640230  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_bool_BSTScatterTableScrapAllocator {
// Assigns a source value into a holder's payload slot after releasing its
// previous contents.
extern "C" void BSFixedString_ctor_2(void* destination, const void* source);

// A holder whose payload pointer sits at offset 0x10 and whose discriminator
// byte sits at offset 8.
struct ValueHolder {
    void* map_;
    uint8_t kind;
    uint8_t pad09[7];
    void* value;
};

void BSTScatterTableKernel_ConstructEntry_bool_BSTScatterTableScrapAllocator(ValueHolder* apEntry, void* apNext, const void* aKey, const uint8_t* aValue) {
    if (!apEntry)
        return;

    BSFixedString_ctor_2(apEntry, aKey);
    uint8_t kind = *aValue;
    apEntry->value = apNext;
    apEntry->kind = kind;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_bool_BSTScatterTableScrapAllocator

// @f4 0x141640340  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_hkbNode {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_hkbNode(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_hkbNode

// @f4 0x1416403b0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_ClipGeneratorSaveData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_ClipGeneratorSaveData(Object* apEntry)
{
    apEntry->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(apEntry) + 8));
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_ClipGeneratorSaveData

// @f4 0x141640410  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_SavedManualSelectorGeneratorData {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_SavedManualSelectorGeneratorData(Object* apEntry)
{
    apEntry->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(apEntry) + 8));
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_SavedManualSelectorGeneratorData

// @f4 0x141640450  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_SavedStateMachineData {
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BSTScatterTableKernel_DestructEntry_SavedStateMachineData(uint64_t apEntry)
{
    *reinterpret_cast<uint64_t*>(apEntry + 0x28) = 0;
    BSFixedString_dtor((apEntry + 8));
    return BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_SavedStateMachineData

// @f4 0x1416404f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PushedSpeedContourInfo {
struct Item {
    void* field_0;
    void* field_8;
    void* field_10;
};

// An array with room for its first elements inside itself: the top bit of the capacity word says the elements
// live in the inline storage; otherwise the storage holds a pointer to a heap block.
struct ItemArray {
    uint32_t capacityAndFlags;
    uint32_t field_4;
    union {
        Item* heapItems;
        Item inlineItems[1];
    };

    Item* GetItems() { return (capacityAndFlags & 0x80000000) ? inlineItems : heapItems; }
};

void BSFixedString_dtor(void* object);

// Releases the member at +8 of each element in [index, index + count).
void BSTArray_DestructItems_PushedSpeedContourInfo(ItemArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Item* item = &array->GetItems()[aiStartIndex];
    if (aiCount != 0) {
        size_t remaining = aiCount;
        do {
            BSFixedString_dtor(&item->field_8);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_PushedSpeedContourInfo

// @f4 0x141640550  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SavedActiveTransitionInfo {
// src: PDB 1.10.155

extern "C" void BSFixedString_dtor(void* p);

struct FixedStr {
    const char* data;
    ~FixedStr() { BSFixedString_dtor(this); }
};

struct Elem {
    uint64_t f00;
    FixedStr s08;
    uint64_t f10;
    FixedStr s18;
    uint64_t f20;
    FixedStr s28;
    FixedStr s30;
    uint64_t f38;
    uint64_t f40;
};

struct ScrapArr {
    void* scrapHeap;
    Elem* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;

    void DestructItems(uint32_t start, uint32_t count);
};

void ScrapArr::DestructItems(uint32_t aiStartIndex, uint32_t aiCount) {
    Elem* p = &pData[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        p[i].~Elem();
    }
}
}   // namespace ns_BSTArray_DestructItems_SavedActiveTransitionInfo

// @f4 0x1416405c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SavedIntervalTransitionInfo {
extern "C" void BSFixedString_dtor(void* apStr);

struct StrWrap {
    uint64_t data;
    ~StrWrap() { BSFixedString_dtor(this); }
};

struct Elem {
    StrWrap s0;
    StrWrap s1;
    uint64_t f10;
};

struct ScrapArr {
    void* heap;
    Elem* data;
    uint32_t cap;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x1416405c0
void ScrapArr::DestructItems(uint32_t aiStartIndex, uint32_t aiCount) {
    Elem* p = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        p->~Elem();
        ++p;
    }
}
}   // namespace ns_BSTArray_DestructItems_SavedIntervalTransitionInfo

// @f4 0x141640610  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_DestructItems {
// A pooled string.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct NamedValue {
    BSFixedString name;
    uint64_t value;
};

struct NamedValueArray {
    uint64_t unk00;
    NamedValue* data;
};

// Destroys count entries starting at index.
void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_DestructItems(NamedValueArray* array, uint32_t aiStartIndex, uint32_t aiCount) {
    NamedValue* entry = &array->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        entry[i].~NamedValue();
    }
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_DestructItems

// @f4 0x141640660  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSTSmartPointer_BShkbAnimationGraph {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_BSTSmartPointer_BShkbAnimationGraph(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSTSmartPointer_BShkbAnimationGraph

// @f4 0x1416406b0  bscore/BSTArray.inl:1452

// An array of hkRefPtr<T> whose elements live inline at +8 while bit 31 of the first word is set, else behind the
// pointer at +8.  src: reasoned
struct HavokReferenceSmallArray {
    hkReferencedObject** Data()
    {
        return (sizeAndFlags & 0x80000000) ? inlineData : data;
    }

    uint32_t sizeAndFlags;
    union {
        hkReferencedObject** data;
        hkReferencedObject* inlineData[1];
    };
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(HavokReferenceSmallArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->Data() + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}

// @f4 0x141640740  bscore/BSTArray.inl:1452
// BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems: destroys a run of entries of an array (from the given position, the given count): each entry's object
// pointer lets go of its reference. NiRefObject and NiPointer are private stand-ins with CommonLibF4's names
// (NiRefObject.h, NiSmartPointer.h); the array and its entries are in own words.



struct ObjectEntry
{
    NiPointer<NiRefObject> object;
    uint8_t unknown008[0x8];
};

struct ObjectEntryArray
{
    void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count);

    ObjectEntry* data;
};

void ObjectEntryArray::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_DestructItems(uint32_t index, uint32_t count)
{
    ObjectEntry* first = data + index;
    for (uint32_t i = 0; i < count; ++i)
        first[i].~ObjectEntry();
}

// @f4 0x141640c00  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ClipGeneratorSaveData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_ClipGeneratorSaveData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_ClipGeneratorSaveData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_ClipGeneratorSaveData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_ClipGeneratorSaveData

// @f4 0x141640c60  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedDirectAtModifierData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SavedDirectAtModifierData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedDirectAtModifierData

// @f4 0x141640cc0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedLookAtModifierData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SavedLookAtModifierData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedLookAtModifierData

// @f4 0x141640d20  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedPoseMatchingGenData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_SavedPoseMatchingGenData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_SavedPoseMatchingGenData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SavedPoseMatchingGenData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedPoseMatchingGenData

// @f4 0x141640d80  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedStateMachineData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_SavedStateMachineData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_SavedStateMachineData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SavedStateMachineData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedStateMachineData

// @f4 0x141640de0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedSyncClipGenData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_SavedSyncClipGenData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_SavedSyncClipGenData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SavedSyncClipGenData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedSyncClipGenData

// @f4 0x141640e40  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedTweenerModifierData {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_SavedTweenerModifierData(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_SavedTweenerModifierData(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_SavedTweenerModifierData(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedTweenerModifierData

// @f4 0x141640f00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_float_BSTScatterTableScrapAllocator {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_float_BSTScatterTableScrapAllocator(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_float_BSTScatterTableScrapAllocator

// @f4 0x141641000  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4 {
struct HashEntry {
    void* key;
    uint8_t unk08[0x50];
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint8_t unk08[0x08];
    HashEntry* end;
};

HashEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(HashTable* table, HashEntry* apTable, uint32_t aHashValue, void** aKey)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & aHashValue];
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
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4

// @f4 0x141641060  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5 {
namespace BShkbUtils {
    struct SavedPoseMatchingGenData;
}

struct BSTScatterTableDefaultKVStorage;

struct BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData {
    BSFixedString key;
    char pad08[0x18];
    BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData* pNext;
};

struct BSTScatterTableDefaultHashPolicy_BSFixedString;

struct BSTScatterTableScrapAllocator_BSTScatterTableEntry;

struct BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData;

template <typename Traits>
class BSTScatterTableKernel;

template <>
class BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData> {
public:
    typedef BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const;
};

// src: PC_PDB_2019 0x141641060
BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* BSTScatterTableKernel<BSTScatterTableTraits_BSFixedString_SavedPoseMatchingGenData>::GetAt(BSTScatterTableEntry_BSFixedString_SavedPoseMatchingGenData const* apTable, unsigned int aHashValue, BSFixedString const& aKey) const
{
    Entry const* result = 0;
    if (apTable) {
        unsigned int mask = *(unsigned int*)(this + 4) - 1;
        Entry const* entry = &apTable[mask & aHashValue];
        if (entry && entry->pNext) {
            void const* wanted = aKey.pData;
            do {
                if (entry->key.pData == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != *(Entry**)(this + 0x10));
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5

// @f4 0x1416410c0  bscore/BSTScatterTable.h:301
struct WideScatterLookupEntry {
    uintptr_t key;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    WideScatterLookupEntry* next;
};

struct WideScatterLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    WideScatterLookupEntry* chainEnd;
};

// src: reasoned name from looking up a wide scatter-table bucket by its hashed key.
const WideScatterLookupEntry* FindWideScatterEntry(const WideScatterLookupTable* table,
                                                    const WideScatterLookupEntry* entries,
                                                    uint32_t hash, const uintptr_t& key)
{
    const WideScatterLookupEntry* match = nullptr;
    if (entries) {
        const WideScatterLookupEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            const uintptr_t searchKey = key;
            do {
                if (entry->key == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return match;
}

// @f4 0x1416411c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph_2

// @f4 0x141641220  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_short_BSTScatterTableScrapAllocator_8 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_short_BSTScatterTableScrapAllocator(HashTable* table, uint16_t* aKey, uint16_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *aKey) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_short_BSTScatterTableScrapAllocator_8

// @f4 0x1416412b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_float_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_Float {
    void* Key;
    float Value;
    uint8_t pad0C[4];
    BSTScatterTableEntry_Float* pNext;
};

struct BSTScatterTableBase_Float {
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    BSTScatterTableEntry_Float* pTerminator;
    uint8_t pad18[8];
    BSTScatterTableEntry_Float* pTable;
};

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1416412b0
bool BSTScatterTableBase_Float_GetAtImpl(const BSTScatterTableBase_Float* table, const BSFixedString& aKey, float& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)aKey.pData, 0);

    BSTScatterTableEntry_Float* entry = table->pTable;
    BSTScatterTableEntry_Float* found = 0;
    if (entry) {
        uint32_t index = hash & (table->uiSize - 1);
        entry = &entry[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey.pData) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_float_BSTScatterTableScrapAllocator

// @f4 0x141641350  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ClipGeneratorSaveData {
// BSTScatterTableBase_GetAtImpl_ClipGeneratorSaveData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_ClipGeneratorSaveData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_ClipGeneratorSaveData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_ClipGeneratorSaveData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_ClipGeneratorSaveData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ClipGeneratorSaveData

// @f4 0x1416413b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedDirectAtModifierData {
// BSTScatterTableBase_GetAtImpl_SavedDirectAtModifierData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SavedDirectAtModifierData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SavedDirectAtModifierData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_SavedDirectAtModifierData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedDirectAtModifierData

// @f4 0x141641410  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedLookAtModifierData {
// BSTScatterTableBase_GetAtImpl_SavedLookAtModifierData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SavedLookAtModifierData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SavedLookAtModifierData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedLookAtModifierData

// @f4 0x141641470  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedPoseMatchingGenData {
// BSTScatterTableBase_GetAtImpl_SavedPoseMatchingGenData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_SavedPoseMatchingGenData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SavedPoseMatchingGenData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SavedPoseMatchingGenData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_SavedPoseMatchingGenData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedPoseMatchingGenData

// @f4 0x1416414d0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedStateMachineData {
// BSTScatterTableBase_GetAtImpl_SavedStateMachineData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_SavedStateMachineData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SavedStateMachineData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SavedStateMachineData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_SavedStateMachineData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedStateMachineData

// @f4 0x141641530  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedSyncClipGenData {
// BSTScatterTableBase_GetAtImpl_SavedSyncClipGenData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_SavedSyncClipGenData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SavedSyncClipGenData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SavedSyncClipGenData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_SavedSyncClipGenData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedSyncClipGenData

// @f4 0x141641590  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedTweenerModifierData {
// BSTScatterTableBase_GetAtImpl_SavedTweenerModifierData: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_SavedTweenerModifierData(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_SavedTweenerModifierData(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_SavedTweenerModifierData(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_SavedTweenerModifierData(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedTweenerModifierData

// @f4 0x1416415f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_bool_BSTScatterTableScrapAllocator {
// BSTScatterTableBase_GetAtImpl_BSFixedString_bool_BSTScatterTableScrapAllocator: looks a 64-bit key up in a scatter table of one-byte values; when it is there, copies its value out.
// Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint8_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_BSFixedString_bool_BSTScatterTableScrapAllocator(const uint64_t& key, uint8_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_BSFixedString_bool_BSTScatterTableScrapAllocator(const uint64_t& aKey, uint8_t& aValue) const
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_bool_BSTScatterTableScrapAllocator

// @f4 0x141641730  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_short {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_short(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_short

// @f4 0x141641780  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_short_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, short>: one slot of the hash table.
struct BSFixedStringShortEntry {
    void* key;
    uint16_t value;
    BSFixedStringShortEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values short: the counts of a hash table.
struct BSFixedStringShortEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringShortEntry* GetNewEntry(BSFixedStringShortEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringShortEntry* BSFixedStringShortEntryKernel::GetNewEntry(BSFixedStringShortEntry* apTable)
{
    BSFixedStringShortEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_short_BSTScatterTableScrapAllocator

// @f4 0x1416417e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_float_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, float>: one slot of the hash table.
struct BSFixedStringFloatEntry {
    void* key;
    float value;
    BSFixedStringFloatEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values float: the counts of a hash table.
struct BSFixedStringFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringFloatEntry* GetNewEntry(BSFixedStringFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringFloatEntry* BSFixedStringFloatEntryKernel::GetNewEntry(BSFixedStringFloatEntry* apTable)
{
    BSFixedStringFloatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_float_BSTScatterTableScrapAllocator

// @f4 0x141641840  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSAnimationGraphLoadScrapper {
// BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper*>: one slot of the hash table.
struct BSFixedStringBSAnimationGraphLoadScrapperEntry {
    void* key;
    void* value;
    BSFixedStringBSAnimationGraphLoadScrapperEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSAnimationGraphLoadScrapper*: the counts of a hash table.
struct BSFixedStringBSAnimationGraphLoadScrapperEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSAnimationGraphLoadScrapperEntry* GetNewEntry(BSFixedStringBSAnimationGraphLoadScrapperEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSAnimationGraphLoadScrapperEntry* BSFixedStringBSAnimationGraphLoadScrapperEntryKernel::GetNewEntry(BSFixedStringBSAnimationGraphLoadScrapperEntry* apTable)
{
    BSFixedStringBSAnimationGraphLoadScrapperEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSAnimationGraphLoadScrapper

// @f4 0x1416418a0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ClipGeneratorSaveData {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_ClipGeneratorSaveData(HashTable* table, HashEntry* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ClipGeneratorSaveData

// @f4 0x1416418f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SavedDirectAtModifierData {
struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

Entry* BSTScatterTableKernel_GetNewEntry_SavedDirectAtModifierData(Table* table, Entry* apTable)
{
    uint32_t count = table->count;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = table->capacity - 1;
        do
        {
            table->freeIndex = (table->freeIndex - 1) & mask;
            Entry* candidate = &apTable[table->freeIndex];
            if (candidate->unknown090 == 0)
                entry = candidate;
        } while (entry == 0);
        table->count = count - 1;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SavedDirectAtModifierData

// @f4 0x141641950  bscore/BSTScatterTable.h:236
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SavedLayerGeneratorData(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_SavedLayerGeneratorData(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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

// @f4 0x1416419b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SavedLookAtModifierData {
namespace BSStringPool { class Entry; }


namespace BShkbUtils {
struct SavedLookAtModifierBoneData;
struct SavedLookAtModifierData {
    bool flags[3];
    float weight;
    bool targetInsideLimits;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> bones;
    BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> eyeBones;
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                             BSTScatterTableDefaultKVStorage> LookAtEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedLookAtModifierData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<LookAtEntry>, 8> LookAtTraits;

// src: PC_PDB_2019 0x1416419b0
template <> LookAtEntry* BSTScatterTableKernel<LookAtTraits>::GetNewEntry(LookAtEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SavedLookAtModifierData

// @f4 0x141641a10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SavedManualSelectorGeneratorData {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_SavedManualSelectorGeneratorData(HashTable* table, HashEntry* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SavedManualSelectorGeneratorData

// @f4 0x141641a60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SavedPoseMatchingGenData {
struct ScatterEntry {
    uint64_t keyLow;
    uint64_t keyHigh;
    uint64_t valueLow;
    uint64_t valueHigh;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

ScatterEntry* BSTScatterTableKernel_GetNewEntry_SavedPoseMatchingGenData(ScatterTable* table, ScatterEntry* apTable)
{
    const uint32_t freeCount = table->freeCount;
    ScatterEntry* freeEntry = nullptr;
    if (freeCount != 0) {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            ScatterEntry* entry = &apTable[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        } while (freeEntry == nullptr);

        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SavedPoseMatchingGenData

// @f4 0x141641ac0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SavedStateMachineData {
namespace BSStringPool { class Entry; }

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString stateName;
    uint64_t transitionState;
    uint32_t stateTime;
    uint16_t stateIDs[4];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
                             BSTScatterTableDefaultKVStorage> SavedStateEntry;
typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedStateMachineData,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<SavedStateEntry>, 8> SavedStateTraits;

// src: PC_PDB_2019 0x141641ac0
template <> SavedStateEntry* BSTScatterTableKernel<SavedStateTraits>::GetNewEntry(SavedStateEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SavedStateMachineData

// @f4 0x141641b20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_SavedSyncClipGenData {
class ScatterTable
{
public:
    struct Entry
    {
        uint8_t unknown000[0xa0];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_SavedSyncClipGenData(Entry* entries);

    uint8_t unknown000[4];
    uint32_t capacity;
    uint32_t count;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_SavedSyncClipGenData(Entry* apTable)
{
    uint32_t index = freeIndex;
    Entry* entry = 0;
    if (count != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --count;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SavedSyncClipGenData

// @f4 0x141641b80  bscore/BSTScatterTable.h:236
// A slot of the table: 0x70 bytes of key and value, then the chain link (null while the slot is free).
struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* BSTScatterTableKernel_GetNewEntry_SavedTweenerModifierData(TableEntry* entries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
};

// Takes a free slot: walks the last-good index backwards (wrapping at the capacity) until it finds a slot with
// no chain link. Returns null when no slot is free.
TableEntry* ScatterTableState::BSTScatterTableKernel_GetNewEntry_SavedTweenerModifierData(TableEntry* entries)
{
    TableEntry* entry = 0;
    if (free) {
        uint32_t mask = capacity - 1;
        do {
            good = (good - 1) & mask;
            TableEntry* candidate = entries + good;
            if (!candidate->next) {
                entry = candidate;
            }
        } while (!entry);
        --free;
    }
    return entry;
}

// @f4 0x141641bd0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_bool_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, bool>: one slot of the hash table.
struct BSFixedStringBoolEntry {
    void* key;
    bool value;
    BSFixedStringBoolEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values bool: the counts of a hash table.
struct BSFixedStringBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBoolEntry* GetNewEntry(BSFixedStringBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBoolEntry* BSFixedStringBoolEntryKernel::GetNewEntry(BSFixedStringBoolEntry* apTable)
{
    BSFixedStringBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFixedString_bool_BSTScatterTableScrapAllocator

// @f4 0x1416420b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_SavedActiveTransitionInfo {
// BSTArray_InitialReserve_SavedActiveTransitionInfo: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 72-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_SavedActiveTransitionInfo(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_SavedActiveTransitionInfo(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 72);
}
}   // namespace ns_BSTArray_InitialReserve_SavedActiveTransitionInfo

// @f4 0x1416420f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_SavedIntervalTransitionInfo {
// BSTArray_InitialReserve_SavedIntervalTransitionInfo: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 24-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_SavedIntervalTransitionInfo(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_SavedIntervalTransitionInfo(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_InitialReserve_SavedIntervalTransitionInfo

// @f4 0x141642130  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_InitialReserve

// @f4 0x141642170  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_SavedLookAtModifierBoneData {
// BSTArray_InitialReserve_SavedLookAtModifierBoneData: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 252-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_SavedLookAtModifierBoneData(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_SavedLookAtModifierBoneData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 252);
}
}   // namespace ns_BSTArray_InitialReserve_SavedLookAtModifierBoneData

// @f4 0x1416421b0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_SavedActiveTransitionInfo {
class BSScrapArrayAllocator {};

// Reserves storage for a scrap array and initialises its elements.
extern bool BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
extern void BSTArray_ConstructDefaultItems_SavedActiveTransitionInfo(void* array, uint32_t first, uint32_t count);

struct ScrapArray : BSScrapArrayAllocator {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase entries; // size at +0x18

    bool BSTArray_InitialSetup_SavedActiveTransitionInfo(uint32_t capacityHint, uint32_t count);
};

bool ScrapArray::BSTArray_InitialSetup_SavedActiveTransitionInfo(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    entries.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&entries, &functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 0x48u);
    if (ok && aiInitialSize) {
        BSTArray_ConstructDefaultItems_SavedActiveTransitionInfo(this, 0, aiInitialSize);
        entries.size = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_SavedActiveTransitionInfo

// @f4 0x141642240  bscore/BSTArray.inl:1495
namespace ns_BSTArray_InitialSetup_SavedIntervalTransitionInfo {
class BSFixedString_ctor_
{
public:
    BSFixedString_ctor_() throw();

    const char* data;
};

struct Element
{
    Element() throw() {}

    BSFixedString_ctor_ first;      // 0x00
    BSFixedString_ctor_ second;     // 0x08
    void* unknown10;                        // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    bool BSTArray_InitialSetup_SavedIntervalTransitionInfo(uint32_t minCount, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

bool ScrapArray::BSTArray_InitialSetup_SavedIntervalTransitionInfo(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t reserve = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool ok = BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(Element));
    if (ok && aiInitialSize)
    {
        Element* items = (Element*)data;
        for (uint32_t i = 0; i < aiInitialSize; ++i)
            new (&items[i]) Element();
        base.size = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_InitialSetup_SavedIntervalTransitionInfo

// @f4 0x1416424d0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_PushediStateInfo {
// src: PC_PDB_2019 0x1416424d0
struct PushediStateInfo {
    unsigned __int64 a;
    unsigned __int64 b;
};
struct BSTTuple_PSI {
    int First;
    PushediStateInfo Second;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* data;
        char local[N];
    };
    void* Items() { return (capacity & 0x80000000) ? local : data; }
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arAllocator, void* apItems, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

class BSTArray_PSI : public BSTSmallArrayHeapAllocator<24>, public BSTArrayBase {
public:
    bool Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue);
};

bool BSTArray_PSI::Insert(unsigned int aiIndex, const BSTTuple_PSI& aValue)
{
    uint32_t uiCapacity = capacity & 0x7fffffff;
    void* pData = Items();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > kFunctor(this);
    bool bResult = BSTArrayBase_InsertUninitialized(this, kFunctor, pData, uiCapacity, aiIndex, sizeof(BSTTuple_PSI));
    if (bResult) {
        BSTTuple_PSI* pItems = (BSTTuple_PSI*)Items();
        BSTTuple_PSI* pDst = &pItems[aiIndex];
        if (pDst) {
            pDst->First = aValue.First;
            pDst->Second = aValue.Second;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_Insert_PushediStateInfo

// @f4 0x141642710  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_int {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized_int(InlineArray* array, uint32_t aiIndex)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, aiIndex, sizeof(Element));
}
}   // namespace ns_BSTArray_InsertUninitialized_int

// @f4 0x141642760  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_PushedSpeedContourInfo {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[24];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<24> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_InsertUninitialized_int(InlineArray* array, uint32_t aiIndex)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<24> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, aiIndex, sizeof(Element));
}
}   // namespace ns_BSTArray_InsertUninitialized_PushedSpeedContourInfo

// @f4 0x1416427b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PushediStateInfo {
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfo;  // BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>, BSTSmallArrayHeapAllocator<24>>
struct BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleIntBShkbAnimationGraph_PushediStateInfoArraySmall24::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(GetData(), aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>) */);
}
}   // namespace ns_BSTArray_MoveItems_PushediStateInfo

// @f4 0x1416427f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSFixedString_BSScrapArrayAllocator {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_BSTTuple_BSFixedString(char* apThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_BSFixedString_BSScrapArrayAllocator

// @f4 0x141642820  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PushedSpeedContourInfo {
struct BShkbAnimationGraph_PushedSpeedContourInfo;  // BShkbAnimationGraph::PushedSpeedContourInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
struct BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24 : BSTSmallArrayHeapAllocator<24>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BShkbAnimationGraph_PushedSpeedContourInfoArraySmall24::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(GetData(), aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BShkbAnimationGraph::PushedSpeedContourInfo) */);
}
}   // namespace ns_BSTArray_MoveItems_PushedSpeedContourInfo

// @f4 0x141642860  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_short()
{
}

// @f4 0x141642870  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_short_BSTScatterTableScrapAllocator()
{
}

// @f4 0x141642880  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BSTScatterTableScrapAllocator()
{
}

// @f4 0x141642890  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ClipGeneratorSaveData()
{
}

// @f4 0x1416428a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedDirectAtModifierData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedDirectAtModifierData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedDirectAtModifierData

// @f4 0x1416428b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedLayerGeneratorData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedLayerGeneratorData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedLayerGeneratorData

// @f4 0x1416428c0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedLookAtModifierData()
{
}

// @f4 0x1416428d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedManualSelectorGeneratorData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedManualSelectorGeneratorData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedManualSelectorGeneratorData

// @f4 0x1416428e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedPoseMatchingGenData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedPoseMatchingGenData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedPoseMatchingGenData

// @f4 0x1416428f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedStateMachineData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedStateMachineData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedStateMachineData

// @f4 0x141642900  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedSyncClipGenData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedSyncClipGenData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedSyncClipGenData

// @f4 0x141642910  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedTweenerModifierData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SavedTweenerModifierData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SavedTweenerModifierData

// @f4 0x141642920  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_bool_BSTScatterTableScrapAllocator

// @f4 0x141642930  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSMovementDataChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSMovementDataChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSMovementDataChangedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_Notify

// @f4 0x141642c30  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTransformDeltaEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTransformDeltaEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTransformDeltaEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_Notify

// @f4 0x1416432a0  bsanimation/BShkbAnimationGraph.h:210
struct PushedSpeedContourInfo;

struct PushedSpeedContourInfo
{
	unsigned __int64 Identifier;
	Member8_Object k8;
    unsigned char QIsValid();
};

unsigned int BSFixedString_QLength(void*);

unsigned char PushedSpeedContourInfo::QIsValid()
{
	if (Identifier)
	{
	unsigned int r0 = BSFixedString_QLength(&k8);
	unsigned __int64 v0 = r0;
	if ((unsigned int)v0)
	{
	return 1;
	}
	}
	return 0;
}

// @f4 0x141643850  bssystem/bstfactory.h:100
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_BSAnimationGraphLoadScrapper(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2(object + 1, source, &count);
    return true;
}

// @f4 0x141643870  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
class ScrapHeap;

struct ShortKeyScatterBucket {
    uint16_t key;
    uint16_t unknown02;
    uint32_t value;
    ShortKeyScatterBucket* next;
};

struct ShortKeyScrapScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ShortKeyScatterBucket* chainEnd;
    ScrapHeap* heap;
    ShortKeyScatterBucket* buckets;
};

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* storage);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(ShortKeyScrapScatterTable* table, ShortKeyScatterBucket* buckets,
                   uint32_t hash, const ShortKeyScatterBucket* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable(ShortKeyScrapScatterTable* table)
{
    const uint32_t oldCapacity = table->capacity;
    ShortKeyScatterBucket* oldBuckets = table->buckets;
    const uint32_t capacity = oldCapacity != 0 ? 2 * oldCapacity : 8;

    ShortKeyScatterBucket* buckets = static_cast<ShortKeyScatterBucket*>(
        ScrapHeap_Allocate(table->heap, size_t(capacity) * sizeof(ShortKeyScatterBucket), 16));
    table->capacity = capacity;
    table->freeCount = capacity;
    table->buckets = buckets;
    table->nextFree = capacity;

    if (buckets) {
        for (uint32_t remaining = capacity; remaining != 0; --remaining, ++buckets) {
            buckets->next = nullptr;
        }
    }

    if (oldBuckets) {
        ShortKeyScatterBucket* entry = oldBuckets;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(table, table->buckets, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->heap, oldBuckets);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x141643940  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator

// @f4 0x141643a10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator

// @f4 0x141643ae0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed); // CRC-32 of an 8-byte key

// One 0x18-byte entry; next is NULL while the entry is unused.
struct Entry
{
    uint64_t         key;   // 0x00
    uint64_t         value; // 0x08
    Entry* next;  // 0x10
};

// A hash table whose entries live in a fixed buffer inside the table.
struct Table
{
    void BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper();
    void BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(Entry* entries, uint32_t hash, Entry* entry); // inserts an entry

    uint32_t         unk00;
    uint32_t         capacity;   // 0x04
    uint32_t         freeCount;  // 0x08
    uint32_t         unk0C;      // 0x0C
    uint64_t         unk10;
    Entry  buffer[8];  // 0x18
    Entry* entries;    // 0xD8
};

// Grows the table (or sets it up with eight entries) and inserts the old entries again.
void Table::BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry* newEntries = buffer;
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    unk0C = newCapacity;
    if (newEntries && newCapacity)
    {
        Entry* entry = newEntries;
        uint32_t count = newCapacity;
        do
        {
            entry->next = NULL;
            ++entry;
        } while (--count);
    }
    if (oldEntries && oldCapacity)
    {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        do
        {
            --count;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BShkbAnimationGraph_2(entries, hash, entry);
            }
            ++entry;
        } while (count);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper
