#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <memory>
#include <windows.h>
#include <atomic>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaHeapAlloc.h"

// src: PC_PDB_2019 0x1403e43c0 (function name); src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class TESObjectREFR;
class NiNode;
class HandleManager;



template <class T, class TAllocator>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin, end,
// operator[], Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()));
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }
    BSTArrayConstIterator<T, TAllocator> begin() const
    {
        return BSTArrayConstIterator<T, TAllocator>(size == 0 ? 0 : this->QBuffer());
    }
    BSTArrayConstIterator<T, TAllocator> end() const
    {
        return BSTArrayConstIterator<T, TAllocator>(size == 0 ? 0 : this->QBuffer() + size);
    }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
    void Swap(BSTArray& arOther)
    {
        unsigned int uiSize = size;
        unsigned int uiOtherSize = arOther.size;
        arOther.size = uiSize;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        unsigned int uiCapacity = this->QAllocSize();
        unsigned int uiOtherCapacity = arOther.QAllocSize();
        arOther.capacity = uiCapacity;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        void* pBuffer = this->QBuffer();
        void* pOtherBuffer = arOther.QBuffer();
        size = uiOtherSize;
        this->capacity = uiOtherCapacity;
        arOther.data = pBuffer;
        this->data = pOtherBuffer;
    }
};

// src: PDB 1.10.155 (class template: the scatter table entry over the handle key and the count value)
template <class KeyType, class T, class KVSPolicy>
struct BSTScatterTableEntry
{
    KeyType key;          // 0x00
    T value;              // 0x04
    void* unknown008;     // 0x08
};

struct BSTScatterTableDefaultKVStorage;

template <class KeyType>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class KeyType, class T, class KVSPolicy, class HashPolicy, class EntryAllocator, unsigned int Count>
struct BSTScatterTableTraits
{
    uint8_t unknown000[0x8]; // 0x00
};

template <class Traits>
class BSTScatterTableKernel : public Traits
{
public:
    // The scatter kernel's no-op functor (src: PDB 1.10.155); the shared map names no copy, so it is called
    // under its placeholder.
    static void NoOpFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >&,
                              const unsigned int&);

    unsigned int unknown008;    // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiLastFree;    // 0x14
    uint8_t unknown018[0x10];   // 0x18
    BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                         BSTScatterTableDefaultKVStorage>* pTerminator; // 0x28
};

template <class Traits>
class BSTScatterTableBase : protected BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();
};

template <class KeyType, class T, class KVSPolicy, template <class> class HashPolicy,
          template <class> class EntryAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<KeyType, T, KVSPolicy, HashPolicy<KeyType>,
                                                       EntryAllocator<BSTScatterTableEntry<KeyType, T, KVSPolicy> >, Count> >
{
};

template <class KeyType, class T>
class BSTDefaultScatterTable : public BSTScatterTable<KeyType, T, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

template <class KeyType, class T, class Policy>
struct BSTHashMapTraits
{
};

template <class Traits>
class BSTHashMapBase;

template <class KeyType, class T, class Policy>
class BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy> > : public BSTHashMapTraits<KeyType, T, Policy>, private Policy
{
};

template <class KeyType, class T, template <class, class> class Policy>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<KeyType, T, Policy<KeyType, T> > >
{
};

// src: PDB 1.10.155 (smart pointer over a reference-counted object; the queued node's first member, at offset 0)
template <class TObject>
class NiPointer
{
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    TObject* m_pObject; // 0x00
};

// src: PDB 1.10.155 (class: the non-reentrant spin lock, its member at offset 0)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            if (uiSpins < 0x2710)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    unsigned int uiLock; // 0x00
};

// Inline operator delete over the engine's memory manager, as the game's own copy (0x140003110) has it; the
// unique_ptr release in the queue drain reaches it.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}


namespace
{
class QueuedAttachData;
}

template <class T, class Allocator, unsigned int Count>
class BSTObjectArena
{
public:
    struct Page;
    ~BSTObjectArena();

    Page* pHead;        // 0x00
    Page** ppTail;      // 0x08
    Page* pCurr;        // 0x10
    Page* pAvail;       // 0x18
    char* pCurrAddPos;  // 0x20
    char* pCurrHeadPos; // 0x28
    unsigned int Size;  // 0x30
    unsigned int unknown034;
};

namespace
{
// src: PDB 1.10.155 (class, members)
class QueuedNodeAttaches
{
public:
    void PerformAttaches() const;

    NiPointer<NiRefObject> unknown000;                          // 0x00
    void (*pAttachFunc)(TESObjectREFR&, NiNode*, bool); // 0x08
    BSTObjectArena<QueuedAttachData, BSTObjectArenaHeapAlloc, 128> ChildrenToAttach; // 0x10
};

// src: PDB 1.10.155 (the traits, the static-buffer policy's Destroy, the singleton base with its policy as its private
// base, QInstancePtr and KillSDM, the singleton with KillSDM)
template <class T, class Op>
struct BSTSDMTraits
{
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
    static void Destroy(T* apPtr) { apPtr->~T(); }
};

template <class Traits>
struct BSTSingletonSDMBase;

template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : public BSTSDMTraits<T, Op>, private Op
{
    static void KillSDM();
};

template <class T, template <class> class Op>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > >
{
    static void KillSDM();
};

// src: PDB 1.10.155 (base, members)
class QueuedCellAttachManager : public BSTSingletonSDM<QueuedCellAttachManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void PerformAttaches(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool));

    BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> QueuedAttaches; // 0x08
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int, BSTDefaultScatterTable> QueuedReferenceMap; // 0x20
    BSNonReentrantSpinLock DataLock; // 0x50
};
}

void QueuedCellAttachManager::PerformAttaches(void (*apPerformAttachFunc)(TESObjectREFR&, NiNode*, bool))
{
    bool bHadWork = false; // Q14: holds whether the swapped queue had work, kept for the bytes (the PDB lists no such local)
    do
    {
        BSTArray<std::unique_ptr<QueuedNodeAttaches>, BSTArrayHeapAllocator> localQueue;
        {
            BSAutoLock<BSNonReentrantSpinLock> lock(DataLock); // Q14: scoped lock guard for the swap and clear, kept for the bytes (the PDB lists no such local)

            localQueue.Swap(QueuedAttaches);
            QueuedAttaches.Clear(true);

            typedef BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                unsigned int, BSTScatterTableDefaultKVStorage,
                BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >,
                BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                                             BSTScatterTableDefaultKVStorage> >, 8> > KernelType;
            KernelType* pKernel = reinterpret_cast<KernelType*>(&QueuedReferenceMap);
            if (pKernel->pTerminator)
            {
                BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                                     BSTScatterTableDefaultKVStorage>* pEntry =
                    reinterpret_cast<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned int,
                                                          BSTScatterTableDefaultKVStorage>*>(pKernel->pTerminator);
                unsigned int uiRemaining = pKernel->uiSize;
                while (uiRemaining--)
                {
                    if (pEntry->unknown008)
                    {
                        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > key;
                        key.iBits = pEntry->key.iBits;
                        KernelType::NoOpFunctor(key, pEntry->value);
                        pEntry->unknown008 = 0;
                    }
                    ++pEntry;
                }
            }
            else
            {
                pKernel->uiSize = 0;
            }
            pKernel->uiFree = pKernel->uiSize;
            pKernel->uiLastFree = pKernel->uiSize;
        }

        bHadWork = localQueue.size != 0;

        for (auto& queuedNode : localQueue)
        {
            queuedNode->pAttachFunc = apPerformAttachFunc;
            queuedNode->PerformAttaches();
        }
    } while (bHadWork);
}
