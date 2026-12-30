#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "shared/CombatRange.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/HandleManager.h"


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by a copy of its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (Actor)
class Actor;

// src: PC_PDB_2019 (CombatRange)

struct lambda_cb2e72eae2deb7b04761e4e2006723cc;

// src: PC_PDB_2019 (CombatTacticalUtilities)
class CombatTacticalUtilities
{
public:
    // src: reasoned name (the closure that rates each reference of the alternate-target table)
    struct AlternateTargetRating;

    friend struct ::lambda_cb2e72eae2deb7b04761e4e2006723cc;

protected:
    // src: PC_PDB_2019 0x1409b6040
    static float CalculateAlternateTargetDPS(Actor& arAttacker, Actor& arTarget, TESObjectREFR& arRef,
        const CombatRange& arRange);
};

// src: reasoned name (the captures of the rating lambda: the actors, the range and the best result so far)
struct CombatTacticalUtilities::AlternateTargetRating
{
    Actor& rAttacker;
    Actor& rTarget;
    const CombatRange& rRange;
    float& rfBestDPS;
    TESObjectREFR*& rpBestRef;
};


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 04, link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KeyValuePolicy,HashPolicy,Allocator,8>)
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<unsigned int, RefHandle, BSTScatterTableDefaultKVStorage> RefHandleEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<RefHandleEntry>, 8> > RefHandleMap;

// src: PC_PDB_2019 (<lambda_cb2e72eae2deb7b04761e4e2006723cc>)
// src: reasoned name (the closure type: rates the reference behind each handle of the table and keeps the best one)
struct lambda_cb2e72eae2deb7b04761e4e2006723cc
{
    const CombatTacticalUtilities::AlternateTargetRating& rRating;

    void operator()(const RefHandleEntry& arEntry) const
    {
        // Look the reference up; the holder drops the reference again at the end of the slot.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(arEntry.value));
        if (spref) {
            // Q14: the captured block is read into a local reference once; read through the capture at every use, it
            // is loaded again after the call and the function comes out shorter.
            const CombatTacticalUtilities::AlternateTargetRating& rSearch = rRating;
            float fDPS = CombatTacticalUtilities::CalculateAlternateTargetDPS(rSearch.rAttacker, rSearch.rTarget, *spref,
                rSearch.rRange);
            if (fDPS > rSearch.rfBestDPS) {
                rSearch.rfBestDPS = fDPS;
                rSearch.rpBestRef = spref;
            }
        }
    }
};

// src: PC_PDB_2019 0x1409b76d0
// Calls the functor for every used slot of the table.
template <>
template <>
void RefHandleMap::ForEachImpl<lambda_cb2e72eae2deb7b04761e4e2006723cc>(
    const lambda_cb2e72eae2deb7b04761e4e2006723cc& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}
