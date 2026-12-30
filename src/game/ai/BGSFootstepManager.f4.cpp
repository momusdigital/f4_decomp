// Functions of game/ai/BGSFootstepManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"

// @f4 0x140e8f250  game/ai/BGSFootstepManager.cpp:68
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSFootstepManager_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e8f250
extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern char BGSFootstepManager_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;
void MainStatus_RegisterForStageEvents(void* self);

struct PublicAllocator : public BSTArrayHeapAllocator
{
    PublicAllocator() {}
    ~PublicAllocator() {}
};
struct PublicArrayBase : public BSTArrayBase
{
    PublicArrayBase() {}
    ~PublicArrayBase() {}
};
struct EventArray
{
    PublicAllocator allocator;
    PublicArrayBase base;
};
struct PublicSpinLock : public BSSpinLock
{
    PublicSpinLock() { owningThread = 0; lockCount = 0; }
};
struct EventSource
{
    PublicSpinLock mLock;
    EventArray pSinksA;
    EventArray pPendingRegistersA;
    EventArray pPendingUnregistersA;
    uint8_t cNotifying;
    uint8_t pad[7];

    __forceinline EventSource()
        : mLock(), pSinksA(), pPendingRegistersA(), pPendingUnregistersA()
    {
        *(void**)((char*)this - 8) = &BSTEventSink_MainStatus_StageEvent_vftable;
        cNotifying = 0;
    }
};
struct Sink
{
    void* vptr;
    Sink() {}
};
struct Singleton
{
    void* ptr;
    Singleton()
    {
        void* p = this;
        if (p)
            BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = (char*)p - 0x60;
        else
            BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = 0;
    }
};
class BGSFootstepManager : public Sink, public EventSource, public Singleton
{
public:
    BGSFootstepManager();
};

BGSFootstepManager::BGSFootstepManager()
{
    *(void**)this = &BGSFootstepManager_vftable;
    MainStatus_RegisterForStageEvents(this);
}
}   // namespace ns_BGSFootstepManager_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e8f300  game/ai/BGSFootstepManager.cpp:74
namespace ns_BGSFootstepManager_dtor {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

// BSTScatterTableKernel<...>::NoOpFunctor (empty; folded, no map name)
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(const BSFixedString& arKey, const BSFixedString& arValue);

// BSTSet<BSFixedString> storage: entry = {key, next}
template <class Key>
class BSTSetStandIn
{
public:
    struct Entry
    {
        Key kKey;
        Entry* pNext;
    };

    __forceinline void Free()
    {
        if (pEntries)
        {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(pEntry->kKey, pEntry->kKey);
                    pEntry->pNext = 0;
                    pEntry->kKey.~Key();
                }
                ++pEntry;
            }
            Deallocate(pEntries);
            pEntries = 0;
            uiCapacity = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    static void Deallocate(void* p) { MemoryManager::Instance().Deallocate(p, false); }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;
    unsigned __int64 uiAllocatorPad;
    Entry* pEntries;
};

// BSTSet<BSFixedString> statics cleared by the footstep manager
extern BSTSetStandIn<BSFixedString> ValidFootstepTags_at_8;
extern BSTSetStandIn<BSFixedString> ValidMidairTags_at_8;

class BGSFootstepManager;
// the manager singleton pointer
extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_BGSFootstepManager;

namespace MainStatus
{
    struct StageEvent;
}
struct BGSFootstepEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class Event>
class BSTEventSource
{
public:
    ~BSTEventSource();

    char data[0x58];
};

template <class Event>
class BSTEventSink;

// MainStatus stage-event sink unregistration (null-checked)
void MainStatus_UnregisterForStageEvents(BSTEventSink<MainStatus::StageEvent>* sink);

class BGSFootstepManager : public BSTEventSource<BGSFootstepEvent>, public BSTEventSink<MainStatus::StageEvent>
{
public:
    virtual ~BGSFootstepManager();
};

// src: PC_PDB_2019 0x140e8f300
BGSFootstepManager::~BGSFootstepManager()
{
    MainStatus_UnregisterForStageEvents(this);
    ValidFootstepTags_at_8.Free();
    ValidMidairTags_at_8.Free();
    BSTSingletonSDMBase_pinstanceS_BGSFootstepManager = 0;
}
}   // namespace ns_BGSFootstepManager_dtor

// @f4 0x140e8f510  game/ai/BGSFootstepManager.cpp:25
namespace ns_InitCachedFormData {
// src: PC_PDB_2019 (BSFixedString, the members used here)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    const char* pData;
};

// The per-thread memory context (TLS 0x9c0), set for the scope.
extern __declspec(thread) unsigned int etMemContextS;
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }
    unsigned int uiSaved;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(const BSFixedString&, const BSFixedString&);   // the set's per-entry clear functor (not in the shared map)

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Free the storage (all entries destroyed first).
    __forceinline void Free()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSTSetKeyValuePolicy(pEntry->kKey, pEntry->kKey);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
            entry_type* pData = pEntries;
            MemoryManager::Instance().Deallocate(pData, false);
            pEntries = 0;
            uiCapacity = 0;
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = 0;
        uiGood = 0;
    }

    // The set insert, written out (inlined where the game inlines it).
    __forceinline void InsertInline(const key_type& kKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & uiMask];
                if (!pBucket->pNext)
                {
                    entry_type* pEnd = pSentinel;
                    new (&pBucket->kKey) key_type(kKey);
                    pBucket->pNext = pEnd;
                    --uiFree;
                    return;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                entry_type* pFree = 0;
                if (uiFree)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    --uiFree;

                    entry_type* pHome = &pTable[typename Traits::hash_policy()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        entry_type* pNext = pBucket->pNext;
                        new (&pFree->kKey) key_type(kKey);
                        pFree->pNext = pNext;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        entry_type* pEnd = pSentinel;
                        new (&pBucket->kKey) key_type(kKey);
                        pBucket->pNext = pEnd;
                    }
                    return;
                }
            }
            Rehash();
        }
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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
    bool SetAtImpl(const key_type& kKey, const value_type& kValue);   // out of line (0x140551010)

private:
    void Rehash();   // 0x1405504b0

public:

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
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

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::operator()(const BSFixedString& kKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
    return uiHash;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8> > FixedStringSetTable;

extern FixedStringSetTable ValidFootstepTags_at_8;   // the cached form names

class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    unsigned char cPad00[0x10];
    unsigned int iFormFlags;        // 10
    unsigned char cPad14[0x0c];
};

// The forms of one type, whose name string (+0x20) is cached.
class NamedForm : public TESForm
{
public:
    BSFixedString sName;            // 20
};

template <class T>
class FormArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (uiSize) p = pBuffer; return const_iterator(p); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pBuffer + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }

    T* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class TESDataHandler
{
public:
    unsigned char cPad000[0xb18];
    FormArray<NamedForm*> kNamedForms;   // b18 (FormArrayA[0x72])
};

// Reaches the table's protected insert.
class FixedStringSetAccess : public FixedStringSetTable
{
public:
    using FixedStringSetTable::SetAtImpl;
};

// The lambda: caches the name of each live form.
struct CacheFormNameLambda
{
    __forceinline bool operator()(NamedForm* apForm) const
    {
        if (!apForm->IsDeleted())
        {
            const BSFixedString& sName = apForm->sName;
            if (sName.QLength())
                static_cast<FixedStringSetAccess&>(ValidFootstepTags_at_8).SetAtImpl(sName, sName);
        }
        return true;
    }
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern FixedStringSetTable ValidMidairTags_at_8;   // the names from the setting
extern const char* sValidMidairFootsteps_uValue_str;           // the setting's comma-separated list
extern const char str_empty_14[];          // ","

namespace
{
// src: PC_PDB_2019 0x140e8f510
void InitCachedFormData()
{
    MemoryContextScope kScope(0x2e);

    ValidFootstepTags_at_8.Free();
    const FormArray<NamedForm*>& kForms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kNamedForms;
    for (FormArray<NamedForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
    {
        NamedForm* pForm = *it;
        if (pForm && !pForm->IsDeleted())
        {
            const BSFixedString& animTag = pForm->sName;
            if (animTag.QLength())
                static_cast<FixedStringSetAccess&>(ValidFootstepTags_at_8).SetAtImpl(animTag, animTag);
        }
    }

    ValidMidairTags_at_8.Free();
    const char* pList = sValidMidairFootsteps_uValue_str;
    if (pList)
    {
        size_t uiLength = strlen(pList) + 1;
        if (uiLength > 1)
        {
            MemoryManager::AutoScrapBuffer buf(uiLength, 8);
            char* pText = static_cast<char*>(buf.pPtr);
            strcpy_s(pText, uiLength, pList);
            char* ptokContext = 0;
            char* pToken = strtok_s(pText, str_empty_14, &ptokContext);
            while (pToken)
            {
                BSFixedString animTag(pToken);
                if (animTag.QLength())
                    ValidMidairTags_at_8.InsertInline(animTag);
                pToken = strtok_s(0, str_empty_14, &ptokContext);
            }
        }
    }
}
}
}   // namespace ns_InitCachedFormData
