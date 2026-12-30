// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <atomic>
#include "NiRefObject.h"
#include <string.h>
#include "shared/HashMap.h"
#include "shared/KeyObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "NiPointer.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "types/CombatActor.h"
#include "types/BGSSaveGameBuffer.h"
#include "Actor.h"

// @f4 0x14103b530  game/ai/combat/CombatBlackboard.h:59
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor(void* object);

// src: reasoned — tail call on a sub-object at offset 8
void CombatBlackboardMember_DestroyObject_Actor(void* self, void* object)
{
    BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor((char*)object + 8);
}

// @f4 0x14103b540  bscore/BSTScatterTable.h:211
struct Self {
    void* f000;
    void* value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableKernel_DestructEntry_BSPointerHandle_BSTSetKeyValuePolicy(Self* self)
{
    self->value = nullptr;
}

// @f4 0x14103b550  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_float_BGSWorldLocation()
{
}

// @f4 0x14103b560  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_ClusterMember_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14103b570  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14103b580  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x14103b590  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x14103b5e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems {
class CombatCluster {
public:
    virtual ~CombatCluster();
    virtual void DeleteThis();
    long refCount;
};

class CombatMember {
public:
    ~CombatMember() {
        CombatCluster* cluster = pCluster;
        if (cluster && _InterlockedDecrement(&cluster->refCount) == 0)
            cluster->DeleteThis();
    }
private:
    unsigned actorHandle;
    int iGroupStrategyAssignment;
    float fDamagePerSecond;
    float fCombatStrength;
    CombatCluster* pCluster;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x14103b5e0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems

// @f4 0x14103b7a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Actor_BSTSetKeyValuePolicy {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_Actor_BSTSetKeyValuePolicy(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor_BSTSetKeyValuePolicy

// @f4 0x14103b880  game/ai/combat/CombatGroup.h:292
namespace ns_CombatCluster_GetClassType {
extern uint32_t CombatCluster_GetClassType_local_static_guard;
extern const char str_CombatCluster[];
extern uint32_t CombatCluster_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCluster_GetClassType()
{
    if ((CombatCluster_GetClassType_local_static_guard & 1) == 0) {
        CombatCluster_GetClassType_local_static_guard |= 1;
        CombatCluster_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCluster);
    }
    return CombatCluster_GetClassType_uiclassType;
}
}   // namespace ns_CombatCluster_GetClassType

// @f4 0x14103b950  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_Actor {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& arElem)
{
    return table->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_Actor

// @f4 0x14103b9e0  bscore/BSTScatterTable.h:236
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
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_Actor(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}

// @f4 0x14103ba30  game/ai/combat/CombatBlackboard.h:56
// Returns the fixed value 0x30; what the value means is not known yet.
int CombatBlackboardMember_GetObjectSize_Actor()
{
    return 0x30;
}

// @f4 0x14103ba40  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor {
// BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor

// @f4 0x14103ba60  bspathfinding/BSPathingLOSGridMap.h:63
struct BSPathingLOSGridMap {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float fPercentSeen;
    float GetSeenPercent();
};

// src: reasoned - float accessor at offset 0x38
float BSPathingLOSGridMap::GetSeenPercent()
{
    return fPercentSeen;
}

// @f4 0x14103ba70  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14103ba90  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}

// @f4 0x14103bab0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatGroup(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14103bac0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve

// @f4 0x14103bb00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve

// @f4 0x14103bb60  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert {
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155

class Actor;

// BSTTuple<Actor *,float>  // src: PDB 1.10.155
struct BSTTupleActorFloat
{
    Actor* First;
    float Second;
};

struct ScrapHeap;

extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator) : pAllocator(allocator), vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable) {}
};

// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTTupleActorFloatArray : BSScrapArrayAllocator, BSTArrayBase
{
    bool BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert(unsigned int aiIndex, const BSTTupleActorFloat& aValue);
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor& arFunctor,
                              void* pBuffer, unsigned int uiAllocSize, unsigned int aiIndex,
                              unsigned int uiElementSize);

