// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <functional>
#include <string.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/ArrayCount.h"
#include "shared/DispatchView.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/Member18_Object.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefStub.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "shared/BSTArrayIterator.h"
#include "BSExtraData.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESQuestTarget.h"
#include "types/ExtraDataList.h"
#include "types/ScrapHeap.h"
#include "types/TESActorBaseData.h"
#include "types/ContainerObject.h"
#include "types/TESContainer.h"
#include "enums/BSAnimGraphVisit.h"
#include "enums/BSContainer.h"

// @f4 0x140513be0  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_TESScriptFunctions_lambda_79ff84d7_operator_call {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    Stack* nextStack;
    uint64_t unk18;
    uint32_t count;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool IsEquipped(uint32_t unk) const;
    uint16_t SumStackCounts() const;

    TESBoundObject* object;
    Stack* stackData;
};

// An object and how many of it there are.
struct ObjectCount {
    uint32_t count;
    TESBoundObject* object;
};

// What is looked for and what was learnt about it.
struct ObjectQuery {
    TESBoundObject* object;
    bool found;
    bool unk09;
    uint16_t unk0A;
};

// Fills an inventory item from an object count and notes whether it is the object that is looked for.
struct FillItemAndCheck {
    uint32_t TESScriptFunctions_lambda_79ff84d7_operator_call(const ObjectCount* source) const;

    // Makes the item hold the counted object; an item always holds at least one.
    static void Fill(BGSInventoryItem& item, const ObjectCount& source)
    {
        uint32_t count = source.count;
        item.object = source.object;
        if (item.stackData) {
            item.stackData->count = count < 1 ? 1 : count;
        }
    }

    // Notes what the query wants to know when the item holds the object that is looked for; answers 0 then, else 1.
    static uint32_t Check(const BGSInventoryItem& item, ObjectQuery& query)
    {
        uint32_t result = 1;
        if (item.object == query.object) {
            query.found = true;
            query.unk09 = item.IsEquipped(0);
            query.unk0A = item.SumStackCounts();
            result = 0;
        }
        return result;
    }

    BGSInventoryItem* item;
    ObjectQuery* query;
};

// Returns 1 to go on and 0 once the object that is looked for has been filled in.
uint32_t FillItemAndCheck::TESScriptFunctions_lambda_79ff84d7_operator_call(const ObjectCount* apContObj) const
{
    uint32_t result = 1;
    if (apContObj) {
        Fill(*item, *apContObj);
        result = Check(*item, *query);
    }
    return result;
}
}   // namespace ns_TESScriptFunctions_lambda_79ff84d7_operator_call

// @f4 0x140513d40  game/ai/AIProcess.h:1441
namespace ns_TESScriptFunctions_lambda_5e49adf0_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESScriptFunctions_lambda_5e49adf0_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_lambda_5e49adf0_operator_call

// @f4 0x140513e40  bscore/BSTArray.inl:629
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESBoundObject {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESBoundObject(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESBoundObject

// @f4 0x140513f20  bscore/BSTArray.h:700
class TestTarget;

// src: reasoned name. One 0x58-byte entry; the walk only looks at its first field.
struct WideEntry {
    void* key;                 // 00
    char unk08[0x58 - 0x08];   // 08
};

// src: reasoned name. The object the entries are tested against.
class TestTarget {
public:
    bool ActorUtils_ShouldRedressForObject(void* key);  // whether the target accepts the key
};

// src: reasoned name. A visitor holding a pointer to the target pointer.
struct RejectKeyVisitor {
    TestTarget** target;  // 00
};

// src: reasoned name. A scrap-allocator array of wide entries (block at +8, count at +0x18).
class WideEntryArray {
public:
    uint32_t BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_0d7cd8ed(RejectKeyVisitor& visitor);

    void* heap;         // 00
    WideEntry* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Walks the entries while the target rejects their keys; returns 0 at the first key it accepts, 1 otherwise.
uint32_t WideEntryArray::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_0d7cd8ed(RejectKeyVisitor& visitor)
{
    WideEntry* it = size == 0 ? 0 : data;
    WideEntry* end = size == 0 ? 0 : data + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = !(*visitor.target)->ActorUtils_ShouldRedressForObject(it->key);
        if (result != 1) {
            break;
        }
    }
    return result;
}

// @f4 0x140513fb0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_93f22c74 {

class TESQuest;

// src: PC_PDB_2019 (class name); fields named for the objective data they hold
class BGSQuestObjective {
public:
    // src: reasoned from the console labels for these objective states
    enum State {
        Displayed = 1,
        Completed = 2,
        CompletedAndDisplayed = 3,
        FailedAndDisplayed = 5
    };

    BGSLocalizedString displayText;
    TESQuest* ownerQuest;
    TESQuestTarget** targets;
    uint32_t targetCount;
    uint16_t index;
    uint8_t flags;
    uint8_t state;
};

// src: PC_PDB_2019 (console logging method)
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

// src: PC_PDB_2019 (console singleton)
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

namespace BSContainer {
    // src: PC_PDB_2019 (result type); enumerator named for traversal behavior
    enum ForEachResult { Continue = 1 };
}

// src: PC_PDB_2019 (const iterator type used by BSTArray)
template <class T>
class BSTArrayConstIterator {
public:
    static BSTArrayConstIterator Begin(const BSTArray<T, BSTArrayHeapAllocator>& array)
    {
        if (array.size == 0)
            return BSTArrayConstIterator();

        BSTArrayConstIterator begin = { static_cast<const T*>(array.data) };
        return begin;
    }

    const T* item;
};

// src: PC_PDB_2019 0x140513fb0
BSContainer::ForEachResult BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_93f22c74(
    const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& objectives)
{
    typedef BSTArrayConstIterator<BGSQuestObjective*> Iterator;
    Iterator current = Iterator::Begin(objectives);
    BGSQuestObjective* const* end;
    if (objectives.size == 0)
        end = nullptr;
    else
        end = static_cast<BGSQuestObjective* const*>(objectives.data) + objectives.size;

    for (; current.item != end; ++current.item) {
        const BGSQuestObjective* objective = *current.item;
        const uint8_t state = objective->state;
        const char* status;
        // Q14: Compare the two adjacent completed states as a byte range.
        if (static_cast<uint8_t>(state - BGSQuestObjective::Completed) <=
            BGSQuestObjective::CompletedAndDisplayed - BGSQuestObjective::Completed)
            status = "COMPLETED";
        else
            status = state == BGSQuestObjective::Displayed || state == BGSQuestObjective::FailedAndDisplayed
                ? "DISPLAYED"
                : "DORMANT";

        const char* text = objective->displayText.QString();
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%u %s %s", static_cast<unsigned int>(objective->index), text, status);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_93f22c74

// @f4 0x140514080  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_af523c50 {
class ArrayElement;

uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_ba42bccc_lambda_1f787f86(ArrayElement* element, void* first, void* second);  // visits one element with both values

// src: reasoned name. What the walk hands to each element: two values the caller set up.
struct ElementPairVisitor {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned name. A BSTArray of element pointers.
class ElementPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_af523c50(ElementPairVisitor& visitor);

    ArrayElement** Items() const { return static_cast<ArrayElement**>(data); }
};

// Visits each element with the visitor's values until one asks to stop, and returns that answer (1 when the
// walk reached the end).
uint32_t ElementPointerArray::BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_af523c50(ElementPairVisitor& functor)
{
    ArrayElement** it = size == 0 ? 0 : Items();
    ArrayElement** end = size == 0 ? 0 : Items() + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_ba42bccc_lambda_1f787f86(*it, functor.first, functor.second);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_af523c50

// @f4 0x140514100  bscore/BSTArray.h:712
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_ForEach_lambda_be15c2ae {
struct Item;
struct Context;

uint32_t TESScriptFunctions_lambda_be15c2ae_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_TESQuestStage_BSTArrayHeapAllocator_ForEach_lambda_be15c2ae(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESScriptFunctions_lambda_be15c2ae_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_ForEach_lambda_be15c2ae

// @f4 0x140514170  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_DisplayInventoryFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t DisplayInventoryFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_DisplayInventoryFunctor(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = DisplayInventoryFunctor_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_DisplayInventoryFunctor

// @f4 0x1405141e0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_DisplayInventoryFunctor {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class EntryVisitor;
class EntryKeyVisitor;  // compares each entry's first field with the key it holds

// A BSTArray of 16-byte entries.
class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void BSTArray_ForEach_DisplayInventoryFunctor(EntryVisitor& visitor) throw();
    void BSTArray_ForEach_GatherDataFunctor(EntryKeyVisitor& visitor) throw();  // the same walk with a key-matching visitor
};

// src: reasoned name. An object that keeps an entry array behind a reader/writer lock; its callers reach it
// through a pointer at +0xf8 of their owner.
class BGSInventoryList {
public:
    void BGSInventoryList_ForEach_DisplayInventoryFunctor(EntryVisitor& visitor);
    void BGSInventoryList_ForEach_GatherDataFunctor(EntryKeyVisitor& visitor);

    char unk00[0x58];
    EntryArray entries;    // 58
    char unk70[0x8];
    BSReadWriteLock lock;  // 78
};

// Visits every entry while holding the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_DisplayInventoryFunctor(EntryVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTArray_ForEach_DisplayInventoryFunctor(arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_DisplayInventoryFunctor

// @f4 0x140514230  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GatherDataFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::IsEquipped (bound in the shared symbol map under another name)
bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem* apItem, unsigned int auiStack);

// src: PC_PDB_2019 (class and field names)
class GatherDataFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arItem.pObject == pObj) {
            bHasObject = true;
            bObjectIsEquipped = BGSInventoryItem_IsEquipped_uint(&arItem, 0);
            usCount = static_cast<unsigned short>(arItem.SumStackCounts());
            result = BSContainer::Stop;
        }
        return result;
    }

    TESBoundObject* pObj;
    bool bHasObject;
    bool bObjectIsEquipped;
    unsigned short usCount;
};

// src: PC_PDB_2019 0x140514230
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(GatherDataFunctor&) const;
}   // namespace ns_BSTArray_ForEach_GatherDataFunctor

// @f4 0x1405142d0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_GatherDataFunctor {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class EntryVisitor;
class EntryKeyVisitor;  // compares each entry's first field with the key it holds

// A BSTArray of 16-byte entries.
class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void BSTArray_ForEach_DisplayInventoryFunctor(EntryVisitor& visitor) throw();
    void BSTArray_ForEach_GatherDataFunctor(EntryKeyVisitor& visitor) throw();  // the same walk with a key-matching visitor
};

