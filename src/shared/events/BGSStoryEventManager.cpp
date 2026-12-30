// Functions of shared/events/BGSStoryEventManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <type_traits>
#include "Setting.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryTeller.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1407ecf10  shared/events/BGSStoryEventManager.cpp:34
namespace ns_BGSRegisteredStoryEvent_ctor_char {
// Initialises the sub-record.  src: reasoned name
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* aSub, void* a2, void* a3);

// The sub-record.  src: reasoned name
struct Sub
{
    void* m_p0;           // 0x00
    unsigned int m_u8;    // 0x08
};

// The object being constructed.  src: reasoned name
struct BGSRegisteredStoryEvent
{
    unsigned int uiUniqueID;    // 0x00
    char pad004[0x04];
    void* pMemberArray;           // 0x08
    Sub Name;            // 0x10
    unsigned char bImmediate;  // 0x20
};

// Initialises the object and its sub-record.
// src: reasoned name
BGSRegisteredStoryEvent* BGSRegisteredStoryEvent_ctor(BGSRegisteredStoryEvent* self, void* apName, unsigned int auiUniqueID, void* apMemberArray, bool abImmediate)
{
    self->uiUniqueID = auiUniqueID;
    self->pMemberArray = apMemberArray;
    Sub* sub = &self->Name;
    sub->m_p0 = NULL;
    sub->m_u8 = 0;
    self->bImmediate = abImmediate;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(sub, apName, 0);
    return self;
}
}   // namespace ns_BGSRegisteredStoryEvent_ctor_char

// @f4 0x1407ecf50  shared/events/BGSStoryEventManager.cpp:43
namespace ns_BGSRegisteredStoryEvent_QName {
extern const char str_empty[]; // ""

// Reasoned: the name at 0x10, or "".
struct BGSRegisteredStoryEvent
{
    const char* BGSRegisteredStoryEvent_QName() const;

    uint8_t     unk00[0x10];
    const char* Name_pString; // 0x10
};

const char* BGSRegisteredStoryEvent::BGSRegisteredStoryEvent_QName() const
{
    return Name_pString ? Name_pString : str_empty;
}
}   // namespace ns_BGSRegisteredStoryEvent_QName

// @f4 0x1407ecf70  shared/events/BGSStoryEventManager.cpp:55
namespace ns_BGSRegisteredStoryEvent_GetMemberByID {
struct BGSStoryEventMember
{
    uint8_t unknown000[0x4];
    uint32_t uiUniqueID;
    uint8_t unknown008[0x10];
};

struct EntryArray
{
    BGSStoryEventMember* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct BGSRegisteredStoryEvent
{
    uint8_t unknown000[0x8];
    EntryArray* pMemberArray;
    BGSStoryEventMember* GetMemberByID(uint32_t value);
};

BGSStoryEventMember* BGSRegisteredStoryEvent::GetMemberByID(uint32_t auiMemberID)
{
    EntryArray* array = pMemberArray;
    if (array)
    {
        uint32_t count = array->count;
        uint32_t index = 0;
        if (count != 0)
        {
            BGSStoryEventMember* entry = array->entries;
            do
            {
                if (entry->uiUniqueID == auiMemberID)
                    return entry;
                ++index;
                ++entry;
            } while (index < count);
        }
    }
    return nullptr;
}
}   // namespace ns_BGSRegisteredStoryEvent_GetMemberByID

// @f4 0x1407ed0b0  shared/events/BGSStoryEventManager.cpp:95
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryEventManager_RegisterEvent {
#define BSTARRAY_SPECIAL_MEMBERS

// src: reasoned name for the empty name fallback.
extern "C" const char str_empty[];

namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& checksum, unsigned int value, unsigned int seed);
}

// src: PC_PDB_2019, string policy and Set declaration.

template <class Char, int Capacity, class Policy>
class BSStringT {
public:
    BSStringT() : data(nullptr), length(0), capacity(0) {}

    void Initialize(const Char* text)
    {
        data = nullptr;
        length = 0;
        capacity = 0;
        Set(text, 0);
    }

    bool Set(const Char* text, size_t length);

    Char* data;
    unsigned short length;
    unsigned short capacity;
};

class BGSStoryEventMember;


// src: PC_PDB_2019, registered event type and copy constructor.
// Member names describe the event ID, member definitions, display name, and dispatch mode.
class BGSRegisteredStoryEvent {
public:
    BGSRegisteredStoryEvent(unsigned int id, BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* members,
                            const char* name, bool immediate)
        : eventID(id), memberArray(members), eventName(), immediate(immediate)
    {
        eventName.Set(name, 0);
    }

    unsigned int eventID;
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* memberArray;
    BSStringT<char, -1, DynamicMemoryManagementPol> eventName;
    bool immediate;
};

// src: PC_PDB_2019, scatter table names from the SetAt and Rehash declarations.
// Field names describe the capacity, free entries, sentinel and allocated table.
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* entries;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_policy;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::allocator_type Allocator;

    void Rehash();

    size_t allocationSize;
    Allocator allocator;

public:
    void SetAt(unsigned int hash, const typename Traits::key_type& key, const typename Traits::mapped_type& value)
    {
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        while (!Kernel::SetAt(allocator.entries, hash, key, value, previousValue))
            Rehash();
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                              8> > Table;
};

template <class Key, class Value, template <class, class> class Policy>
class BSTHashMap {
    size_t initialCapacity;
    typename Policy<Key, Value>::Table table;

public:
    void SetAt(unsigned int hash, const Key& key, const Value& value)
    {
        table.SetAt(hash, key, value);
    }
};

class BGSStoryEventManager {
public:
    unsigned int RegisterEvent(const char* apName, const char* apUniqueID,
                               BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* apMemberArray, bool abImmediate);

private:
    // src: PC_PDB_2019, BGSStoryEventManager layout.
    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

// src: PC_PDB_2019 0x1407ed0b0
unsigned int BGSStoryEventManager::RegisterEvent(const char* apName, const char* apUniqueID,
                                                 BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* apMemberArray,
                                                 bool abImmediate)
{
    const unsigned int eventID = (static_cast<int>(apUniqueID[3]) << 24)
                      + (static_cast<int>(apUniqueID[2]) << 16)
                      + (static_cast<int>(apUniqueID[1]) << 8)
                      + static_cast<int>(apUniqueID[0]);

    const unsigned int uiID = eventID;
    typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> AllocatorFunctor;
    BGSRegisteredStoryEvent event(uiID, apMemberArray, apName, abImmediate);
    std::aligned_storage<sizeof(AllocatorFunctor), __alignof(AllocatorFunctor)>::type functorStorage;
    AllocatorFunctor* allocator = new (&functorStorage) AllocatorFunctor(&RegisteredEventArray);
    const unsigned int index = RegisteredEventArray.AddUninitialized(*allocator, RegisteredEventArray.capacity,
                                                                      sizeof(BGSRegisteredStoryEvent));
    // Q14: Keep the temporary name buffer available for the copy and cleanup.
    char* nameBuffer = event.eventName.data;
    BGSRegisteredStoryEvent* entry = &static_cast<BGSRegisteredStoryEvent*>(RegisteredEventArray.data)[index];
    allocator->AllocatorFunctor::~AllocatorFunctor();

    if (entry) {
        entry->eventID = event.eventID;
        const char* name = nameBuffer ? nameBuffer : str_empty;
        entry->memberArray = event.memberArray;
        entry->eventName.Initialize(name);
        entry->immediate = event.immediate;
    }
    const unsigned int uiindex = index;
    if (nameBuffer)
        MemoryManager::Instance().Deallocate(nameBuffer, false);
    const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(eventID);
    RegisteredEventIDMap.SetAt(hash, uiID, uiindex);
    return index;
}
}   // namespace ns_BGSStoryEventManager_RegisterEvent
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407ed250  shared/events/BGSStoryEventManager.cpp:120
namespace ns_BGSStoryEventManager_GetEventData {
// A 40-byte record.
struct BGSRegisteredStoryEvent {
    uint64_t unk00;
    uint64_t pMemberArray;
    uint64_t Name_pString;
    uint64_t unk18;
    uint64_t unk20;
};

struct BGSStoryEventManager {
    BGSRegisteredStoryEvent* RegisteredEventArray_pBuffer;
    BGSRegisteredStoryEvent* GetEventData(uint32_t index);
};

// BGSStoryEventManager_GetEventData: returns the address of the record at an index.  src: reasoned name (placeholder kept)
BGSRegisteredStoryEvent* BGSStoryEventManager::GetEventData(uint32_t auiIndex)
{
    return &RegisteredEventArray_pBuffer[auiIndex];
}
}   // namespace ns_BGSStoryEventManager_GetEventData

// @f4 0x1407ed270  shared/events/BGSStoryEventManager.cpp:130
namespace ns_BGSStoryEventManager_GetEventIndex {
// src: PC_PDB_2019 0x1407ed270
// Shared/Events/BGSStoryEventManager.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};



struct BGSRegisteredStoryEvent;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager>
{
public:
    unsigned int GetEventIndex(unsigned int auiUniqueID) const;

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RegisteredEventIDMap;
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

unsigned int BGSStoryEventManager::GetEventIndex(unsigned int auiUniqueID) const
{
    unsigned int uiIndex;
    if (RegisteredEventIDMap.GetValue(auiUniqueID, uiIndex))
        return uiIndex;
    return 0xFFFFFFFF;
}
}   // namespace ns_BGSStoryEventManager_GetEventIndex

// @f4 0x1407ed300  shared/events/BGSStoryEventManager.cpp:143
namespace ns_BGSStoryEventManager_GetEventMemberIndex {
struct Elem {
    uint32_t pad;
    uint32_t key;
    uint32_t rest[4];
};
struct ElemArray {
    Elem *data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};
struct Slot {
    uint64_t pad;
    ElemArray *array;
    uint64_t rest[3];
};
struct BGSStoryEventManager {
    Slot *slots;
    int BGSStoryEventManager_GetEventMemberIndex(uint32_t index, uint32_t key);
};
int BGSStoryEventManager::BGSStoryEventManager_GetEventMemberIndex(uint32_t auiEventIndex, uint32_t auiMemberUniqueID) {
    int result = -1;
    ElemArray *arr = slots[auiEventIndex].array;
    for (uint32_t i = 0; i < arr->size; ++i) {
        if (result != -1)
            break;
        if (arr->data[i].key == auiMemberUniqueID)
            result = i;
    }
    return result;
}
}   // namespace ns_BGSStoryEventManager_GetEventMemberIndex

// @f4 0x1407ed350  shared/events/BGSStoryEventManager.cpp:162
struct BGSStoryEventManager_GetEventMemberArray_Entry
{
    uint64_t unk00;
    void*    object; // 0x08
    uint8_t  unk10[0x18];
};

// Reasoned: the object of entry i (40-byte entries at 0x00).
struct BGSStoryEventManager_GetEventMemberArray_Array
{
    void* BGSStoryEventManager_GetEventMemberArray(uint32_t index) const;
    BGSStoryEventManager_GetEventMemberArray_Entry* data;
};

void* BGSStoryEventManager_GetEventMemberArray_Array::BGSStoryEventManager_GetEventMemberArray(uint32_t index) const
{
    return data[index].object;
}

// @f4 0x1407ed570  shared/events/BGSStoryEventManager.cpp:296
extern const char str_empty_14[];

struct Parts
{
    char text[6][260];
};

void BGSStoryEventManager_BuildDisplayStringsForEvent(void* arg0, Parts* parts, void* arg2);

void BGSStoryEventManager_BuildDisplayStringForEvent(void* self, char* buffer, uint32_t size, void* arEvent)
{
    Parts parts;
    buffer[0] = 0;
    BGSStoryEventManager_BuildDisplayStringsForEvent(self, &parts, arEvent);
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (parts.text[i][0])
        {
            if (i)
                strcat_s(buffer, size, str_empty_14);
            strcat_s(buffer, size, parts.text[i]);
        }
    }
}

// @f4 0x1407ed610  shared/events/BGSStoryEventManager.cpp:191
namespace ns_BGSStoryEventManager_ProcessEvents {
// src: PC_PDB_2019 0x1407ed610



extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;


class BGSRegisteredStoryEvent;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t idx) {
        return static_cast<T*>(data)[idx];
    }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

typedef struct MemCtxGuard {
    uint32_t prev;
    MemCtxGuard(uint32_t ctx) throw() : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~MemCtxGuard() throw() {
        etMemContextS = prev;
    }
} MemCtxGuard;

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    void ProcessEvents() throw();

    BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator> RegisteredEventArray;
    uint8_t RegisteredEventIDMap[0x30];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> EventArray;
    BSSpinLock EventArrayLock;
};

void BGSStoryEventManager::ProcessEvents() throw() {
    MemCtxGuard guard(108);
    if (EventArray.size != 0) {
        EventArrayLock.Lock();
        for (uint32_t i = 0; i < EventArray.size; ++i) {
            BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->AddStoryEvent(EventArray[i]);
        }
        EventArray.Clear();
        EventArrayLock.Unlock();
    }
}
}   // namespace ns_BGSStoryEventManager_ProcessEvents

// @f4 0x1407ed6e0  shared/events/BGSStoryEventManager.cpp:317
namespace ns_BGSStoryEventManager_SaveGame {
struct BGSSaveGameBuffer
{
    char pad00[8];
    char* data;                 // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t size;              // 0x14

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t newSize) throw();   // grow

    void Write32(const uint32_t& v)
    {
        uint32_t newSize = size + 4;
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(newSize);
        *(uint32_t*)(data + size) = v;
        size = newSize;
    }
};

extern uint32_t BGSStoryEvent_uiNextID;

void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count) throw();

struct Elem
{
    char pad[0x38];
};

void BGSStoryEvent_SaveGame(Elem* elem, BGSSaveGameBuffer* stream) throw();

struct Array
{
    Elem* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class BGSStoryEventManager
{
public:
    void BGSStoryEventManager_SaveGame(BGSSaveGameBuffer* stream);

    char pad00[0x48];
    Array items;      // 0x48
};

void BGSStoryEventManager::BGSStoryEventManager_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t tag = BGSStoryEvent_uiNextID;
    apSaveGameBuffer->Write32(tag);
    Array* arr = &items;
    uint32_t n = arr ? items.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, n);
    size_t offset = 0;
    for (uint32_t i = 0; i < n; ++i, offset += sizeof(Elem))
        BGSStoryEvent_SaveGame((Elem*)((char*)arr->data + offset), apSaveGameBuffer);
}
}   // namespace ns_BGSStoryEventManager_SaveGame

// @f4 0x1407ed790  shared/events/BGSStoryEventManager.cpp:326
namespace ns_BGSStoryEventManager_LoadGame {
extern char BGSStoryEvent_uiNextID[];


class BGSStoryEventArray {
public:
    bool SetSize(uint32_t size);

    BGSStoryEvent* data;
    uint32_t capacity;
    uint32_t size;
};

struct BGSStoryEventManager {
    void* RegisteredEventArray_pBuffer;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* RegisteredEventIDMap_pTerminator;
    void* field38;
    void* RegisteredEventIDMap_pTable;
    BGSStoryEventArray EventArray;
    void LoadGame(BGSLoadGameBuffer* stream);
};

void BGSLoadGameBuffer_LoadDataEndian(void* stream, const char* tag, uint32_t a, uint32_t b);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* stream);
void BGSStoryEvent_LoadGame(BGSStoryEvent* entry, void* stream);

// BGSStoryEventManager_LoadGame: reads the event count and then each event entry from the stream.
void BGSStoryEventManager::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, BGSStoryEvent_uiNextID, 4, 4);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    EventArray.SetSize(count);
    if (count) {
        size_t n = count;
        size_t offset = 0;
        do {
            BGSStoryEvent_LoadGame((BGSStoryEvent*)((uint8_t*)EventArray.data + offset), apLoadGameBuffer);
            offset += sizeof(BGSStoryEvent);
            --n;
        } while (n);
    }
}
}   // namespace ns_BGSStoryEventManager_LoadGame

// @f4 0x1407ed820  shared/events/BGSStoryEventManager.cpp:335
namespace ns_BGSStoryEventManager_Revert {
extern uint32_t BGSStoryEvent_uiNextID;

// Reasoned: clears the global count, and this object's count (0x58) when it has a target (0x48).
struct BGSStoryEventManager
{
    void BGSStoryEventManager_Revert();

    uint8_t  unk00[0x48];
    void*    EventArray_pBuffer; // 0x48
    uint8_t  unk50[8];
    uint32_t EventArray_iSize;  // 0x58
};

void BGSStoryEventManager::BGSStoryEventManager_Revert()
{
    BGSStoryEvent_uiNextID = 0;
    if (EventArray_pBuffer)
        EventArray_iSize = 0;
}
}   // namespace ns_BGSStoryEventManager_Revert

// @f4 0x1407ed840  shared/events/BGSStoryEventManager.cpp:174
namespace ns_BGSStoryEventManager_AddEvent {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

struct Record
{
    uint8_t data[0x38];
};

struct RecordArray
{
    Record* records;
    uint32_t count;
    uint32_t capacity;
};

struct BGSStoryEventManager
{
    uint8_t unk00[0x48];
    RecordArray array;
    uint8_t unk58[8];
    BSSpinLock lock;

    uint32_t BGSStoryEventManager_AddEvent(uint32_t key, void* extra);
};

void BSSpinLock_Lock(BSSpinLock* lock, int32_t spinCount);
uint32_t BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add_unsigned_int_void(RecordArray* array, uint32_t key, void* extra);
uint32_t BGSStoryEvent_AssignNextID(Record* record);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

inline void ReleaseLock(BSSpinLock* lock)
{
    uint32_t count = lock->lockCount;
    uint32_t remaining = count - 1;
    if (remaining == 0)
    {
        lock->owningThread = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Finds or creates the record for the key under the table lock and returns its value.
uint32_t BGSStoryEventManager::BGSStoryEventManager_AddEvent(uint32_t auiIndex, void* apEvent)
{
    AllocationContextScope scope;
    scope.Enter(0x6c);
    BSSpinLock_Lock(&lock, 0);
    uint32_t index = BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add_unsigned_int_void(&array, auiIndex, apEvent);
    uint32_t result = BGSStoryEvent_AssignNextID(&array.records[index]);
    ReleaseLock(&lock);
    scope.Leave();
    return result;
}
}   // namespace ns_BGSStoryEventManager_AddEvent

// @f4 0x1407ed900  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryEventManager_lambda_03687292_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryEventManager_lambda_03687292_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryEventManager_lambda_03687292_operator_call

// @f4 0x1407ed980  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryEventManager_lambda_53d88bbd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryEventManager_lambda_53d88bbd_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryEventManager_lambda_53d88bbd_operator_call

// @f4 0x1407eda10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEventManager_lambda_bb910095_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryEventManager_lambda_bb910095_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStoryEventManager_lambda_bb910095_operator_call

// @f4 0x1407eda60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEventManager_lambda_bb910095_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryEventManager_lambda_bb910095_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSStoryEventManager_lambda_bb910095_helper_func_cdecl

// @f4 0x1407edae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEventManager_lambda_a786b224_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStoryEventManager_lambda_a786b224_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryEventManager_lambda_a786b224_operator_call

// @f4 0x1407edb00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryEventManager_lambda_a786b224_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryEventManager_lambda_a786b224_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryEventManager_lambda_a786b224_helper_func_cdecl

// @f4 0x1407edbc0  bscore/BSTArray.inl:1366
// A record in the table walked below.
struct TableEntry {
    uint32_t id;
    uint32_t slot;
    void* links[6];
};

// The table header: its first field points at the records.
struct TableHeader {
    TableEntry* entries;
};

void BGSStoryEvent_ctor_uint(TableEntry* entry, uint32_t a4, void* a5);

// Visits a run of table records, skipping an absent table position.
void BSTArray_ConstructItems_BGSStoryEventManager(TableHeader* table, uint32_t first, uint32_t count, uint32_t aP0, void* aP1) {
    TableEntry* entry = table->entries + first;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        if (entry)
            BGSStoryEvent_ctor_uint(entry, aP0, aP1);
    }
}

// @f4 0x1407edc40  bscore/bsstring.h:660
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_ctor_BGSStoryEventManager {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char str_empty[];

uint64_t BSStringT_char_1_DynamicMemoryManagementPol_ctor_BGSStoryEventManager(uint64_t self, uint64_t arString)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arString);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(str_empty), 0);
    return self;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_ctor_BGSStoryEventManager

// @f4 0x1407edc80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1407edca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1407edcd0
namespace ns_BGSRegisteredStoryEvent_ctor_BGSStoryEventManager {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// The empty string.  src: reasoned (.rdata)
extern const char str_empty[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    BSStringT(const BSStringT& other) : data(0), length(0), capacity(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(other.c_str(), 0); }
    BSStringT& operator=(const BSStringT& other)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.c_str(), 0);
        return *this;
    }

    const char* c_str() const { return data ? data : str_empty; }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

// A story event type that scripts registered.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRegisteredStoryEvent {
public:
    BGSRegisteredStoryEvent(BGSRegisteredStoryEvent& other);

    uint32_t eventID;
    void* keyword;
    BSStringT name;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
BGSRegisteredStoryEvent::BGSRegisteredStoryEvent(BGSRegisteredStoryEvent& other) : eventID(other.eventID), keyword(other.keyword), name(other.name), enabled(other.enabled)
{
}
}   // namespace ns_BGSRegisteredStoryEvent_ctor_BGSStoryEventManager

// @f4 0x1407edd30  bscore/BSTArray.inl:155
void BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}

// @f4 0x1407edd60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor {
struct BGSStoryEvent;  // BGSStoryEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryEventArray::BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1407eddb0
namespace ns_BGSRegisteredStoryEvent_dtor {
struct BGSRegisteredStoryEvent
{
    uint8_t unknown000[0x10];
    void* Name_pString;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BGSRegisteredStoryEvent_dtor(BGSRegisteredStoryEvent* object)
{
    void* allocation = object->Name_pString;
    if (allocation != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(allocation, false);
        object->Name_pString = NULL;
    }
}
}   // namespace ns_BGSRegisteredStoryEvent_dtor

// @f4 0x1407ede50
namespace ns_BGSRegisteredStoryEvent_scalar_deleting_dtor {
struct BGSRegisteredStoryEvent;

struct BGSRegisteredStoryEvent
{
    uint8_t pad0[0x10];
    void* Name_pString; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

BGSRegisteredStoryEvent* BGSRegisteredStoryEvent_scalar_deleting_dtor(BGSRegisteredStoryEvent* apArg1, int apArg2)
{
    void* value3 = apArg1->Name_pString;
    if (apArg1->Name_pString != 0)
    {
        void* value2 = apArg1->Name_pString;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apArg1->Name_pString;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value2 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
        apArg1->Name_pString = 0;
        value3 = value2;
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
}   // namespace ns_BGSRegisteredStoryEvent_scalar_deleting_dtor

// @f4 0x1407ee020  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      destination2 = (int64_t *)(*self + 0x10);
      value3 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 5;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1407ee0d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Clear {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryEventArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1407ee100  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems {
// BGSStoryEvent (56 bytes)
struct BGSStoryEvent {
    // BGSStoryEvent::BGSStoryEvent  // src: modding community (Buffout 4 PDB)
    void BGSStoryEvent_ctor();

    uint8_t bytes[56];
};

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BGSStoryEventArray::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BGSStoryEvent* item = &static_cast<BGSStoryEvent*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BGSStoryEvent_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1407ee150  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_DestructItems {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);

template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : private Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
            pString = 0;
        }
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
class BGSStoryEventMember;
class BGSRegisteredStoryEvent {
    unsigned uiUniqueID;
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* pMemberArray;
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;
    bool bImmediate;
};

template<>
// src: PC_PDB_2019 0x1407ee150
void BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSRegisteredStoryEvent* items = static_cast<BGSRegisteredStoryEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~BGSRegisteredStoryEvent();
}
}   // namespace ns_BSTArray_BGSRegisteredStoryEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407ee200  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_SetSize {
struct BGSStoryEvent;  // BGSStoryEvent
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSStoryEventArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 56  /* sizeof(BGSStoryEvent) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 56  /* sizeof(BGSStoryEvent) */);
        }
        if (result) {
            BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_SetSize

// @f4 0x142a6af30  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStoryEventManager

// @f4 0x142a6af60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager

// @f4 0x142a6af70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryEventManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryEventManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryEventManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryEventManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryEventManager

// @f4 0x142a6af80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStoryEventManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryEventManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStoryEventManager, 0);
}

// @f4 0x142bc1ec0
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

// @f4 0x142bc1f20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSStoryEventManager

// @f4 0x142bc1f30
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSStoryEventManager()
{
}
