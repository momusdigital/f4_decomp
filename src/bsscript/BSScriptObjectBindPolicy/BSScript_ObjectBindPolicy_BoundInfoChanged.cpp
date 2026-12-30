#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "types/ScrapHeap.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x1426e2b50 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names and the typedef names in
// BSTScatterTableTraits and BSTHashMapTraits are ours; untouched ranges are gaps named by their offset)

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


inline bool operator==(const BSFixedString& arA, const BSFixedString& arB)
{
    return arA.pData == arB.pData;
}

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum MEM_CONTEXT
{
    MC_VM_BINDING = 0x16
};

// The thread-local memory context (src: PDB 1.10.155): AutoMemContext saves and sets it.
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class, member, the constructor, the destructor, Enter and Leave with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (struct template, the members, QKey and QValue)
template <class TMapKey, class TMapValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TMapKey& aKey, const TMapValue& aValue) : Key(aKey), Value(aValue) {}

    const TMapKey& QKey() const { return Key; }
    const TMapValue& QValue() const { return Value; }
    TMapValue& QValue() { return Value; }

    TMapKey Key;
    TMapValue Value;
};

// src: PDB 1.10.155 (struct template)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// The 64-bit key hash: the entry pointer of the interned string is hashed (src: PDB 1.10.155, the policy's Hash copied at its uses)
template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct template, the entry link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext) {}
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    TStored& QValue() { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (class template, the static member, the member, the constructor and Deallocate with its parameter)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    static const bool bAllocatorFreeMemoryOnClearC;

    BSTScatterTableScrapAllocator() : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()) {}
    ~BSTScatterTableScrapAllocator() {}

    TEntry* Allocate(unsigned int auiCount) const
    {
        return static_cast<TEntry*>(pThreadScrapHeap->Allocate(static_cast<size_t>(auiCount) * sizeof(TEntry), 0x10));
    }
    void Deallocate(TEntry* apTable) const { pThreadScrapHeap->Deallocate(apTable); }

    ScrapHeap* pThreadScrapHeap;
};

// src: PDB 1.10.155 (struct template, the static member; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;

    static const bool bFreeMemoryOnClearC;
};

// src: PDB 1.10.155 (class template, the bases, the nested functor, the members, the constructor, ConstructEntry,
// GetNewEntry, HashToEntry, InitializeTable, SetAt, GetAt and QTerminatorAddr)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename TTraits::LookupType&, const typename TTraits::StoredType&) {}
    };

    // BSTScatterTableKernel<...>::NoOpFunctor, called through its placeholder: the shared map has no name for it.
    static void NoOpFunctor(const typename TTraits::LookupType& aKey, const typename TTraits::StoredType& aValue);

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const typename TTraits::LookupType& aKey,
                               const typename TTraits::StoredType& aValue)
    {
        if (apEntry)
        {
            new (apEntry) EntryType(aKey, aValue, apNext);
        }
    }

    EntryType* GetNewEntry(EntryType* apEntries);

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHash)
    {
        return &apTable[auiHash & (uiSize - 1)];
    }

    void InitializeTable(EntryType* apTable)
    {
        if (apTable)
        {
            unsigned int uiCount = uiSize;
            while (uiCount--)
            {
                apTable->pNext = 0;
                ++apTable;
            }
        }
    }

    bool SetAt(EntryType* apEntries, unsigned int auiHash, EntryType* apSource);

    template <class TFunctor>
    bool SetAt(EntryType* apEntries, unsigned int auiHash, const typename TTraits::LookupType& aKey,
               const typename TTraits::StoredType& aValue, TFunctor& aFunctor);

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const typename TTraits::LookupType& aKey) const
    {
        const EntryType* pEntry = 0;
        if (apTable)
        {
            const EntryType* pCurr = &apTable[aHashValue & (uiSize - 1)];
            if (pCurr && pCurr->pNext)
            {
                do
                {
                    if (pCurr->QKey() == aKey)
                    {
                        pEntry = pCurr;
                        break;
                    }
                    pCurr = pCurr->pNext;
                } while (pCurr && pCurr != pTerminator);
            }
        }
        return pEntry;
    }

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}

    static EntryType* QTerminatorAddr()
    {
        // The terminator entry of this table type, read through its placeholder: the shared map has no name for it.
        extern EntryType BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTScatterTableScrapAllocator;
        return &BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTScatterTableScrapAllocator;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <class TTraits>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apEntries, unsigned int auiHash, EntryType* apSource)
{
    if (apEntries)
    {
        EntryType* pEntry = HashToEntry(apEntries, auiHash);
        if (!pEntry->pNext)
        {
            memcpy_s(pEntry, sizeof(EntryType), apSource, sizeof(EntryType));
            pEntry->pNext = pTerminator;
            --uiFree;
            return true;
        }
        EntryType* pNewEntry = GetNewEntry(apEntries);
        EntryType* pHead = HashToEntry(apEntries, this->Hash(pEntry->QKey()));
        if (pEntry == pHead)
        {
            memcpy_s(pNewEntry, sizeof(EntryType), apSource, sizeof(EntryType));
            pNewEntry->pNext = pEntry->pNext;
            pEntry->pNext = pNewEntry;
            return true;
        }
        EntryType* pPrev = pHead;
        while (pPrev->pNext != pEntry)
            pPrev = pPrev->pNext;
        memcpy_s(pNewEntry, sizeof(EntryType), pEntry, sizeof(EntryType));
        pPrev->pNext = pNewEntry;
        memcpy_s(pEntry, sizeof(EntryType), apSource, sizeof(EntryType));
        pEntry->pNext = pTerminator;
        return true;
    }
    return false;
}