// src: reasoned name. An object that keeps an entry array behind a reader/writer lock; its callers reach it
// through a pointer at +0xf8 of their owner.
class BGSInventoryList {
public:
    void BGSInventoryList_ForEach_DisplayInventoryFunctor(EntryVisitor& visitor);
    void BGSInventoryList_ForEach_GatherDataFunctor(EntryKeyVisitor& visitor);

    char unk00[0x58];
    EntryArray entries;    // 58
    char unk70[0x8];
    BSReadWriteLock lock;  // 78
};

// Visits the entries with a key-matching visitor while holding the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_GatherDataFunctor(EntryKeyVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTArray_ForEach_GatherDataFunctor(arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_GatherDataFunctor

// @f4 0x140514320  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int SetAnimationGraphVarFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = SetAnimationGraphVarFunctor_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_SetAnimationGraphVarFunctor

// @f4 0x140514440  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ba42bccc_lambda_1f787f86 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_ba42bccc_lambda_1f787f86(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_ba42bccc_lambda_1f787f86(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ba42bccc_lambda_1f787f86

// @f4 0x140514510  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_79ff84d7 {
struct BoundObject;

struct Stack
{
    const void* methods;
    uint32_t uiRefCount;
    Stack* spNextStack;
    ExtraDataList* spExtra;
    uint32_t count;
};

struct BGSInventoryItem
{
    BoundObject* object;
    Stack* stack;

    void Set(BoundObject* baseObject, uint32_t count)
    {
        object = baseObject;
        if (stack)
            stack->count = count < 1 ? 1 : count;
    }
};

struct ContainerObject
{
    uint32_t count;
    BoundObject* object;
};

struct TESContainer
{
    void* allocator;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct GatherDataFunctor
{
    BoundObject* object;
    bool bHasObject;
    bool bObjectIsEquipped;
    uint16_t count;
};

bool BGSInventoryItem_IsEquipped_uint(const BGSInventoryItem* item, uint32_t stackIndex);
uint32_t BGSInventoryItem_SumStackCounts(const BGSInventoryItem* item);

enum VisitResult
{
    Stop,
    Continue
};

struct InventoryVisitor
{
    BGSInventoryItem* item;
    GatherDataFunctor* match;

    VisitResult VisitEntry(BoundObject* object, uint32_t count)
    {
        item->Set(object, count);
        GatherDataFunctor* result = match;
        BGSInventoryItem* current = item;
        VisitResult status = Continue;
        if (current->object == result->object)
        {
            result->bHasObject = true;
            result->bObjectIsEquipped = BGSInventoryItem_IsEquipped_uint(current, 0);
            result->count = static_cast<uint16_t>(BGSInventoryItem_SumStackCounts(current));
            status = Stop;
        }
        return status;
    }

