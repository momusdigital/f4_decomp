// Functions of shared/ai/BGSPackageProcedureSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "shared/FactoryMapEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/IBSTCreator.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IProcedureTreeItem.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SourceStruct.h"
#include "BSFixedString.h"
#include "shared/FactoryManager.h"
#include "shared/FixedString.h"
#include "fields/BGSProcedureTreeOneChildExecState.h"
#include "types/BGSProcedureDoneExecState.h"
#include "shared/ScatterEntry.h"
#include "shared/IAIWorldLocation.h"
#include "types/BGSProcedureHoldPositionExecState.h"

// @f4 0x1406be6b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureTravelExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be6d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureTreeProcedure_IProcedureTreeItem_Destroy(void*, IProcedureTreeItem* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be6f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureTreeRandom_IProcedureTreeItem_Destroy(void*, IProcedureTreeItem* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be710  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureTreeRandomExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be730  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureTreeSequence_IProcedureTreeItem_Destroy(void*, IProcedureTreeItem* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be750  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureTreeSequenceExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be770  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureTreeSimultaneous(void*, IProcedureTreeItem* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be790  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureTreeSimultaneousExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be7b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeItem_DESTRUCTOR_DECLARED
#define IProcedureTreeItem_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureTreeStacked_IProcedureTreeItem_Destroy(void*, IProcedureTreeItem* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeItem_DESTRUCTOR_DECLARED")

// @f4 0x1406be7d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureTreeStackedExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be7f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureUseIdleMarkerExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be810  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureUseMagicExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be830  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureUseWeaponExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be850  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureWaitExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be870  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedureTreeExecState_DESTRUCTOR_DECLARED
#define IProcedureTreeExecState_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_BGSProcedureWanderExecState(void*, IProcedureTreeExecState* product)
{
    delete product;
}
#pragma pop_macro("IProcedureTreeExecState_DESTRUCTOR_DECLARED")

// @f4 0x1406be890  shared/ai/IProcedureTreeItem.h:78
namespace ns_BGSProcedureTreeExecStateFactory_DestroySafe {
class IProcedureTreeExecState;
extern "C" void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern "C" void* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* self, void* arg);

extern "C" void BGSProcedureTreeExecStateFactory_DestroySafe(IProcedureTreeExecState* apExecState)
{
    if (apExecState == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(apExecState);
    typedef void* (__fastcall *Fn28)(void*);
    void* rbx = reinterpret_cast<Fn28>(vtable[5])(apExecState);
    void* rax = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
    void* obj = BSTFactoryManager_GetFactory_IProcedureTreeExecState(rax, rbx);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[2])(obj, apExecState);
    }
}
}   // namespace ns_BGSProcedureTreeExecStateFactory_DestroySafe

// @f4 0x1406be920  shared/ai/IProcedureTreeItem.h:130
namespace ns_IProcedureTreeItem_GetAllowPreferredSpeed {
class IProcedureTreeItem;

bool IProcedureTreeItem_GetAllowPreferredSpeed(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace ns_IProcedureTreeItem_GetAllowPreferredSpeed

// @f4 0x1406be930  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_IProcedureTreeExecState {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState(void*);

void BSTHashMapBase_GetAt_IProcedureTreeExecState(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_IProcedureTreeExecState

// @f4 0x1406be940  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2

// @f4 0x1406be9a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState {
// BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState(const uint64_t& aKey, uint64_t& aValue) const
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IProcedureTreeExecState

// @f4 0x1406bea40  shared/ai/IProcedureTreeItem.h:125
namespace ns_IProcedureTreeItem_GetCombatProcedure {
class IProcedureTreeItem;

bool IProcedureTreeItem_GetCombatProcedure(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace ns_IProcedureTreeItem_GetCombatProcedure

// @f4 0x1406bea50  shared/ai/BGSProcedureDialogue.h:85
namespace ns_BGSProcedureDialogueExecState_GetDialogueTopicSelection {
class BGSTopicSubtypeUnion;
struct BGSProcedureDialogueExecState {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t hTargetActor;
    uint8_t unk14;
};

void* BGSProcedureDialogueExecState_GetDialogueTopicSelection(BGSProcedureDialogueExecState* self) {
    return &self->unk14;
}
}   // namespace ns_BGSProcedureDialogueExecState_GetDialogueTopicSelection

// @f4 0x1406bea60  shared/ai/BGSProcedureTree.h:264
namespace ns_BGSProcedureTreeOneChildExecState_GetDialogueTopicSelection {
class BGSTopicSubtypeUnion;
// Hands out a value.  src: reasoned name
struct IProcedureTreeExecState {
    virtual void Unknown00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void* Get() = 0;  // vtable +0x18
};

// An object with an optional part at +0x8.  src: reasoned name
struct BGSProcedureTreeOneChildExecState {
    char unknown000[0x8];
    IProcedureTreeExecState* part;

    void* BGSProcedureTreeOneChildExecState_GetDialogueTopicSelection();
};

// The part's value, or null when there is no part.
void* BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_GetDialogueTopicSelection()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_GetDialogueTopicSelection

// @f4 0x1406bea80  shared/ai/BGSProcedureTree.h:457
namespace ns_BGSProcedureTreeSimultaneousExecState_GetDialogueTopicSelection {
class BGSTopicSubtypeUnion;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

struct ChildInfo
{
    void* pUnknown00;
    IProcedureTreeExecState* spState;
};

// src: PC_PDB_2019 0x1406bea80
// children array: pointer, capacity, size
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState
{
public:
    ChildInfo* pChildren;
    unsigned int uiCapacity;
    unsigned int uiUnknown14;
    unsigned int uiSize;
    bool empty() const { return uiSize == 0; }
    ChildInfo* begin() const { return empty() ? 0 : pChildren; }
    ChildInfo* end() const { return empty() ? 0 : pChildren + uiSize; }
    virtual const BGSTopicSubtypeUnion* GetDialogueTopicSelection() const;
};

const BGSTopicSubtypeUnion* BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection() const
{
    const BGSTopicSubtypeUnion* r = 0;
    for (ChildInfo* it = begin(), *e = end(); it != e; ++it) {
        if (it->spState) {
            r = it->spState->GetDialogueTopicSelection();
            if (r) break;
        }
    }
    return r;
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_GetDialogueTopicSelection

// @f4 0x1406beae0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_IProcedureTreeExecState {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x1800];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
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

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_IProcedureTreeExecState

// @f4 0x1406beb70  shared/ai/BGSProcedureTree.h:175
namespace ns_BGSProcedureTreeBranch_GetFlagOverrides {
class BGSProcedureTreeBranch;

int BGSProcedureTreeBranch_GetFlagOverrides(const BGSProcedureTreeBranch*)
{
    return 0;
}
}   // namespace ns_BGSProcedureTreeBranch_GetFlagOverrides

// @f4 0x1406beb80  shared/ai/BGSProcedureTree.h:357
namespace ns_BGSProcedureTreeSimultaneous_GetFlagOverrides {
class BGSPackageFlagOverrides;
struct BGSProcedureTreeSimultaneous {
    uint64_t unk00;
    uint64_t Condition;
    uint64_t ChildrenA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    BGSPackageFlagOverrides* pFlagOverrides;
};

const BGSPackageFlagOverrides* BGSProcedureTreeSimultaneous_GetFlagOverrides(const BGSProcedureTreeSimultaneous* self) {
    return self->pFlagOverrides;
}
}   // namespace ns_BGSProcedureTreeSimultaneous_GetFlagOverrides

// @f4 0x1406beb90  shared/ai/BGSProcedureHoldPosition.h:84

const IAIWorldLocation* BGSProcedureHoldPositionExecState_GetHoldPositionLocation(const BGSProcedureHoldPositionExecState* self) {
    return self->pHoldLocation;
}

// @f4 0x1406beba0  shared/ai/BGSProcedureTree.h:266
namespace ns_BGSProcedureTreeOneChildExecState_GetHoldPositionLocation {
class IAIWorldLocation;
// Hands out a value.  src: reasoned name
struct IProcedureTreeExecState {
    virtual void Unknown00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void* Get() = 0;  // vtable +0x20
};

// An object with an optional part at +0x8.  src: reasoned name
struct BGSProcedureTreeOneChildExecState {
    char unknown000[0x8];
    IProcedureTreeExecState* part;

    void* BGSProcedureTreeOneChildExecState_GetHoldPositionLocation();
};

// The part's value, or null when there is no part.
void* BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_GetHoldPositionLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_GetHoldPositionLocation

// @f4 0x1406bebc0  shared/ai/BGSProcedureTree.h:473
namespace ns_BGSProcedureTreeSimultaneousExecState_GetHoldPositionLocation {
class IProcedureTreeExecState  // src: RTTI
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual IProcedureTreeExecState* GetHoldPositionLocation();
};

struct ChildState
{
    void* unk00;
    IProcedureTreeExecState* state;
};

struct ChildStateArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ChildState* begin() { return size == 0 ? 0 : static_cast<ChildState*>(data); }
    ChildState* end() { return size == 0 ? 0 : static_cast<ChildState*>(data) + size; }

};

class BGSProcedureTreeSimultaneousExecState  // src: RTTI
{
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();

    ChildStateArray children;

    IProcedureTreeExecState* GetHoldPositionLocation();
};

IProcedureTreeExecState* BGSProcedureTreeSimultaneousExecState::GetHoldPositionLocation()
{
    IProcedureTreeExecState* result = 0;
    for (ChildState& child : children)
    {
        if (child.state)
        {
            result = child.state->GetHoldPositionLocation();
            if (result)
                break;
        }
    }
    return result;
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_GetHoldPositionLocation

// @f4 0x1406bec20  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_IAIWorldLocation {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_IAIWorldLocation(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IAIWorldLocation

// @f4 0x1406bec80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_IProcedureTreeExecState {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_IProcedureTreeExecState(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IProcedureTreeExecState

// @f4 0x1406bece0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_IProcedureTreeItem {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_IProcedureTreeItem(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IProcedureTreeItem

// @f4 0x1406bed40  shared/ai/IProcedureTreeItem.h:124
namespace ns_IProcedureTreeItem_GetSuccessCompletesPackage {
class IProcedureTreeItem;

bool IProcedureTreeItem_GetSuccessCompletesPackage(const IProcedureTreeItem*)
{
    return false;
}
}   // namespace ns_IProcedureTreeItem_GetSuccessCompletesPackage

// @f4 0x1406bed50  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_IAIWorldLocation(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1406bed70  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1406bed90  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1406bedb0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_IProcedureTreeItem(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1406bedd0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_IProcedureTreeExecState(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1406bede0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_IProcedureTreeItem(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1406bedf0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_InitSDM

// @f4 0x1406bee00  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_InitSDM

// @f4 0x1406bee10  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_InitSDM

// @f4 0x1406bee20  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_InitSDM

// @f4 0x1406bee30  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureAcquireExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureAcquireExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureAcquireExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureAcquireExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureAcquireExecState

// @f4 0x1406bee40  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureActivateExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureActivateExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureActivateExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureActivateExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureActivateExecState

// @f4 0x1406bee50  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureDialogueActivateExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureDialogueActivateExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureDialogueActivateExecState

// @f4 0x1406bee60  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureDialogueExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureDialogueExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureDialogueExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureDialogueExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureDialogueExecState

// @f4 0x1406bee70  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bee80  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bee90  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureEscortExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureEscortExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureEscortExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureEscortExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureEscortExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406beea0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406beeb0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406beec0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureFlightGrabExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureFlightGrabExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureFlightGrabExecState

// @f4 0x1406beed0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureFollowExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureFollowExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406beee0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406beef0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureHeadtrackExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureHeadtrackExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureHeadtrackExecState

// @f4 0x1406bef00  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureHoldPositionExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureHoldPositionExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureHoldPositionExecState

// @f4 0x1406bef10  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bef20  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureKeepAnEyeOnExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureKeepAnEyeOnExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureKeepAnEyeOnExecState

// @f4 0x1406bef30  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureLockUnlockExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureLockUnlockExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureLockUnlockExecState

// @f4 0x1406bef40  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bef50  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedurePatrolExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedurePatrolExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedurePatrolExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedurePatrolExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedurePatrolExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bef60  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedurePlayIdleExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedurePlayIdleExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedurePlayIdleExecState

// @f4 0x1406bef70  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bef80  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureSandboxExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureSandboxExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureSandboxExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureSandboxExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureSandboxExecState

// @f4 0x1406bef90  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406befa0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureSitSleepExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureSitSleepExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureSitSleepExecState

// @f4 0x1406befb0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureStayAwayExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureStayAwayExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureStayAwayExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureStayAwayExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureStayAwayExecState

// @f4 0x1406befc0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTravelExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTravelExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406befd0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeProcedure {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureTreeProcedure(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTreeProcedure, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeProcedure

// @f4 0x1406befe0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_InitSDM

// @f4 0x1406beff0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeRandomExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureTreeRandomExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeRandomExecState

// @f4 0x1406bf000  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_InitSDM

// @f4 0x1406bf010  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeSequenceExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureTreeSequenceExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeSequenceExecState

// @f4 0x1406bf020  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_InitSDM

// @f4 0x1406bf030  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeSimultaneousExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureTreeSimultaneousExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureTreeSimultaneousExecState

// @f4 0x1406bf040  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_InitSDM

// @f4 0x1406bf050  shared/ai/BGSTypedItem.h:50
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureTreeStackedExecState(char* rcx)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState, rcx);
}

// @f4 0x1406bf060  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureUseIdleMarkerExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureUseIdleMarkerExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureUseIdleMarkerExecState

// @f4 0x1406bf070  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureUseMagicExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseMagicExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureUseMagicExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureUseMagicExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureUseMagicExecState

// @f4 0x1406bf080  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_InitSDM_BGSProcedureUseWeaponExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_InitSDM_BGSProcedureUseWeaponExecState(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_InitSDM_BGSProcedureUseWeaponExecState

// @f4 0x1406bf090  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bf0a0  shared/ai/BGSTypedItem.h:50
namespace ns_BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_InitSDM {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureWanderExecState[];
void* BSFixedString_operator_assign(void*, void*);

void* BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_InitSDM(char* DataTypeName)
{
    return BSFixedString_operator_assign(BGSTypedItem_TypeName_BGSProcedureWanderExecState, DataTypeName);
}
}   // namespace ns_BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_InitSDM

// @f4 0x1406bf0b0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_IAIWorldLocation(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x1406bf0d0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_IProcedureTreeExecState {
// BSTScatterTableKernel_InitializeTable_IProcedureTreeExecState: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_IProcedureTreeExecState(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_IProcedureTreeExecState(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_IProcedureTreeExecState

// @f4 0x1406bf0f0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_IProcedureTreeItem {
// BSTScatterTableKernel_InitializeTable_IProcedureTreeItem: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_IProcedureTreeItem(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_IProcedureTreeItem(Entry* apTable)
{
    if (apTable) {
        for (uint32_t n = count; n; --n, ++apTable) {
            apTable->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_IProcedureTreeItem

// @f4 0x1406bf110  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IProcedureTreeExecState()
{
}

// @f4 0x1406bf120  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_IProcedureTreeItem()
{
}

// @f4 0x1406bf130  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_IProcedureTreeExecState {
// src: PC_PDB_2019 0x1406bf130
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedureTreeExecState>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedureTreeExecState;
class BSFixedString { const char* m_data; };

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IProcedureTreeExecState;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IProcedureTreeExecState), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_IProcedureTreeExecState;
extern uint32_t BSTSingletonImplicit_local_static_guard_IProcedureTreeExecState;
extern FactoryInstance BSTSingletonImplicit_instance_IProcedureTreeExecState;
void atexit_BSTSingletonImplicit_instance_IProcedureTreeExecState();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IProcedureTreeExecState;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IProcedureTreeExecState, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_IProcedureTreeExecState;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IProcedureTreeExecState & 1))
    {
        BSTSingletonImplicit_local_static_guard_IProcedureTreeExecState |= 1;
        new (&BSTSingletonImplicit_instance_IProcedureTreeExecState) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_IProcedureTreeExecState);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IProcedureTreeExecState = 2;
    }
    return BSTSingletonImplicit_instance_IProcedureTreeExecState;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_IProcedureTreeExecState

// @f4 0x1406bf210  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x1406bf210
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedureTreeItem>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_IProcedureTreeItem;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_IProcedureTreeItem), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_IProcedureTreeItem;
extern uint32_t BSTSingletonImplicit_local_static_guard_IProcedureTreeItem;
extern FactoryInstance BSTSingletonImplicit_instance_IProcedureTreeItem;
void atexit_BSTSingletonImplicit_instance_IProcedureTreeItem();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_IProcedureTreeItem;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_IProcedureTreeItem, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_IProcedureTreeItem;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_IProcedureTreeItem & 1))
    {
        BSTSingletonImplicit_local_static_guard_IProcedureTreeItem |= 1;
        new (&BSTSingletonImplicit_instance_IProcedureTreeItem) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_IProcedureTreeItem);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IProcedureTreeItem = 2;
    }
    return BSTSingletonImplicit_instance_IProcedureTreeItem;
}

// @f4 0x1406bf330  shared/ai/BGSProcedureTree.h:531
// An indexable table: the current index and the element array.
// src: reasoned name
struct Lookup
{
    unsigned char pad00[0x10];
    uint32_t index;    // 0x10
    unsigned char pad14[4];
    uint32_t* items;   // 0x18
};

// Returns the element at the table's current index.
extern "C" uint32_t BGSProcedureTreeRandomExecState_QNodeIndex(Lookup* self)
{
    return self->items[self->index];
}

// @f4 0x1406bf340  shared/ai/BGSProcedureTree.h:295
// Reads the dword the object keeps at offset 0x10; no other part of the type is visible here.
uint32_t BGSProcedureTreeSequenceExecState_QNodeIndex(uint32_t* object)
{
    return object[4];
}

// @f4 0x1406bf350  shared/ai/BGSProcedureTree.h:326
// An object whose word at 0x10 this getter reads; the words below it are not used here.
struct ValueHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t value;   // 0x10
};

