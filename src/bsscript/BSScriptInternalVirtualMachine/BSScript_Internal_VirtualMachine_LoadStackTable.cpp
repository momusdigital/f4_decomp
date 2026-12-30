#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define CACHEDERRORMESSAGE_CHARPTR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_ErrorLogger.h"
#include <intrin.h>
#include <string.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        Enter(aeMemContext, abOverridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT aeMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = aeMemContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

namespace BSScript { class Stack; class Object; class IStackCallbackFunctor; }

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }

    static __forceinline void Destroy(T* apPtr) { delete apPtr; }
    static __forceinline void ReleaseDtor(T* apPtr) { if (apPtr && apPtr->DecRef() == 0) delete apPtr; }
};

template <>
struct BSTSmartPointerIntrusiveRefCount<BSScript::Object>
{
    static BSScript::Object* Acquire(BSScript::Object* apPtr);
    static void Release(BSScript::Object* apPtr);
    static __forceinline void ReleaseDtor(BSScript::Object* apPtr);
};

template <>
struct BSTSmartPointerIntrusiveRefCount<BSScript::Stack>
{
    static BSScript::Stack* Acquire(BSScript::Stack* apPtr);
    static void Release(BSScript::Stack* apPtr);
    static __forceinline void Destroy(BSScript::Stack* apPtr);
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef T PointerTargetType;
    typedef RefCountPolicy<T> PolicyType;

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::ReleaseDtor(pPtr); }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!() const { return pPtr == 0; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        pPtr = RefCountPolicy<T>::Acquire(apPtr);
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* pPtr;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}



template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TKey& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <class T>
struct BSTScatterTableHeapAllocator
{
    static void Deallocate(void* apMemory) { operator delete(apMemory); }
};

template <class T>
class BSTScatterTableScrapAllocator
{
public:
    void Deallocate(T* apTable) { pHeap->Deallocate(apTable); }

    ScrapHeap* pHeap;
};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
    const TKey& QKey() const { return key; }
    const TValue& QValue() const { return value; }

    TKey key;                    // 00
    TValue value;                // 08
    BSTScatterTableEntry* pNext; // 10
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int I>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TStorage StorageType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return apTable ? &apTable[HashToIndex(auiHashValue)] : 0;
    }

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return apTable ? &apTable[HashToIndex(auiHashValue)] : 0;
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pResult = 0;
        const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->QKey() == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
        return pResult;
    }

    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);

    EntryType* GetNewEntry(EntryType* apTable);

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TPreviousValueFunctor& arPreviousValueHandler);

    unsigned int QCount() const { return uiSize - uiFree; }

    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    EntryType* pTerminator;  // 10
};

// Naturally non-inlined same-TU body for VC2012 interprocedural mod/ref analysis
template <class TTraits>
template <class TPreviousValueFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey,
                                           const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
{
    if (!apTable) return false;
    EntryType* pBucket = &apTable[HashToIndex(auiHashValue)];
    if (!pBucket->pNext)
    {
        pBucket->key = aKey;
        pBucket->value = aValue;
        pBucket->pNext = pTerminator;
        --uiFree;
        return true;
    }
    EntryType* pEntry = pBucket;
    do
    {
        if (pEntry->key == aKey)
        {
            pEntry->value = aValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != pTerminator);

        EntryType* pFree = 0;
    if (uiFree > 0)
    {
        unsigned int uiIdx = uiLastFree;
        while (uiIdx > 0)
        {
            --uiIdx;
            if (!apTable[uiIdx].pNext) { pFree = &apTable[uiIdx]; uiLastFree = uiIdx; --uiFree; break; }
        }
        if (!pFree)
        {
            uiIdx = uiSize;
            while (uiIdx > uiLastFree)
            {
                --uiIdx;
                if (!apTable[uiIdx].pNext) { pFree = &apTable[uiIdx]; uiLastFree = uiIdx; --uiFree; break; }
            }
        }
    }
    if (!pFree) return false;
    EntryType* pHome = &apTable[this->Hash(pBucket->key) & (uiSize - 1)];
    if (pBucket == pHome)
    {
        pFree->key = aKey;
        pFree->value = aValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev->pNext != pBucket) pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(EntryType), pBucket, sizeof(EntryType));
        pPrev->pNext = pFree;
        pBucket->pNext = pTerminator;
        pBucket->key = aKey;
        pBucket->value = aValue;
    }
    return true;
}

template <class TKey, class TValue, class TTable>
struct BSTHashMapTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TTable TableType;
};

template <class K, class V> struct NoOpFunctorHelper { static __forceinline void Call(const K& k, const V& v); };
void BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTSmartPointerIntrusiveRefCount(const unsigned int&, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>&);
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;
    typedef TTraits TraitsType;

    template <class TTraits2>
    friend class BSTHashMapBase;

    __forceinline bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bResult = pEntry != 0;
        if (bResult) aValue = pEntry->QValue();
        return bResult;
    }

    template <class TIter>
    __forceinline bool SetAtIterImpl(const KeyType& aKey, const ValueType& aValue, const TIter& aIter)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
        {
            if (aIter) Rehash(); else Rehash();
        }
        return true;
    }
    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor)) Rehash();
        return true;
    }

    __forceinline void Clear() { KillTableInline(BSTScatterTableKernel_NoOpFunctor_BSScript_Stack_BSTSmartPointerIntrusiveRefCount, false); }

    template <class TFunctor>
    inline void ForEach(const TFunctor& arFunctor) const
    {
        if (pTable)
        {
            const EntryType* pEnd = pTable + this->uiSize;
            for (const EntryType* pEntry = pTable; pEntry != pEnd; ++pEntry)
            {
                if (pEntry->pNext) arFunctor(pEntry->QKey(), pEntry->QValue());
            }
        }
    }

    class iterator
    {
    public:
        iterator(EntryType* apTable, unsigned int auiSize) : pEntry(0), pEnd(0)
        {
            if (apTable)
            {
                pEntry = apTable;
                pEnd = apTable + auiSize;
                for (bool b = true; b;)
                {
                    if (pEntry < pEnd && !pEntry->pNext)
                        ++pEntry;
                    else
                        b = false;
                }
            }
        }

        explicit iterator(EntryType* apEnd) : pEntry(apEnd), pEnd(apEnd) {}

        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        operator bool() const { return pEntry != 0; }
        EntryType& operator*() const { return *pEntry; }
        EntryType* operator->() const { return pEntry; }

    private:
        EntryType* pEntry;
        EntryType* pEnd;
    };

    iterator begin()
    {
        return iterator(pTable, this->uiSize);
    }

    iterator end()
    {
        return iterator(pTable ? pTable + this->uiSize : 0);
    }

    __forceinline ~BSTScatterTableBase() { KillTableInline(BSTScatterTableKernel<TTraits>::NoOpFunctor, true); }

protected:
    BSTScatterTableBase(unsigned int auiSize);

    template <class TFunctor>
    void ForEachImpl(const TFunctor& arFunctor) const;

private:
    template <class TFunctor>
    void KillTable(TFunctor& arFunctor, bool abDestroyTable);

    template <class TFunctor>
    __forceinline void KillTableInline(TFunctor& arFunctor, bool abDestroyTable)
    {
        if (pTable)
        {
            EntryType* pEntry = pTable;
            unsigned int uiCount = this->uiSize;
            while (uiCount != 0)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    arFunctor(pEntry->QKey(), pEntry->QValue());
                    if (abDestroyTable)
                    {
                        pEntry->pNext = 0;
                        if (pEntry->value.pPtr)
                        {
                            typename ValueType::PointerTargetType* pPtr = pEntry->value.pPtr;
                            if (pPtr->DecRef() == 0)
                                ValueType::PolicyType::Destroy(pPtr);
                        }
                    }
                    else
                    {
                        typename ValueType::PointerTargetType* pPtr = pEntry->QValue().pPtr;
                        pEntry->pNext = 0;
                        ValueType::PolicyType::Release(pPtr);
                    }
                }
                ++pEntry;
            }
            if (abDestroyTable)
            {
                TTraits::AllocatorType::Deallocate(pTable);
                pTable = 0;
                this->uiSize = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiLastFree = this->uiFree = this->uiSize;
    }

    void Rehash();

    EntryType* pTable; // 20
};

template <class TKey, class TValue, class TStorage, template <class> class THashPolicy, template <class> class TAllocator, int I>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TKey, TValue, TStorage, THashPolicy<TKey>, TAllocator<BSTScatterTableEntry<TKey, TValue, TStorage>>, I> >
{
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<TKey, TValue, TStorage, THashPolicy<TKey>, TAllocator<BSTScatterTableEntry<TKey, TValue, TStorage>>, I> >
        BaseType;
    typedef BSTScatterTable ScatterTableType;

    BSTScatterTable(unsigned int auiSize) : BaseType(auiSize) {}
    __forceinline ~BSTScatterTable() {}
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
public:
    BSTDefaultScatterTable(unsigned int auiSize)
        : BSTScatterTable<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>(auiSize) {}
};

template <class TKey, class TValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTable<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableScrapAllocator, 8>
{
public:
#ifdef __clang__
    BSTDefaultScrapScatterTable(unsigned int auiSize)
        : BSTScatterTable<TKey, TValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableScrapAllocator, 8>(auiSize) {}
#else
    BSTDefaultScrapScatterTable(unsigned int auiSize) : ScatterTableType(auiSize) {}
#endif
    __forceinline ~BSTDefaultScrapScatterTable() {}
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    template <class TOtherTraits>
    friend class BSTHashMapBase;

    template <class TOtherTraits>
    struct CopyKV
    {
        CopyKV(BSTHashMapBase<TOtherTraits>* apDestination) : pDestination(apDestination) {}

        void operator()(const KeyType& aKey, const ValueType& aValue) const;

        BSTHashMapBase<TOtherTraits>* pDestination;
    };

    BSTHashMapBase(unsigned int auiSize) : TableType(auiSize) {}
    __forceinline ~BSTHashMapBase() {}

    __forceinline bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    __forceinline bool SetAt(const KeyType& aKey, const ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
    template <class TIter> __forceinline bool SetAtIter(const KeyType& aKey, const ValueType& aValue, const TIter& aIter) { return this->SetAtIterImpl(aKey, aValue, aIter); }

    __forceinline void Clear() { TableType::Clear(); }

    template <class TFunctor>
    inline void ForEach(const TFunctor& arFunctor) const { this->BSTScatterTableBase<typename TableType::TraitsType>::ForEach(arFunctor); }

    unsigned int QCount() const { return this->BSTScatterTableKernel<typename TableType::TraitsType>::QCount(); }

    typedef typename BSTScatterTableBase<typename TableType::TraitsType>::iterator iterator;
    iterator begin() { return TableType::begin(); }
    iterator end() { return TableType::end(); }

    template <class TOtherTraits>
    BSTHashMapBase& operator=(const BSTHashMapBase<TOtherTraits>& arOther)
    {
        if (reinterpret_cast<const void*>(&arOther) != reinterpret_cast<const void*>(this))
        {
            static_cast<TableType&>(*this).KillTable(BSTScatterTableKernel<typename TableType::TraitsType>::NoOpFunctor, true);
            arOther.ForEachImpl(typename BSTHashMapBase<TOtherTraits>::template CopyKV<TTraits>(this));
        }
        return *this;
    }
};

template <class TKey, class TValue, class TTable = BSTDefaultScatterTable<TKey, TValue> >
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, TTable> >
{
public:
    BSTHashMap(unsigned int auiSize) : BSTHashMapBase<BSTHashMapTraits<TKey, TValue, TTable> >(auiSize) {}
};

template <class TKey, class TValue>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable<TKey, TValue> > >
{
public:
    typedef BSTHashMapBase<BSTHashMapTraits<TKey, TValue, BSTDefaultScrapScatterTable<TKey, TValue> > > BaseType;

    BSTScrapHashMap(unsigned int auiSize) : BaseType(auiSize) {}
    __forceinline ~BSTScrapHashMap() {}

    using BaseType::operator=;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    enum SeekMode
    {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aOffset, BSStorageDefs::SeekMode aeMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apData) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apData) = 0;

    template <class T>
    __forceinline BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<unsigned char*>(&kValue));
        if (eResult == BSStorageDefs::NONE)
            arValue = kValue;
        return eResult;
    }

    __forceinline BSStorageDefs::ErrorCode ReadBool(bool& arValue) const
    {
        bool bValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(bool), reinterpret_cast<unsigned char*>(&bValue));
        if (eResult == BSStorageDefs::NONE)
            arValue = bValue;
        return eResult;
    }

    uint8_t unknown00c[0x14];
};

namespace BSJobs { class JobList; }
namespace BSScript
{
    class Array;
    class BoundScript;
    class IFunction;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class ITypeLinkedCallback;
    struct LogEvent;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;
    class Variable;
    class TypeInfo { public: enum RawType; };
}
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}
template <class T0> class BSScrapArray;
template <class T0, class T1> class BSTSet;
template <class T0, class T1, int I2> class BSTObjectArena;
template <class T0> class BSTThreadScrapFunction;

namespace BSScript
{
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    private:
        unsigned int uiRefCount;
    };

    class Object
    {
    public:
        void IncRef();
        unsigned int DecRef();
        ~Object();
    };

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum StackType
        {
            TYPE_NORMAL = 0,
            TYPE_PROPERTY_INIT = 1,
            TYPE_INIT_EVENT = 2,
            TYPE_MAX = 3
        };

        ~Stack();

        unsigned int QStackID() const { return uiStackID; }

        uint8_t unknown004[0x7c];
        unsigned int uiStackID; // 80
    };

    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(ILoader*) = 0;
        virtual void SetLinkedCallback(ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy<BSFixedString> >&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, Variable>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const TypeInfo&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const Variable&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, Variable&) const = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<Variable>&)>&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<Variable>&)>&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSFixedString&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const Variable&) = 0;
        virtual ErrorLogger& GetErrorLogger() const = 0;
        virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface,
                               public IVMDebugInterface, private BSTEventSource<StatsEvent>
        {
        public:
            ErrorLogger& rkErrorLogger;   // 80
            uint8_t unknown088[0xbd60 - 0x88];
            BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>,
                       BSTDefaultScatterTable<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > >
                kAllRunningStacks;   // bd60
            BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>,
                       BSTDefaultScatterTable<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > >
                kWaitingLatentReturns;   // bd90
            unsigned int uiNextStackID;   // bdc0

        private:
            bool LoadStackTable(const BSStorage& akStorage, unsigned int& aruiStackCount, bool& arbDataValid);

            template <class T> __forceinline void PostWarningToLogger(T aMsg) { ErrorLogger& rLogger = rkErrorLogger; Internal::CachedErrorMessageImpl<T> kMsg(aMsg); rLogger.PostCachedError(kMsg, ErrorLogger::ERR_WARNING); }
            void CreateStack(unsigned int auiStackID, Stack::StackType aeType,
                             const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback,
                             const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind,
                             BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack);
        };
    }
}

inline BSScript::Stack* BSTSmartPointerIntrusiveRefCount<BSScript::Stack>::Acquire(BSScript::Stack* apPtr)
{
    if (apPtr) apPtr->IncRef();
    return apPtr;
}

inline void BSTSmartPointerIntrusiveRefCount<BSScript::Stack>::Release(BSScript::Stack* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
    {
        apPtr->~Stack();
        operator delete(apPtr);
    }
}

inline BSScript::Object* BSTSmartPointerIntrusiveRefCount<BSScript::Object>::Acquire(BSScript::Object* apPtr)
{
    if (apPtr) apPtr->IncRef();
    return apPtr;
}

inline void BSTSmartPointerIntrusiveRefCount<BSScript::Object>::Release(BSScript::Object* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
    {
        apPtr->~Object();
        operator delete(apPtr);
    }
}

__forceinline void BSTSmartPointerIntrusiveRefCount<BSScript::Object>::ReleaseDtor(BSScript::Object* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
    {
        apPtr->~Object();
        operator delete(apPtr);
    }
}

__forceinline void BSTSmartPointerIntrusiveRefCount<BSScript::Stack>::Destroy(BSScript::Stack* apPtr)
{
    apPtr->~Stack();
    operator delete(apPtr);
}

template <>
__forceinline BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer()
{
    if (pPtr && pPtr->DecRef() == 0)
    {
        BSScript::Stack* p = pPtr;
        p->~Stack();
        operator delete(p);
    }
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern const char str_warning_stack_id_u_already_used_checking[];
extern const char str_Unable_to_load_basic_stack_information_f[];

// src: PC_PDB_2019 0x142747490
namespace BSScript { namespace Internal {
bool VirtualMachine::LoadStackTable(const BSStorage& akStorage, unsigned int& aruiStackCount, bool& arbDataValid)
{
    typedef BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> StackPointer;
    typedef BSTScrapHashMap<unsigned int, StackPointer> StackBackupMap;

    StackBackupMap krunningStacksBackup(kAllRunningStacks.QCount());
    krunningStacksBackup = kAllRunningStacks;
    kAllRunningStacks.Clear();

    bool bResult;
    {
        AutoMemContext autoMemContext(MC_VM_SYSTEM, true, __FILE__, __LINE__);

        if (akStorage.ReadValue(uiNextStackID) == BSStorageDefs::NONE &&
            akStorage.ReadValue(aruiStackCount) == BSStorageDefs::NONE)
        {
            bResult = true;
        }
        else
        {
            bResult = false;
            PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<const char*>(str_Unable_to_load_basic_stack_information_f), ErrorLogger::ERR_ERROR);
        }

        unsigned int uistackID = 0;
        StackPointer knewStack;
        BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> knullCallback;

        for (unsigned int uiIndex = 0; uiIndex < aruiStackCount && bResult; ++uiIndex)
        {
            bool bHasStackData;
            unsigned int uiReadID;
            if (akStorage.ReadValue(uiReadID) == BSStorageDefs::NONE &&
                (uistackID = uiReadID, akStorage.ReadBool(bHasStackData) == BSStorageDefs::NONE))
            {
                bResult = true;
                CreateStack(uiReadID, Stack::TYPE_NORMAL, knullCallback, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>(), knewStack);
                if (knewStack)
                {
                    if (bHasStackData)
                        kWaitingLatentReturns.SetAt(knewStack->QStackID(), knewStack);
                }
                else
                {
                    char serrorText[1024];
                    if (uiReadID & 1) FormatTextBuffer(serrorText, sizeof(serrorText), "Unable to recreate stack %u from save game", uiReadID); else FormatTextBuffer(serrorText, sizeof(serrorText), "Unable to recreate stack %u from save game", uiReadID);
                    PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<char*>(serrorText), ErrorLogger::ERR_ERROR);
                    arbDataValid = false;
                }
            }
            else
            {
                bResult = false;
                PostCachedErrorToLogger(Internal::CachedErrorMessageImpl<const char*>("Unable to load stack table entry from save game"), ErrorLogger::ERR_ERROR);
            }
        }

        for (StackBackupMap::iterator iter = krunningStacksBackup.begin(); iter != krunningStacksBackup.end(); ++iter)
        {
            StackPointer kstackBackup;
            if (iter)
            {
                uistackID = iter->key;
                kstackBackup = iter->value;
            }
            StackPointer spExisting;
            if (kAllRunningStacks.GetAt(uistackID, spExisting) && spExisting)
            {
                kstackBackup->uiStackID = uiNextStackID;
                kAllRunningStacks.SetAtIter(uiNextStackID, kstackBackup, iter);
                for (++uiNextStackID; kAllRunningStacks.GetAt(uiNextStackID, spExisting) && spExisting; ++uiNextStackID)
                {
                    char swarningString[1024];
                    FormatTextBuffer(swarningString, sizeof(swarningString), str_warning_stack_id_u_already_used_checking, uiNextStackID);
                    PostWarningToLogger(swarningString);
                }
            }
            else
            {
                kAllRunningStacks.SetAt(uistackID, kstackBackup);
            }
        }
    }
    return bResult;
}
}}
