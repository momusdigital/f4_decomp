#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    void IncRef() throw();   // Q14: declared nothrow so the /EHsc build inlines the empty-bucket entry with no exception frame, as the game does
};
}


namespace GameScript
{
namespace
{
class MagicEffectApplyFilter;

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MagicEffectApplyFilterSet, 32 bytes: reference count, then the filters)
class MagicEffectApplyFilterSet
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;                                   // 0x00
    BSTArray<MagicEffectApplyFilter*, BSTArrayHeapAllocator> FiltersA;       // 0x08
};
}
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment kept copy 0x14000d7d0)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }

    T* pPtr;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_t;
typedef BSTSmartPointer<GameScript::MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyFilterSetPtr_t;
typedef BSTScatterTableTraits<ObjectPtr_t, MagicEffectApplyFilterSetPtr_t, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectPtr_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr_t, MagicEffectApplyFilterSetPtr_t, BSTScatterTableDefaultKVStorage> >, 8>
    MagicEffectApplyFilterTraits_t;
typedef BSTScatterTableKernel<MagicEffectApplyFilterTraits_t> MagicEffectApplyFilterKernel_t;

// src: PC_PDB_2019 0x1412fc200
template bool MagicEffectApplyFilterKernel_t::SetAt<MagicEffectApplyFilterKernel_t::NoOpPreviousValueFunctor>(
    MagicEffectApplyFilterKernel_t::Entry* apTable, unsigned int auiHashValue, const MagicEffectApplyFilterKernel_t::Key& aKey, const MagicEffectApplyFilterKernel_t::Value& aValue, MagicEffectApplyFilterKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