// Reads the object's value word.
uint32_t BGSProcedureTreeStackedExecState_QNodeIndex(const ValueHolder* object)
{
    return object->value;
}

// @f4 0x1406bf360  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_IProcedureTreeExecState {
extern void* BSTScatterTableKernel_deadbeef_IProcedureTreeExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437367a0.
void* BSTScatterTableKernel_QTerminatorAddr_IProcedureTreeExecState()
{
    return &BSTScatterTableKernel_deadbeef_IProcedureTreeExecState;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_IProcedureTreeExecState

// @f4 0x1406bf370  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_IProcedureTreeItem {
extern void* BSTScatterTableKernel_deadbeef_IProcedureTreeItem;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437367a4.
void* BSTScatterTableKernel_QTerminatorAddr_IProcedureTreeItem()
{
    return &BSTScatterTableKernel_deadbeef_IProcedureTreeItem;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_IProcedureTreeItem

// @f4 0x1406bf380  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureDialogueExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureDialogueExecState;

class BGSProcedureDialogueExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureDialogueExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureDialogueExecState_IProcedureTreeExecState_QType

// @f4 0x1406bf390  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureDoneExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_QType

// @f4 0x1406bf3a0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureEatExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_QType

// @f4 0x1406bf3b0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureFindExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_QType

// @f4 0x1406bf3c0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureHoldPositionExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;

class BGSProcedureHoldPositionExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureHoldPositionExecState

// @f4 0x1406bf3d0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureKeepAnEyeOnExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState;

class BGSProcedureKeepAnEyeOnExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureKeepAnEyeOnExecState

// @f4 0x1406bf3e0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureSayExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_QType

// @f4 0x1406bf3f0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

class BGSProcedureTreeRandom;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>::QType() const
{
    return BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_QType

// @f4 0x1406bf400  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureTreeRandomExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

class BGSProcedureTreeRandomExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureTreeRandomExecState

// @f4 0x1406bf410  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

class BGSProcedureTreeSequence;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>::QType() const
{
    return BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_QType

// @f4 0x1406bf420  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureTreeSequenceExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

class BGSProcedureTreeSequenceExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureTreeSequenceExecState

// @f4 0x1406bf430  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

class BGSProcedureTreeSimultaneous;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_QType

// @f4 0x1406bf440  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureTreeSimultaneousExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

class BGSProcedureTreeSimultaneousExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureTreeSimultaneousExecState

// @f4 0x1406bf450  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

class BGSProcedureTreeStacked;
class BGSProcedureTreeBranch;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>::QType() const
{
    return BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_QType

// @f4 0x1406bf460  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_QType_BGSProcedureTreeStackedExecState {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

class BGSProcedureTreeStackedExecState;
class BGSProcedureTreeOneChildExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureTreeStackedExecState

// @f4 0x1406bf470  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureWaitExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_QType

// @f4 0x1406bf480  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QTypeS {
extern void* BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1438ccff0.
void* BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QTypeS()
{
    return &BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QTypeS

// @f4 0x1406bf490  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QTypeS {
extern void* BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1438cd008.
void* BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QTypeS()
{
    return &BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QTypeS

// @f4 0x1406bf4a0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QTypeS {
extern void* BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd030.
void* BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QTypeS()
{
    return &BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_QTypeS

// @f4 0x1406bf4b0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QTypeS {
extern void* BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd050.
void* BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QTypeS()
{
    return &BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QTypeS

// @f4 0x1406bf4c0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureAcquireExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_TypeName_BGSProcedureAcquireExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030a8.
void* BGSTypedItem_BGSProcedureAcquireExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_TypeName_BGSProcedureAcquireExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureAcquireExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf4d0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureActivateExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureActivateExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030b8.
void* BGSTypedItem_QTypeS_BGSProcedureActivateExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureActivateExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureActivateExecState

// @f4 0x1406bf4e0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureDialogueActivateExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030d8.
void* BGSTypedItem_QTypeS_BGSProcedureDialogueActivateExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureDialogueActivateExecState

// @f4 0x1406bf4f0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureDialogueExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureDialogueExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030c8.
void* BGSTypedItem_QTypeS_BGSProcedureDialogueExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureDialogueExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureDialogueExecState

// @f4 0x1406bf500  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd120.
void* BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf510  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030e8.
void* BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf520  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureEscortExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_TypeName_BGSProcedureEscortExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a030f8.
void* BGSTypedItem_BGSProcedureEscortExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_TypeName_BGSProcedureEscortExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureEscortExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf530  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03108.
void* BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf540  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03118.
void* BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf550  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureFlightGrabExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03128.
void* BGSTypedItem_QTypeS_BGSProcedureFlightGrabExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureFlightGrabExecState

// @f4 0x1406bf560  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_TypeName_BGSProcedureFollowExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03140.
void* BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_TypeName_BGSProcedureFollowExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureFollowExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf570  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03160.
void* BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf580  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureHeadtrackExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458cd180.
void* BGSTypedItem_QTypeS_BGSProcedureHeadtrackExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureHeadtrackExecState

// @f4 0x1406bf590  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureHoldPositionExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03170.
void* BGSTypedItem_QTypeS_BGSProcedureHoldPositionExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureHoldPositionExecState

// @f4 0x1406bf5a0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_QTypeS {
extern void* BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03180.
void* BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_QTypeS()
{
    return &BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf5b0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureKeepAnEyeOnExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a03190.
void* BGSTypedItem_QTypeS_BGSProcedureKeepAnEyeOnExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureKeepAnEyeOnExecState

// @f4 0x1406bf5c0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureLockUnlockExecState {
extern void* BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a031a8.
void* BGSTypedItem_QTypeS_BGSProcedureLockUnlockExecState()
{
    return &BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureLockUnlockExecState

// @f4 0x1406bf5d0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName[];

void* BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf5e0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedurePatrolExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedurePatrolExecState[];

void* BGSTypedItem_BGSProcedurePatrolExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_TypeName_BGSProcedurePatrolExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedurePatrolExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf5f0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedurePlayIdleExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState[];

void* BGSTypedItem_QTypeS_BGSProcedurePlayIdleExecState()
{
    return BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedurePlayIdleExecState

// @f4 0x1406bf600  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];

void* BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf610  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureSandboxExecState[];

void* BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf620  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName[];

void* BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf630  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureSitSleepExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureSitSleepExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureSitSleepExecState

// @f4 0x1406bf640  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureStayAwayExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureStayAwayExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureStayAwayExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureStayAwayExecState

// @f4 0x1406bf650  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTravelExecState[];

void* BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_TypeName_BGSProcedureTravelExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTravelExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf660  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeProcedure {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];

void* BGSTypedItem_QTypeS_BGSProcedureTreeProcedure()
{
    return BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeProcedure

// @f4 0x1406bf670  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];

void* BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_QTypeS()
{
    return BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_QTypeS

// @f4 0x1406bf680  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeRandomExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureTreeRandomExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeRandomExecState

// @f4 0x1406bf690  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];

void* BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_QTypeS()
{
    return BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_QTypeS

// @f4 0x1406bf6a0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeSequenceExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureTreeSequenceExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeSequenceExecState

// @f4 0x1406bf6b0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];

void* BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_QTypeS()
{
    return BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
}
}   // namespace ns_BGSTypedItem_BGSProcedureTreeSimultaneous_BGSProcedureTreeBranch_QTypeS

// @f4 0x1406bf6c0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeSimultaneousExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureTreeSimultaneousExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeSimultaneousExecState

// @f4 0x1406bf6d0  shared/ai/BGSTypedItem.h:47
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];

void* BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_QTypeS()
{
    return BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
}

// @f4 0x1406bf6e0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeStackedExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureTreeStackedExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureTreeStackedExecState

// @f4 0x1406bf6f0  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureUseIdleMarkerExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureUseIdleMarkerExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureUseIdleMarkerExecState

// @f4 0x1406bf700  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureUseMagicExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseMagicExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureUseMagicExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureUseMagicExecState

// @f4 0x1406bf710  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_QTypeS_BGSProcedureUseWeaponExecState {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState[];

void* BGSTypedItem_QTypeS_BGSProcedureUseWeaponExecState()
{
    return BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;
}
}   // namespace ns_BGSTypedItem_QTypeS_BGSProcedureUseWeaponExecState

// @f4 0x1406bf720  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName[];

void* BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf730  shared/ai/BGSTypedItem.h:47
namespace ns_BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_QTypeS {
// src: reasoned name

extern unsigned char BGSTypedItem_TypeName_BGSProcedureWanderExecState[];

void* BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_QTypeS()
{
    return BGSTypedItem_TypeName_BGSProcedureWanderExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureWanderExecState_IProcedureTreeExecState_QTypeS

// @f4 0x1406bf740  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_IProcedureTreeExecState {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_IProcedureTreeExecState(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_IProcedureTreeExecState

// @f4 0x1406bf750  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_IProcedureTreeItem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_IProcedureTreeItem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_IProcedureTreeItem

// @f4 0x1406bf760  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_IProcedureTreeExecState {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_IProcedureTreeExecState(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_IProcedureTreeExecState

// @f4 0x1406bf770  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_IProcedureTreeItem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_IProcedureTreeItem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_IProcedureTreeItem

// @f4 0x1406bf780  shared/ai/BGSProcedure.h:377

// Does nothing in this class.
void BGSProcedureDoneExecState::RecycleChildren()
{
}

// @f4 0x1406bf790  shared/ai/BGSProcedureTree.h:244
namespace ns_BGSProcedureTreeOneChildExecState_RecycleChildren {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
uint64_t BSTFactoryManager_GetFactory_IProcedureTreeExecState(uint64_t, uint64_t);

void BGSProcedureTreeOneChildExecState_RecycleChildren(int64_t self)

{

  int64_t *pChildState2;

  uint64_t value2;

  uint64_t iProcedureTreeExecState;

  int64_t *iProcedureTreeExecState2;

  pChildState2 = *(int64_t * *)&((fields::BGSProcedureTreeOneChildExecState *)self)->pChildState;

  if (pChildState2 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback1*>((*pChildState2 + 0x28)))((uint64_t)(pChildState2));

    iProcedureTreeExecState = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

    iProcedureTreeExecState2 = (int64_t *)BSTFactoryManager_GetFactory_IProcedureTreeExecState((uint64_t)(iProcedureTreeExecState),(uint64_t)(value2));

    if (iProcedureTreeExecState2 != (int64_t *)0x0) {

      (*reinterpret_cast<const StoredCallback2*>((*iProcedureTreeExecState2 + 0x10)))((uint64_t)(iProcedureTreeExecState2), (uint64_t)(pChildState2));

    }

    *(uint64_t *)&((fields::BGSProcedureTreeOneChildExecState *)self)->pChildState = 0;

    return;

  }

  *(uint64_t *)&((fields::BGSProcedureTreeOneChildExecState *)self)->pChildState = 0;

  return;

}
}   // namespace ns_BGSProcedureTreeOneChildExecState_RecycleChildren

// @f4 0x1406bf810  shared/ai/BGSProcedureTree.h:446
namespace ns_BGSProcedureTreeSimultaneousExecState_RecycleChildren {

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    virtual void CopyFrom(const IProcedureTreeExecState* other);
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Clear();
    virtual const BSFixedString& GetName() const;
};

struct IBSTCreator_IProcedureTreeExecState {
    virtual ~IBSTCreator_IProcedureTreeExecState();
    virtual IProcedureTreeExecState* Create() const;
    virtual void Destroy(const IProcedureTreeExecState* object) const;
};


extern FactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern IBSTCreator_IProcedureTreeExecState* BSTFactoryManager_GetFactory_IProcedureTreeExecState(FactoryManager* manager, const BSFixedString& key);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* ptr) : ptr(ptr) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        T* ptr;
    };

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    void Release() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    struct ChildInfo {
        uint64_t unk00;
        IProcedureTreeExecState* execState;
    };

    // src: PC_PDB_2019 0x1406bf810
    virtual void RecycleChildren();

    BSTArray<ChildInfo, BSTArrayHeapAllocator> ChildInfoA;
};

// src: PC_PDB_2019 0x1406bf810
void BGSProcedureTreeSimultaneousExecState::RecycleChildren()
{
    for (ChildInfo& child : ChildInfoA) {
        IProcedureTreeExecState* state = child.execState;
        if (state) {
            const BSFixedString& name = state->GetName();
            IBSTCreator_IProcedureTreeExecState* creator = BSTFactoryManager_GetFactory_IProcedureTreeExecState(&BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), name);
            if (creator) {
                creator->Destroy(state);
            }
        }
        child.execState = 0;
    }
    ChildInfoA.Release();
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_RecycleChildren

// @f4 0x1406bf8e0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IAIWorldLocation {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IAIWorldLocation(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IAIWorldLocation(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IAIWorldLocation

// @f4 0x1406bf900  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IProcedureTreeExecState {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IProcedureTreeExecState(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_IProcedureTreeExecState(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IProcedureTreeExecState(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_IProcedureTreeExecState(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IProcedureTreeExecState

// @f4 0x1406bf920  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IProcedureTreeItem {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IProcedureTreeItem(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_IProcedureTreeItem(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IProcedureTreeItem(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_IProcedureTreeItem(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IProcedureTreeItem

// @f4 0x1406bf980  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IAIWorldLocation {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IAIWorldLocation(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x198);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x10;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x198) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4(self, *reinterpret_cast<void**>(base + 0x198), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IAIWorldLocation

// @f4 0x1406bfa30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IProcedureTreeExecState {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IProcedureTreeExecState(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IProcedureTreeExecState

// @f4 0x1406bfae0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IProcedureTreeItem {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IProcedureTreeItem(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IProcedureTreeItem

// @f4 0x1406bfbc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_IAIWorldLocation(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IAIWorldLocation(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4

// @f4 0x1406bfd10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_IProcedureTreeExecState(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IProcedureTreeExecState(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5

// @f4 0x1406bfe60  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_IProcedureTreeItem(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IProcedureTreeItem(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6

// @f4 0x1406bffb0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash_IAIWorldLocation(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x198];
    void* entries;

    // src: PC_PDB_2019 0x1406bffb0
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(const uint64_t* key, const void* val);
};

bool ScatterBaseNode::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(const uint64_t* aKey, const void* aValue) {
    uint32_t hash;
    uint8_t functor;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM(this, entries, h, aKey, aValue, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash_IAIWorldLocation(this);
        ok = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM(this, entries, h, aKey, aValue, &functor);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_4

// @f4 0x1406c0040  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5 {

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(FixedScatterTable* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void BSTScatterTableBase_Rehash_IProcedureTreeExecState(FixedScatterTable* table);

// Inserts key/value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_IProcedureTreeExecState(FixedScatterTable* table, void** aKey, void* aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_2(table, table->entries, keyHash, aKey, aValue, &result))
    {
        BSTScatterTableBase_Rehash_IProcedureTreeExecState(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_5

// @f4 0x1406c00d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC_uint64(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_3(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash_IProcedureTreeItem(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void BSTScatterTableBase_SetAtImpl_IProcedureTreeItem(Object* self, void** aKey, void* aValue)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_uint64(&scratch, *aKey, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_3(self, self->list, value, aKey, aValue, &out))
        BSTScatterTableBase_Rehash_IProcedureTreeItem(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageProcedureSDM_6

// @f4 0x1406c0160  shared/ai/BGSProcedureTree.h:178
namespace ns_BGSProcedureTreeBranch_SetFlagOverrides {
// src: RTTI .?AVBGSProcedureTreeBranch@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureTreeBranch {
public:
    virtual bool BGSProcedureTreeBranch_Validate();  // vtable slot 10
    virtual void SetFlagOverrides();  // vtable slot 15
    virtual bool BGSProcedureTreeBranch_CanHaveFlagOverrides();  // vtable slot 16
};

// Does nothing in this class.
void BGSProcedureTreeBranch::SetFlagOverrides()
{
}
}   // namespace ns_BGSProcedureTreeBranch_SetFlagOverrides

// @f4 0x1406c0170  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_IAIWorldLocation {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_IAIWorldLocation(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_IAIWorldLocation

// @f4 0x1406c0180  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_IProcedureTreeExecState {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_IProcedureTreeExecState(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_IProcedureTreeExecState

// @f4 0x1406c0190  bscore/BSTScatterTable.h:221
namespace ns_BSTScatterTableKernel_SetTableCounters_IProcedureTreeItem {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_IProcedureTreeItem(ThreeInts* ptr, int auiSize)
{
    ptr->second = auiSize;
    ptr->third = auiSize;
    ptr->fourth = auiSize;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_IProcedureTreeItem

// @f4 0x1406c01a0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IAIWorldLocation {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue_IAIWorldLocation(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IAIWorldLocation

// @f4 0x1406c01b0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IProcedureTreeExecState {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue_IProcedureTreeExecState(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IProcedureTreeExecState

// @f4 0x1406c01c0  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IProcedureTreeItem {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableDefaultKVStorage_SetValue_IProcedureTreeItem(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IProcedureTreeItem

// @f4 0x1406c01d0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_IAIWorldLocation {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_IAIWorldLocation(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_IAIWorldLocation

// @f4 0x1406c01e0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_IProcedureTreeExecState {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_IProcedureTreeExecState(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_IProcedureTreeExecState

// @f4 0x1406c01f0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_IProcedureTreeItem {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void BSTScatterTableEntry_SetValue_IProcedureTreeItem(Object* obj, void** aValue)
{
    obj->ptr = *aValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_IProcedureTreeItem

// @f4 0x1406c0200  shared/ai/BGSProcedureTree.h:183
namespace ns_BGSProcedureTreeBranch_Validate {
class BGSProcedureTreeBranch;

bool BGSProcedureTreeBranch_Validate(const BGSProcedureTreeBranch*)
{
    return true;
}
}   // namespace ns_BGSProcedureTreeBranch_Validate

// @f4 0x1406c0210  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM

// @f4 0x1406c0230  bscore/BSTArray.inl:276
namespace ns_BSTArray_begin_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM_2

// @f4 0x1406c0250  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x1406c0270  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_end_BGSProcedureTreeSimultaneousExecState_ChildInfo_BGSPackageProcedureSDM_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x142a56df0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageProcedureSDM {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageProcedureSDM();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageProcedureSDM() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageProcedureSDM

// @f4 0x142a56e20  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSPackageProcedureSDM(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a56e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM

// @f4 0x142a56e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM

// @f4 0x142a56e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM

// @f4 0x142a56e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM

// @f4 0x142a56e70  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56e90  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56eb0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56ed0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56ef0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56f10  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56f30  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56f50  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56f70  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56f90  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56fb0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56fd0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM

// @f4 0x142a56ff0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57010  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57030  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57050  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57070  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM {

extern FixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;

void BSFixedString_ctor(FixedString*);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM();
int atexit_atonexit(void (*cleanup)());

int init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57090  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM {

extern FixedString BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;

FixedString* BSFixedString_ctor(FixedString* string);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM();
int atexit_atonexit(void (*cleanup)());

int init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM

// @f4 0x142a570b0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM

// @f4 0x142a570d0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM

// @f4 0x142a570f0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57110  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57130  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57150  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57170  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57190  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM

// @f4 0x142a571b0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM

// @f4 0x142a571d0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM

// @f4 0x142a571f0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57210  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57230  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57250  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57270  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57290  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM

// @f4 0x142a572b0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM

// @f4 0x142a572d0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM

// @f4 0x142a572f0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM

// @f4 0x142a57310  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57330  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57350  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57370  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57390  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureAcquireExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureAcquireExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM

// @f4 0x142a573b0  shared/ai/BGSTypedItem.h:57
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureActivateExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSPackageProcedureSDM);
}

// @f4 0x142a573d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM

// @f4 0x142a573f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureDialogueExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureDialogueExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM

// @f4 0x142a57410  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57430  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57450  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureEscortExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureEscortExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM

// @f4 0x142a57470  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57490  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a574b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM {
// Static initializer: constructs the global object at BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState and registers its exit-time teardown.

struct StaticObject
{
	void BSFixedString_ctor();

	uint64_t unk00;  // 00
};

extern StaticObject BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;

void atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM();
int atexit_atonexit(void (*a_func)());

void init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM()
{
	BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState.BSFixedString_ctor();
	atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM

// @f4 0x142a574d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureFollowExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM

// @f4 0x142a574f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57510  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM

// @f4 0x142a57530  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM

// @f4 0x142a57550  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57570  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM {
// dynamic initializer for 'BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>::TypeName'  // src: PDB 1.10.155

extern unsigned char BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState[];   // TypeName fixed string

void BSFixedString_ctor(void* thisPtr);      // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 atexit_atonexit(__int64 callback);// atexit registration
void atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM();                   // atexit destructor for TypeName

__int64 init_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM()
{
	BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState);
	return atexit_atonexit((__int64)atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM

// @f4 0x142a57590  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM

// @f4 0x142a575b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a575d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedurePatrolExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedurePatrolExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM

// @f4 0x142a575f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM

// @f4 0x142a57610  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57630  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureSandboxExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM

// @f4 0x142a57650  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57670  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM

// @f4 0x142a57690  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureStayAwayExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM

// @f4 0x142a576b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTravelExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM

// @f4 0x142a576d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM

// @f4 0x142a576f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57710  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM

// @f4 0x142a57730  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57750  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM

// @f4 0x142a57770  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM {
extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
extern char atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM;
extern void BSFixedString_ctor(void*);
extern void atexit_atonexit(void*);

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM

// @f4 0x142a57790  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM

// @f4 0x142a577b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM

// @f4 0x142a577d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM

// @f4 0x142a577f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSPackageProcedureSDM

// @f4 0x142a57810  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseMagicExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM

// @f4 0x142a57830  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM {
// Global object built at startup; only its address is used here.
struct GlobalObject
{
    uint64_t objectData;
};

extern GlobalObject BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;

void BSFixedString_ctor(GlobalObject* object);
int atexit_atonexit(void (*function)());
void atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM();

// Startup initializer: constructs the global object and registers its teardown to run at exit.
void init_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM

// @f4 0x142a57850  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142a57870  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureWanderExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureWanderExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM

// @f4 0x142a57890  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSPackageProcedureSDM {
extern float DEG_1_BGSPackageProcedureSDM;
extern float real_41700000;
extern float DEG_15_BGSPackageProcedureSDM;

void init_DEG_15_BGSPackageProcedureSDM()
{
	DEG_15_BGSPackageProcedureSDM = real_41700000 * DEG_1_BGSPackageProcedureSDM;
}
}   // namespace ns_init_DEG_15_BGSPackageProcedureSDM

// @f4 0x142a578b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSPackageProcedureSDM {
extern float DEG_TO_RAD_BGSPackageProcedureSDM;
extern float DEG_1_BGSPackageProcedureSDM;

void init_DEG_1_BGSPackageProcedureSDM()
{
    DEG_1_BGSPackageProcedureSDM = DEG_TO_RAD_BGSPackageProcedureSDM;
}
}   // namespace ns_init_DEG_1_BGSPackageProcedureSDM

// @f4 0x142a578d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSPackageProcedureSDM[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageProcedureSDM()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPackageProcedureSDM, 0);
}

// @f4 0x142a578e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSPackageProcedureSDM {
extern float fHk2BSScaleSC_BGSPackageProcedureSDM;
extern float fBS2HkScaleSC_BGSPackageProcedureSDM;

float init_bhkConvert_fBS2HkScaleSC_BGSPackageProcedureSDM()
{
    fBS2HkScaleSC_BGSPackageProcedureSDM = 1.0f / fHk2BSScaleSC_BGSPackageProcedureSDM;
    return 1.0f / fHk2BSScaleSC_BGSPackageProcedureSDM;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSPackageProcedureSDM

// @f4 0x142a57900  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPackageProcedureSDM {
extern float DEG_15_BGSPackageProcedureSDM;
extern float fMaxAngleToConsiderForwardC_BGSPackageProcedureSDM;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPackageProcedureSDM()
{
    fMaxAngleToConsiderForwardC_BGSPackageProcedureSDM = DEG_15_BGSPackageProcedureSDM;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPackageProcedureSDM

// @f4 0x142a57920  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageProcedureSDM {
extern float DEG_15_BGSPackageProcedureSDM;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageProcedureSDM;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageProcedureSDM()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageProcedureSDM = DEG_15_BGSPackageProcedureSDM;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageProcedureSDM

// @f4 0x142a57940  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSPackageProcedureSDM {
extern float DEG_1_BGSPackageProcedureSDM;
extern float fSmallAngleS_BGSPackageProcedureSDM;

void init_Movement_Constants_fSmallAngleS_BGSPackageProcedureSDM()
{
    fSmallAngleS_BGSPackageProcedureSDM = DEG_1_BGSPackageProcedureSDM;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSPackageProcedureSDM

// @f4 0x142a57960  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSPackageProcedureSDM {
extern float DEG_1_BGSPackageProcedureSDM;
extern float fSmallAngleSpeedS_BGSPackageProcedureSDM;

void init_Movement_Constants_fSmallAngleSpeedS_BGSPackageProcedureSDM()
{
    fSmallAngleSpeedS_BGSPackageProcedureSDM = DEG_1_BGSPackageProcedureSDM;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSPackageProcedureSDM

// @f4 0x142a57980  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSPackageProcedureSDM {
extern float fBS2HkScaleSC_BGSPackageProcedureSDM;
extern float vBS2HkScaleSC_BGSPackageProcedureSDM;
extern float vBS2HkScaleSC_m128_f32_1_BGSPackageProcedureSDM;
extern float vBS2HkScaleSC_m128_f32_2_BGSPackageProcedureSDM;

void init_bhkConvert_vBS2HkScaleSC_BGSPackageProcedureSDM()
{
	vBS2HkScaleSC_BGSPackageProcedureSDM = fBS2HkScaleSC_BGSPackageProcedureSDM;
	vBS2HkScaleSC_m128_f32_1_BGSPackageProcedureSDM = fBS2HkScaleSC_BGSPackageProcedureSDM;
	vBS2HkScaleSC_m128_f32_2_BGSPackageProcedureSDM = fBS2HkScaleSC_BGSPackageProcedureSDM;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSPackageProcedureSDM

// @f4 0x142a579b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSPackageProcedureSDM {
extern float fHk2BSScaleSC_BGSPackageProcedureSDM;
extern float vHk2BSScaleSC_BGSPackageProcedureSDM;
extern float vHk2BSScaleSC_m128_f32_1_BGSPackageProcedureSDM;
extern float vHk2BSScaleSC_m128_f32_2_BGSPackageProcedureSDM;

void init_bhkConvert_vHk2BSScaleSC_BGSPackageProcedureSDM()
{
	vHk2BSScaleSC_BGSPackageProcedureSDM = fHk2BSScaleSC_BGSPackageProcedureSDM;
	vHk2BSScaleSC_m128_f32_1_BGSPackageProcedureSDM = fHk2BSScaleSC_BGSPackageProcedureSDM;
	vHk2BSScaleSC_m128_f32_2_BGSPackageProcedureSDM = fHk2BSScaleSC_BGSPackageProcedureSDM;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSPackageProcedureSDM

// @f4 0x142bb87f0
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

// @f4 0x142bb8850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageProcedureSDM

// @f4 0x142bb8860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageProcedureSDM

// @f4 0x142bb8870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageProcedureSDM

// @f4 0x142bb8880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageProcedureSDM

// @f4 0x142bb8890
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureAcquireParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb88a0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb88b0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb88c0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb88d0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb88e0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb88f0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8900
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFindParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8910
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFleeParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8920
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFlightGrabParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8930
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8940
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8950
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes); }

// @f4 0x142bb8960
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8970
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8980
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHeadtrackParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8990
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb89a0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoverParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb89b0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureKeepAnEyeOnParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb89c0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb89d0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureOrbitParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb89e0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb89f0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a00
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a10
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a20
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a30
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a40
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a50
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a60
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureStayAwayParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a70
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureTravelParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a80
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8a90
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8aa0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseMagicParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8ab0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseWeaponParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8ac0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWaitParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8ad0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSPackageProcedureSDM

// @f4 0x142bb8ae0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8af0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8b00
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8b10
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8b20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureAcquireExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureAcquireExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureAcquireExecState_BGSPackageProcedureSDM

// @f4 0x142bb8b30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSPackageProcedureSDM

// @f4 0x142bb8b40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSPackageProcedureSDM

// @f4 0x142bb8b50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureDialogueExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueExecState_BGSPackageProcedureSDM

// @f4 0x142bb8b60
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8b70
namespace ns_atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8b80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureEscortExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureEscortExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSPackageProcedureSDM

// @f4 0x142bb8b90
namespace ns_atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureFindExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8ba0
namespace ns_atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureFleeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8bb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFlightGrabExecState_BGSPackageProcedureSDM

// @f4 0x142bb8bc0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFollowExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSPackageProcedureSDM

// @f4 0x142bb8bd0
namespace ns_atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8be0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHeadtrackExecState_BGSPackageProcedureSDM

// @f4 0x142bb8bf0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_BGSPackageProcedureSDM

// @f4 0x142bb8c00
namespace ns_atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureHoverExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8c10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureKeepAnEyeOnExecState_BGSPackageProcedureSDM

// @f4 0x142bb8c20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSPackageProcedureSDM

// @f4 0x142bb8c30
namespace ns_atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureOrbitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8c40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedurePatrolExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedurePatrolExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSPackageProcedureSDM

// @f4 0x142bb8c50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSPackageProcedureSDM

// @f4 0x142bb8c60
namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8c70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSPackageProcedureSDM

// @f4 0x142bb8c80
namespace ns_atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8c90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSitSleepExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSPackageProcedureSDM

// @f4 0x142bb8ca0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureStayAwayExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureStayAwayExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureStayAwayExecState_BGSPackageProcedureSDM

// @f4 0x142bb8cb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTravelExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTravelExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTravelExecState_BGSPackageProcedureSDM

// @f4 0x142bb8cc0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSPackageProcedureSDM

// @f4 0x142bb8cd0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8ce0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSPackageProcedureSDM

// @f4 0x142bb8cf0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8d00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSPackageProcedureSDM

// @f4 0x142bb8d10
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSPackageProcedureSDM

// @f4 0x142bb8d20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSPackageProcedureSDM

// @f4 0x142bb8d30
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8d40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSPackageProcedureSDM

// @f4 0x142bb8d50
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState); }

// @f4 0x142bb8d60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseMagicExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseMagicExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseMagicExecState_BGSPackageProcedureSDM

// @f4 0x142bb8d70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseWeaponExecState_BGSPackageProcedureSDM

// @f4 0x142bb8d80
namespace ns_atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureWaitExecState_IProcedureTreeExecState_TypeName_BGSPackageProcedureSDM

// @f4 0x142bb8d90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureWanderExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureWanderExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSPackageProcedureSDM

// @f4 0x142bb8da0
namespace ns_atexit_BSTSingletonImplicit_instance_IProcedureTreeExecState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSPackageProcedureSDM;
void BSTScatterTableBase_dtor_IProcedureTreeExecState(void *object);

void atexit_BSTSingletonImplicit_instance_IProcedureTreeExecState() { BSTScatterTableBase_dtor_IProcedureTreeExecState(&instance_at_8_BGSPackageProcedureSDM); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IProcedureTreeExecState

// @f4 0x142bb8db0
namespace ns_atexit_BSTSingletonImplicit_instance_IProcedureTreeItem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_BGSPackageProcedureSDM_2;
void BSTScatterTableBase_dtor_IProcedureTreeItem(void *object);

void atexit_BSTSingletonImplicit_instance_IProcedureTreeItem() { BSTScatterTableBase_dtor_IProcedureTreeItem(&instance_at_8_BGSPackageProcedureSDM_2); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_IProcedureTreeItem

// @f4 0x142bb8dc0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationInteriorCell {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAIWorldLocation_vftable;
extern void* regBGSAIWorldLocationInteriorCell;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationInteriorCell()
{
    regBGSAIWorldLocationInteriorCell = &IBSTCreator_IAIWorldLocation_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationInteriorCell

// @f4 0x142bb8dd0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPointRadius {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAIWorldLocation_vftable;
extern void* regBGSAIWorldLocationPointRadius;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPointRadius()
{
    regBGSAIWorldLocationPointRadius = &IBSTCreator_IAIWorldLocation_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPointRadius

// @f4 0x142bb8de0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPrimitive {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAIWorldLocation_vftable;
extern void* regBGSAIWorldLocationPrimitive;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPrimitive()
{
    regBGSAIWorldLocationPrimitive = &IBSTCreator_IAIWorldLocation_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationPrimitive

// @f4 0x142bb8df0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationRefRadius {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAIWorldLocation_vftable;
extern void* regBGSAIWorldLocationRefRadius;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationRefRadius()
{
    regBGSAIWorldLocationRefRadius = &IBSTCreator_IAIWorldLocation_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSAIWorldLocationRefRadius

// @f4 0x142bb8e00
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureAcquireExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureAcquireExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureAcquireExecState()
{
    regBGSProcedureAcquireExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureAcquireExecState

// @f4 0x142bb8e10
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureActivateExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureActivateExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureActivateExecState()
{
    regBGSProcedureActivateExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureActivateExecState

// @f4 0x142bb8e20
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueActivateExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureDialogueActivateExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueActivateExecState()
{
    regBGSProcedureDialogueActivateExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueActivateExecState

// @f4 0x142bb8e30
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureDialogueExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueExecState()
{
    regBGSProcedureDialogueExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDialogueExecState

// @f4 0x142bb8e40
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDoneExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureDoneExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDoneExecState()
{
    regBGSProcedureDoneExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureDoneExecState

// @f4 0x142bb8e50
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEatExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureEatExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEatExecState()
{
    regBGSProcedureEatExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEatExecState

// @f4 0x142bb8e60
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEscortExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureEscortExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEscortExecState()
{
    regBGSProcedureEscortExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureEscortExecState

// @f4 0x142bb8e70
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFindExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureFindExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFindExecState()
{
    regBGSProcedureFindExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFindExecState

// @f4 0x142bb8e80
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFleeExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureFleeExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFleeExecState()
{
    regBGSProcedureFleeExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFleeExecState

// @f4 0x142bb8e90
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFlightGrabExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureFlightGrabExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFlightGrabExecState()
{
    regBGSProcedureFlightGrabExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFlightGrabExecState

// @f4 0x142bb8ea0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFollowExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureFollowExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFollowExecState()
{
    regBGSProcedureFollowExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureFollowExecState

// @f4 0x142bb8eb0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureGuardExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureGuardExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureGuardExecState()
{
    regBGSProcedureGuardExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureGuardExecState

// @f4 0x142bb8ec0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHeadtrackExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureHeadtrackExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHeadtrackExecState()
{
    regBGSProcedureHeadtrackExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHeadtrackExecState

// @f4 0x142bb8ed0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoldPositionExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureHoldPositionExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoldPositionExecState()
{
    regBGSProcedureHoldPositionExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoldPositionExecState

// @f4 0x142bb8ee0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoverExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureHoverExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoverExecState()
{
    regBGSProcedureHoverExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureHoverExecState

// @f4 0x142bb8ef0
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureKeepAnEyeOnExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureKeepAnEyeOnExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureKeepAnEyeOnExecState()
{
    regBGSProcedureKeepAnEyeOnExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureKeepAnEyeOnExecState

// @f4 0x142bb8f00
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureLockUnlockExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureLockUnlockExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureLockUnlockExecState()
{
    regBGSProcedureLockUnlockExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureLockUnlockExecState

// @f4 0x142bb8f10
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureOrbitExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureOrbitExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureOrbitExecState()
{
    regBGSProcedureOrbitExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureOrbitExecState

// @f4 0x142bb8f20
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePatrolExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedurePatrolExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePatrolExecState()
{
    regBGSProcedurePatrolExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePatrolExecState

// @f4 0x142bb8f30
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePlayIdleExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedurePlayIdleExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePlayIdleExecState()
{
    regBGSProcedurePlayIdleExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedurePlayIdleExecState

// @f4 0x142bb8f40
namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureRangeExecState {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedureTreeExecState_vftable;
extern void* regBGSProcedureRangeExecState;

void atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureRangeExecState()
{
    regBGSProcedureRangeExecState = &IBSTCreator_IProcedureTreeExecState_vftable;
}
}   // namespace ns_atexit_BGSPackageProcedureSDM_InitSDM_regBGSProcedureRangeExecState
