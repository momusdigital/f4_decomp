// src/f4staging/f4blk_1405e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1405e2ab0
namespace f4m_1405e2ab0 {
struct Object;

// Captures by reference.  src: reasoned name
struct Pack {
    bool* result;
    uint32_t value;
};

void FUN_1405e8be0(Object* object, Pack* pack);

// Runs the worker and returns what it found.
bool FUN_1405e2ab0(Object* object, uint32_t value)
{
    bool result = false;
    Pack pack = { &result, value };
    FUN_1405e8be0(object, &pack);
    return result;
}
}   // namespace f4m_1405e2ab0

// @f4 0x1405e2af0
namespace f4m_1405e2af0 {
// src: PC_PDB_2019 0x1405e2af0

class BGSLocation;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& arMap) : pCurrent(0), pLimit(0)
        {
            if (arMap.pEntries) {
                pLimit = arMap.pEntries + arMap.uiCapacity;
                pCurrent = arMap.pEntries;
                bool bDone = false;
                do {
                    if (pCurrent < pLimit && !pCurrent->pNext)
                        ++pCurrent;
                    else
                        bDone = true;
                } while (!bDone);
            }
        }
        explicit const_iterator(Entry* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        V GetValue() const
        {
            V value = 0;
            if (pCurrent)
                value = pCurrent->value;
            return value;
        }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pLimit && !pCurrent->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x18];
    Entry* pEntries;           // +0x28
};

class TESQuest
{
public:
    bool CheckIsLocAlreadyAliased(BGSLocation* apLocation) const;

    char pad00[0x88];
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;   // +0x88
};

bool TESQuest::CheckIsLocAlreadyAliased(BGSLocation* apLocation) const
{
    bool bFound = false;
    BSTHashMap<unsigned int, BGSLocation*>::const_iterator kIter = pAliasedLocMap.begin();
    const BSTHashMap<unsigned int, BGSLocation*>::const_iterator kEnd = pAliasedLocMap.end();
    while (kIter != kEnd && !bFound) {
        BGSLocation* pLocation = kIter.GetValue();
        ++kIter;
        if (pLocation && pLocation == apLocation)
            bFound = true;
    }
    return bFound;
}
}   // namespace f4m_1405e2af0

// @f4 0x1405e2ba0
namespace f4m_1405e2ba0 {
// src: PC_PDB_2019 (BGSBaseAlias: its id at 0x18)
class BGSBaseAlias
{
public:
    char cData00[0x18];
    unsigned int uiAliasID;   // 0x18
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...BGSBaseAlias...>, 32 bytes: the quest's aliases by id; a slot per id
// hash, each holding the alias's index in its high half and the next slot of the chain in its low half, 0xffff ending
// either; field names assumed)
struct AliasScatterTable
{
    unsigned int QFirstSlot(unsigned int auiAliasID) const { return pSlots[auiAliasID & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESQuest, 752 bytes: pAliasesA at 0x70, AliasesTable at 0x170)
class TESQuest
{
private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;

    // One slot of the alias-id index: the alias's index in the high half, the next slot of the chain in the low half
    // (0xffff ends either).
    static unsigned int QAliasOfSlot(unsigned int auiSlot) { return auiSlot >> 16; }
    static unsigned int QNextOfSlot(unsigned int auiSlot) { return auiSlot & 0xffff; }

public:
    char cData00[0x70];
    BGSBaseAlias** pAliasesA;          // 0x70 (the buffer of the BSTArray<BGSBaseAlias*>)
    char cData78[0x170 - 0x78];
    AliasScatterTable AliasesTable;    // 0x170
};

// The index in the alias array of the alias with this id, or -1.
// src: PC_PDB_2019 0x1405e2ba0
unsigned int TESQuest::GetAliasIndex(unsigned int auiAliasID) const
{
    unsigned int uiIndex = 0xffffffff;
    if (auiAliasID != 0xffffffff)
    {
        unsigned int uiSlot = AliasesTable.QFirstSlot(auiAliasID);
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            if (pAliasesA[QAliasOfSlot(uiSlot)]->uiAliasID == auiAliasID)
                uiIndex = QAliasOfSlot(uiSlot);
            else if (QNextOfSlot(uiSlot) != 0xffff)
            {
                const AliasScatterTable& rIndex = AliasesTable;
                do
                {
                    uiSlot = rIndex.QNextSlot(uiSlot);
                    if (pAliasesA[QAliasOfSlot(uiSlot)]->uiAliasID == auiAliasID)
                        uiIndex = QAliasOfSlot(uiSlot);
                } while (uiIndex == 0xffffffff && QNextOfSlot(uiSlot) != 0xffff);
            }
        }
    }
    return uiIndex;
}
}   // namespace f4m_1405e2ba0

// @f4 0x1405e2c50
namespace f4m_1405e2c50 {
class TESQuest;
class TESFile;
class BGSLocation;
class BGSQuestInstanceText;
class TESQuestStage;
class BGSQuestObjective;
class TESGlobal;
class TESObjectREFR;

// src: reasoned name for the quest form's inherited form data
class BGSStoryManagerTreeForm {
protected:
    virtual ~BGSStoryManagerTreeForm();

    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    BGSStoryManagerTreeForm* parent;
};

class TESFullName {
protected:
    virtual ~TESFullName();

    BSFixedString fullName;
};

// src: PC_PDB_2019 0x1405e2c50
class BGSBaseAlias {
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;
    TESQuest* pOwningQuest;

public:
    unsigned int uiAliasID;

private:
    unsigned int uiFlags;
    unsigned short eFillType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    const T& operator[](size_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: reasoned names for the scatter table's allocation and bucket state
template <class Key, class Value>
struct BSTHashMap {
    struct Entry {
        BSTTuple<Key, Value> value;
        Entry* next;
    };

    uintptr_t tableState;
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    Entry* sentinel;
    uintptr_t heapState;
    Entry* entries;
};

template <class T, class Handle>
class BSPointerHandle {
    Handle handle;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, unsigned int InlineCapacity>
class BSTSmallArray;

class BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lockState;
};

struct QUEST_DATA {
    uint16_t flags;
    uint8_t priority;
    uint8_t type;
    uint32_t delay;
};

// src: reasoned names for the packed index table's bucket storage and mask
template <class Array, class Access>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t nextFreeIndex;

    // src: reasoned name for the first entry in a key's bucket
    uint32_t GetBucket(unsigned int key) const
    {
        return entries[mask & key];
    }
};

// src: PC_PDB_2019 0x1405e2c50
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
    struct ListStagesAccess;
    struct ListObjectivesAccess;
    struct AliasesAccess;

    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int> > FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*>, ListStagesAccess> StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*>, ListObjectivesAccess> ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*>, AliasesAccess> AliasesTable;

    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;
};

// src: PC_PDB_2019 0x1405e2c50
unsigned int TESQuest::GetAliasIndex(const BGSBaseAlias& arAlias) const
{
    const unsigned int aliasID = arAlias.uiAliasID;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    const unsigned int indexMask = 0xffff0000u;
    const uint16_t endOfChain = 0xffffu;
    unsigned int index = invalidIndex;
    if (aliasID != invalidIndex) {
        const uint32_t bucket = AliasesTable.GetBucket(aliasID);
        if ((bucket & indexMask) != indexMask) {
            if (pAliasesA[bucket >> 16]->uiAliasID == aliasID) {
                index = bucket >> 16;
            } else if ((bucket & endOfChain) != endOfChain) {
                size_t entry = bucket;
                const uint32_t* entries = AliasesTable.entries;
                for (;;) {
                    const uint32_t nextEntry = entries[static_cast<uint16_t>(entry)];
                    entry = nextEntry;
                    if (pAliasesA[nextEntry >> 16]->uiAliasID == aliasID) {
                        index = nextEntry >> 16;
                    }
                    if (index != invalidIndex || (nextEntry & endOfChain) == endOfChain) {
                        break;
                    }
                }
            }
        }
    }
    return index;
}
}   // namespace f4m_1405e2c50

// @f4 0x1405e2d10
namespace f4m_1405e2d10 {
void FUN_1406197a0(void*, void*);

int FUN_1405e2d10(void* apArg1, void* apArg2)
{
    FUN_1406197a0(apArg2, apArg2);
    return 1;
}
}   // namespace f4m_1405e2d10

// @f4 0x1405e2d30
namespace f4m_1405e2d30 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141b111f0(void* allocator) throw();   // frees an array's heap buffer
void FUN_141b10fc0(uint32_t* size) throw();    // the array base's destructor
void FUN_141b11250(void* allocator) throw();   // the heap allocator's destructor

// An item of the list: its owner link at +0x40.
class E2D30Item {
public:
    virtual ~E2D30Item();

    char unk08[0x38];    // 08
    void* owner;         // 40
};

// The holder of the list: its link at +0x28 and its state at +0x38.
class E2D30Holder {
public:
    virtual ~E2D30Holder();

    char unk08[0x20];    // 08
    void* owner;         // 28
    char unk30[0x08];    // 30
    int32_t state;       // 38
};

// A list of items.
struct E2D30List {
    E2D30Item** data;     // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~E2D30List()
    {
        if (data) {
            FUN_141b111f0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
        FUN_141b11250(this);
    }
};

extern void* DAT_1458cf080;  // the manager that unregisters items

void FUN_14010ec30(void* manager, void* item);  // unregisters an item

// src: reasoned name (deletes a holder's items; the real name is not known yet).
// Unregisters and deletes every item of the list and empties it; for a holder in a state below 2, also unregisters
// and deletes the holder and destroys and frees the list. Returns 1.
uint32_t FUN_1405e2d30(void* unused, E2D30Holder* holder, E2D30List* list)
{
    if (list) {
        E2D30Item** it = list->size == 0 ? 0 : list->data;
        E2D30Item** end = list->size == 0 ? 0 : list->data + list->size;
        for (; it != end; ++it) {
            E2D30Item* item = *it;
            if (item) {
                FUN_14010ec30(DAT_1458cf080, item);
                item->owner = NULL;
                delete item;
            }
        }
        if (list->data) {
            FUN_141b111f0(list);
            list->size = 0;
        }
    }
    if (holder && holder->state < 2) {
        FUN_14010ec30(DAT_1458cf080, holder);
        holder->owner = NULL;
        delete holder;
        if (list) {
            list->~E2D30List();
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.FUN_141b0f2e0(list, false);
        }
    }
    return 1;
}
}   // namespace f4m_1405e2d30

// @f4 0x1405e2ee0
namespace f4m_1405e2ee0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405e2ee0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1405e2ee0

// @f4 0x1405e2f10
namespace f4m_1405e2f10 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1405e2f10(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1405e2f10

// @f4 0x1405e2f30
namespace f4m_1405e2f30 {
struct QueueLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Initialize()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArraySize* FUN_141b10d00(ArraySize* size);
int FUN_142936bcc(void (*cleanup)());
void FUN_142b6eff0();

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;

    void Initialize()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&size);
    }
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;
};

extern WorkQueues DAT_1459db0a0;
extern uint32_t DAT_1459db0f8;

WorkQueues* FUN_1405e2f30()
{
    if (!(DAT_1459db0f8 & 1))
    {
        DAT_1459db0f8 |= 1;
        DAT_1459db0a0.lock.Initialize();
        DAT_1459db0a0.pending.Initialize();
        DAT_1459db0a0.running.Initialize();
        DAT_1459db0a0.completed.Initialize();
        DAT_1459db0a0.stopped = false;
        FUN_142936bcc(FUN_142b6eff0);
    }
    return &DAT_1459db0a0;
}
}   // namespace f4m_1405e2f30

// @f4 0x1405e2fd0
namespace f4m_1405e2fd0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1405e2fd0 {
public:
    BSTEventSource_1405e2fd0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459db158;
extern BSTEventSource_1405e2fd0 DAT_1459db100;
void FUN_142b6f0e0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_1405e2fd0* GetEventSource_1405e2fd0()
{
    if (!(DAT_1459db158 & 1)) {
        DAT_1459db158 |= 1;
        DAT_1459db100.BSTEventSource_1405e2fd0::BSTEventSource_1405e2fd0();
        FUN_142936bcc(FUN_142b6f0e0);
    }
    return &DAT_1459db100;
}
}   // namespace f4m_1405e2fd0
