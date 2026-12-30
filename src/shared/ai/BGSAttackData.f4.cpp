// Functions of shared/ai/BGSAttackData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSKeyword.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSSkinForm.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/TESRace.h"
#include "types/AttackData.h"
#include "types/BGSAttackData.h"
#include "types/TESDescription.h"

// @f4 0x1406a4140  shared/ai/BGSAttackData.cpp:358
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSAttackDataMap_InitItem {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSeed);
}

// Q14: TESForm::GetFile, AddCompileIndex, and GetFormByNumericID are not yet declared in TESForm.h.
class TESFile;
extern "C"
{
    TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);   // TESForm::GetFile
    void TESForm_AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);   // TESForm::AddCompileIndex
    TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID
}

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { next = 0; }

    TKey first;
    TValue second;
    BSTScatterTableEntry* next;
};

template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const TKey& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiHash;
    }
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiUnknown00;
    TEntry* pEntries;
};

template <class TKey, class TValue, class TStorage, class THash, class TAllocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef TKey Key;
    typedef TValue Value;
    typedef THash Hasher;
    typedef TAllocator Allocator;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> Entry;
};

template <class TTraits>
class BSTScatterTableKernel
{
public:
    typedef typename TTraits::Key Key;
    typedef typename TTraits::Value Value;
    typedef typename TTraits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) const {}
    };

    unsigned int size() const { return uiSize - uiFree; }

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& arKey, const Value& arValue)
    {
        if (apEntry)
        {
            new (&apEntry->first) Key(arKey);
            new (&apEntry->second) Value(arValue);
            apEntry->next = apNext;
        }
    }

    Entry* GetNewEntry(Entry* apTable)
    {
        Entry* pFound = 0;
        if (uiFree)
        {
            unsigned int uiMask = uiSize - 1;
            do
            {
                uiLastFree = (uiLastFree - 1) & uiMask;
                if (!apTable[uiLastFree].next)
                    pFound = apTable + uiLastFree;
            } while (!pFound);
            --uiFree;
        }
        return pFound;
    }

    template <class TFunctor>
    bool SetAt(Entry* apTable, unsigned int auiHash, const Key& arKey, const Value& arValue, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        Entry* pEntry = apTable + (auiHash & (uiSize - 1));
        if (!pEntry->next)
        {
            ConstructEntry(pEntry, pSentinel, arKey, arValue);
            --uiFree;
            return true;
        }
        Entry* pCur = pEntry;
        do
        {
            if (pCur->first.pData == arKey.pData)
            {
                arFunctor(pCur->second);
                pCur->second = arValue;
                return true;
            }
            pCur = pCur->next;
        } while (pCur != pSentinel);

        Entry* pNew = GetNewEntry(apTable);
        if (!pNew)
            return false;

        Entry* pHome = apTable + (TTraits::Hasher::Hash(pEntry->first) & (uiSize - 1));
        if (pEntry == pHome)
        {
            ConstructEntry(pNew, pEntry->next, arKey, arValue);
            pEntry->next = pNew;
        }
        else
        {
            while (pHome->next != pEntry)
                pHome = pHome->next;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->next = pNew;
            ConstructEntry(pEntry, pSentinel, arKey, arValue);
        }
        return true;
    }

    bool RelocateEntry(Entry* apTable, unsigned int auiHash, const Entry& arEntry)
    {
        if (!apTable)
            return false;
        Entry* pEntry = apTable + (auiHash & (uiSize - 1));
        if (!pEntry->next)
        {
            memcpy_s(pEntry, sizeof(Entry), &arEntry, sizeof(Entry));
            pEntry->next = pSentinel;
            --uiFree;
            return true;
        }
        Entry* pNew = GetNewEntry(apTable);
        Entry* pHome = apTable + (TTraits::Hasher::Hash(pEntry->first) & (uiSize - 1));
        if (pEntry == pHome)
        {
            memcpy_s(pNew, sizeof(Entry), &arEntry, sizeof(Entry));
            pNew->next = pEntry->next;
            pEntry->next = pNew;
        }
        else
        {
            while (pHome->next != pEntry)
                pHome = pHome->next;
            memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
            pHome->next = pNew;
            memcpy_s(pEntry, sizeof(Entry), &arEntry, sizeof(Entry));
            pEntry->next = pSentinel;
        }
        return true;
    }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::Allocator
{
public:
    typedef BSTScatterTableKernel<TTraits> Kernel;
    typedef typename Kernel::Entry Entry;

    struct Iterator
    {
        Iterator() : pEntry(0), pEnd(0) {}
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator=(const Iterator& arIt)
        {
            if (this != &arIt)
            {
                pEntry = arIt.pEntry;
                pEnd = arIt.pEnd;
            }
            return *this;
        }
        Iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->next);
            return *this;
        }
        Iterator operator++(int)
        {
            Iterator kOld(*this);
            ++(*this);
            return kOld;
        }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        Entry* pTable = this->pEntries;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiSize;
            // Q14: repeated table check keeps the skip loop top-tested
            while (pTable && pEntry < pEnd && !pEntry->next)
                ++pEntry;
        }
        return Iterator(pEntry, pEnd);
    }
    Entry* end() const { return this->pEntries ? this->pEntries + this->uiSize : 0; }

    Iterator RemoveAtImpl(const Iterator& arIt)
    {
        Entry* pEntry = arIt.pEntry;
        Entry* pNext = pEntry;
        if (pEntry)
        {
            Entry* pVictim = pEntry->next;
            if (pVictim)
            {
                if (pVictim == this->pSentinel)
                {
                    Entry* pHome = this->pEntries + (TTraits::Hasher::Hash(pEntry->first) & (this->uiSize - 1));
                    if (pHome != pEntry)
                    {
                        while (pHome->next != pEntry)
                            pHome = pHome->next;
                        pHome->next = this->pSentinel;
                    }
                    pVictim = pEntry;
                    ++pNext;
                }
                else
                {
                    *pEntry = *pVictim;
                    if (pVictim < pEntry)
                        ++pNext;
                }
                pVictim->~Entry();
                ++this->uiFree;
            }
            // Q14: repeated entry check keeps the skip loop top-tested
            while (pEntry && pNext < arIt.pEnd && !pNext->next)
                ++pNext;
        }
        return Iterator(pNext, arIt.pEnd);
    }

    void SetAtImpl(const typename Kernel::Key& arKey, const typename Kernel::Value& arValue)
    {
        unsigned int uiHash = TTraits::Hasher::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
    }

private:
    void Rehash()
    {
        unsigned int uiOldSize = this->uiSize;
        Entry* pOldTable = this->pEntries;
        unsigned int uiNewSize = uiOldSize ? (uiOldSize * 2) : 8;
        Entry* pNewTable = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry) * uiNewSize, 0, false));
        this->uiSize = uiNewSize;
        this->uiFree = uiNewSize;
        this->pEntries = pNewTable;
        this->uiLastFree = uiNewSize;
        if (pNewTable)
        {
            for (unsigned int i = 0; i < uiNewSize; ++i)
                pNewTable[i].next = 0;
        }
        if (pOldTable)
        {
            for (unsigned int i = 0; i < uiOldSize; ++i)
            {
                if (pOldTable[i].next)
                    this->RelocateEntry(this->pEntries, TTraits::Hasher::Hash(pOldTable[i].first), pOldTable[i]);
            }
            MemoryManager::Instance().Deallocate(pOldTable, false);
        }
    }
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<TKey>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<TKey, TValue, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap
{
public:
    typedef typename TTable<TKey, TValue>::Table Table;
    unsigned int size() const { return kTable.size(); }

    uint64_t uiUnknown00;
    Table kTable;
};

class SpellItem : public TESForm
{
};



struct AttackData
{
    uint64_t uiUnknown00;
    SpellItem* pAttackSpell;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    BGSKeyword* pAttackType;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
};

class BGSAttackData : public NiRefObject
{
public:
    BSFixedString Event;
    AttackData Data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class TESRace;

class BGSAttackDataMap : public NiRefObject
{
public:
    bool HasAttackData(const BSFixedString& arEvent) const;
    void InitItem(TESForm* apOwner);

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable> AttackDataMap;
    TESRace* pDefaultDataRace;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
};


class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;
};




class BGSAttackDataForm : public BaseFormComponent
{
public:
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm
{
};

// src: PC_PDB_2019 0x1406a4140
void BGSAttackDataMap::InitItem(TESForm* apOwner)
{
    if (pDefaultDataRace)
    {
        unsigned int uidefaultDataRaceID = (unsigned int)(uintptr_t)pDefaultDataRace;
        if (uidefaultDataRaceID && apOwner)
        {
            TESForm_AddCompileIndex(uidefaultDataRaceID, TESForm_GetFile(apOwner, -1));
            pDefaultDataRace = dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(uidefaultDataRaceID));
        }
    }

    BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData> >::Table::Iterator it = AttackDataMap.kTable.begin();
    while (it.pEntry != AttackDataMap.kTable.end())
    {
        NiPointer<BGSAttackData> spdata;
        if (it.pEntry)
            spdata = it.pEntry->second;
        it++;

        if (spdata->Data.pAttackSpell)
        {
            SpellItem* pform = spdata->Data.pAttackSpell;
            unsigned int uiattackSpellID = (unsigned int)(uintptr_t)pform;
            if (uiattackSpellID && apOwner)
            {
                TESForm_AddCompileIndex(uiattackSpellID, TESForm_GetFile(apOwner, -1));
                pform = dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(uiattackSpellID));
            }
            spdata->Data.pAttackSpell = pform;
        }
        if (spdata->Data.pAttackType)
        {
            BGSKeyword* pform = spdata->Data.pAttackType;
            unsigned int uiattackTypeID = (unsigned int)(uintptr_t)pform;
            if (uiattackTypeID && apOwner)
            {
                TESForm_AddCompileIndex(uiattackTypeID, TESForm_GetFile(apOwner, -1));
                pform = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(uiattackTypeID));
            }
            spdata->Data.pAttackType = pform;
        }
        if (spdata->pWeaponEquipSlot)
        {
            BGSEquipSlot* pform = spdata->pWeaponEquipSlot;
            unsigned int uiweaponEquipSlotID = (unsigned int)(uintptr_t)pform;
            if (uiweaponEquipSlotID && apOwner)
            {
                TESForm_AddCompileIndex(uiweaponEquipSlotID, TESForm_GetFile(apOwner, -1));
                pform = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(uiweaponEquipSlotID));
            }
            spdata->pWeaponEquipSlot = pform;
        }
        if (spdata->pRequiredEquipSlot)
        {
            BGSEquipSlot* pform = spdata->pRequiredEquipSlot;
            unsigned int uirequiredEquipSlotID = (unsigned int)(uintptr_t)pform;
            if (uirequiredEquipSlotID && apOwner)
            {
                TESForm_AddCompileIndex(uirequiredEquipSlotID, TESForm_GetFile(apOwner, -1));
                pform = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(uirequiredEquipSlotID));
            }
            spdata->pRequiredEquipSlot = pform;
        }
    }

    if (pDefaultDataRace)
    {
        NiPointer<BGSAttackDataMap> spdefaultAttackData(pDefaultDataRace->spAttackDataMap);
        BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData> >::Table::Iterator it2 = AttackDataMap.kTable.begin();
        while (it2.pEntry != AttackDataMap.kTable.end())
        {
            NiPointer<BGSAttackData> spdata;
            if (it2.pEntry)
                spdata = it2.pEntry->second;
            if (!spdefaultAttackData->HasAttackData(spdata->Event))
                it2 = AttackDataMap.kTable.RemoveAtImpl(it2);
            else
                it2++;
        }

        if (spdefaultAttackData->AttackDataMap.size() != AttackDataMap.size())
        {
            BSTDefaultScatterTable<BSFixedString, NiPointer<BGSAttackData> >::Table::Iterator it3 = spdefaultAttackData->AttackDataMap.kTable.begin();
            while (it3.pEntry != spdefaultAttackData->AttackDataMap.kTable.end())
            {
                NiPointer<BGSAttackData> spdata;
                if (it3.pEntry)
                    spdata = it3.pEntry->second;
                it3++;
                if (!HasAttackData(spdata->Event))
                    AttackDataMap.kTable.SetAtImpl(spdata->Event, spdata);
            }
        }
    }
}
}   // namespace ns_BGSAttackDataMap_InitItem
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1406a4750  shared/ai/BGSAttackData.cpp:462
namespace ns_BGSAttackDataMap_Copy {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}



struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        new (&entry.first) K(key);
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1406a54f0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    struct iterator {
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < end && entry->IsEmpty());
            return *this;
        }

        typename Kernel::Entry* entry;
        typename Kernel::Entry* end;
    };

    iterator begin() const
    {
        iterator it;
        it.entry = 0;
        it.end = 0;
        typename Kernel::Entry* table = this->entries;
        if (table) {
            it.entry = table;
            it.end = table + this->size;
            while (table && it.entry < it.end && it.entry->IsEmpty())
                ++it.entry;
        }
        return it;
    }
    typename Kernel::Entry* end() const { return this->entries ? this->entries + this->size : 0; }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};



class BGSAttackData : public NiRefObject {
public:
    BGSAttackData();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    BGSAttackData& operator=(const BGSAttackData& other)
    {
        eventName = other.eventName;
        memcpy_s(&data, sizeof(data), &other.data, sizeof(data));
        pWeaponEquipSlot = other.pWeaponEquipSlot;
        pRequiredEquipSlot = other.pRequiredEquipSlot;
        return *this;
    }

    BSFixedString eventName;
    AttackData data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class BGSAttackDataMap : public NiRefObject {
public:
    void Copy(BGSAttackDataMap* apCopy, TESForm* apOwner);
    void Clear();

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData> > AttackDataMap;
    TESRace* pDefaultDataRace;
};

// src: PC_PDB_2019 0x1406a4750
void BGSAttackDataMap::Copy(BGSAttackDataMap* apCopy, TESForm* apOwner)
{
    if (this != apCopy) {
        Clear();
        pDefaultDataRace = apCopy->pDefaultDataRace;
        auto it = apCopy->AttackDataMap.table.begin();
        while (it.entry != apCopy->AttackDataMap.table.end()) {
            NiPointer<BGSAttackData> spsource;
            if (it.entry)
                spsource = it.entry->second;
            ++it;

            NiPointer<BGSAttackData> spattackData(new BGSAttackData);
            *spattackData = *spsource;
            AttackDataMap.table.SetAt(spattackData->eventName, spattackData);
        }
    }
}
}   // namespace ns_BGSAttackDataMap_Copy

// @f4 0x1406a4990  shared/ai/BGSAttackData.cpp:195
namespace ns_BGSAttackDataMap_HasAttackData {
// src: PC_PDB_2019 0x1406a4990
// Shared/AI/BGSAttackData.cpp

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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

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

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};


class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

class BGSAttackData : public NiRefObject
{
};

class TESRace;

class BGSAttackDataMap : public NiRefObject
{
public:
    bool HasAttackData(const BSFixedString& arEvent) const;

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData>, BSTDefaultScatterTable> AttackDataMap;
    TESRace* pDefaultDataRace;
};

bool BGSAttackDataMap::HasAttackData(const BSFixedString& arEvent) const
{
    NiPointer<BGSAttackData> spAttackData;
    return AttackDataMap.GetValue(arEvent, spAttackData);
}
}   // namespace ns_BGSAttackDataMap_HasAttackData

// @f4 0x1406a4a90  shared/ai/BGSAttackData.cpp:214
namespace ns_BGSAttackDataMap_GetBestAttackData {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

namespace BSStringPool {
class Entry;
}


template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : m_pObject(object)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            T* object = other.m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    struct iterator {
        iterator& operator++()
        {
            do {
                ++entry;
            } while (entry < end && entry->IsEmpty());
            return *this;
        }

        typename Kernel::Entry* entry;
        typename Kernel::Entry* end;
    };

    iterator begin() const
    {
        iterator it;
        it.entry = 0;
        it.end = 0;
        typename Kernel::Entry* table = this->entries;
        if (table) {
            it.entry = table;
            it.end = table + this->size;
            while (table && it.entry < it.end && it.entry->IsEmpty())
                ++it.entry;
        }
        return it;
    }
    typename Kernel::Entry* end() const { return this->entries ? this->entries + this->size : 0; }

};

template <class K, class V>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};



class BGSAttackData : public NiRefObject {
public:
    BSFixedString eventName;
    AttackData data;
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class BGSAttackDataMap : public NiRefObject {
public:
    bool GetBestAttackData(NiPointer<BGSAttackData>& arspAttackData) const;

    BSTHashMap<BSFixedString, NiPointer<BGSAttackData> > AttackDataMap;
    TESRace* pDefaultDataRace;
};

// src: PC_PDB_2019 0x1406a4a90
bool BGSAttackDataMap::GetBestAttackData(NiPointer<BGSAttackData>& arspAttackData) const
{
    arspAttackData = 0;
    auto it = AttackDataMap.table.begin();
    while (it.entry != AttackDataMap.table.end()) {
        NiPointer<BGSAttackData> spdata;
        if (it.entry)
            spdata = it.entry->second;
        ++it;

        if (!arspAttackData.m_pObject || spdata->data.fDamageMult > arspAttackData->data.fDamageMult)
            arspAttackData = spdata;
    }
    return arspAttackData.m_pObject != 0;
}
}   // namespace ns_BGSAttackDataMap_GetBestAttackData

// @f4 0x1406a5410  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSAttackData {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}





// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x1406a5410
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (abFreeMemory) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    void (&functor)(BSFixedString const&, NiPointer<BGSAttackData> const&), bool freeEntries);
}   // namespace ns_BSTScatterTableBase_KillTable_BGSAttackData

// @f4 0x1406a58f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSAttackData {
// MemoryManager::UpdateInitState (protected static).
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;





template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry {
    Key key;                        // 00
    T value;                        // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class Key, class T, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef T ValueType;
    typedef BSTScatterTableEntry<Key, T, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);

    uint32_t unk00;          // 00
    uint32_t uiSize;         // 04
    uint32_t uiFreeCount;    // 08
    uint32_t uiFreeOffset;   // 0C
    void* eolValue;          // 10
    uint64_t unk18;          // 18
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
protected:
    ~BSTScatterTableBase();

    static void FreeMemory(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    typename Traits::EntryType* pTable;  // 20
};

typedef BSTScatterTableEntry<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage> AttackDataEntry;
typedef BSTScatterTableTraits<BSFixedString, NiPointer<BGSAttackData>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<AttackDataEntry>, 8> AttackDataTraits;

// src: PC_PDB_2019 0x1406a58f0
template <>
BSTScatterTableBase<AttackDataTraits>::~BSTScatterTableBase()
{
    if (pTable) {
        AttackDataEntry* entry = pTable;
        uint32_t remaining = uiSize;
        while (remaining) {
            --remaining;
            if (entry->pNext) {
                NoOpFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~BSTScatterTableEntry();
            }
            ++entry;
        }
        FreeMemory(pTable);
        uiSize = 0;
        uiFreeCount = 0;
        pTable = 0;
    } else {
        uiSize = 0;
        uiFreeCount = 0;
    }
    uiFreeOffset = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSAttackData
