// Functions of game/ai/animation/BSRagdollContactListenerModifierInterface in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "NiAVObject.h"
#include "hkbContext.h"
#include "types/bhkPhysicsSystem.h"

// @f4 0x140f9d3a0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_ef047d21 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage; the top bit says the local buffer is in use)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size); }

    // Out of line; the instances over anonymous-namespace types bind by address (see below).
    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::QBuffer()));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::QBuffer()));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};


// src: PC_PDB_2019 (BShkbAnimationGraph)
class BShkbAnimationGraph
{
public:
    NiAVObject* GetTarget() const { return GetTargetImpl(); }

private:
    NiAVObject* GetTargetImpl() const;
};

namespace BShkbAnimationGraphHelpers
{
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}

// The target object of the graph a behavior context belongs to.
inline NiAVObject* GetTarget(const hkbContext& arContext)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    return pGraph ? pGraph->GetTarget() : 0;
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ContactListenerData, 88 bytes: an object at 0x30, the owner it belongs to at 0x38)
    struct ContactListenerData
    {
        char cData00[0x30];
        void* pObject;   // 0x30
        void* pOwner;    // 0x38
        char cData40[0x18];
    };

}

// `anonymous namespace'::RevertRagdollState and the two BSTArray<ContactListenerData> removals: their names carry the
// anonymous namespace, so they are bound by address.
void RevertRagdollState_ContactListenerData_NiAVObject(ContactListenerData& arData, NiAVObject* apTarget);
void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >* apArray, uint32_t auiIndex, uint32_t auiCount);
void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >* apArray, uint32_t auiIndex, uint32_t auiCount);

template <>
inline void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Remove(uint32_t auiIndex, uint32_t auiCount)
{
    BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove(this, auiIndex, auiCount);
}

template <>
inline void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveFast(uint32_t auiIndex, uint32_t auiCount)
{
    BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast(this, auiIndex, auiCount);
}

// The lambda that reverts and removes the first listener data of an owner (the graph's target is passed when the
// data has no object of its own).
class lambda_ef047d217904173c4d6b9bc3181264e2
{
public:
    BSContainer::ForEachResult operator()(ContactListenerData& arEntry, bool& rbRemove) const
    {
        rbRemove = arEntry.pOwner == pOwner;
        if (rbRemove)
        {
            if (arEntry.pObject)
                RevertRagdollState_ContactListenerData_NiAVObject(arEntry, 0);
            else
                RevertRagdollState_ContactListenerData_NiAVObject(arEntry, GetTarget(*pContext));
        }
        return rbRemove ? BSContainer::Stop : BSContainer::Continue;
    }

    void* pOwner;
    const hkbContext* pContext;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140f9d3a0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::ConditionalRemove<lambda_ef047d217904173c4d6b9bc3181264e2>(
    const lambda_ef047d217904173c4d6b9bc3181264e2& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ef047d21
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f9d570  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_fc862017 {
// src: PDB 1.10.155 (function name, parameter names; class, member and method names, iterator and array layouts)


// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aOther) const { return pCurrent != aOther.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }

    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

    BSTArrayIterator operator+(unsigned int aIndex) const
    {
        return BSTArrayIterator(const_cast<T*>(this->pCurrent) + aIndex);
    }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin, end and GetIndex with
// their parameters); an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer())); }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);  // Remove (src: PDB 1.10.155)
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);  // RemoveFast (src: PDB 1.10.155)
};

struct BSTScrapSetNode
{
    bhkPhysicsSystem* values[6];
    BSTScrapSetNode* children[7];
    unsigned int count;
    uint32_t unknown06c;
};

// The nested functor the scrap set walk calls for each physics system (src: PDB 1.10.155 for its
// out-of-line call operator at the placeholder address, and for the captures its construction stores)
struct ScrapSetWalkFunctor
{
    bool& releasedRagdoll;
    bool& bshouldDelete;
    ContactListenerData& data;
    NiAVObject* ap3d;

    int BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(bhkPhysicsSystem* apPhysicsSystem);  // its call operator (src: PDB 1.10.155)
};

int BSTBTreePolicy_IterateNode_bhkPhysicsSystem(BSTScrapSetNode* apNode, ScrapSetWalkFunctor*& aFunctor);  // IterateNode (src: PDB 1.10.155)

struct BSTScrapSet
{
    void ForEach(ScrapSetWalkFunctor& aFunctor) const
    {
        ScrapSetWalkFunctor* pFunctor = &aFunctor;
        BSTScrapSetNode* node = pRootNode;
        if (node == 0 || node->count == 0)
            return;

        unsigned int count = node->count;
        BSTScrapSetNode** entry = node->children;
        bhkPhysicsSystem** value = node->values;
        do
        {
            if (*entry != 0 && BSTBTreePolicy_IterateNode_bhkPhysicsSystem(*entry, pFunctor) != 1)
                return;
            if (pFunctor->BSRagdollContactListenerModifierInterfac_lambda_b0481963_operator_call(*value) != 1)
                return;
            ++entry;
            ++value;
        }
        while (--count != 0);

        if (*entry != 0)
            BSTBTreePolicy_IterateNode_bhkPhysicsSystem(*entry, pFunctor);
    }

    uint8_t unknown000[0x10];
    BSTScrapSetNode* pRootNode;
};

// src: PDB 1.10.155 (the captures, in offset order)
struct ReleaseRagdollFunctor
{
    bool& releasedRagdoll;
    BSTScrapSet& physicsSystemSet;
    NiAVObject* ap3d;

    bool operator()(ContactListenerData& aData, bool& bshouldDelete) const
    {
        ScrapSetWalkFunctor functor = { releasedRagdoll, bshouldDelete, aData, ap3d };
        physicsSystemSet.ForEach(functor);
        return !bshouldDelete;
    }
};

// src: PC_PDB_2019 0x140f9d570
void BSTArray_ConditionalRemove_lambda_fc862017(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760>>* apArray,
                   const ReleaseRagdollFunctor& aFunctor,
                   bool abRemoveFast)
{
    BSTArrayIterator<ContactListenerData> it = apArray->begin();
    int bContinue = 1;  // Q14: holds the functor's continuation result, kept for the bytes (the PDB lists no such local); 566 B with it, 493 B without
    while (it != apArray->end() && bContinue == 1)
    {
        bool bshouldDelete = false;
        bContinue = aFunctor(*it, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
            {
                unsigned int index = apArray->GetIndex(it);  // Q14: holds the element index for the removal call and the iterator reset, kept for the bytes (the PDB lists no such local); 566 B with both index locals, 631 B with the index inlined
                apArray->RemoveFast(index, 1);
                if (apArray->QEmpty())
                    it = apArray->end();
                else
                    it = apArray->begin() + index;
            }
            else
            {
                unsigned int index = apArray->GetIndex(it);  // Q14: holds the element index for the removal call and the iterator reset, kept for the bytes (the PDB lists no such local); 566 B with both index locals, 631 B with the index inlined
                apArray->Remove(index, 1);
                if (apArray->QEmpty())
                    it = apArray->end();
                else
                    it = apArray->begin() + index;
            }
        }
        else
        {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_fc862017

// @f4 0x140f9fbb0  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_bhkPhysicsSystem {
// src: PC_PDB_2019 0x140f9fbb0
// Game/AI/Animation/BSRagdollContactListenerModifierInterface.cpp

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
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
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



template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }

    T* m_pObject;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<NiPointer<T> >
{
    unsigned int operator()(const NiPointer<T>& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.m_pObject, 0);
        return uiHash;
    }
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef HashPolicy<Key> hash_policy;
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTSetBase : public Traits, public BSTSetKeyValuePolicy, public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    bool GetIsElement(const key_type& arElem) const;
};

typedef BSTSetBase<BSTSetTraits<NiPointer<bhkPhysicsSystem>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > PhysicsSystemSet;

template <>
bool PhysicsSystemSet::GetIsElement(const NiPointer<bhkPhysicsSystem>& arElem) const
{
    NiPointer<bhkPhysicsSystem> spElem;
    entry_type* pEntry = this->FindImpl(arElem, BSTScatterTableDefaultHashPolicy<NiPointer<bhkPhysicsSystem> >()(arElem));
    bool bFound = pEntry ? true : false;
    if (bFound)
        spElem = pEntry->kKey;
    return bFound;
}
}   // namespace ns_BSTSetBase_GetIsElement_bhkPhysicsSystem

// @f4 0x140fa0230  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveAt {
// src: PDB 1.10.155 (function name, parameter name; class, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex, Remove and RemoveAt with
// their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);  // Remove (src: PDB 1.10.155)

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveAt(
    BSTArrayIterator<ContactListenerData> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);  // Remove
    if (QEmpty())
        return end();
    return BSTArrayIterator<ContactListenerData>(static_cast<ContactListenerData*>(QBuffer()) + uiIndex);
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveAt

// @f4 0x140fa02d0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast_BSTArrayIterator {
// src: PDB 1.10.155 (function name, parameter name; class, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace
{
// src: PDB 1.10.155 (the size, 0x58)
struct ContactListenerData
{
    uint8_t unknown000[0x58];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two RemoveFast
// with their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);  // RemoveFast (src: PDB 1.10.155)

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<ContactListenerData> BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveFast(
    BSTArrayIterator<ContactListenerData> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    RemoveFast(uiIndex, 1);  // RemoveFast
    if (QEmpty())
        return end();
    return BSTArrayIterator<ContactListenerData>(static_cast<ContactListenerData*>(QBuffer()) + uiIndex);
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast_BSTArrayIterator