    VisitResult Visit(const ContainerObject* entry)
    {
        VisitResult status = Continue;
        if (entry)
            status = VisitEntry(entry->object, entry->count);
        return status;
    }
};

VisitResult TESContainer_ForEachContainerObject_lambda_79ff84d7(const TESContainer* inventory, InventoryVisitor* arFunc)
{
    VisitResult result = Continue;
    for (uint32_t index = 0; index < inventory->uiNumContainerObjects; ++index)
    {
        ContainerObject* entry = inventory->pContainerObjectsA[index];
        result = arFunc->Visit(entry);
        if (result != Continue)
            index = inventory->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_79ff84d7

// @f4 0x1405145e0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_d01d8ca1 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

class TESBoundObject;


struct Holder {
    Target* target;
    void* owner;
};

uint32_t TESObjectREFR_FindLeveledItemObjectFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->i_count;
        target->field_00 = record->pObj;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = TESObjectREFR_FindLeveledItemObjectFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_d01d8ca1(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d01d8ca1

// @f4 0x140514670  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_f9c45120 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t DisplayInventoryFunctor_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = DisplayInventoryFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_f9c45120(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_f9c45120

// @f4 0x1405148e0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_ModifyMapMarkerFunctor {
class SlotItem;

// src: reasoned name. A visitor whose walk stops when it returns 0.
class ModifyMapMarkerFunctor {
public:
    uint32_t ModifyMapMarkerFunctor_operator_call(SlotItem* item);  // visits one item
};

// A BSTArray of item pointers; null slots are skipped.
class SlotItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SlotItem** Items() const { return static_cast<SlotItem**>(data); }
};

// src: reasoned name. An object with a table of item arrays starting at +0x68, one 0x18-byte array per slot.
class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType_ModifyMapMarkerFunctor(int32_t slot, ModifyMapMarkerFunctor& visitor);

    char unk00[0x68];
    SlotItemArray slots[1];  // 68
};

// Visits the non-null items of one slot until the visitor returns 0.
void TESDataHandler::TESDataHandler_ForEachFormOfType_ModifyMapMarkerFunctor(int32_t aeType, ModifyMapMarkerFunctor& arFunc)
{
    SlotItemArray& items = slots[aeType];
    SlotItem** it = items.size == 0 ? 0 : items.Items();
    SlotItem** end = items.size == 0 ? 0 : items.Items() + items.size;
    for (; it != end; ++it) {
        if (*it && !arFunc.ModifyMapMarkerFunctor_operator_call(*it)) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_ModifyMapMarkerFunctor

// @f4 0x140514950  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_AddToContainerFunctor {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

class FormReceiver;

// Hands one form to the receiver (count, no flags, no extra data).
void TESLeveledList_AddCalcedObject(FormReceiver* receiver, TESForm* form, uint32_t count, bool flag, void* extra, void* owner);

// src: reasoned name. Where the accepted forms go, and how many of each.
struct AddToContainerFunctor {
    FormReceiver* rTempCont;  // 00
    uint32_t iCount;          // 08
};

// A BSTArray of form pointers.
class FormList : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    TESForm** Items() const { return static_cast<TESForm**>(data); }
};

// src: reasoned name. An object with a form list at +0x20.
class BGSListForm {
public:
    void BGSListForm_ForEachInList_AddToContainerFunctor(AddToContainerFunctor& request);

    char unk00[0x20];
    FormList forms;  // 20
};

// Hands every form of the list that passes the slot 0x2e test to the receiver.
void BGSListForm::BGSListForm_ForEachInList_AddToContainerFunctor(AddToContainerFunctor& arFunc)
{
    TESForm** it = forms.size == 0 ? 0 : forms.Items();
    TESForm** end = forms.size == 0 ? 0 : forms.Items() + forms.size;
    for (; it != end; ++it) {
        TESForm* form = *it;
        if (form->PassesCollectTest()) {
            TESLeveledList_AddCalcedObject(arFunc.rTempCont, form, arFunc.iCount, false, 0, 0);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_AddToContainerFunctor

// @f4 0x1405149f0  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_AddToRemoveAFunctor {
struct Form;
typedef bool (*FormPredicate)(const Form* form);

struct Form
{
    const FormPredicate* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;

    bool IsAccepted() const { return vtable[46](this); }
};

struct FormArrayStorage
{
    Form** entries;
    uint32_t capacity;
};

struct FormArray
{
    FormArrayStorage storage;
    uint32_t count;

    Form** GetIterator(uint32_t index, uint32_t available) const
    {
        Form** iterator = 0;
        if (available)
            iterator = storage.entries + index;
        return iterator;
    }
};

struct BGSListForm
{
    Form form;
    FormArray ArrayOfForms;
};

struct AddToRemoveAFunctor
{
    FormArray* rRemoveA;
};

struct ArrayAllocatorFunctor
{
    const void* vtable;
    FormArray* array;
};

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocatorFunctor* allocator, uint32_t capacity, uint32_t entrySize);

inline void AppendForm(FormArray* array, Form* form)
{
    ArrayAllocatorFunctor allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->storage.capacity, sizeof(Form*));
    allocator.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != UINT32_MAX)
    {
        Form** entry = array->storage.entries + index;
        if (entry)
            *entry = form;
    }
}

void BGSListForm_ForEachInList_AddToRemoveAFunctor(const BGSListForm* list, AddToRemoveAFunctor* arFunc)
{
    const uint32_t count = list->ArrayOfForms.count;
    Form** iterator = list->ArrayOfForms.GetIterator(0, count);
    Form** end = list->ArrayOfForms.GetIterator(count, count);
    for (; iterator != end; ++iterator)
    {
        Form* form = *iterator;
        if (form->IsAccepted())
            AppendForm(arFunc->rRemoveA, form);
    }
}
}   // namespace ns_BGSListForm_ForEachInList_AddToRemoveAFunctor

// @f4 0x140514cc0  shared/tesforms/character/BGSBodyPartData.h:87
class SlotHandler;

// src: reasoned name. One filled slot: its owner key at +0x100 and a flag byte at +0x114.
struct SlotData {
    char unk000[0x100];
    void* owner;        // 100
    char unk108[0xc];
    uint8_t flags;      // 114  0x20: the slot wants the handler
};

// src: reasoned name. Called for each matching slot.
class SlotHandler {
public:
    void Actor_OnCrippleLimb(SlotData* slot);
};

// src: reasoned name. An object with 26 slot pointers at +0x58.
class SlotOwner {
public:
    void BGSBodyPartData_ForEachPart_lambda_96553d88(void* owner, SlotHandler** const& handler);

    char unk00[0x58];
    SlotData* slots[26];  // 58
};

// Hands each slot that belongs to owner and has flag 0x20 set to the handler.
void SlotOwner::BGSBodyPartData_ForEachPart_lambda_96553d88(void* owner, SlotHandler** const& handler)
{
    for (int i = 0; i < 26; ++i) {
        SlotData* slot = slots[i];
        if (slot && slot->owner == owner && (slot->flags & 0x20)) {
            (*handler)->Actor_OnCrippleLimb(slot);
        }
    }
}

// @f4 0x140514e50  game/magic/ReferenceEffect.h:67
namespace ns_ReferenceEffect_InstantiateTransientHitEffect_BGSArtObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* OwnedController_ctor(void*, void*, void*, void*, void*);
void* ModelReferenceEffect_ctor_ReferenceEffectController(void*, void*);
void* ReferenceEffect_InitializeTransientHitEffect(void*, float, int);
void* OwnedCameraEffectController_ctor(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ReferenceEffect_InstantiateTransientHitEffect_BGSArtObject(void* apRefObject, void* apArt, float afTime, void* apFacingTarget, unsigned char abAttachToCamera, unsigned char abInheritRotation, void* ap3D, unsigned char abInterfaceEffect)
{
    void* value7;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* value15;
    void* result9;
    void* result10;
    void* value11;
    if (abAttachToCamera != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
        if (result2 == 0)
        {
            value7 = result2;
            goto L_d4;
        }
        result3 = OwnedCameraEffectController_ctor(result2, apArt, abInheritRotation);
        value11 = result3;
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            result4 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0);
        void* value8;
        void* value9;
        if (result5 != 0)
        {
            result6 = OwnedController_ctor(result5, apRefObject, apArt, apFacingTarget, ap3D);
            value8 = result6;
            value9 = result6;
        }
        else
        {
            value7 = result5;
            L_d4: ;
            value8 = value7;
            value9 = 0;
        }
        value11 = value9;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        result7 = MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    result8 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xd8, 0, 0);
    value15 = 0;
    if (result8 != 0)
    {
        result9 = ModelReferenceEffect_ctor_ReferenceEffectController(result8, value11);
        value15 = result9;
    }
    result10 = ReferenceEffect_InitializeTransientHitEffect(value15, afTime, abInterfaceEffect);
    return value15;
}
}   // namespace ns_ReferenceEffect_InstantiateTransientHitEffect_BGSArtObject

// @f4 0x140514fe0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESScriptFunctions_lambda_059e7a10_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESScriptFunctions_lambda_059e7a10_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10

// @f4 0x1405150c0  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor {
struct SelectedObject;
struct ObjectHandle;
struct SpinLock;

extern __declspec(thread) int32_t etMemContextS;

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
void RequestIdleFunctor_operator_call(ObjectHandle* output, SelectedObject* const* object);

struct SpinLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct SelectionAccess
{
    SpinLock* lock;

    void Enter(SpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Leave();
    }
};

struct SelectionArray
{
    uint32_t storageFlags;
    union
    {
        SelectedObject** allocated;
        SelectedObject* embedded[1];
    };
    uint32_t count;

    SelectedObject** Data()
    {
        return storageFlags & 0x80000000u ? embedded : allocated;
    }
};

struct BSAnimationGraphManager
{
    static const size_t objectsOffset = 0x40;
    static const size_t lockOffset = 0xc8;
    static const size_t selectedIndexOffset = 0xd8;

    SelectionArray& Objects()
    {
        return *reinterpret_cast<SelectionArray*>(reinterpret_cast<char*>(this) + objectsOffset);
    }

    SpinLock& Lock()
    {
        return *reinterpret_cast<SpinLock*>(reinterpret_cast<char*>(this) + lockOffset);
    }

    uint32_t SelectedIndex() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + selectedIndexOffset);
    }

    void BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(ObjectHandle* output);
};

