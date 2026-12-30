// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkMultiMap.h"
#include <intrin.h>
#include "shared/AlwaysMatchFunctor.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "types/SayOnceTimeStampStruct.h"
#include "types/TESFaction.h"
#include "types/CrimeGoldStruct.h"
#include "types/TESQuestTarget.h"
#include "shared/ConditionCheckParams.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESObjectCELL.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/GridCell.h"
#include "enums/BSContainer.h"

// @f4 0x140ed0030  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2dc2248e {
struct VatsEffectTarget;

template <class T>
struct BSTSmartPointer
{
    T* pObject;
};

struct ScatterEntry
{
    uint32_t key;
    uint32_t pad04;
    BSTSmartPointer<VatsEffectTarget> value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* pTable;

    struct const_iterator
    {
        ScatterEntry* pEntry;
        ScatterEntry* pEnd;

        void operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && pEntry->pNext == 0);
        }

        bool operator!=(const const_iterator& arOther) const
        {
            return pEntry != arOther.pEntry;
        }
    };

    const_iterator begin() const
    {
        const_iterator it;
        it.pEntry = 0;
        it.pEnd = 0;
        if (pTable)
        {
            it.pEntry = pTable;
            it.pEnd = pTable + uiSize;
            bool bSearching = true;
            while (bSearching && it.pEntry < it.pEnd)
            {
                if (it.pEntry->pNext != 0)
                {
                    bSearching = false;
                }
                else
                {
                    ++it.pEntry;
                }
            }
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pTable ? pTable + uiSize : 0;
        it.pEnd = it.pEntry;
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_2dc2248e(const void* apFunctor) const;
};

extern ScatterTable PerkUtilities_HighlightedObjectMap_at_8;

void BSCRC32_GenerateCRC_2(uint32_t& aruiOutCRC, uint32_t auiKey, uint32_t auiSeed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(ScatterTable* apMap, ScatterEntry* apTable, uint32_t auiHash, const uint32_t& aruiKey, const AlwaysMatchFunctor& arMatch);
void VatsEffectControl_RemoveTarget(const BSTSmartPointer<VatsEffectTarget>& arTarget);

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_2dc2248e(const void* aFunctor) const
{
    (void)aFunctor;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd)
    {
        uint32_t uiKey = it.pEntry->key;
        uint32_t uiHash;
        BSCRC32_GenerateCRC_2(uiHash, uiKey, 0);
        AlwaysMatchFunctor match;
        BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(&PerkUtilities_HighlightedObjectMap_at_8, PerkUtilities_HighlightedObjectMap_at_8.pTable, uiHash, uiKey, match);
        VatsEffectControl_RemoveTarget(it.pEntry->value);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2dc2248e

// @f4 0x140ed00e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4ea82291 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// A hash table: topic ids to their last times.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SayOnceTable {
public:
    struct Entry {
        uint32_t key;
        SayOnceTimeStampStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4ea82291a2181d5a203713a4308bb5a7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_4ea82291(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4ea82291a2181d5a203713a4308bb5a7_: the work done on each entry (its type has no name in C++).
struct Work4ea82291 {
    // _lambda_4ea82291a2181d5a203713a4308bb5a7_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult PlayerCharacter_lambda_4ea82291_operator_call(uint32_t& key, SayOnceTimeStampStruct& value);

    BSContainer::ForEachResult operator()(uint32_t& key, SayOnceTimeStampStruct& value) { return PlayerCharacter_lambda_4ea82291_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void SayOnceTable::BSTScatterTableBase_ForEachImpl_lambda_4ea82291<Work4ea82291>(Work4ea82291& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4ea82291

// @f4 0x140ed0180  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_FriendshipFactionsStruct {
struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer* buffer, const void* form, unsigned int flags);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int minSize);

struct SaveFunctor {
    BGSSaveGameBuffer** bufferSlot;
};

struct ScatterEntry {
    const void* key;
    uint16_t values[4];
    uint64_t occupied;
};

struct ScatterTable {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* entries;
};

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end) { return cur < end && cur->occupied == 0; }

// src: PC_PDB_2019 0x140ed0180
void BSTScatterTableBase_ForEachImpl_FriendshipFactionsStruct(const ScatterTable* table, const SaveFunctor* aFunctor)
{
    ScatterEntry* it = 0;
    ScatterEntry* scanEnd = 0;
    ScatterEntry* end = 0;

    ScatterEntry* first = table->entries;
    if (first != 0)
    {
        uint64_t n1 = table->count;
        it = first;
        scanEnd = first + n1;

        while (IsEmpty(it, scanEnd))
            ++it;
    }

    end = 0;
    if (first != 0)
    {
        uint64_t n2 = table->count;
        end = first + n2;
    }

    if (it == end)
        return;

    do
    {
        BGSSaveGameBuffer* buffer = *aFunctor->bufferSlot;
        uint16_t* value = it->values;
        BGSSaveGameBuffer_SaveFormID_TESForm(buffer, it->key, 0);

        uint64_t count = 4;
        do
        {
            BGSSaveGameBuffer* current = *aFunctor->bufferSlot;
            uint16_t v = *value;
            uint32_t newSize = current->size + 2;
            if (newSize > current->capacity)
                BGSSaveGameBuffer_ExpandBuffer(current, newSize);
            uint32_t offset = current->size;
            uint8_t* data = current->data;
            ++value;
            *(uint16_t*)(data + offset) = v;
            current->size = newSize;
        } while (--count != 0);

        for (;;)
        {
            ++it;
            if (it >= scanEnd)
                break;
            if (it->occupied == 0)
                continue;
            break;
        }
    } while (it != end);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_FriendshipFactionsStruct

// @f4 0x140ed02a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CrimeGoldStruct {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A faction.  src: RTTI


// A hash table: factions to crime gold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CrimeGoldTable {
public:
    struct Entry {
        TESFaction* key;
        CrimeGoldStruct value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6b9492dc7005263e9b5b90d83ef81fbc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_CrimeGoldStruct(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6b9492dc7005263e9b5b90d83ef81fbc_: the work done on each faction (its type has no name in C++).
struct Work6b9492dc {
    // _lambda_6b9492dc7005263e9b5b90d83ef81fbc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult PlayerCharacter_lambda_6b9492dc_operator_call(TESFaction*& key, CrimeGoldStruct& value);

    BSContainer::ForEachResult operator()(TESFaction*& key, CrimeGoldStruct& value) { return PlayerCharacter_lambda_6b9492dc_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void CrimeGoldTable::BSTScatterTableBase_ForEachImpl_CrimeGoldStruct<Work6b9492dc>(Work6b9492dc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CrimeGoldStruct

// @f4 0x140ed0340  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_81a98a73 {
// BSTScatterTableBase_ForEachImpl_lambda_81a98a73: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (PlayerCharacter_lambda_81a98a73_operator_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class ReferenceHandle
{
public:
    ReferenceHandle(const ReferenceHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t PlayerCharacter_lambda_81a98a73_operator_call(uint32_t key, ReferenceHandle value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        ReferenceHandle value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_81a98a73(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_81a98a73(const EntryVisitor& aFunctor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = aFunctor.PlayerCharacter_lambda_81a98a73_operator_call(it.entry->key, it.entry->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_81a98a73

// @f4 0x140ed04e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_StolenItemValueStruct {
int PlayerCharacter_lambda_b978f028_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_StolenItemValueStruct(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = PlayerCharacter_lambda_b978f028_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_StolenItemValueStruct

// @f4 0x140ed0580  bscore/BSTScatterTable.h:1505
// Opaque smart pointer to a Vats effect target; eight bytes of storage.  src: PDB 1.10.155
struct VatsEffectTargetSmartPtr
{
    void* ptr;
};

// One slot in the VatsEffectTarget scatter table.  src: PDB 1.10.155
struct EffectTargetEntry
{
    unsigned __int64 key;                 // 0x00 - BSPointerHandle<TESObjectREFR>
    VatsEffectTargetSmartPtr value;       // 0x08 - BSTSmartPointer<VatsEffectTarget>
    EffectTargetEntry* pNext;             // 0x10
};

// BSTScatterTableBase for VatsEffectTarget values.  src: PDB 1.10.155
struct EffectTargetMap
{
    char pad0[4];
    unsigned int uiSize;                  // 0x04
    char pad8[0x18];
    EffectTargetEntry* pTable;            // 0x20
};

extern "C" void VatsEffectControl_AddTarget(VatsEffectTargetSmartPtr* apTarget); // VatsEffectControl::AddTarget  // src: PDB 1.10.155

void BSTScatterTableBase_ForEachImpl_lambda_be787e3e(EffectTargetMap* apTable) // src: PC_PDB_2019 0x140ed0580
{
    EffectTargetEntry* end = nullptr;
    EffectTargetEntry* entries = apTable->pTable;
    EffectTargetEntry* current = nullptr;
    EffectTargetEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[apTable->uiSize];
        while (current < scanEnd ? current->pNext == end : false)
            ++current;
    }
    if (apTable->pTable != nullptr)
    {
        end = &apTable->pTable[apTable->uiSize];
    }

    while (current != end)
    {
        VatsEffectControl_AddTarget(&current->value);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}

// @f4 0x140ed0730  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_CheckForQuestTargetsUpdateFunctor {
class TESQuest : public TESForm {};



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

class QuestTargetArray : public BSTArray<TESQuestTarget*, BSTArrayHeapAllocator> {};

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The member names are inferred from their uses.
namespace
{
struct CheckForQuestTargetsUpdateFunctor
{
    TESObjectREFR* pRef;
    BSContainer::ForEachResult result;
    ConditionCheckParams params;

    BSContainer::ForEachResult operator()(TESQuest* const& quest, QuestTargetArray* targets)
    {
        params.InitFromForm(quest);
        for (TESQuestTarget* target : *targets)
        {
            if (target)
                target->UpdateTargetRef(pRef);
        }
        return result;
    }
};

}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const Entry* end) : current(end), limit(end) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    Iterator begin() const { return Iterator(*this); }
    Iterator end() const { return Iterator(pTable ? pTable + this->uiSize : 0); }

protected:
    // src: PC_PDB_2019 0x140ed0730
    template <class F> void ForEachImpl(F& aFunctor) const
    {
        Iterator it = begin();
        Iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; it != last && result == BSContainer::kContinue; ++it)
            result = aFunctor(it.current->key, it.current->value);
    }

};

typedef BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage> QuestEntry;
typedef BSTScatterTableTraits<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESQuest*>, BSTScatterTableHeapAllocator<QuestEntry>, 8> QuestTraits;
template void BSTScatterTableBase<QuestTraits>::ForEachImpl(CheckForQuestTargetsUpdateFunctor&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CheckForQuestTargetsUpdateFunctor

// @f4 0x140ed0a20  shared/fileio/TES.h:704
namespace ns_TES_ForEachLoadedCell_lambda_50357a28 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}



class GridCellArray
{
public:
    uint8_t pad0[0x10];
    unsigned int iDimension;
    GridCell* Get(unsigned int aiX, unsigned int aiY) const;
};

class TES
{
public:
    uint8_t pad0[0x18];
    GridCellArray* pGridCellA;
    uint8_t pad20[0x38];
    TESObjectCELL* pInteriorCell;
public:
    BSContainer::ForEachResult ForEachLoadedCell(const void* arFunctor, const NiPoint3& arLocation, float afDistance) const;
};

struct LocationCoord
{
    int x;
    int y;
};

struct Context
{
    LocationCoord* locationCoord;
    const NiPoint3* arLocation;
    const float* afDistance;
    const void* arFunctor;
};

extern "C" float real_3f800000;

BSContainer::ForEachResult PlayerCharacter_lambda_50357a28_operator_call(const void*, void*);
BSContainer::ForEachResult PlayerCharacter_lambda_09d1b657_operator_call(const Context*, TESObjectCELL*);

// src: PC_PDB_2019 0x140ed0a20
BSContainer::ForEachResult TES::ForEachLoadedCell(const void* arFunctor, const NiPoint3& arLocation, float afDistance) const
{
    const TES* a_this = this;
    const void* savedFunctor = arFunctor;
    void* interiorCell = a_this->pInteriorCell;
    if (interiorCell != 0)
        return PlayerCharacter_lambda_50357a28_operator_call(savedFunctor, interiorCell);

    float y = arLocation.y;
    float* roundingAddress = &real_3f800000;
    float rounding = *roundingAddress;
    float fy = static_cast<float>(static_cast<int>(y));
    if (0.0f <= y - fy)
    {
    }
    else
    {
        fy -= rounding;
    }

    float x = arLocation.x;
    float fx = static_cast<float>(static_cast<int>(x));
    if (0.0f <= x - fx)
    {
    }
    else
    {
        fx -= real_3f800000;
    }

    GridCellArray* __restrict cells = a_this->pGridCellA;
    int xCoord = static_cast<int>(fx) >> 12;
    int yCoord = static_cast<int>(fy) >> 12;

    LocationCoord locationCoord;
    locationCoord.x = xCoord;
    locationCoord.y = yCoord;

    Context context;
    context.locationCoord = &locationCoord;
    context.arLocation = &arLocation;
    context.afDistance = &afDistance;
    context.arFunctor = savedFunctor;

    BSContainer::ForEachResult result =
        static_cast<BSContainer::ForEachResult>(1);
    int row = 0;
    unsigned int dimension = cells->iDimension;

    if (dimension)
    {
        do
        {
            if (result != ::BSContainer::Continue)
                break;

            unsigned int column = 0;
            if (dimension != 0)
            {
                do
                {
                    if (result != ::BSContainer::Continue)
                        break;

                    TESObjectCELL* cell = cells->Get(static_cast<unsigned int>(row), column)->pCell;
                    if (cell != 0)
                        if (cell->cCellState == 8)
                            result = PlayerCharacter_lambda_09d1b657_operator_call(&context, cell);
                    ++column;
                } while (column < cells->iDimension);
            }

            dimension = cells->iDimension;
            ++row;
        } while (static_cast<unsigned int>(row) < dimension);
    }

    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_50357a28

// @f4 0x140ed0b50  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_b3adb1ec {
struct GridDistantArray;
struct NiDirectionalLight;
class LambdaB3adb1ec;
typedef LambdaB3adb1ec LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class GridCellArray {
public:
    ForEachResult ForEachAttachedCell();
};



namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell)
{
    apCell->QueueReferences(false);
    apCell->QueueGrassData();
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140ed0b50
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_2->pInteriorCell) {
        result = VisitCell(interior);
    } else {
        ForEachResult r = pGridCellA->ForEachAttachedCell();
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_b3adb1ec

// @f4 0x140ed0bf0  game/ai/Actor.h:2283
extern "C" void ActorMagicCaster_AdjustLight(void* obj, void* arg);

extern "C" void Actor_ForEachMagicCaster_AdjustFirstPersonLightMagicCasterVisitor(void* self, void* arg)
{
    void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x3c8);
    for (uint32_t i = 0; i < 4; ++i) {
        void* obj = slot[i];
        if (obj != nullptr) {
            ActorMagicCaster_AdjustLight(obj, arg);
        }
    }
}

// @f4 0x140ed0c40  game/ai/Actor.h:2283
extern "C" void ActorMagicCaster_SwitchCastingNode(void* ptr);

extern "C" void Actor_ForEachMagicCaster_Show1stPersonMagicCasterVisitor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    for (int i = 0; i < 4; ++i) {
        void* ptr = *reinterpret_cast<void**>(p);
        if (ptr != nullptr) {
            ActorMagicCaster_SwitchCastingNode(ptr);
        }
        p += 8;
    }
}

// @f4 0x140ed0d70  game/ai/AIProcess.h:1458
// Receives a value together with its one-character kind tag.  src: reasoned name
extern "C" void AIProcess_ForEachEquippedItem_lambda_bb364c99(void* pReceiver, char cTag, void*** ppValue);

// The object a value is forwarded for.  src: reasoned name
struct ValueReceiver
{
    uint8_t m_uiUnk000[0x10];
};

// Forwards a value to the receiver tagged '+'.  src: reasoned name
void ForwardValue(ValueReceiver* pReceiver, void* pValue)
{
    void* pLocal = pValue;
    void** ppLocal = &pLocal;
    AIProcess_ForEachEquippedItem_lambda_bb364c99(pReceiver, '+', &ppLocal);
}

// @f4 0x140ed0da0  game/ai/AIProcess.h:1458
void AIProcess_ForEachEquippedItem_lambda_65b6c220(void* owner, uint8_t kind, void* argument);   // the general form

// src: the function's name is not known. AIProcess_ForEachEquippedItem_lambda_65b6c220 with kind 0x2B and the address of a pointer to the second argument.
void AIProcess_ForEachMuzzleFlash_lambda_53935fb6(void* owner, void* value)
{
    void* copy = value;
    void* pointer = &copy;
    AIProcess_ForEachEquippedItem_lambda_65b6c220(owner, 0x2b, &pointer);
}

// @f4 0x140ed0e80  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_b9221fcd {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_8e9c9783(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_8e9c9783(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_b9221fcd

// @f4 0x140ed0ec0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_e51f56fd {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_e15454ee(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_e15454ee(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_e51f56fd

// @f4 0x140ed0f00  game/ai/PlayerCharacter.h:1220
namespace ns_PlayerCharacter_ForEachRune_FindReplacementSlotFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class Projectile
{
public:
    char pad00[0x20];
    BSHandleRefObject handleRef;  // 0x20
    char pad30[0x224 - 0x30];
    float fAge;                             // 0x224
};

struct SmartPtr
{
    Projectile* p;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

class FindReplacementSlotFunctor
{
public:
    BSContainer::ForEachResult operator()(const uint32_t& arhRune, uint32_t auiArrayIndex)
    {
        SmartPtr sprune;
        sprune.p = 0;
        ResolveHandle(&arhRune, sprune);
        if (!sprune.p)
        {
            uiReplacementIndex = auiArrayIndex;
            return BSContainer::kStop;
        }
        if (!(fMaxAge >= sprune.p->fAge))
        {
            uiReplacementIndex = auiArrayIndex;
            fMaxAge = sprune.p->fAge;
        }
        BSHandleRefObject* ref = &sprune.p->handleRef;
        if ((AtomicDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
        return BSContainer::kContinue;
    }

    uint32_t uiReplacementIndex;    // 0
    float fMaxAge;                  // 4
};

class PlayerCharacter
{
public:
    template <class F> void ForEachRune(F& aFunctor) const;

    char pad00[0x768];
    uint32_t* runesData;    // 0x768
    uint32_t runesCap;      // 0x770
    uint32_t padCap;
    uint32_t runesSize;     // 0x778
};

// src: PC_PDB_2019 0x140ed0f00
template <class F>
void PlayerCharacter::ForEachRune(F& aFunctor) const
{
    for (uint32_t i = 0; i < runesSize; ++i)
    {
        if (aFunctor(runesData[i], i) != BSContainer::kContinue)
            return;
    }
}

template void PlayerCharacter::ForEachRune<FindReplacementSlotFunctor>(FindReplacementSlotFunctor&) const;
}   // namespace ns_PlayerCharacter_ForEachRune_FindReplacementSlotFunctor

// @f4 0x140ed0fb0  bscore/BSTScatterTable.h:342
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_QuestTargetArray_PlayerCharacter(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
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