template <class TTraits>
template <class TFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apEntries, unsigned int auiHash, const typename TTraits::LookupType& aKey,
                                           const typename TTraits::StoredType& aValue, TFunctor& aFunctor)
{
    if (apEntries)
    {
        EntryType* pEntry = HashToEntry(apEntries, auiHash);
        if (!pEntry->pNext)
        {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            return true;
        }
        EntryType* pCurr = pEntry;
        do
        {
            if (pCurr->QKey() == aKey)
            {
                aFunctor(pCurr->QKey(), pCurr->QValue());
                pCurr->QValue() = aValue;
                return true;
            }
            pCurr = pCurr->pNext;
        } while (pCurr != pTerminator);

        EntryType* pNewEntry = GetNewEntry(apEntries);
        if (pNewEntry)
        {
            EntryType* pHead = HashToEntry(apEntries, this->Hash(pEntry->QKey()));
            if (pEntry == pHead)
            {
                ConstructEntry(pNewEntry, pEntry->pNext, aKey, aValue);
                pEntry->pNext = pNewEntry;
            }
            else
            {
                EntryType* pPrev = pHead;
                while (pPrev->pNext != pEntry)
                    pPrev = pPrev->pNext;
                memcpy_s(pNewEntry, sizeof(EntryType), pEntry, sizeof(EntryType));
                pPrev->pNext = pNewEntry;
                ConstructEntry(pEntry, pTerminator, aKey, aValue);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class TTraits>
typename BSTScatterTableKernel<TTraits>::EntryType* BSTScatterTableKernel<TTraits>::GetNewEntry(EntryType* apEntries)
{
    EntryType* pEntry = 0;
    if (uiFree)
    {
        unsigned int uiMask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            if (!apEntries[uiLastFree].pNext)
            {
                pEntry = &apEntries[uiLastFree];
            }
        } while (!pEntry);
        --uiFree;
    }
    return pEntry;
}

// src: PDB 1.10.155 (class template, the bases, the constructor and destructor, GetAtImpl, SetAtImpl, QSizeImpl, Rehash and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    BSTScatterTableBase() : pTable(0) {}

    __forceinline ~BSTScatterTableBase()
    {
        if (pTable)
        {
            EntryType* pEntry = pTable;
            unsigned int uiRemaining = this->uiSize;
            while (uiRemaining--)
            {
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<TTraits>::NoOpFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            this->Deallocate(pTable);
        }
    }

protected:
    bool GetAtImpl(const LookupType& aKey, StoredType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    bool SetAtImpl(const LookupType& aKey, const StoredType& aValue, TFunctor& arPreviousValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        while (!this->SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    unsigned int QSizeImpl() const { return this->uiSize - this->uiFree; }

private:
    void Rehash();

public:
    EntryType* pTable;
};

template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    unsigned int uiOldSize = this->uiSize;
    EntryType* pOldTable = pTable;
    unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    pTable = this->Allocate(uiNewSize);
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    this->InitializeTable(pTable);
    if (pOldTable)
    {
        EntryType* pEntry = pOldTable;
        unsigned int uiRemaining = uiOldSize;
        while (uiRemaining--)
        {
            if (pEntry->pNext)
            {
                unsigned int uiHash = this->Hash(pEntry->QKey());
                this->SetAt(pTable, uiHash, pEntry);
            }
            ++pEntry;
        }
        this->Deallocate(pOldTable);
    }
}

// src: PDB 1.10.155 (class template, the base)
template <class TMapKey, class TMapValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                                       BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    typedef BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                  BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    __forceinline ~BSTDefaultScrapScatterTable() {}
};

// src: PDB 1.10.155 (class template, the base)
template <class TMapKey, class TMapValue>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    typedef BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    ~BSTDefaultScatterTable() {}
};

// src: PDB 1.10.155 (struct template, the typedef names are ours)
template <class TMapKey, class TMapValue, template <class, class> class TTable>
struct BSTHashMapTraits
{
    typedef TMapKey LookupType;
    typedef TMapValue StoredType;
    typedef TTable<TMapKey, TMapValue> TableType;
};

// src: PDB 1.10.155 (class template, the bases, the destructor, GetAt, SetAt and QSize)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    BSTHashMapBase() {}
    __forceinline ~BSTHashMapBase() {}

    bool GetAt(const LookupType& aKey, StoredType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    bool SetAt(const LookupType& aKey, const StoredType& aValue)
    {
        typename BSTScatterTableKernel<typename TTraits::TableType::Traits>::NoOpPreviousValueFunctor kFunctor;
        return this->SetAtImpl(aKey, aValue, kFunctor);
    }

    unsigned int QSize() const { return this->QSizeImpl(); }
};

// src: PDB 1.10.155 (class template, the base)
template <class TMapKey, class TMapValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, BSTDefaultScrapScatterTable> >
{
public:
    __forceinline ~BSTScrapHashMap() {}
};

// src: PDB 1.10.155 (class template, the members)
template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int uiSize;

    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[8];
    };
};

// src: PDB 1.10.155 (class template, the base)
template <class TMapKey, class TMapValue, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, TTable> >
{
public:
    ~BSTHashMap() {}
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the destructor,
// Clear with its parameter, and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pItems = static_cast<T*>(this->QBuffer());
        if (pItems)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiIndex = 0; uiIndex < uiCount; ++uiIndex)
                pItems[uiIndex].~T();
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// src: PDB 1.10.155 (class template, the base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (class, the constructor, the destructor, the assignment and the dereference)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the assignments, GetPtr, the dereference and the member)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { TRefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { TRefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { TRefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            T* pNewPtr = arOther.pPtr;
            TRefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            TRefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            TRefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            TRefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript
{
    class IHandleReaderWriter;
    class MergedBoundScript;
    class Object;
    struct IObjectHandlePolicy;

    // src: PC_PDB_2019 0x1426ff320 (ClearProperties), 0x1426fec80 (Copy), 0x1426fee70 (MakeDiff), 0x1426ff040 (operator==);
    // src: PDB 1.10.155 (class, the base, the members, the destructor, the enumerators, Copy, MakeDiff, operator== and operator delete)
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        enum DiffType
        {
            DIFF_ADD = 0,
            DIFF_EDIT = 1,
            DIFF_INHERITED = 2,
            DIFF_DELETE = 3
        };

        ~BoundScript() { ClearProperties(); }

        void ClearProperties();
        static void Copy(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arCopy, const BoundScript& arSource);
        static void MakeDiff(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arDiff, const BoundScript& arSource);
        bool operator==(const BoundScript& arOther) const;
        bool operator!=(const BoundScript& arOther) const;
        const BSFixedString& QType() const;
        DiffType QDiffType() const;
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        BSFixedString sType;
        DiffType eDiffType : 3;
        unsigned int uiPropertyCount : 29;
    };

    // src: PDB 1.10.155 (struct, the virtual functions with their parameters)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& auiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const = 0;
        virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 auiHandle) const = 0;
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual void PersistHandle(unsigned __int64 auiHandle) = 0;
        virtual void ReleaseHandle(unsigned __int64 auiHandle) = 0;
        virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString& akString) const = 0;
    };

    class IVMObjectBindInterface;

    // src: PDB 1.10.155 (class, the base, virtual slot 51 GetObjectHandlePolicy and its const overload at slot 52;
    // the overload pair is declared in descending slot order)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
        virtual void unknown078();
        virtual void unknown080();
        virtual void unknown088();
        virtual void unknown090();
        virtual void unknown098();
        virtual void unknown0a0();
        virtual void unknown0a8();
        virtual void unknown0b0();
        virtual void unknown0b8();
        virtual void unknown0c0();
        virtual void unknown0c8();
        virtual void unknown0d0();
        virtual void unknown0d8();
        virtual void unknown0e0();
        virtual void unknown0e8();
        virtual void unknown0f0();
        virtual void unknown0f8();
        virtual void unknown100();
        virtual void unknown108();
        virtual void unknown110();
        virtual void unknown118();
        virtual void unknown120();
        virtual void unknown128();
        virtual void unknown130();
        virtual void unknown138();
        virtual void unknown140();
        virtual void unknown148();
        virtual void unknown150();
        virtual void unknown158();
        virtual void unknown160();
        virtual void unknown168();
        virtual void unknown170();
        virtual void unknown178();
        virtual void unknown180();
        virtual void unknown188();
        virtual void unknown190();
        virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
    };

    class BSStorage;
    class Variable;

    // src: PDB 1.10.155 (class, the members, virtual slots 1 to 15 with their parameters; the ResolveProperties and
    // ConvertProperties overload pairs are declared in descending slot order, GetBoundInfoDiff and BoundInfoChanged)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiHandle) = 0;
        virtual void ObjectNoLongerNeeded(unsigned __int64 auiHandle) = 0;
        virtual void AddBoundInfoImpl(unsigned __int64 auiHandle) = 0;
        virtual void ClearBoundInfoImpl(unsigned __int64 auiHandle) = 0;
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiHandle) = 0;
        virtual void ClearAllBoundInfoImpl() = 0;
        virtual void PostBindObject(unsigned __int64 auiHandle) const = 0;
        virtual unsigned int GetExtraInfoSize(unsigned __int64 auiHandle) const = 0;
        virtual void WriteExtraInfo(unsigned __int64 auiHandle, const IHandleReaderWriter& akHandleReaderWriter, BSStorage& akStorage) const = 0;
        virtual void ReadExtraInfo(unsigned __int64 auiHandle, unsigned short ausVersion, const IHandleReaderWriter& akHandleReaderWriter, const BSStorage& akStorage) = 0;
        virtual bool IsIgnoringClear() const = 0;
        virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&,
                                       const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>&, bool) = 0;
        virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&,
                                       const MergedBoundScript&, bool) = 0;
        virtual void ConvertProperties(unsigned __int64, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>&, bool,
                                       BSTScrapHashMap<BSFixedString, Variable>&, unsigned int&) const = 0;
        virtual void ConvertProperties(unsigned __int64, const MergedBoundScript&, bool,
                                       BSTScrapHashMap<BSFixedString, Variable>&, unsigned int&) const = 0;

        void GetBoundInfoDiff(unsigned __int64 auiCObjHandle, BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const;
        bool BoundInfoChanged(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const;

        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
        BSSpinLock kAttachedScriptsLock;
        BSTHashMap<unsigned __int64, BSTSmallSharedArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >, BSTDefaultScatterTable> kAttachedScripts;
    };
}

namespace BSScript
{

// src: PC_PDB_2019 0x1426e2b50
bool ObjectBindPolicy::BoundInfoChanged(unsigned __int64 auiCObjHandle, const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> >& arBoundScripts) const
{
    AutoMemContext memContext(MC_VM_BINDING, false, __FILE__, __LINE__);
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > knewScripts;
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> ptemp;

    const bool bHasParent = pVM->GetObjectHandlePolicy().HasParent(auiCObjHandle);

    for (unsigned int uiIndex = 0; uiIndex < arBoundScripts.size; ++uiIndex)
    {
        if (bHasParent)
        {
            BoundScript::MakeDiff(ptemp, *arBoundScripts[uiIndex]);
            if (ptemp->eDiffType != BoundScript::DIFF_INHERITED)
                knewScripts.SetAt(ptemp->sType, ptemp);
        }
        else if (arBoundScripts[uiIndex]->eDiffType != BoundScript::DIFF_DELETE)
        {
            BoundScript::Copy(ptemp, *arBoundScripts[uiIndex]);
            ptemp->eDiffType = BoundScript::DIFF_ADD;
            knewScripts.SetAt(ptemp->sType, ptemp);
        }
    }

    BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> > kcurInfo;
    GetBoundInfoDiff(auiCObjHandle, kcurInfo);

    bool bSame = kcurInfo.size == knewScripts.QSize();
    for (unsigned int uiIndex = 0; bSame && uiIndex < kcurInfo.size; ++uiIndex)
    {
        const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& rpCur = kcurInfo[uiIndex];
        bSame = knewScripts.GetAt(rpCur->sType, ptemp) && ptemp && (*ptemp == *rpCur) &&
                (ptemp->eDiffType == rpCur->eDiffType);
    }
    return !bSame;
}
}
