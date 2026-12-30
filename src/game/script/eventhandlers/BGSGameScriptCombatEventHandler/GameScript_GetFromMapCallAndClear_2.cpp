#include "f4_common.h"
// the array's constructors and destructors are the game's here: the filter set's own destructor calls them
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

#include <intrin.h>
#include "TESForm.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp


namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// objects that count the references held to them
struct BSIntrusiveRefCounted
{
    volatile long lRefCount;
};

// the game's delete (kept copy 0x140003110): the block goes back to the memory manager
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// the reference count policy of BSTSmartPointer: the object carries the count itself
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void IncRefCount(T* apObject)
    {
        _InterlockedIncrement(&apObject->lRefCount);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->lRefCount) == 0)
            delete apObject;
    }
};

// a smart pointer to an object that carries its own reference count
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        RefCountPolicy<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    bool empty() const { return pPtr == 0; }

    bool operator==(const BSTSmartPointer& apRHS) const { return pPtr == apRHS.pPtr; }

    BSTSmartPointer& operator=(const BSTSmartPointer& apRHS)
    {
        if (apRHS.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = apRHS.pPtr;
            if (pPtr)
                RefCountPolicy<T>::IncRefCount(pPtr);
            if (pOld)
                RefCountPolicy<T>::Release(pOld);
        }
        return *this;
    }

    T* pPtr;   // 0x00
};

namespace BSScript
{
    class Object;
}

namespace GameScript
{
    namespace
    {
        class MagicEffectApplyFilter;

        // the filters of one script; the shared array has no destructor modelled yet, so this one frees its block as
        // the game's does before the base parts go
        class MagicEffectApplyFilterArray : public BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator>
        {
        public:
            ~MagicEffectApplyFilterArray()
            {
                if (data)
                    Deallocate();
                size = 0;
            }
        };

        // the magic effects one script filters, each matched by three values
        class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
        {
        public:
            void RemoveFilter(unsigned __int64 auiScriptObject, const TESForm* apForm, bool abFlag);

            bool empty() const { return Filters.size == 0; }

            MagicEffectApplyFilterArray Filters;   // 0x08
        };

        // removes one filter from a script's filter set; the three values it is matched by stay with the caller
        struct RemoveFilterFunctor
        {
            void operator()(const BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet) const
            {
                arFilterSet->RemoveFilter((unsigned __int64)m_pScript->pPtr, *m_ppForm, *m_pbFlag);
            }

            const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>* m_pScript;   // 0x00
            TESForm* const* m_ppForm;                                                              // 0x08
            const bool* m_pbFlag;                                                                  // 0x10
        };
    }
}

// the hash is the CRC of the key's raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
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

template <class Traits>
class BSTScatterTableKernel;

template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

protected:
    template <class V>
    bool GetAtImpl(const key_type& arKey, V& arValue) const;

    bool RemoveImpl(const key_type& arKey);
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // matches every entry
    struct AlwaysMatchFunctor
    {
    };

    // the entry that holds the key, or null
    const typename Traits::entry_type* GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash,
                                             const typename Traits::key_type& arKey) const
    {
        const typename Traits::entry_type* pFound = 0;
        if (apEntries)
        {
            const typename Traits::entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != this->pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey, V& arValue) const
    {
        const typename Traits::entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    template <class MatchFunctor>
    bool ConditionalRemoveAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
                             MatchFunctor& arMatch);
};

// the lookups belong to the kernel, so they are written out here, after it
template <class Traits>
template <class V>
bool BSTScatterTableBase<Traits>::GetAtImpl(const key_type& arKey, V& arValue) const
{
    return static_cast<const BSTScatterTableKernel<Traits>*>(this)->GetAt(pEntries, typename Traits::hash_policy()(arKey), arKey, arValue);
}

// the match functors belong to the kernel, so the removal is written out here, after it
template <class Traits>
bool BSTScatterTableBase<Traits>::RemoveImpl(const key_type& arKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)arKey, 0);
    BSTScatterTableKernel<Traits>::AlwaysMatchFunctor match;
    return static_cast<BSTScatterTableKernel<Traits>*>(this)->ConditionalRemoveAt(pEntries, uiHash, arKey, match);
}

// the game's usual table for a key and value pair
template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value,
                                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                                                     8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

// the table object sits at +8, after the two empty bases
template <class Traits>
class BSTHashMapBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>,
                       public BSTScatterTableDefaultKVStorage,
                       public Traits::table_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

public:
    bool GetAt(const key_type& arKey, value_type& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool Remove(const key_type& arKey) { return this->RemoveImpl(arKey); }
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace GameScript
{
    // looks one value up, lets the functor work on it, and erases the entry when that leaves it empty
    // src: PC_PDB_2019 0x1412f8790
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value spValue;
        if (arMap.GetAt(arKeyToFind, spValue))
        {
            bool bEmpty = spValue.empty();
            if (!bEmpty)
            {
                aFunctor(spValue);
                bEmpty = spValue->empty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;
typedef BSTHashMap<ScriptObjectPtr, FilterSetPtr, BSTDefaultScatterTable> FilterSetMap;

template void GameScript::GetFromMapCallAndClear<ScriptObjectPtr, FilterSetPtr, GameScript::RemoveFilterFunctor>(FilterSetMap&,
                                                                                                                 const ScriptObjectPtr&,
                                                                                                                 const GameScript::RemoveFilterFunctor&);