void BSAnimationGraphManager::BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor(ObjectHandle* arFunctorC)
{
    AllocationContextScope allocation;
    allocation.Enter(0x73);

    SelectionAccess access;
    access.Enter(Lock());
    const uint32_t index = SelectedIndex();
    if (index < Objects().count)
        RequestIdleFunctor_operator_call(arFunctorC, Objects().Data() + index);
    access.Leave();

    allocation.Leave();
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_RequestIdleFunctor

// @f4 0x140515270  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSHeadPart_ctor_TESScriptFunctions {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BGSHeadPart_ctor_TESScriptFunctions();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BGSHeadPart_ctor_TESScriptFunctions()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BGSHeadPart_ctor_TESScriptFunctions

// @f4 0x1405152a0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESNPC_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESNPC_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESNPC_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESNPC_ctor

// @f4 0x1405152d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor_TESScriptFunctions {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_ctor_TESScriptFunctions

// @f4 0x140515300  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_ctor_TESScriptFunctions {
void BSTArrayBase_ctor(void*);

void* BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_ctor_TESScriptFunctions(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_ctor_TESScriptFunctions

// @f4 0x140515330  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ctor_uint {

struct BSTArrayCount
{
    uint32_t count;
};


struct PointerArray : BSTArrayHeapAllocator
{
    BSTArrayCount count;
    PointerArray* BSTArray_TESForm_BSTArrayHeapAllocator_ctor_uint(uint32_t capacity);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayCount* count);
bool BSTArrayBase_InitialReserve(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

PointerArray* PointerArray::BSTArray_TESForm_BSTArrayHeapAllocator_ctor_uint(uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
    BSTArrayBase_InitialReserve(&count, &reserve, aiReserveSize, sizeof(void*));
    return this;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140515390  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESNPC_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESNPC_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_ctor

// @f4 0x140515420  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_TESFaction_128_ctor_TESScriptFunctions {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_TESFaction_128_ctor_TESScriptFunctions(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_TESFaction_128_ctor_TESScriptFunctions

// @f4 0x140515580  shared/tesforms/gameplay/TESScriptFunctions.cpp:23748
namespace ns_ModifyMapMarkerFunctor_ctor {
struct ModifyMapMarkerFunctor;

struct ModifyMapMarkerFunctor
{
	unsigned __int64 MarkersA_pScrapHeap;
	unsigned __int64 MarkersA_pBuffer;
	unsigned int MarkersA_uiAllocSize;
	char pad14[0x4];
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned int iEnableTravel;
};

void BSTArrayBase_ctor(void*);

ModifyMapMarkerFunctor* ModifyMapMarkerFunctor_ctor(ModifyMapMarkerFunctor* apThis)
{
	apThis->MarkersA_pScrapHeap = 0;
	apThis->MarkersA_pBuffer = 0;
	apThis->MarkersA_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k18);
	apThis->u20 = 0;
	apThis->iEnableTravel = 0;
	return apThis;
}
}   // namespace ns_ModifyMapMarkerFunctor_ctor

// @f4 0x1405155c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17794
namespace ns_SetAnimationGraphVarFunctor_ctor {
// src: PC_PDB_2019 0x1405155c0
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
struct SetAnimationGraphVarFunctor {
    uint8_t name[8];   // +0
    void* pVarVal;         // +8
    void* pVarValOpt1;          // +0x10
    void* pVarValOpt2;          // +0x18
    uint8_t bSuccessful;      // +0x20
};

void* SetAnimationGraphVarFunctor_ctor(SetAnimationGraphVarFunctor* self, const char* apVarName, const char* apVarVal, const char* apVarValOpt1, const char* apVarValOpt2)
{
    BSFixedString_ctor_char(&self->name, apVarName);
    self->pVarVal = (void*)apVarVal;
    self->pVarValOpt1 = (void*)apVarValOpt1;
    self->pVarValOpt2 = (void*)apVarValOpt2;
    self->bSuccessful = 0;
    return self;
}
}   // namespace ns_SetAnimationGraphVarFunctor_ctor

// @f4 0x140515660
namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_dtor {
extern "C" void BSTArray_dtor_BSTSmartPointer_BSPathingDoor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct BSNavmeshInfoPathBase_BSScrapArrayAllocator_dtor_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSNavmeshInfoPathBase_BSScrapArrayAllocator_dtor(BSNavmeshInfoPathBase_BSScrapArrayAllocator_dtor_Struct* self)
{
    BSTArray_dtor_BSTSmartPointer_BSPathingDoor(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (self->unk08 != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->unk18 = 0;
    }
    BSTArrayBase_dtor(&self->unk18);
}
}   // namespace ns_BSNavmeshInfoPathBase_BSScrapArrayAllocator_dtor

// @f4 0x1405156a0
namespace ns_BSScrapArray_BGSHeadPart_dtor {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSHeadPart_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSHeadPartPtrArrayScrap::BSScrapArray_BGSHeadPart_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSHeadPart_dtor

// @f4 0x1405156d0
namespace ns_BSScrapArray_TESNPC_dtor {
struct TESNPC;  // TESNPC
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESNPC*, BSScrapArrayAllocator>
struct TESNPCPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESNPC_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESNPCPtrArrayScrap::BSScrapArray_TESNPC_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESNPC_dtor

// @f4 0x140515700  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSHeadPart_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSHeadPart_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_dtor

// @f4 0x140515730  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_dtor

// @f4 0x140515770  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESNPC_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESNPC_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_dtor

// @f4 0x1405157a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_TESScriptFunctions {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_TESScriptFunctions();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_TESScriptFunctions()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_dtor_TESScriptFunctions

// @f4 0x1405157d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_BSPathingDoor {
extern "C" long _InterlockedDecrement(long* value);

struct BSPathingDoor
{
    virtual void unknown000(int value);
    long uiRefCount;
};

struct Object
{
    uint8_t unknown000[0x8];
    BSPathingDoor** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_BSTSmartPointer_BSPathingDoor(Object* object)
{
    BSPathingDoor** entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSPathingDoor* entry = *entries;
                if (entry != NULL && _InterlockedDecrement(&entry->uiRefCount) == 0)
                    entry->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_BSPathingDoor

// @f4 0x1405158a0
namespace ns_BSTSmallArray_TESFaction_128_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_TESFaction_128_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTSmallArray_TESFaction_128_dtor

// @f4 0x140515900  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_void_cdecl_BSFixedString_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_void_cdecl_BSFixedString_dtor();
};

void ObjectStub::BSTThreadScrapFunction_void_cdecl_BSFixedString_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_void_cdecl_BSFixedString_dtor

// @f4 0x140515970  VC/functional:515
namespace ns_std_Func_class_dtor_TESScriptFunctions {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_TESScriptFunctions(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_TESScriptFunctions

// @f4 0x1405159b0  VC/functional:637
namespace ns_std_function_void_cdecl_BSFixedString_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_BSFixedString_dtor();
};

void ObjectStub::std_function_void_cdecl_BSFixedString_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_BSFixedString_dtor

// @f4 0x140515a00
namespace ns_BSScrapNavmeshInfoPath_dtor {
extern "C" void BSTArray_dtor_BSTSmartPointer_BSPathingDoor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct BSScrapNavmeshInfoPath
{
    uint64_t Infos_pScrapHeap;
    void* Infos_pBuffer;
    uint64_t unk10;
    uint32_t Infos_iSize;
    uint32_t unk1c;
    uint64_t Doors_pScrapHeap;
};

extern "C" void BSScrapNavmeshInfoPath_dtor(BSScrapNavmeshInfoPath* self)
{
    BSTArray_dtor_BSTSmartPointer_BSPathingDoor(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (self->Infos_pBuffer != nullptr) {
        BSScrapArrayAllocator_Deallocate(self);
        self->Infos_iSize = 0;
    }
    BSTArrayBase_dtor(&self->Infos_iSize);
}
}   // namespace ns_BSScrapNavmeshInfoPath_dtor

// @f4 0x140515a50
namespace ns_DisplayInventoryFunctor_dtor {
class ScrapHeap;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. Owns one block from the engine heap.
class DisplayInventoryFunctor {
public:
    void DisplayInventoryFunctor_dtor();

    void* OutfitString_pString;  // 00
};

// Returns the block to the heap and forgets it.
void DisplayInventoryFunctor::DisplayInventoryFunctor_dtor()
{
    void* toFree = OutfitString_pString;
    if (toFree) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(toFree, false);
        OutfitString_pString = 0;
    }
}
}   // namespace ns_DisplayInventoryFunctor_dtor

// @f4 0x140515ac0
namespace ns_ModifyMapMarkerFunctor_dtor {
struct ModifyMapMarkerFunctor {
    void* MarkersA_pScrapHeap;
    void* MarkersA_pBuffer;
    uint32_t MarkersA_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void ModifyMapMarkerFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(ModifyMapMarkerFunctor* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void ModifyMapMarkerFunctor::ModifyMapMarkerFunctor_dtor()
{
    if (MarkersA_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_ModifyMapMarkerFunctor_dtor

// @f4 0x140515af0
namespace ns_RequestIdleFunctor_dtor {
extern "C" void BSFixedString_dtor(void* self);

struct BSAnimationGraphManager {
    virtual void Release(uint32_t flags);
    uint32_t uiRefCount;
};

struct RequestIdleFunctor {
    uint64_t EventName;
    void* AnimFilePath;
    BSAnimationGraphManager* spManager;
};

extern "C" void RequestIdleFunctor_dtor(RequestIdleFunctor* self)
{
    BSAnimationGraphManager* ref = self->spManager;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&ref->uiRefCount)) == 0) {
            ref->Release(1);
        }
    }
    BSFixedString_dtor(&self->AnimFilePath);
    BSFixedString_dtor(self);
}
}   // namespace ns_RequestIdleFunctor_dtor

// @f4 0x140515b40  bsmain/Setting.h:1052
void SettingHandlerMap_SettingUpdated(void*, int);

void* SettingT_GameSettingCollection_operator_assign_int(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}

// @f4 0x140515b60  bsmain/Setting.h:1055
namespace ns_SettingT_GameSettingCollection_operator_assign_uint {
void SettingHandlerMap_SettingUpdated(void*, int);

void* SettingT_GameSettingCollection_operator_assign_uint(void* apArg1, int aiValue)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aiValue;
    SettingHandlerMap_SettingUpdated(apArg1, aiValue);
    return apArg1;
}
}   // namespace ns_SettingT_GameSettingCollection_operator_assign_uint

// @f4 0x140515b80  bsmain/Setting.h:1044
namespace ns_SettingT_GameSettingCollection_operator_assign_char {
void Setting_operator_assign_char(void* apThis);

void* SettingT_GameSettingCollection_operator_assign_char(void* apThis)
{
	Setting_operator_assign_char(apThis);
	return apThis;
}
}   // namespace ns_SettingT_GameSettingCollection_operator_assign_char

// @f4 0x140515ba0  bsmain/Setting.h:1061
namespace ns_SettingT_GameSettingCollection_operator_assign_bool {
struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};

void SettingHandlerMap_SettingUpdated(FlaggedObject* self);

FlaggedObject* SettingT_GameSettingCollection_operator_assign_bool(FlaggedObject* self, bool abValue)
{
    self->flag = (uint8_t)abValue;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace ns_SettingT_GameSettingCollection_operator_assign_bool

// @f4 0x140515bc0  bsmain/Setting.h:1055
namespace ns_SettingT_INISettingCollection_operator_assign_uint {
void SettingHandlerMap_SettingUpdated(void*, int);

void* SettingT_INISettingCollection_operator_assign_uint(void* apArg1, int aiValue)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aiValue;
    SettingHandlerMap_SettingUpdated(apArg1, aiValue);
    return apArg1;
}
}   // namespace ns_SettingT_INISettingCollection_operator_assign_uint

// @f4 0x140515be0  bsmain/Setting.h:1044
void Setting_operator_assign_char(void* apThis);

void* SettingT_INISettingCollection_operator_assign_char(void* apThis)
{
	Setting_operator_assign_char(apThis);
	return apThis;
}

// @f4 0x140515d80  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SetAnimationGraphVarFunctor {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int SetAnimationGraphVarFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SetAnimationGraphVarFunctor(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = SetAnimationGraphVarFunctor_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_SetAnimationGraphVarFunctor

// @f4 0x140515de0  shared/tesforms/gameplay/TESScriptFunctions.cpp:822
namespace ns_AddToContainerFunctor_operator_call {
struct ItemForm
{
    typedef bool (*FormPredicate)(ItemForm*);
    FormPredicate* virtualFunctions;
};

struct InventoryList;
struct InventoryStack;
struct InventoryFilter;
struct InventoryResult;

struct InventoryVisitor
{
    InventoryList* inventory;
    int32_t count;
};

void TESLeveledList_AddCalcedObject(InventoryList* inventory, ItemForm* form, int32_t count,
    InventoryStack* stack, InventoryResult* result, InventoryFilter* filter);

enum VisitResult
{
    ContinueVisit = 1
};

VisitResult AddToContainerFunctor_operator_call(InventoryVisitor* visitor, ItemForm* apForm)
{
    if (apForm->virtualFunctions[46](apForm))
    {
        TESLeveledList_AddCalcedObject(visitor->inventory, apForm, visitor->count, 0, 0, 0);
    }
    return ContinueVisit;
}
}   // namespace ns_AddToContainerFunctor_operator_call

// @f4 0x140515e30  shared/tesforms/gameplay/TESScriptFunctions.cpp:944
namespace ns_AddToRemoveAFunctor_operator_call {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

// src: reasoned name. A BSTArray of form pointers on the engine heap.
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

// src: reasoned name. A visitor that collects the forms passing the slot 0x2e test into an array.
class CollectFormsVisitor {
public:
    uint32_t AddToRemoveAFunctor_operator_call(TESForm* form);

    FormArray* forms;  // 00
};

// Appends the form when it passes the test; always asks for the next form.
uint32_t CollectFormsVisitor::AddToRemoveAFunctor_operator_call(TESForm* apForm)
{
    if (apForm->PassesCollectTest()) {
        FormArray* array = forms;
        uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                                 sizeof(TESForm*));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<TESForm**>(array->data)[index]) TESForm*(apForm);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AddToRemoveAFunctor_operator_call

// @f4 0x140515f40  game/interface/UIMessageData.h:194
// src: RTTI .?AVDefaultMessageBoxCallback@@; slot 1 of its vtable is the message box's answer handler. Its real name is
// not known yet.
class DefaultMessageBoxCallback {
public:
    virtual void DefaultMessageBoxCallback_operator_call(uint8_t button);  // vtable slot 1

    uint64_t unk08;
    void (*callback)(uint8_t button);  // 10
};

// Forwards the chosen button to the stored callback, if there is one.
void DefaultMessageBoxCallback::DefaultMessageBoxCallback_operator_call(uint8_t button)
{
    if (callback) {
        callback(button);
    }
}

// @f4 0x140516360  shared/tesforms/gameplay/TESScriptFunctions.cpp:14315
namespace ns_DisplayInventoryFunctor_operator_call_ExtraDataList {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

BSExtraData* GetOutfitItemExtraData(const ExtraDataList*);

template <class Char, int Size, class Policy> class BSStringT {
public:
    bool Set(const Char*, uint64_t);
};
class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};
int FormatBSString(BSString*, const char*, ...);

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t);

    struct Dispatch {
        void* precedingSlots[58];
        const char* (*GetName)(TESForm*);
    };
    Dispatch* dispatch;
    uint64_t formState;
    uint32_t formFlags;
    uint32_t formID;
};

class ExtraOutfitItem {
public:
    unsigned char extraData[0x18];
    uint32_t outfitID;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit(void (*callback)());

class DisplayInventoryFunctor {
public:
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);

private:
    BSString OutfitString;
};

// src: PC_PDB_2019 0x140516360
BSContainer::ForEachResult DisplayInventoryFunctor::operator()(const ExtraDataList& arExtra)
{
    const ExtraOutfitItem* extra =
        reinterpret_cast<const ExtraOutfitItem*>(GetOutfitItemExtraData(&arExtra));
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    const char* empty = BSFixedString_QEmptyString_empty.QString();
    OutfitString.Set(empty, 0);
    if (extra) {
        TESForm* outfit = TESForm::GetFormByNumericID(extra->outfitID);
        if (outfit) {
            TESForm::Dispatch* dispatch = outfit->dispatch;
            uint32_t id = outfit->formID;
            const char* name = dispatch->GetName(outfit);
            FormatBSString(&OutfitString, " - Outfit '%s (%08X)'", name, id);
            return BSContainer::Continue;
        }
        FormatBSString(&OutfitString, " - Outfit 'MISSING (%08X)'", extra->outfitID);
    }
    return BSContainer::Continue;
}
}   // namespace ns_DisplayInventoryFunctor_operator_call_ExtraDataList

// @f4 0x140516430  shared/tesforms/gameplay/TESScriptFunctions.cpp:11704
namespace ns_GatherDataFunctor_operator_call {
// src: reasoned name. An entry keyed by its first field, followed by a chain of nodes.
class KeyedNodeEntry {
public:
    uint8_t BGSInventoryItem_IsEquipped_uint(uint32_t index) const;  // a byte of the index-th node of the chain
    uint32_t BGSInventoryItem_SumStackCounts() const;               // the sum of the chain's counts

    void* key;    // 00
    void* chain;  // 08
};

// src: reasoned name. A visitor that looks for the entry with its key and records what it found.
class FindKeyedEntryVisitor {
public:
    uint32_t GatherDataFunctor_operator_call(KeyedNodeEntry* entry);

    void* key;          // 00
    bool found;         // 08
    uint8_t firstByte;  // 09
    uint16_t total;     // 0a
};

// On the entry with the key: records the first node's byte and the chain total, then stops the walk (0);
// otherwise asks for the next entry (1).
uint32_t FindKeyedEntryVisitor::GatherDataFunctor_operator_call(KeyedNodeEntry* arItem)
{
    if (arItem->key == key) {
        found = true;
        firstByte = arItem->BGSInventoryItem_IsEquipped_uint(0);
        total = static_cast<uint16_t>(arItem->BGSInventoryItem_SumStackCounts());
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_GatherDataFunctor_operator_call

// @f4 0x140516780
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSPathingDoor {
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

void* BSTSmartPointer_scalar_deleting_dtor_BSPathingDoor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSPathingDoor

// @f4 0x1405167f0
namespace ns_std_Func_base_scalar_deleting_dtor_TESScriptFunctions {
struct MemoryManager;
class BSFixedString;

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

// The stored callable of a std::function<void(BSFixedString&)> that lives on the game heap.
class FixedStringCallback : public std::_Func_base<void, BSFixedString&>
{
public:
    FixedStringCallback* std_Func_base_scalar_deleting_dtor_TESScriptFunctions(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
FixedStringCallback* FixedStringCallback::std_Func_base_scalar_deleting_dtor_TESScriptFunctions(uint32_t flags)
{
    this->std::_Func_base<void, BSFixedString&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_TESScriptFunctions

// @f4 0x140516840
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fad6a62d {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_BSFixedString;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_fad6a62d(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_BSFixedString;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_fad6a62d

// @f4 0x140516890
namespace ns_DefaultMessageBoxCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IMessageBoxCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* DefaultMessageBoxCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_DefaultMessageBoxCallback_scalar_deleting_dtor

// @f4 0x1405168e0
namespace ns_GraphVarTypeQuery_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAnimGraphVisit_BShkbVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* GraphVarTypeQuery_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GraphVarTypeQuery_scalar_deleting_dtor

// @f4 0x140516940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSHeadPart_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSHeadPart_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSHeadPart_BSScrapArrayAllocator_Clear

// @f4 0x140516970  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x3F8];
    uint32_t unk408;
};

extern "C" void BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear(BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear_Struct* self, uint8_t abFreeMemory)
{
    void* ptr;
    if ((self->flags & 0x80000000U) != 0) {
        ptr = (reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        if (abFreeMemory != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->unk408 = 0;
    }
}
}   // namespace ns_BSTArray_TESFaction_BSTSmallArrayHeapAllocator_1024_Clear

// @f4 0x1405169b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESNPC_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESNPC_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESNPC_BSScrapArrayAllocator_Clear

// @f4 0x1405169e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_TESScriptFunctions {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_TESScriptFunctions(bool enable);
};

void NiCamera::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_TESScriptFunctions(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Clear_TESScriptFunctions

// @f4 0x140516a10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_BSPathingDoor {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};


// src: reasoned name. A scrap-heap array of NiPointers: the allocator (heap, block, capacity) and the count at +0x18.
class ScrapPointerArray {
public:
    void BSScrapArrayAllocator_Deallocate();  // returns the block to its scrap heap (the scrap allocator's Deallocate)
    void BSTArray_Clear_BSTSmartPointer_BSPathingDoor(bool freeMemory);

    ScrapHeap* heap;    // 00
    NiPointer* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Drops every element's reference, optionally gives the block back, and empties the array.
void ScrapPointerArray::BSTArray_Clear_BSTSmartPointer_BSPathingDoor(bool abFreeMemory)
{
    if (data) {
        NiPointer* item = data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            item[i].~NiPointer();
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_BSPathingDoor

// @f4 0x140516ae0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPathingDoor {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void BSTArray_DestructItems_BSPathingDoor(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::BSTArray_DestructItems_BSPathingDoor(uint32_t aiStartIndex, uint32_t aiCount)
{
    NiPointer* item = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace ns_BSTArray_DestructItems_BSPathingDoor

// @f4 0x140516b30  bsdevices/BSInputEnableManager.h:349
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void BSInputEnableManager_EnableOtherEvent(uint64_t manager, uint32_t first, uint32_t second, uint8_t flag, uint32_t fourth);

void BSInputEnableLayer_EnableOtherEvent(const uint32_t& source, uint32_t second, uint8_t flag, uint32_t fourth)
{
    BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, source, second, flag, fourth);
}

// @f4 0x140516cc0  shared/tesforms/world/TESImageSpaceModifier.h:445
namespace ns_TESImageSpaceModifier_GetGetHit {

// src: RTTI .?AVTESImageSpaceModifier@@ (a TESForm)
class TESImageSpaceModifier : public TESForm {
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its id

extern bool TESImageSpaceModifier_bAllowGetHit;                   // set once the game data is loaded
extern TESImageSpaceModifier* TESImageSpaceModifier_pGetHit;  // the cached modifier

// src: reasoned name. Returns the image space modifier with form id 0x162, looked up once and cached; null while
// the game data is not loaded.
TESImageSpaceModifier* TESImageSpaceModifier_GetGetHit()
{
    if (!TESImageSpaceModifier_bAllowGetHit) {
        return 0;
    }
    if (!TESImageSpaceModifier_pGetHit) {
        TESImageSpaceModifier_pGetHit = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(0x162));
    }
    return TESImageSpaceModifier_pGetHit;
}
}   // namespace ns_TESImageSpaceModifier_GetGetHit

// @f4 0x140516d70  bsmain/Setting.h:829
// src: reasoned name. An entry found by its name, which it keeps at +0x10.
struct NamedEntry {
    char unk00[0x10];
    const char* name;  // 10
};

// src: modding community (BSSimpleList: an inline head node; an empty list has no item and no next node)
struct NamedEntryNode {
    NamedEntry* item;      // 00
    NamedEntryNode* next;  // 08
};

// src: reasoned name. An owner with a list of named entries at +0x118.
class NamedEntryOwner {
public:
    NamedEntry* SettingCollectionList_Setting_GetPtr(const char* name);

    char unk000[0x118];
    NamedEntryNode entries;  // 118
};

// Returns the entry whose name equals name (case-insensitive), or null.
NamedEntry* NamedEntryOwner::SettingCollectionList_Setting_GetPtr(const char* name)
{
    NamedEntry* found = 0;
    if (name) {
        for (NamedEntryNode* node = &entries; node && (node->next || node->item); node = node->next) {
            NamedEntry* entry = node->item;
            if (_stricmp(entry->name, name) == 0) {
                found = entry;
                break;
            }
        }
    }
    return found;
}

// @f4 0x140516e20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_TESForm_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140516f50  shared/ai/ActorValue.h:222
namespace ns_ActorValue_QIGNORE_CRIPPLED_LIMBS {
// ActorValue_QIGNORE_CRIPPLED_LIMBS: the pointer at +0xF8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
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
    void*    value;  // F8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QIGNORE_CRIPPLED_LIMBS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QIGNORE_CRIPPLED_LIMBS

// @f4 0x140517060  bshavok/bhkCharacterController.h:611
extern "C" {
    uint32_t hknpCharacterContext_getState(void* param);
}

struct bhkCharacterController_QIsFlying_Param {
    uint8_t unk00[0x2a0];
};

bool bhkCharacterController_QIsFlying(bhkCharacterController_QIsFlying_Param* self) {
    bhkCharacterController_QIsFlying_Param* target = reinterpret_cast<bhkCharacterController_QIsFlying_Param*>(reinterpret_cast<uint8_t*>(self) + 0x2a0);
    uint32_t result = hknpCharacterContext_getState(target);
    return (result == 4);
}

// @f4 0x140517150  shared/formcomponents/TESActorBaseData.h:216

// Marks the actor base essential or not. An essential actor is no longer only protected, so the
// protected flag (0x800) is cleared first.
void TESActorBaseData::SetEssential(bool essential)
{
    if (essential) {
        SetFlagBit(0x800, false, true);
    }
    SetFlagBit(2, essential, true);
}

// @f4 0x1405172f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17766
namespace ns_GraphVarTypeQuery_Visit {
typedef int (*Callback)(__int64, __int64);
extern __int64 imp_stricmp;

int GraphVarTypeQuery_Visit(__int64 obj, __int64 apNode)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int cursor;
    __int64 index;
    __int64 cursor2;
    if (apNode != 0) {
        ptr = *(__int64*)(apNode + 0xc8);
        if (ptr != 0) {
            ptr2 = *(__int64*)(ptr + 0x68);
            if (ptr2 != 0) {
                cursor = 0;
                if (*(int*)(ptr2 + 0x38) > (int)cursor) {
                    index = cursor;
                    cursor2 = cursor;
                    again:
                    if (*(int*)(obj + 0x18) == -1) {
                        if ((unsigned int)((Callback)imp_stricmp)(*(__int64*)(cursor2 + *(__int64*)(ptr2 + 0x30)) & -2, *(__int64*)(obj + 0x20)) == 0) {
                            *(int*)(obj + 0x18) = (unsigned int)*((char*)*(__int64*)((char*)*(__int64*)(apNode + 0xc8) + 0x20) + index + 4);
                        }
                        ++cursor;
                        cursor2 += 8;
                        index += 6;
                        if ((int)cursor < *(int*)(ptr2 + 0x38)) goto again;
                    }
                    return BSAnimGraphVisit::Stop;
                }
                return BSAnimGraphVisit::Stop;
            }
        }
        return BSAnimGraphVisit::Stop;
    }
    return BSAnimGraphVisit::Stop;
}
}   // namespace ns_GraphVarTypeQuery_Visit

// @f4 0x1405173e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_fad6a62d {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_fad6a62d;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62d
{
};

struct Lambdafad6a62dFuncImpl
{
    template <class Other>
    Lambdafad6a62dFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_fad6a62d), callee(func), allocator(al)
    {
    }
    Lambdafad6a62dFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdafad6a62d callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdafad6a62dFuncImpl* Lambdafad6a62dFuncImpl::_Copy(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdafad6a62dFuncImpl(callee);
    return static_cast<Lambdafad6a62dFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Copy_lambda_fad6a62d

// @f4 0x140517450  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_fad6a62d {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62dFuncImpl
{
    virtual Lambdafad6a62dFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafad6a62dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafad6a62dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafad6a62dFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_fad6a62d

// @f4 0x1405174b0  VC/functional:239
void BSFixedString_operator_shl(void*, const char*);

void std_Func_impl_Do_call_lambda_fad6a62d(void* apArg1, void* apArg2)
{
    BSFixedString_operator_shl(apArg2, "console");
}

// @f4 0x1405174c0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_fad6a62d_0_Get_TESScriptFunctions(void* self) { return self; }

// @f4 0x1405174d0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_fad6a62d_0_Get_TESScriptFunctions_2(void* self) { return self; }

// @f4 0x1405174e0  VC/functional:239
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_fad6a62d(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x1405174f0  VC/functional:515
namespace ns_std_Func_class_Local_TESScriptFunctions {
class NiPointer {
public:
    bool std_Func_class_Local_TESScriptFunctions();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_TESScriptFunctions()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_TESScriptFunctions

// @f4 0x140517500  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_fad6a62d {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fad6a62d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_lambda_fad6a62d;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdafad6a62d
{
};

struct Lambdafad6a62dFuncImpl
{
    template <class Other>
    Lambdafad6a62dFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_lambda_fad6a62d), callee(func), allocator(al)
    {
    }
    Lambdafad6a62dFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdafad6a62d callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdafad6a62dFuncImpl* Lambdafad6a62dFuncImpl::_Move(void* _Where)
{
    if (_Where == 0)
        _Where = allocator.allocate(1);
    new (_Where) Lambdafad6a62dFuncImpl(callee);
    return static_cast<Lambdafad6a62dFuncImpl*>(_Where);
}
}   // namespace ns_std_Func_impl_Move_lambda_fad6a62d

// @f4 0x140517580  VC/functional:239
extern void* lambda_fad6a62d_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1436f0e80.
void* std_Func_impl_Target_type_lambda_fad6a62d()
{
    return &lambda_fad6a62d_RTTI_Type_Descriptor;
}

// @f4 0x140517590  VC/functional:515
namespace ns_std_Func_class_Tidy_TESScriptFunctions {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_TESScriptFunctions(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TESScriptFunctions

// @f4 0x1405175c0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_fad6a62d {
// The game's heap manager and its per-thread scrap heap; only the calls used here are declared.
class ScrapHeap {
public:
    void* ScrapHeap_Allocate(size_t size, uint32_t alignment);  // ScrapHeap::Allocate (public modding-community name)
    void ScrapHeap_Deallocate(void* block);  // ScrapHeap::Deallocate (public modding-community name)
};

class MemoryManager {
public:
    ScrapHeap* MemoryManager_GetThreadScrapHeap();  // MemoryManager::GetThreadScrapHeap (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: public modding-community name. The allocator behind scrap-heap arrays; this instance serves arrays
// of 16-byte elements, and its deallocate twin follows it.
class BSScrapArrayAllocator {
public:
    void* BSTThreadScrapSTLAllocator_allocate_lambda_fad6a62d(size_t count);  // BSScrapArrayAllocator::Allocate
};

// Takes room for count 16-byte elements, 8-byte aligned, from the calling thread's scrap heap.
void* BSScrapArrayAllocator::BSTThreadScrapSTLAllocator_allocate_lambda_fad6a62d(size_t aiCount)
{
    size_t size = aiCount * 16;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap()->ScrapHeap_Allocate(size, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_fad6a62d

// @f4 0x140517730  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_fad6a62d {
// The game's heap manager and its per-thread scrap heap; only the calls used here are declared.
class ScrapHeap {
public:
    void ScrapHeap_Deallocate(void* block);  // ScrapHeap::Deallocate (public modding-community name)
};

class MemoryManager {
public:
    ScrapHeap* MemoryManager_GetThreadScrapHeap();  // MemoryManager::GetThreadScrapHeap (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: public modding-community name. The allocator behind scrap-heap arrays; its allocate twin sits just
// before this function and requests count * 16 bytes from the same scrap heap.
class BSScrapArrayAllocator {
public:
    void BSTThreadScrapSTLAllocator_deallocate_lambda_fad6a62d(void* block);  // BSScrapArrayAllocator::Deallocate
};

// Returns an array buffer to the calling thread's scrap heap.
void BSScrapArrayAllocator::BSTThreadScrapSTLAllocator_deallocate_lambda_fad6a62d(void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap()->ScrapHeap_Deallocate(apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_fad6a62d

// @f4 0x1429d19a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions

// @f4 0x1429d19d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptFunctions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d19e0  bscore/BSTScatterTable.h:163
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

// @f4 0x1429d1a30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions

// @f4 0x1429d1a40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions

// @f4 0x1429d1a50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions

// @f4 0x1429d1a60  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions);
}

// @f4 0x1429d1a70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions

// @f4 0x1429d1a80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptFunctions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptFunctions

// @f4 0x1429d1a90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions

// @f4 0x1429d1aa0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions);
}

// @f4 0x1429d1ab0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions {
void atexit_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions

// @f4 0x1429d1ac0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESScriptFunctions {
extern float DEG_1_TESScriptFunctions;
extern float real_41700000;
extern float DEG_15_TESScriptFunctions;

void init_DEG_15_TESScriptFunctions()
{
	DEG_15_TESScriptFunctions = real_41700000 * DEG_1_TESScriptFunctions;
}
}   // namespace ns_init_DEG_15_TESScriptFunctions

// @f4 0x1429d1ae0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_TESScriptFunctions {
extern float DEG_1_TESScriptFunctions;
extern float real_43340000;
extern float DEG_180_TESScriptFunctions;

void init_DEG_180_TESScriptFunctions()
{
	DEG_180_TESScriptFunctions = real_43340000 * DEG_1_TESScriptFunctions;
}
}   // namespace ns_init_DEG_180_TESScriptFunctions

// @f4 0x1429d1b00  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESScriptFunctions;
extern float DEG_1_TESScriptFunctions;

void init_DEG_1_TESScriptFunctions()
{
    DEG_1_TESScriptFunctions = DEG_TO_RAD_TESScriptFunctions;
}

// @f4 0x1429d1b20  bscore/bscoremath.h:58
namespace ns_init_DEG_360_TESScriptFunctions {
extern float DEG_1_TESScriptFunctions;
extern float real_43b40000;
extern float DEG_360_TESScriptFunctions;

void init_DEG_360_TESScriptFunctions()
{
	DEG_360_TESScriptFunctions = real_43b40000 * DEG_1_TESScriptFunctions;
}
}   // namespace ns_init_DEG_360_TESScriptFunctions

// @f4 0x1429d1b40  bscore/bscoremath.h:49
namespace ns_init_DEG_45_TESScriptFunctions {
extern float DEG_1_TESScriptFunctions;
extern float real_42340000;
extern float DEG_45_TESScriptFunctions;

void init_DEG_45_TESScriptFunctions()
{
	DEG_45_TESScriptFunctions = real_42340000 * DEG_1_TESScriptFunctions;
}
}   // namespace ns_init_DEG_45_TESScriptFunctions

// @f4 0x1429d1b60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESScriptFunctions[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptFunctions()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScriptFunctions, 0);
}

// @f4 0x1429d1b70  shared/tesforms/gameplay/TESScriptFunctions.cpp:357
extern unsigned char ScriptUtil_LastCreatedReferenceArray[];
extern unsigned char ScriptUtil_LastCreatedReferenceArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ScriptUtil_LastCreatedReferenceArray();

void init_ScriptUtil_LastCreatedReferenceArray()
{
    BSTArrayHeapAllocator_ctor(ScriptUtil_LastCreatedReferenceArray);
    BSTArrayBase_ctor(ScriptUtil_LastCreatedReferenceArray_iSize);
    atexit_atonexit(atexit_ScriptUtil_LastCreatedReferenceArray);
}

// @f4 0x1429d1ba0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions {
extern float fHk2BSScaleSC_TESScriptFunctions;
extern float fBS2HkScaleSC_TESScriptFunctions;

void init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions()
{
    fBS2HkScaleSC_TESScriptFunctions = 1.0f / fHk2BSScaleSC_TESScriptFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScriptFunctions

// @f4 0x1429d1bc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions {
extern float DEG_15_TESScriptFunctions;
extern float fMaxAngleToConsiderForwardC_TESScriptFunctions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions()
{
    fMaxAngleToConsiderForwardC_TESScriptFunctions = DEG_15_TESScriptFunctions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptFunctions

// @f4 0x1429d1be0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions {
extern float DEG_15_TESScriptFunctions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions = DEG_15_TESScriptFunctions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESScriptFunctions

// @f4 0x1429d1c00  bspathfinding/MovementDefines.h:205
extern float DEG_1_TESScriptFunctions;
extern float fSmallAngleS_TESScriptFunctions;

void init_Movement_Constants_fSmallAngleS_TESScriptFunctions()
{
    fSmallAngleS_TESScriptFunctions = DEG_1_TESScriptFunctions;
}

// @f4 0x1429d1c20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions {
extern float DEG_1_TESScriptFunctions;
extern float fSmallAngleSpeedS_TESScriptFunctions;

void init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions()
{
    fSmallAngleSpeedS_TESScriptFunctions = DEG_1_TESScriptFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptFunctions

// @f4 0x1429d1c40  shared/tesforms/gameplay/TESScriptFunctions.cpp:362
namespace ns_init_ScriptUtil_pEnableLayer {
void atexit_ScriptUtil_pEnableLayer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ScriptUtil_pEnableLayer()
{
    atexit_atonexit(atexit_ScriptUtil_pEnableLayer);
}
}   // namespace ns_init_ScriptUtil_pEnableLayer

// @f4 0x1429d1c50  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_TESScriptFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESScriptFunctions, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions

// @f4 0x1429d1c80  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESScriptFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions();

void init_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESScriptFunctions, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions);
}

// @f4 0x1429d1cb0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions {
class BSFixedString;

extern BSFixedString sSelfVarNameC_TESScriptFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESScriptFunctions, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESScriptFunctions

// @f4 0x1429d1ce0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_TESScriptFunctions {
class BSFixedString;

extern BSFixedString sStateVarNameC_TESScriptFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_TESScriptFunctions()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESScriptFunctions, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESScriptFunctions

// @f4 0x1429d1d10  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESScriptFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESScriptFunctions, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions

// @f4 0x1429d1d40  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_TESScriptFunctions;
extern float vBS2HkScaleSC_TESScriptFunctions;
extern float vBS2HkScaleSC_m128_f32_1_TESScriptFunctions;
extern float vBS2HkScaleSC_m128_f32_2_TESScriptFunctions;

// Stores one shared float constant into three consecutive float globals.
void init_bhkConvert_vBS2HkScaleSC_TESScriptFunctions()
{
    vBS2HkScaleSC_TESScriptFunctions = fBS2HkScaleSC_TESScriptFunctions;
    vBS2HkScaleSC_m128_f32_1_TESScriptFunctions = fBS2HkScaleSC_TESScriptFunctions;
    vBS2HkScaleSC_m128_f32_2_TESScriptFunctions = fBS2HkScaleSC_TESScriptFunctions;
}

// @f4 0x1429d1d70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float fHk2BSScaleSC_TESScriptFunctions;
extern float vHk2BSScaleSC_TESScriptFunctions;
extern float vHk2BSScaleSC_m128_f32_1_TESScriptFunctions;
extern float vHk2BSScaleSC_m128_f32_2_TESScriptFunctions;

void init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions()
{
    float value = fHk2BSScaleSC_TESScriptFunctions;
    vHk2BSScaleSC_TESScriptFunctions = value;
    vHk2BSScaleSC_m128_f32_1_TESScriptFunctions = value;
    vHk2BSScaleSC_m128_f32_2_TESScriptFunctions = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptFunctions

// @f4 0x142b6c6a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptFunctions

// @f4 0x142b6c700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptFunctions

// @f4 0x142b6c710
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptFunctions()
{
}

// @f4 0x142b6c720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptFunctions

// @f4 0x142b6c730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_TESScriptFunctions

// @f4 0x142b6c740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESScriptFunctions

// @f4 0x142b6c750
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptFunctions()
{
}

// @f4 0x142b6c760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_TESScriptFunctions

// @f4 0x142b6c770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_TESScriptFunctions

// @f4 0x142b6c780
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_TESScriptFunctions;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_TESScriptFunctions); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESScriptFunctions

// @f4 0x142b6c790
namespace ns_atexit_ScriptUtil_LastCreatedReferenceArray {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ScriptUtil_LastCreatedReferenceArray;
void BSTArray_DestructItems_BGSProcedureStayAway(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_ScriptUtil_LastCreatedReferenceArray()
{
    if (ScriptUtil_LastCreatedReferenceArray.heap.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&ScriptUtil_LastCreatedReferenceArray, 0, ScriptUtil_LastCreatedReferenceArray.base.size);
        ScriptUtil_LastCreatedReferenceArray.heap.Deallocate();
        ScriptUtil_LastCreatedReferenceArray.base.size = 0;
    }
    BSTArrayBase_dtor(&ScriptUtil_LastCreatedReferenceArray.base);
    BSTArrayHeapAllocator_dtor(&ScriptUtil_LastCreatedReferenceArray.heap);
}
}   // namespace ns_atexit_ScriptUtil_LastCreatedReferenceArray

// @f4 0x142b6c7f0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* ScriptUtil_pEnableLayer;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void atexit_ScriptUtil_pEnableLayer()
{
    void* value = ScriptUtil_pEnableLayer;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
}

// @f4 0x142b6c850
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESScriptFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions() { BSFixedString_dtor(&sBaseObjectNameC_TESScriptFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESScriptFunctions

// @f4 0x142b6c860
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESScriptFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions() { BSFixedString_dtor(&sEmptyStateNameC_TESScriptFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESScriptFunctions

// @f4 0x142b6c870
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESScriptFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions() { BSFixedString_dtor(&sSelfVarNameC_TESScriptFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESScriptFunctions

// @f4 0x142b6c880
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESScriptFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESScriptFunctions() { BSFixedString_dtor(&sStateVarNameC_TESScriptFunctions); }

// @f4 0x142b6c890
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESScriptFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESScriptFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESScriptFunctions
