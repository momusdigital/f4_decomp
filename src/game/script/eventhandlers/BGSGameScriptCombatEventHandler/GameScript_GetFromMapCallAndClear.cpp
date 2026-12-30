#include "f4_common.h"
// the array's constructors and destructors are the game's here: the filter set's own destructor calls them
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"

#include <intrin.h>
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
            T* pNew = apRHS.pPtr;
            if (pNew)
                RefCountPolicy<T>::IncRefCount(pNew);
            pPtr = pNew;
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
        class HitFilter;

        // the filters of one script; the shared array has no destructor modelled yet, so this one frees its block as
        // the game's does before the base parts go
        class HitFilterArray : public BSTArray<HitFilter, BSTArrayHeapAllocator>
        {
        public:
            ~HitFilterArray()
            {
                if (data)
                    Deallocate();
                size = 0;
            }
        };

        // the hits one script filters, each matched by a set of values
        class HitFilterSet : public BSIntrusiveRefCounted
        {
        public:
            bool empty() const { return Filters.size == 0; }

            HitFilterArray Filters;   // 0x08
        };

        // the values one hit is matched by; one entry of a filter set
        class HitFilter
        {
        public:
            unsigned __int64 uiScriptObject;   // 0x00
            unsigned int uiTargetID;           // 0x08
            unsigned int uiCasterID;           // 0x0c
            unsigned int uiFunction;           // 0x10
            unsigned int uiExplosion;          // 0x14
            unsigned int uiProjectile;         // 0x18
            unsigned int uiCollision;          // 0x1c
            bool bBlockAttack;                 // 0x20
        };

        // takes the matching filters out of a script's filter set (kept copy 0x1412f46a0)
        void BSTArray_ConditionalRemove_lambda_20562221(BSTArray<HitFilter, BSTArrayHeapAllocator>* apFilters, HitFilter aFilter, bool abAll);

        // takes one filter out of a script's filter set; the values it is matched by stay with the caller
        struct HitFilterFunctor;

        // the functor's own work (kept copy 0x1412ee960)
        inline void BGSGameScriptCombatEventHandler_lambda_cdd873e4_operator_call(const HitFilterFunctor& arFunctor, const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet);

        struct HitFilterFunctor
        {
            void operator()(const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet) const
            {
                BGSGameScriptCombatEventHandler_lambda_cdd873e4_operator_call(*this, arFilterSet);
            }

            const unsigned __int64* m_pScriptObject;   // 0x00
            const TESForm* const* m_ppTarget;          // 0x08
            const TESForm* const* m_ppCaster;          // 0x10
            const unsigned int* m_pFunction;           // 0x18
            const unsigned int* m_pExplosion;          // 0x20
            const unsigned int* m_pProjectile;         // 0x28
            const unsigned int* m_pCollision;          // 0x30
            const bool* m_pbBlockAttack;               // 0x38
        };

        // one filter is built from the captured values and taken out
        inline void BGSGameScriptCombatEventHandler_lambda_cdd873e4_operator_call(const HitFilterFunctor& arFunctor, const BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>& arFilterSet)
        {
            HitFilter filter;
            filter.uiScriptObject = *arFunctor.m_pScriptObject;
            filter.uiTargetID = arFunctor.m_ppTarget ? (*arFunctor.m_ppTarget)->iFormID : 0;
            filter.uiCasterID = arFunctor.m_ppCaster ? (*arFunctor.m_ppCaster)->iFormID : 0;
            filter.uiFunction = *arFunctor.m_pFunction;
            filter.uiExplosion = *arFunctor.m_pExplosion;
            filter.uiProjectile = *arFunctor.m_pProjectile;
            filter.uiCollision = *arFunctor.m_pCollision;
            filter.bBlockAttack = *arFunctor.m_pbBlockAttack;
            BSTArray_ConditionalRemove_lambda_20562221(&arFilterSet->Filters, filter, true);
        }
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
    // src: PC_PDB_2019 0x1412f8680
    template <class Key, class Value, class Functor>
    void GetFromMapCallAndClear(BSTHashMap<Key, Value, BSTDefaultScatterTable>& arMap, const Key& arKeyToFind, const Functor& aFunctor)
    {
        Value pvalue;
        if (arMap.GetAt(arKeyToFind, pvalue))
        {
            bool bEmpty = pvalue.empty();
            if (!bEmpty)
            {
                aFunctor(pvalue);
                bEmpty = pvalue->empty();
            }
            if (bEmpty)
                arMap.Remove(arKeyToFind);
        }
    }
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ScriptObjectPtr;
typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> FilterSetPtr;
typedef BSTHashMap<ScriptObjectPtr, FilterSetPtr, BSTDefaultScatterTable> FilterSetMap;

template void GameScript::GetFromMapCallAndClear<ScriptObjectPtr, FilterSetPtr, GameScript::HitFilterFunctor>(FilterSetMap&,
                                                                                                               const ScriptObjectPtr&,
                                                                                                               const GameScript::HitFilterFunctor&);