bool BSTTupleActorFloatArray::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert(unsigned int aiIndex, const BSTTupleActorFloat& aValue)
{
    unsigned int uiAllocSize = this->capacity;
    void* pBuffer = this->data;
    ScrapAllocatorFunctor arFunctor(this);
    bool result = BSTArrayBase_InsertUninitialized(this, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                                pBuffer, uiAllocSize, aiIndex, 0x10u);
    if (result)
    {
        BSTTupleActorFloat* slot = (BSTTupleActorFloat*)this->data + aiIndex;
        if (slot != nullptr)
        {
            slot->First = aValue.First;
            slot->Second = aValue.Second;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert

// @f4 0x14103bbe0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InsertUninitialized {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InsertUninitialized(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x14103bc20  game/ai/combat/CombatBlackboard.inl:488
void CombatBlackboardUtilities_LoadObject_Actor(void *first, void *second);

void CombatBlackboardMember_LoadObject_Actor(void *, void *first, void *second) {
  CombatBlackboardUtilities_LoadObject_Actor(first, second);
}

// @f4 0x14103bc30  game/ai/combat/CombatBlackboard.inl:470
struct CombatBlackboardActorSet;

struct CombatBlackboardSetMember {
	void* vtable;
	CombatBlackboardActorSet* set;
};

extern void BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(void* set, void* handleRef);

// Forwards the handle to the other member's actor set.
void CombatBlackboardMember_MergeObjects_Actor(CombatBlackboardSetMember* self, uint64_t value, CombatBlackboardSetMember* other)
{
	uint64_t handle = value;
	uint64_t* valuePtr = &handle;
	BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(&other->set, &valuePtr);
}

// @f4 0x14103bc60  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_MoveItems {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatMemberArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(CombatMember) */);
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_MoveItems

// @f4 0x14103bc90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_MoveItems {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatSearchLocationArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_MoveItems

// @f4 0x14103bcc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_MoveItems {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatTargetArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 208  /* sizeof(CombatTarget) */);
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_MoveItems

// @f4 0x14103bcf0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor()
{
}

// @f4 0x14103bd00  bscore/BSTObjectArena.h:66
// BSTObjectArena_PageEnd_BSTTuple3: returns address 0x600 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BSTObjectArena_PageEnd_BSTTuple3(void* self) { return (char*)self + 0x600; }

// @f4 0x14103bd10  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_Actor(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x14103bd20  bscore/BSTObjectArena.h:68
// BSTObjectArena_PageEndT_BSTTuple3: returns address 0x600 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BSTObjectArena_PageEndT_BSTTuple3(void* self) { return (char*)self + 0x600; }

// @f4 0x14103bd30  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_Actor(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x14103c0a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* next;
};

struct Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* table, Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* source);

void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* entries = (Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor

// @f4 0x14103c1f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_RemoveFast {
extern "C" long _InterlockedDecrement(long volatile* value);



class CombatObject : public NiRefObject {};
class CombatCluster : public CombatObject {};

class CombatMember : public CombatActor {
    NiPointer<CombatCluster> spCluster;
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatMember, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14103c1f0
void BSTArray<CombatMember, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef CombatMember Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14103c2a0  bscore/BSTArray.inl:1146
void BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 48);
    array->elements.size -= count;
}

// @f4 0x14103c300  bscore/BSTArray.inl:1146
void BSTArray_CombatTarget_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 208);
    array->elements.size -= count;
}

// @f4 0x14103c360  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple3 {
struct Block {
    uint64_t raw[0x600 / 8];
    Block* next;
};

struct BlockQueue {
    uint64_t unk00;
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    uint64_t unk28;
    Block* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_BSTTuple3(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_RemoveHeadPage_BSTTuple3(bool abFreeMemory) {
    Block* blk = head;
    Block* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple3

// @f4 0x14103c3e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CombatMember {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_CombatMember(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CombatMember

// @f4 0x14103c460  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSTTuple3 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x600];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSTTuple3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x600) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x608);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0xc;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTTuple3

// @f4 0x14103c4f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CombatMember {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_CombatMember(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CombatMember

// @f4 0x14103c580  game/ai/combat/CombatBlackboard.inl:479

// Saves each element of the set.  src: traced callee
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_39929875(void* set, void* context);


// A blackboard member that serialises a set.  src: PC_PDB_2019 0x14103c580
class CombatBlackboardMember : public CombatBlackboardMemberBase {
public:
    virtual void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, void* apObject) const;
};

// Writes the element count and then each element through the functor.
void CombatBlackboardMember::SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, void* apObject) const
{
    BGSSaveGameBuffer* pBuffer = apSaveGameBuffer;
    unsigned int size = apObject
        ? (*(unsigned int*)((char*)apObject + 0xc) - *(unsigned int*)((char*)apObject + 0x10))
        : 0;
    apSaveGameBuffer->SaveVariableSizedValue(size);

    BGSSaveGameBuffer** ppBuffer = &pBuffer;
    BGSSaveGameBuffer*** pppBuffer = &ppBuffer;
    BSTScatterTableBase_ForEachImpl_lambda_39929875((char*)apObject + 8, &pppBuffer);
}

// @f4 0x14103c5e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_float_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_float_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_float_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_SetAllocSize

// @f4 0x14103c620  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14103c660  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 48);
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14103c6a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 208);
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14103c6f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2 {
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
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2

// @f4 0x14103c880  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2

// @f4 0x14103c910  game/ai/combat/CombatGroup.h:180
namespace ns_CombatMember_SetCluster {
struct CombatCluster
{
    virtual void vf0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount; // +0x8
};

struct CombatMember
{
    uint8_t pad0[0xc];
    uint32_t flags; // +0xc
    CombatCluster* spCluster; // +0x10
    unsigned char SetCluster(CombatCluster* apCluster, bool abActiveCluster);
};

unsigned char CombatMember::SetCluster(CombatCluster* apCluster, bool abActiveCluster)
{
    CombatCluster* oldCluster = spCluster;
    if (oldCluster != apCluster)
    {
        if (apCluster != nullptr)
            _InterlockedIncrement((long*)&apCluster->m_uiRefCount);
        spCluster = apCluster;
        if (oldCluster != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement((long*)&oldCluster->m_uiRefCount);
            if (newRefCount == 0)
                oldCluster->DeleteThis();
        }
    }
    bool bActive = spCluster != nullptr && abActiveCluster != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (bActive)
        flags |= 0x10000;
    else
        flags &= ~0x10000u;
    return bActive;
}
}   // namespace ns_CombatMember_SetCluster

// @f4 0x14103cbb0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize {
struct Position
{
    float x;
    float y;
    float z;
};

struct PositionArray
{
    Position* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize(uint32_t requested);
};

bool BSTArrayHeapAllocator_Allocate(PositionArray* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PositionArray* array, uint32_t capacity, uint32_t count, uint32_t first, uint32_t skipped, uint32_t entrySize);
void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(PositionArray* array, uint32_t first, uint32_t count);

bool PositionArray::BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool resized = true;
    if (!aiNewSize)
    {
        Clear();
    }
    else if (aiNewSize == count)
    {
        resized = true;
    }
    else if (aiNewSize > capacity)
    {
        resized = capacity == 0
            ? BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Position))
            : BSTArrayHeapAllocator_Reallocate(this, aiNewSize, count, 0, 0, sizeof(Position));
        if (resized)
            BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(this, count, aiNewSize - count);
    }
    else if (aiNewSize >= count)
    {
        BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(this, count, aiNewSize - count);
    }

    if (resized)
        count = aiNewSize;
    return resized;
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cc50  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);



// src: PC_PDB_2019 (class name)
class CombatCluster : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x14103cc50
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatCluster> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cd80  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize {
// A refcounted payload held by one combat member.  // src: PDB 1.10.155
struct CombatCluster
{
    virtual void OnZeroRefs() = 0;  // src: PDB 1.10.155
    virtual void Release() = 0;     // src: PDB 1.10.155
    long m_uiRefCount;
};

// CombatMember  // src: PDB 1.10.155
struct CombatMember
{
    unsigned __int64 field0;
    unsigned __int64 field8;
    CombatCluster* object;
};

// BSTArray<CombatMember,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
    bool BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize);
};

extern "C" bool BSTArrayHeapAllocator_Allocate(CombatMemberArray* array, unsigned int count, unsigned int itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(CombatMemberArray* array, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
extern "C" void BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(CombatMemberArray* array, unsigned int index, unsigned int count);
extern "C" void BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems(CombatMemberArray* array, unsigned int index, unsigned int count);

// BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
bool CombatMemberArray::BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize)
{
    CombatMemberArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                CombatCluster** slot = &((CombatMember*)array->data)->object;
                __int64 remaining = existingSize;
                do
                {
                    CombatCluster* object = *slot;
                    if (object != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&object->m_uiRefCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    slot += 3;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = BSTArrayHeapAllocator_Allocate(array, aiNewSize, capacity + 0x18);
                else
                    allocated = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, current, 0, 0, 0x18);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(array, current, aiNewSize - current);
            }
            else
            {
                if (aiNewSize < current)
                    BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems(array, aiNewSize, current - aiNewSize);
                else
                    BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize

// @f4 0x14103ce70  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetSize {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_CombatSearchLocation(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatSearchLocationArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 48  /* sizeof(CombatSearchLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 48  /* sizeof(CombatSearchLocation) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_CombatSearchLocation(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_CombatSearchLocation(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cf10  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize {
// An array of 0xD0-byte elements: the heap block followed by the element count.
struct UnkD0Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems(UnkD0Array* array, uint32_t index, uint32_t count);

// Sets the element count, growing the block and initializing the new elements when needed.
bool BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize(UnkD0Array* array, uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        result = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 0xD0);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 0xD0);
        }
        if (result) {
            BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems(array, array->base.size, aiNewSize - array->base.size);
        }
    } else if (aiNewSize >= array->base.size) {
        BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems(array, array->base.size, aiNewSize - array->base.size);
    }
    if (result) {
        array->base.size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cff0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Swap {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void BSTArrayInternal_SwapElements(Record* first, Record* second, Record* result, uint64_t size);

void BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Swap(RecordArray* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record result;
    BSTArrayInternal_SwapElements(object->elements + aiIndex1, object->elements + aiIndex2, &result, sizeof(Record));
}
}   // namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Swap

// @f4 0x14103d030  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BGSWorldLocation_32_Swap {
struct Record
{
    uint8_t unknown000[0x20];
};

void BSTArrayInternal_SwapElements(void* object, void* source, Record* record, uint32_t size);

void BSTArrayInternal_SwapItems_BSTTuple_float_BGSWorldLocation_32_Swap(void* apItem1, void* apItem2)
{
    Record tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BGSWorldLocation_32_Swap

// @f4 0x14103d050  game/ai/combat/CombatGroup.cpp:3726
namespace ns_CombatStrengthActorData_UpdateCombatStrength {
template <class T>
class BSScrapArray {
public:
    void* m_allocator;
    T* m_data;
    unsigned int m_pad10;
    unsigned int m_allocSize;
    unsigned int m_size;
    unsigned int m_pad1c;

    const T* begin() const { const T* p = 0; if (m_size) p = m_data; return p; }
    const T* end() const { const T* p = 0; if (m_size) p = m_data + m_size; return p; }
};


class CombatActor {
public:
    int m_pad0;
    float m_fDPS;
    float m_fStrength;
    unsigned int m_flags;

    void SetFlag(unsigned int flag, bool set) {
        if (set) m_flags |= flag;
        else m_flags &= ~flag;
    }
};

struct CombatStrengthActorData {
    CombatActor* pCombatActor;
    Actor* pActor;
    float fHealth;

    bool UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth, bool abQueueUpdate) const;
};

// src: PC_PDB_2019 0x14103d050
bool CombatStrengthActorData::UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth, bool abQueueUpdate) const
{
    pCombatActor->SetFlag(1, abQueueUpdate && !(pCombatActor->m_fDPS < 0.0f));

    if ((pCombatActor->m_flags & 1) == 0) {
        pCombatActor->m_fDPS = 0.0f;
        const CombatStrengthActorData* it = arTargetArray.begin();
        const CombatStrengthActorData* end = arTargetArray.end();
        for (; it != end; ++it) {
            float fDamage = pActor->GetDamagePerSecond(it->pActor) * it->fHealth;
            pCombatActor->m_fDPS += fDamage;
        }
        pCombatActor->m_fDPS /= afTotalHealth;
        pCombatActor->m_fStrength = pCombatActor->m_fDPS * fHealth;
    }

    return (pCombatActor->m_flags & 1) != 0;
}
}   // namespace ns_CombatStrengthActorData_UpdateCombatStrength

// @f4 0x14103d260  bscore/BSTObjectArena.h:555
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary600(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x600) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x600);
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

// @f4 0x14103d2d0  bscore/BSTObjectArena.h:555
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

    CursorPair BSTObjectArena_begin_Actor();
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

CursorPair CursorRange::BSTObjectArena_begin_Actor() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}

// @f4 0x142ab8d00  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup);
}

// @f4 0x142ab8d30  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatGroup()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab8d40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup

// @f4 0x142ab8d50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup

// @f4 0x142ab8d60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup

// @f4 0x142ab8d70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup

// @f4 0x142ab8d80  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;

void init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup() {
    const uint32_t nextId = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatActorKilledEvent_uiEventID = nextId;
    CombatEvent_GenerateEventID_uiEventTypeCounter = nextId + 1;
}
}   // namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup

// @f4 0x142ab8da0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatGroupMergedEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatGroupMergedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID

// @f4 0x142ab8dc0  game/ai/combat/CombatGroup.cpp:189
extern char str_CombatGroupMemberKilledSet;

extern KeyObject CombatGroupMemberKilledSetKey;
extern char CombatBlackboardKey_vftable_Actor;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatGroupMemberKilledSetKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatGroupMemberKilledSetKey() {
    CombatBlackboardMemberBase_ctor(&CombatGroupMemberKilledSetKey, &str_CombatGroupMemberKilledSet);
    CombatGroupMemberKilledSetKey.vtable = &CombatBlackboardKey_vftable_Actor;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatGroupMemberKilledSetKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatGroupMemberKilledSetKey);
}

// @f4 0x142ab8e40  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_15_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_15_CombatGroup()
{
    DEG_15_CombatGroup = DEG_1_CombatGroup * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatGroup

// @f4 0x142ab8e60  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_180_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_180_CombatGroup()
{
    DEG_180_CombatGroup = DEG_1_CombatGroup * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatGroup

// @f4 0x142ab8e80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatGroup {
extern float DEG_TO_RAD_CombatGroup;
extern float DEG_1_CombatGroup;

void init_DEG_1_CombatGroup()
{
    DEG_1_CombatGroup = DEG_TO_RAD_CombatGroup;
}
}   // namespace ns_init_DEG_1_CombatGroup

// @f4 0x142ab8ea0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_360_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_360_CombatGroup()
{
    DEG_360_CombatGroup = DEG_1_CombatGroup * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatGroup

// @f4 0x142ab8ec0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatGroup[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatGroup, 0);
}

// @f4 0x142ab8ed0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatGroup {
extern float fHk2BSScaleSC_CombatGroup;
extern float fBS2HkScaleSC_CombatGroup;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatGroup()
{
    fBS2HkScaleSC_CombatGroup = 1.0f / fHk2BSScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatGroup

// @f4 0x142ab8ef0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup {
extern float DEG_15_CombatGroup;
extern float fMaxAngleToConsiderForwardC_CombatGroup;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup()
{
    fMaxAngleToConsiderForwardC_CombatGroup = DEG_15_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup

// @f4 0x142ab8f10  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_CombatGroup;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup = DEG_15_CombatGroup;
}

// @f4 0x142ab8f30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatGroup {
extern float DEG_1_CombatGroup;
extern float fSmallAngleS_CombatGroup;

void init_Movement_Constants_fSmallAngleS_CombatGroup()
{
    fSmallAngleS_CombatGroup = DEG_1_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatGroup

// @f4 0x142ab8f50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatGroup {
extern float DEG_1_CombatGroup;
extern float fSmallAngleSpeedS_CombatGroup;

void init_Movement_Constants_fSmallAngleSpeedS_CombatGroup()
{
    fSmallAngleSpeedS_CombatGroup = DEG_1_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatGroup

// @f4 0x142ab8f70  game/ai/combat/CombatGroup.cpp:203
namespace ns_init_registerCombatCluster {
struct CombatClusterRegistration;

extern CombatClusterRegistration registerCombatCluster;
void atexit_registerCombatCluster();

void AutoRegisterCombatObject_CombatCluster_ctor(CombatClusterRegistration* registration);
int atexit_atonexit(void (*cleanup)());

void init_registerCombatCluster()
{
    AutoRegisterCombatObject_CombatCluster_ctor(&registerCombatCluster);
    atexit_atonexit(&atexit_registerCombatCluster);
}
}   // namespace ns_init_registerCombatCluster

// @f4 0x142ab8f90  game/ai/combat/CombatGroup.cpp:201
namespace ns_init_usCombatClusterShapeIDConst {
extern unsigned short usCombatClusterShapeIDConst;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCombatClusterShapeIDConst()
{
    usCombatClusterShapeIDConst = CombatObjectBase_GenerateClassType("Combat Cluster Shape");
}
}   // namespace ns_init_usCombatClusterShapeIDConst

// @f4 0x142ab8fb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatGroup {
extern float fBS2HkScaleSC_CombatGroup;
extern float vBS2HkScaleSC_CombatGroup;
extern float vBS2HkScaleSC_m128_f32_1_CombatGroup;
extern float vBS2HkScaleSC_m128_f32_2_CombatGroup;

void init_bhkConvert_vBS2HkScaleSC_CombatGroup()
{
	vBS2HkScaleSC_CombatGroup = fBS2HkScaleSC_CombatGroup;
	vBS2HkScaleSC_m128_f32_1_CombatGroup = fBS2HkScaleSC_CombatGroup;
	vBS2HkScaleSC_m128_f32_2_CombatGroup = fBS2HkScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatGroup

// @f4 0x142ab8fe0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatGroup {
extern float fHk2BSScaleSC_CombatGroup;
extern float vHk2BSScaleSC_CombatGroup;
extern float vHk2BSScaleSC_m128_f32_1_CombatGroup;
extern float vHk2BSScaleSC_m128_f32_2_CombatGroup;

void init_bhkConvert_vHk2BSScaleSC_CombatGroup()
{
	vHk2BSScaleSC_CombatGroup = fHk2BSScaleSC_CombatGroup;
	vHk2BSScaleSC_m128_f32_1_CombatGroup = fHk2BSScaleSC_CombatGroup;
	vHk2BSScaleSC_m128_f32_2_CombatGroup = fHk2BSScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatGroup

// @f4 0x142bea450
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

// @f4 0x142bea4b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup()
{
}

// @f4 0x142bea4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup

// @f4 0x142bea4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup

// @f4 0x142bea4e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup

// @f4 0x142bea4f0
namespace ns_atexit_CombatGroupMemberKilledSetKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatGroupMemberKilledSetKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatGroupMemberKilledSetKey() { CombatBlackboardMemberBase_dtor(&CombatGroupMemberKilledSetKey); }
}   // namespace ns_atexit_CombatGroupMemberKilledSetKey

// @f4 0x142bea500
namespace ns_atexit_registerCombatCluster {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCluster;

void atexit_registerCombatCluster()
{
    registerCombatCluster = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCluster
