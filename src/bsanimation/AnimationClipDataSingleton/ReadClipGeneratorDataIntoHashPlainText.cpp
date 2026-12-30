#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "types/ScrapHeap.h"

class BSResourceNiBinaryStream;
class ClipGeneratorData;
extern char BSTScatterTableKernel_deadbeef_BSTTuple_float;

// The supplied BSFixedString has its real storage but not its lifetime members.
// These are transparent bridges to the actual constructor/destructor ABI.
BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);
void BSFixedString_dtor(BSFixedString*);
unsigned int BSResourceNiBinaryStream_GetLine(BSResourceNiBinaryStream*, char*, unsigned int, int);

namespace BSStringUtilities { char* Rstrip(char*); }
namespace BSCRC32 {
    void GenerateCRC(unsigned int&, unsigned __int64, unsigned int);
}

// src: PC_PDB_2019 BSTTuple<float,bool>
template<class FirstType, class SecondType> struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template<class TKey, class TValue> struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<> struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    unsigned int operator()(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return crc;
    }
};

template<class Entry> class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pThreadScrapHeap;
};

template<class Key, class Value, template<class, class> class Storage,
         class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_type;
    typedef Allocator allocator_type;
};

template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {};

    template<class PreviousValueHandler>
    bool SetAt(entry_type*, unsigned int, const key_type&, const value_type&,
               PreviousValueHandler&);

    const entry_type* Find(entry_type* table, const key_type& key) const {
        const unsigned int hash = typename Traits::hash_type()(key);
        if (table) {
            entry_type* entry = &table[hash & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key.pData == key.pData)
                        return entry;
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return 0;
    }

    entry_type* GetNewEntry(entry_type* table) {
        entry_type* fresh = 0;
        if (uiFree) {
            do {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                if (!table[uiLastFree].pNext)
                    fresh = &table[uiLastFree];
            } while (!fresh);
            --uiFree;
        }
        return fresh;
    }
    bool InsertEntry(entry_type* table, unsigned int hash, entry_type* source);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            public Traits::allocator_type {
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    void Insert(entry_type* table, const key_type& key, const value_type& value) {
        const unsigned int hash = typename Traits::hash_type()(key);
        typename kernel_type::NoOpPreviousValueFunctor previousValue;
        if (!this->SetAt(table, hash, key, value, previousValue)) {
            do {
                Rehash();
            } while (!this->SetAt(pTable, hash, key, value, previousValue));
        }
    }

    entry_type* pTable;

protected:
    explicit BSTScatterTableBase(unsigned int);
    ~BSTScatterTableBase();

private:
    void Rehash();
};

template<class Key, class Value>
class BSTDefaultScrapScatterTable : public BSTScatterTableBase<
    BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value,
            BSTScatterTableDefaultKVStorage> >, 8> > {
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value,
            BSTScatterTableDefaultKVStorage> >, 8> > base_type;
public:
    explicit BSTDefaultScrapScatterTable(unsigned int count) : base_type(count) {}
};

template<class Key, class Value, class Table> struct BSTHashMapTraits {
    typedef Table table_type;
};

template<class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {
    typedef typename Traits::table_type table_type;
public:
    explicit BSTHashMapBase(unsigned int count) : table_type(count) {}
};

template<class Key, class Value>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value,
    BSTDefaultScrapScatterTable<Key, Value> > > {
    typedef BSTHashMapBase<BSTHashMapTraits<Key, Value,
        BSTDefaultScrapScatterTable<Key, Value> > > base_type;
public:
    explicit BSTScrapHashMap(unsigned int count) : base_type(count) {}
};

template<class Key, class Value> struct BSTDefaultScatterTable;
template<class Key, class Value, template<class, class> class Table>
class BSTHashMap;

typedef BSTTuple<float, bool> EventData;
typedef BSTScrapHashMap<BSFixedString, EventData> EventsMap;
typedef BSTScatterTableEntry<BSFixedString, EventData,
    BSTScatterTableDefaultKVStorage> EventEntry;
typedef BSTHashMap<BSFixedString, const ClipGeneratorData*,
    BSTDefaultScatterTable> ClipDataMap;

static_assert(sizeof(EventData) == 8, "PDB tuple");
static_assert(sizeof(EventEntry) == 24, "PDB entry");
static_assert(sizeof(EventsMap) == 48, "PDB scrap map");
static_assert(offsetof(EventsMap, uiSize) == 12, "PDB inherited size");
static_assert(offsetof(EventsMap, pTerminator) == 24, "PDB terminator");
static_assert(offsetof(EventsMap, pTable) == 40, "PDB table");

BSFixedString* BSFixedString_ctor_2(BSFixedString*, const BSFixedString*);
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_float(void*, void*);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSTTuple_AnimationClipDataSingleton_2(void*, void*, unsigned int, void*);

// @f4-second-body 0x141614a20
template<class Traits>
template<class PreviousValueHandler>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* table, unsigned int hash, const key_type& key,
    const value_type& value, PreviousValueHandler&)
{
    if (!table)
        return false;
    entry_type* entry = &table[hash & (uiSize - 1)];
    if (!entry->pNext) {
        entry_type* term = pTerminator;
        BSFixedString_ctor_2(&entry->Key, &key);
        entry->Value = value;
        entry->pNext = term;
        --uiFree;
        return true;
    }
    entry_type* cur = entry;
    do {
        if (cur->Key.pData == key.pData) {
            cur->Value = value;
            return true;
        }
        cur = cur->pNext;
    } while (cur != pTerminator);
    entry_type* fresh = 0;
    if (uiFree) {
        do {
            uiLastFree = (uiLastFree - 1) & (uiSize - 1);
            if (!table[uiLastFree].pNext)
                fresh = &table[uiLastFree];
        } while (!fresh);
        --uiFree;
    }
    if (!fresh)
        return false;
    entry_type* home = &table[typename Traits::hash_type()(entry->Key) & (uiSize - 1)];
    if (home == entry) {
        BSFixedString_ctor_2(&fresh->Key, &key);
        fresh->Value = value;
        fresh->pNext = entry->pNext;
        entry->pNext = fresh;
    } else {
        while (home->pNext != entry)
            home = home->pNext;
        memcpy_s(fresh, sizeof(entry_type), entry, sizeof(entry_type));
        home->pNext = fresh;
        BSFixedString_ctor_2(&entry->Key, &key);
        entry->Value = value;
        entry->pNext = pTerminator;
    }
    return true;
}

// @f4-second-body 0x14161ab10
template<class Traits>
bool BSTScatterTableKernel<Traits>::InsertEntry(entry_type* table, unsigned int hash, entry_type* source)
{
    if (!table)
        return false;
    entry_type* entry = &table[hash & (uiSize - 1)];
    if (!entry->pNext) {
        memcpy_s(entry, sizeof(entry_type), source, sizeof(entry_type));
        entry->pNext = pTerminator;
        --uiFree;
        return true;
    }
    entry_type* fresh = GetNewEntry(table);
    entry_type* home = &table[typename Traits::hash_type()(entry->Key) & (uiSize - 1)];
    if (entry == home) {
        memcpy_s(fresh, sizeof(entry_type), source, sizeof(entry_type));
        fresh->pNext = entry->pNext;
        entry->pNext = fresh;
    } else {
        while (home->pNext != entry)
            home = home->pNext;
        memcpy_s(fresh, sizeof(entry_type), entry, sizeof(entry_type));
        home->pNext = fresh;
        memcpy_s(entry, sizeof(entry_type), source, sizeof(entry_type));
        entry->pNext = pTerminator;
    }
    return true;
}

// @f4-second-body 0x141615900
template<class Traits>
BSTScatterTableBase<Traits>::BSTScatterTableBase(unsigned int count)
{
    unsigned int newSize = 0;
    if (count) {
        newSize = 1;
        unsigned int bits = 32;
        while (newSize < count && bits--)
            newSize += newSize;
    }
    this->uiSize = newSize;
    this->uiFree = newSize;
    this->pTerminator = reinterpret_cast<entry_type*>(&BSTScatterTableKernel_deadbeef_BSTTuple_float);
    this->uiLastFree = newSize;
    this->pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pTable = count ? static_cast<entry_type*>(this->pThreadScrapHeap->Allocate(this->uiSize * sizeof(entry_type), 16)) : 0;
    if (count && pTable) {
        entry_type* e = pTable;
        for (unsigned int n = this->uiSize; n; --n, ++e)
            e->pNext = 0;
    }
}

// @f4-second-body 0x141616a60
template<class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
    if (pTable) {
        entry_type* e = pTable;
        for (unsigned int n = this->uiSize; n; ++e) {
            --n;
            if (e->pNext) {
                BSTScatterTableKernel_NoOpFunctor_BSTTuple_float(e, &e->Value);
                e->pNext = 0;
                BSFixedString_dtor(&e->Key);
            }
        }
        this->pThreadScrapHeap->Deallocate(pTable);
        this->uiSize = 0;
        this->uiFree = 0;
        pTable = 0;
    } else {
        this->uiSize = 0;
        this->uiFree = 0;
    }
    this->uiLastFree = 0;
}

// @f4-second-body 0x141619ed0
template<class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldSize = this->uiSize;
    entry_type* oldTable = pTable;
    unsigned int newSize = oldSize ? oldSize + oldSize : 8;
    entry_type* t = static_cast<entry_type*>(this->pThreadScrapHeap->Allocate(newSize * sizeof(entry_type), 16));
    this->uiSize = newSize;
    this->uiFree = newSize;
    pTable = t;
    this->uiLastFree = newSize;
    if (t) {
        for (unsigned int n = newSize; n; --n, ++t)
            t->pNext = 0;
    }
    if (oldTable) {
        entry_type* e = oldTable;
        for (unsigned int n = oldSize; n; ++e) {
            --n;
            if (e->pNext) {
                typename Traits::hash_type h;
                this->InsertEntry(pTable, h(e->Key), e);
            }
        }
        this->pThreadScrapHeap->Deallocate(oldTable);
    }
}

BSFixedString* BSFixedString_ctor(BSFixedString*);
BSFixedString* BSFixedString_operator_assign(BSFixedString*, const BSFixedString*);
extern float real_7f7fffff;

class ClipGeneratorData {
public:
    struct Event {
        BSFixedString sName;
        float fTime;
        bool bFlag;
    };
    static ClipGeneratorData* Create(const BSFixedString& arName, const EventsMap& arEvents, float afSpeed,
        float afCropStart, bool abMirrored, bool abDynamic);

    BSFixedString sName;
    float fSpeed;
    float fCropStart;
    unsigned char ucEventCount;
    bool bMirrored;
    bool bDynamic;
    Event aEvents[1];
};

// @f4-second-body 0x1416101f0
ClipGeneratorData* ClipGeneratorData::Create(const BSFixedString& arName, const EventsMap& arEvents, float afSpeed,
    float afCropStart, bool abMirrored, bool abDynamic)
{
    unsigned int uiCount = arEvents.uiSize - arEvents.uiFree;
    ClipGeneratorData* pData = static_cast<ClipGeneratorData*>(
        MemoryManager::Instance().Allocate(uiCount * sizeof(Event) + 0x18, 0, false));
    if (!pData)
        return 0;
    BSFixedString_ctor(&pData->sName);
    pData->fSpeed = afSpeed;
    pData->fCropStart = afCropStart;
    BSFixedString_operator_assign(&pData->sName, &arName);
    pData->ucEventCount = (unsigned char)uiCount;
    pData->bMirrored = abMirrored;
    pData->bDynamic = abDynamic;
    Event* pOut = pData->aEvents;
    BSFixedString kName;
    BSFixedString_ctor(&kName);
    float fTime = real_7f7fffff;
    bool bFlag = false;
    const EventEntry* pEntry = 0;
    const EventEntry* pEnd = 0;
    if (arEvents.pTable) {
        pEntry = arEvents.pTable;
        pEnd = arEvents.pTable + arEvents.uiSize;
        while (pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
    }
    const EventEntry* pLast = arEvents.pTable ? arEvents.pTable + arEvents.uiSize : 0;
    while (pEntry != pLast) {
        if (pEntry) {
            BSFixedString_operator_assign(&kName, &pEntry->Key);
            fTime = pEntry->Value.First;
            bFlag = pEntry->Value.Second;
        }
        if (pOut) {
            BSFixedString_ctor_2(&pOut->sName, &kName);
            pOut->bFlag = bFlag;
            pOut->fTime = fTime;
        }
        do {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
        ++pOut;
    }
    BSFixedString_dtor(&kName);
    return pData;
}

struct ClipKernel {
    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    void* pAllocator;
    struct Entry { BSFixedString Key; const ClipGeneratorData* Value; Entry* pNext; }* pTable;
};
struct ClipNoOp {};
bool BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(ClipKernel*, ClipKernel::Entry*, unsigned int, const BSFixedString&, const ClipGeneratorData* const&, ClipNoOp&);
void BSTScatterTableBase_Rehash_ClipGeneratorData(ClipKernel*);

// @f4-second-body 0x141610c70
void SetupInfoInHash(const BSFixedString& arGeneratorName, const BSFixedString& arAnimName, const EventsMap& arEvents,
                  float afSpeed, float afCropStart, bool abMirrored, bool abDynamic, ClipDataMap& arClipGeneratorData)
{
    const ClipGeneratorData* pData = ClipGeneratorData::Create(arAnimName, arEvents, afSpeed, afCropStart,
        abMirrored, abDynamic);
    ClipKernel* pKernel = reinterpret_cast<ClipKernel*>(reinterpret_cast<char*>(&arClipGeneratorData) + 8);
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arGeneratorName.pData), 0);
    ClipKernel::Entry* pFound = 0;
    if (pKernel->pTable) {
        ClipKernel::Entry* pEntry = &pKernel->pTable[uiHash & (pKernel->uiSize - 1)];
        if (pEntry && pEntry->pNext) {
            do {
                if (pEntry->Key.pData == arGeneratorName.pData) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pKernel->pTerminator);
        }
    }
    if (pFound) {
        ClipGeneratorData* pOld = const_cast<ClipGeneratorData*>(pFound->Value);
        if (pOld) {
            BSFixedString_dtor(&pOld->sName);
            MemoryManager::Instance().Deallocate(pOld, false);
        }
    }
    unsigned int uiKey;
    BSCRC32::GenerateCRC(uiKey, reinterpret_cast<unsigned __int64>(arGeneratorName.pData), 0);
    ClipNoOp kNoOp;
    if (!BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(pKernel, pKernel->pTable, uiKey, arGeneratorName, pData, kNoOp)) {
        do {
            BSTScatterTableBase_Rehash_ClipGeneratorData(pKernel);
        } while (!BSTScatterTableKernel_SetAt_BSFixedString_ClipGeneratorData_NoOpPreviousValueFunctor(pKernel, pKernel->pTable, uiKey, arGeneratorName, pData, kNoOp));
    }
}

// src: PC_PDB_2019 0x141611330
// Real anonymous-namespace name: ReadClipGeneratorDataIntoHashPlainText.
namespace {
void ReadClipGeneratorDataIntoHashPlainText(unsigned int aVersion,
                  BSResourceNiBinaryStream& arGeneratorDataFile,
                  ClipDataMap& arClipGeneratorData)
{
    char readData[1024];
    BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
    unsigned int count = atoi(readData);
    for (unsigned int i = 0; i < count; ++i) {
        char generatorName[1024];
        char boundAnimName[1024];
        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, generatorName, 1024, '\n');
        BSStringUtilities::Rstrip(generatorName);
        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, boundAnimName, 1024, '\n');
        BSStringUtilities::Rstrip(boundAnimName);

        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
        float speed = static_cast<float>(atof(readData));
        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
        float cropStart = static_cast<float>(atof(readData));
        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
        bool mirrored = atoi(readData) > 0;
        bool dynamic = false;
        if (aVersion > 1) {
            BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
            dynamic = atoi(readData) > 0;
        }

        BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
        int parsedEventCount = atoi(readData);
        unsigned int eventCount = parsedEventCount >= 0 ? parsedEventCount : 0;
        EventsMap eventsMap(eventCount);
        if (eventCount > 0) {
            EventEntry* entries = eventsMap.pTable;
            for (unsigned int j = 0; j < eventCount; ++j) {
                BSResourceNiBinaryStream_GetLine(&arGeneratorDataFile, readData, 1024, '\n');
                BSStringUtilities::Rstrip(readData);
                char* colon = strchr(readData, ':');
                if (colon) {
                    *colon = ' ';
                    float time = static_cast<float>(atof(colon));
                    *colon = '\0';
                    BSFixedString fixedEventString;
                    BSFixedString_ctor_char(&fixedEventString, readData);
                    if (!eventsMap.Find(entries, fixedEventString)) {
                        EventData value = { time, false };
                        eventsMap.Insert(entries, fixedEventString, value);
                        entries = eventsMap.pTable;
                    }
                    BSFixedString_dtor(&fixedEventString);
                }
            }
        }

        BSFixedString boundString;
        BSFixedString generatorString;
        // Both real temporary constructions belong to the Setup full expression.
        SetupInfoInHash(*BSFixedString_ctor_char(&generatorString, generatorName),
                      *BSFixedString_ctor_char(&boundString, boundAnimName),
                      eventsMap, speed, cropStart, mirrored, dynamic,
                      arClipGeneratorData);
        BSFixedString_dtor(&generatorString);
        BSFixedString_dtor(&boundString);
    }
}

} // anonymous namespace, as recorded by PC_PDB_2019
