// src/f4staging/f4blk_140540000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140540040
namespace f4m_140540040 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_a5f6bec27ce70096ed4d6e4ff5d588cb;
typedef lambda_a5f6bec27ce70096ed4d6e4ff5d588cb LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult FUN_14053f430(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult FUN_1405403c0(const lambda_a5f6bec27ce70096ed4d6e4ff5d588cb& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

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
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* DAT_145aa4288;

// src: PC_PDB_2019 0x140540040
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->FUN_14053f430(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->FUN_1405403c0(arFunc);
    }
    goto done;

visitInterior:
    result = interior->FUN_1405403c0(arFunc);
done:
    return result;
}
}   // namespace f4m_140540040

// @f4 0x1405400d0
namespace f4m_1405400d0 {
struct BGSQuestObjective;

enum QUEST_OBJECTIVE_STATE : int;

struct BGSQuestObjectiveArray1405400d0 {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        BGSQuestObjective** current;
        Iterator(BGSQuestObjective** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        BGSQuestObjective* operator*() const { return *current; }
    };

    Iterator begin() const
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSQuestObjective**>(items.data));
    }
    Iterator end() const
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSQuestObjective**>(items.data) + itemCount.size);
    }
};

struct TESQuest1405400d0 {
    uint8_t pad00[0x118];
    BGSQuestObjectiveArray1405400d0 m_listObjectives;
};

struct lambda_6a8ffa4d74489b61d42f742f3337dc81 {
};

extern "C" void FUN_140577840(BGSQuestObjective* objective, QUEST_OBJECTIVE_STATE state);

// src: PC_PDB_2019 0x1405400d0
void FUN_1405400d0(const TESQuest1405400d0* quest, const lambda_6a8ffa4d74489b61d42f742f3337dc81& arFunctor)
{
    for (BGSQuestObjectiveArray1405400d0::Iterator it = quest->m_listObjectives.begin(), end = quest->m_listObjectives.end(); it != end; ++it) {
        BGSQuestObjective* objective = *it;
        FUN_140577840(objective, static_cast<QUEST_OBJECTIVE_STATE>(1));
        FUN_140577840(objective, static_cast<QUEST_OBJECTIVE_STATE>(3));
    }
}
}   // namespace f4m_1405400d0

// @f4 0x1405401b0
namespace f4m_1405401b0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class TableVisitor;

// src: reasoned name. A table walked under the manager's spin lock.
class GuardedTable {
public:
    // Visits each entry. The game keeps no unwind state across this call, so it is declared as not throwing.
    void FUN_14053fbb0(TableVisitor& visitor) throw();
};

// src: reasoned name. A manager with a spin lock at +0x630 that guards the table at +0x7f8.
class GuardedTableOwner {
public:
    void FUN_1405401b0(TableVisitor& visitor);

    char unk000[0x630];
    BSSpinLock lock;  // 630
    char unk638[0x7f8 - 0x638];
    GuardedTable table;  // 7f8
};

// Visits the table while holding the spin lock.
void GuardedTableOwner::FUN_1405401b0(TableVisitor& visitor)
{
    BSAutoSpinLock locker(&lock);
    table.FUN_14053fbb0(visitor);
}
}   // namespace f4m_1405401b0

// @f4 0x140540230
namespace f4m_140540230 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class ReverseItem;

// src: reasoned name. A visitor called with each item, newest first; it returns 1 to go on. The game keeps no
// unwind state across the call, so it is declared as not throwing.
class ReverseVisitor {
public:
    uint32_t FUN_140536680(ReverseItem* item) throw();
};

// src: reasoned name. An owner with an item array at +0x70 (count at +0x80) guarded by the spin lock at +0xc0.
class GuardedItemOwner {
public:
    uint32_t FUN_140540230(ReverseVisitor& visitor);

    char unk00[0x70];
    ReverseItem** items;  // 70
    uint32_t capacity;    // 78
    uint32_t pad7c;       // 7c
    uint32_t count;       // 80
    char unk84[0xc0 - 0x84];
    BSSpinLock lock;  // c0
};

// Visits the items from the last to the first while holding the spin lock, until the visitor asks to stop;
// returns the visitor's last answer (1 when every item was visited).
uint32_t GuardedItemOwner::FUN_140540230(ReverseVisitor& visitor)
{
    BSAutoSpinLock locker(&lock);
    uint32_t result = 1;
    for (int64_t i = static_cast<int32_t>(count - 1); i >= 0 && result == 1; --i) {
        ReverseItem* item = items[i];
        result = visitor.FUN_140536680(item);
    }
    return result;
}
}   // namespace f4m_140540230

// @f4 0x1405404a0
namespace f4m_1405404a0 {
namespace BSContainer {
    enum ForEachResult : uint32_t { kContinue = 1 };
}

struct TESBoundObject;
struct TESObjectREFR;
struct TESForm;
struct TBO_InstanceData;
struct Actor;
struct BGSEquipSlot;
struct INSTANCE_FILTER;

struct ExtraDataList {
    uint32_t refCount;
};

struct SmartPtr {
    ExtraDataList* ptr;
};

struct Stack {
    void* pad00;
    void* pad08;
    Stack* next;
    ExtraDataList* extra;
    uint32_t count;
    uint8_t flags;
};

struct Item {
    void* pObject;
    Stack* spStackData;
};

struct Lambda {
    TESObjectREFR** refr;
    TESBoundObject** object;
    Actor** actor;
    uint32_t* count;
};

struct RefObject {
    virtual void Release(uint32_t flags) = 0;
    volatile long refCount;
};

struct Instance {
    void* form;
    RefObject* extra;
};

extern "C" {
    extern void* DAT_1459d75c8;
    extern int DAT_1438cce00;
    extern char DAT_1438cc980;

    void FUN_1403fbb00(TESObjectREFR*, TESBoundObject*, SmartPtr*, uint32_t, TESBoundObject*, const INSTANCE_FILTER*, const TESBoundObject*);
    void FUN_1402f7b50(Instance*, TESForm*, TBO_InstanceData*);
    bool FUN_140e1bcd0(void*, Actor*, const Instance&, uint32_t, uint32_t, const BGSEquipSlot*, bool, bool, bool, bool, bool);
    void FUN_140080790(ExtraDataList*);
    void FUN_141b0f450(char*, int*);
    void FUN_141b0f2e0(char*, void*, bool);
}

struct lambda_370534308edc92bbeaeaa17d993f7d04 {
    TESObjectREFR** refr;
    TESBoundObject** object;
    Actor** actor;
    uint32_t* count;
};

struct BGSInventoryItem {
    void* pObject;
    Stack* spStackData;

    // src: PC_PDB_2019 0x1405404a0
    BSContainer::ForEachResult ForEachStack(const lambda_370534308edc92bbeaeaa17d993f7d04& arFunctor) const;
};

static inline bool HasStack_1405404a0(const Stack* p) { if (p) return true; return false; }

BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const lambda_370534308edc92bbeaeaa17d993f7d04& lambda) const
{
    Stack* stack = spStackData;
    ExtraDataList* held = 0;
    while (HasStack_1405404a0(stack)) {
        ExtraDataList* extra = stack->extra;
        held = 0;
        if (extra != 0) {
            _InterlockedIncrement(reinterpret_cast<long*>(&extra->refCount));
            held = extra;
        }
        uint32_t count = stack->count;
        SmartPtr sp;
        sp.ptr = held;
        if (held != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
        FUN_1403fbb00(*lambda.refr, *lambda.object, &sp, count, 0, 0, 0);
        if ((stack->flags & 7) != 0 && *lambda.actor != 0) {
            Instance inst;
            FUN_1402f7b50(&inst, (TESForm*)*lambda.object, 0);
            FUN_140e1bcd0(DAT_1459d75c8, *lambda.actor, inst, *lambda.count, 1, 0, false, false, true, false, false);
            RefObject* pExtra = inst.extra;
            if (pExtra != 0 && _InterlockedDecrement(&pExtra->refCount) == 0)
                pExtra->Release(1);
        }
        ++*lambda.count;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            FUN_140080790(held);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, held, false);
        }
        stack = stack->next;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405404a0

// @f4 0x140540840
namespace f4m_140540840 {
class ListedObject;
class ObjectTarget;

// src: reasoned name. An object kept in the list; 0x1405f90b0 applies the target to it.
class ListedObject {
public:
    void FUN_1405f90b0(ObjectTarget* target, bool flag);
};

// A BSTArray of object pointers.
class ListedObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ListedObject** Items() const { return static_cast<ListedObject**>(data); }
};

// src: reasoned name. An owner with an object list at +0x100.
class ListedObjectOwner {
public:
    void FUN_140540840(ObjectTarget* const& target);

    char unk000[0x100];
    ListedObjectArray objects;  // 100
};

// Applies the target to every listed object, with the flag set.
void ListedObjectOwner::FUN_140540840(ObjectTarget* const& target)
{
    ListedObject** it = objects.size == 0 ? 0 : objects.Items();
    ListedObject** end = objects.size == 0 ? 0 : objects.Items() + objects.size;
    for (; it != end; ++it) {
        (*it)->FUN_1405f90b0(target, true);
    }
}
}   // namespace f4m_140540840

// @f4 0x1405408c0
namespace f4m_1405408c0 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

// src: reasoned reader for the packed variable user flags
class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;
    size_t consumed;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult ForEachVariable(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace f4m_1405408c0

// @f4 0x1405409e0
namespace f4m_1405409e0 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

// src: reasoned reader for the packed variable user flags
class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;
    size_t consumed;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult FUN_1405409e0(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::FUN_1405409e0(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->FUN_1405409e0(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->FUN_1405409e0(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace f4m_1405409e0

// @f4 0x140540b00
namespace f4m_140540b00 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

// src: reasoned reader for the packed variable user flags
class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;
    size_t consumed;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult FUN_140540b00(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::FUN_140540b00(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->FUN_140540b00(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->FUN_140540b00(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace f4m_140540b00

// @f4 0x140540c20
namespace f4m_140540c20 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

// src: reasoned reader for the packed variable user flags
class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;
    size_t consumed;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult FUN_140540c20(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::FUN_140540c20(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->FUN_140540c20(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->FUN_140540c20(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace f4m_140540c20

// @f4 0x140540d40
namespace f4m_140540d40 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)
class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

// src: reasoned reader for the packed variable user flags
class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;
    size_t consumed;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult FUN_140540d40(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::FUN_140540d40(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->FUN_140540d40(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->FUN_140540d40(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace f4m_140540d40

// @f4 0x140540fc0
namespace f4m_140540fc0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Key_140540fc0
{
    Key_140540fc0(const Key_140540fc0& o) : value(o.value) {}
    void* value;
};

struct Value_140540fc0
{
    Value_140540fc0(const Value_140540fc0& o) : value(o.value) {}
    void* value;
};

struct Entry_140540fc0
{
    Key_140540fc0 key;          // 0x00
    Value_140540fc0 value;      // 0x08
    Entry_140540fc0* next;      // 0x10
};

typedef void (*Callback_140540fc0)(Key_140540fc0 key, Value_140540fc0 value);

struct Table_140540fc0
{
    uint32_t pad00;
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t freeCount;         // 0x0c
    char pad10[0x10];
    Entry_140540fc0* entries;   // 0x20

    void FUN_140540fc0(Callback_140540fc0 callback, bool freeMemory);
};

void Table_140540fc0::FUN_140540fc0(Callback_140540fc0 callback, bool freeMemory)
{
    Entry_140540fc0* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                callback(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeMemory)
        {
            Entry_140540fc0* memory = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
    {
        count = 0;
    }
    size = count;
    freeCount = count;
}
}   // namespace f4m_140540fc0
