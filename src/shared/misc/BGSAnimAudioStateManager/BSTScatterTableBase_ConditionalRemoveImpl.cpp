#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/BSTIteratorBase.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableHeapAllocator.h"

class lambda_0d39bfce63e7ffad3cb80d3f85470f55;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry();

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

// (the string table's hash is not used here)
template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
};

template <class T, class Handle>
struct BSTScatterTableDefaultHashPolicy<BSPointerHandle<T, Handle> >
{
    unsigned int operator()(const BSPointerHandle<T, Handle>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.iBits, 0);
        return uiHash;
    }
};


template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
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

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};


template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

public:
    // ConditionalRemoveImpl<lambda_0d39bfce63e7ffad3cb80d3f85470f55> (out of line; the lambda type cannot be named in the map)
    void ConditionalRemoveImpl(const lambda_0d39bfce63e7ffad3cb80d3f85470f55& aFunctor);

protected:
    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};



// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>: GetSmartPointer bound in the symbol map)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace
{
class AnimSoundEntry;
}
typedef BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount> AnimSoundEntryPtr;
typedef BSTScatterTableTraits<BSFixedString, AnimSoundEntryPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, AnimSoundEntryPtr, BSTScatterTableDefaultKVStorage> >, 8>
    AnimSoundTableTraits;

// The closure of the lambda that drops the sounds of one reference (captures the reference by address; out of line).
class lambda_0d39bfce63e7ffad3cb80d3f85470f55
{
public:
    NiPointer<TESObjectREFR>* pspRef;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::RefAnimSounds: reference count, then its sound table at +8)
class RefAnimSounds
{
public:
    void StopAllSounds();

    long uiRefCount;                                    // 0x00
    unsigned int uiPad04;                               // 0x04
    BSTScatterTableBase<AnimSoundTableTraits> kSounds;  // 0x08
};
}

typedef BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> RefAnimSoundsPtr;

// The closure of the lambda the reference table is pruned with (captureless, inlined).
class lambda_0761635c854b0bda2f30403de9e3d05c
{
public:
    BSContainer::ForEachResult operator()(const ObjectRefHandle& ahRef, const RefAnimSoundsPtr& aspSounds, bool& abshouldDelete) const
    {
        NiPointer<TESObjectREFR> spRef;
        ObjectRefHandle hRef = ahRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spRef)
        {
            lambda_0d39bfce63e7ffad3cb80d3f85470f55 kFunctor = { &spRef };
            aspSounds->kSounds.ConditionalRemoveImpl(kFunctor);
        }
        else
        {
            aspSounds->StopAllSounds();
            abshouldDelete = true;
        }
        return BSContainer::kContinue;
    }
};

typedef BSTScatterTableTraits<ObjectRefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectRefHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectRefHandle, RefAnimSoundsPtr, BSTScatterTableDefaultKVStorage> >, 8>
    RefSoundsTableTraits;

// src: PC_PDB_2019 0x14016dd00
template void BSTScatterTableBase<RefSoundsTableTraits>::ConditionalRemoveImpl<lambda_0761635c854b0bda2f30403de9e3d05c>(
    const lambda_0761635c854b0bda2f30403de9e3d05c& aFunctor);
