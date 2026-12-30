#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_TypeInfo.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSink.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerator used here)
enum MEM_CONTEXT
{
    MC_VM_BIND = 0x16
};

// the thread-local current memory context
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext, member, the constructor, Enter and Leave)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeMemContext, bool abOverridable, const char* apFile, int aiLine)
    {
        Enter(aeMemContext, abOverridable, apFile, aiLine);
    }

    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT aeMemContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = aeMemContext;
    }

    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}


// src: PDB 1.10.155 (the policy's acquire and release)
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
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    // the engine's class-level heap operators (its heap redefinition for engine classes)
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void* operator new(unsigned __int64, void* apPlace) { return apPlace; }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    static void operator delete(void*, void*) {}

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (pPtr != arspOther.pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(arspOther.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
    // src: PDB 1.10.155 (class BoundScript: the reference count, the type name and the diff type)
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        enum DiffType
        {
            DT_NONE = 0,
            DT_FULL = 3
        };

        ~BoundScript() { ClearProperties(); }

        // Q14: the increment the smart pointer's acquire uses
        void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

        void ClearProperties();
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        const BSFixedString& QType() const { return sType; }
        DiffType QDiffType() const { return eDiffType; }

        BSFixedString sType;              // 08
        DiffType eDiffType : 3;           // 10
        unsigned int uiPropertyCount : 29;
    };

    typedef BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

    // src: PDB 1.10.155 (class MergedBoundScript: the child and the parent script)
    class MergedBoundScript
    {
    public:
        MergedBoundScript(const BoundScriptPtr& arspChild, const BoundScriptPtr& arspParent)
            : spChildScript(arspChild), spParentScript(arspParent) {}

        BoundScriptPtr spChildScript;
        BoundScriptPtr spParentScript;
    };
}

// src: PDB 1.10.155 (class template BSTSmallSharedArray: the size and the inline or shared storage)
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            QBuffer()->~T();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                *QBuffer() = *arOther.QBuffer();
            else
                new (kInlineStorage) T(*arOther.QBuffer());
        }
        else
        {
            if (uiSize == 1)
                QBuffer()->~T();
            pSharedStorage = arOther.pSharedStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    unsigned int QSize() const { return uiSize; }
    T* QBuffer() { return uiSize > 1 ? pSharedStorage : reinterpret_cast<T*>(kInlineStorage); }
    const T* QBuffer() const { return uiSize > 1 ? pSharedStorage : reinterpret_cast<const T*>(kInlineStorage); }
    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    unsigned int uiSize;
    union
    {
        T* pSharedStorage;
        char kInlineStorage[sizeof(T)];
    };
};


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

    TKey key;
    TValue value;
    BSTScatterTableEntry* pNext;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int I>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> EntryType;
};

inline bool KeysEqual(unsigned __int64 aLeft, unsigned __int64 aRight) { return aLeft == aRight; } // Q14: key comparison
inline bool KeysEqual(const BSFixedString& aLeft, const BSFixedString& aRight) { return aLeft.pData == aRight.pData; } // Q14: key comparison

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

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pResult = 0;
        const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (KeysEqual(pEntry->QKey(), aKey))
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

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TPreviousValueFunctor& arPreviousValueHandler);

    unsigned int QCount() const { return uiSize - uiFree; }

    unsigned int uiSize;     // 04
    unsigned int uiFree;     // 08
    unsigned int uiLastFree; // 0c
    EntryType* pTerminator;  // 10
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bResult = pEntry != 0;
        if (bResult) aValue = pEntry->QValue();
        return bResult;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor)) Rehash();
        return true;
    }

protected:
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

    template <class TFunctor>
    void ForEachImpl(TFunctor& arFunctor) const;

private:
    void Rehash();

public:
    EntryType* pTable; // 20
};

// src: PDB 1.10.155 (the hash map traits: the key and value types)
template <class TTraits>
struct BSTHashMapTraits
{
};

// src: PDB 1.10.155 (the hash map over a scatter table: the constructor, GetAt, SetAt and ForEach)
template <class TTraits>
class BSTHashMap : public BSTHashMapTraits<TTraits>, public BSTScatterTableBase<TTraits>
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

    BSTHashMap(unsigned int auiSize) : BSTScatterTableBase<TTraits>(auiSize) {}
    ~BSTHashMap() {}

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }

    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const { this->ForEachImpl(arFunctor); }
};


template <class TTraits>
BSTScatterTableBase<TTraits>::BSTScatterTableBase(unsigned int auiSize)
{
    unsigned int uiAlloc = 0;
    if (auiSize)
    {
        uiAlloc = 1;
        unsigned int uiShift = 31;
        while (uiAlloc < auiSize && uiShift--)
            uiAlloc <<= 1;
    }
    this->uiSize = uiAlloc;
    this->uiFree = uiAlloc;
    this->uiLastFree = uiAlloc;
    extern char BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTScatterTableScrapAllocator;
    this->pTerminator = reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTScatterTableScrapAllocator);
    this->pHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (auiSize)
    {
        pTable = static_cast<EntryType*>(this->pHeap->Allocate(sizeof(EntryType) * this->uiSize, 16));
        for (unsigned int i = 0; i < this->uiSize; ++i)
            pTable[i].pNext = 0;
    }
    else
    {
        pTable = 0;
    }
}

template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    unsigned int uiNewSize = this->uiSize ? this->uiSize * 2 : 8;
    EntryType* pNew = static_cast<EntryType*>(this->pHeap->Allocate(sizeof(EntryType) * uiNewSize, 16));
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    EntryType* pOld = pTable;
    unsigned int uiOldSize = this->uiSize;
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = uiNewSize;
    pTable = pNew;
    if (pOld)
    {
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor fn;
        for (unsigned int i = 0; i < uiOldSize; ++i)
        {
            if (pOld[i].pNext)
            {
                unsigned int h = this->Hash(pOld[i].key);
                this->SetAt(pTable, h, pOld[i].key, pOld[i].value, fn);
                pOld[i].pNext = 0;
                pOld[i].value.~ValueType();
                pOld[i].key.~KeyType();
            }
        }
        this->Deallocate(pOld);
    }
}

template <class TTraits>
template <class TPreviousValueFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
    TPreviousValueFunctor& arPreviousValueHandler)
{
    if (!apTable)
        return false;
    EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
    if (pEntry->pNext)
    {
        EntryType* pCur = pEntry;
        do
        {
            if (KeysEqual(pCur->key, aKey))
            {
                pCur->value = aValue;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur && pCur != pTerminator);
        if (!uiFree)
            return false;
        while (apTable[--uiLastFree].pNext)
            if (uiLastFree == 0) uiLastFree = uiSize;
        EntryType* pFree = &apTable[uiLastFree];
        new (&pFree->key) KeyType(aKey);
        new (&pFree->value) ValueType(aValue);
        pFree->pNext = pEntry->pNext;
        pEntry->pNext = pFree;
        --uiFree;
        return true;
    }
    new (&pEntry->key) KeyType(aKey);
    new (&pEntry->value) ValueType(aValue);
    pEntry->pNext = pTerminator;
    --uiFree;
    return true;
}

typedef BSTScatterTableTraits<BSFixedString, BSScript::BoundScriptPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::BoundScriptPtr, BSTScatterTableDefaultKVStorage> >, 8>
    ChildScriptTraits;

typedef BSTScatterTableTraits<BSFixedString, BSScript::MergedBoundScript, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::MergedBoundScript, BSTScatterTableDefaultKVStorage> >, 8>
    MergedScriptTraits;

template <>
inline BSTScatterTableBase<ChildScriptTraits>::~BSTScatterTableBase() {}

void BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTScatterTableScrapAllocator(const BSFixedString&, const BSScript::BoundScriptPtr&);

template <>
__forceinline BSTHashMap<ChildScriptTraits>::~BSTHashMap()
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
                BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTScatterTableScrapAllocator(pEntry->QKey(), pEntry->QValue());
                {
                    ValueType kTmp;
                    kTmp.pPtr = pEntry->value.pPtr;
                    pEntry->pNext = 0;
                }
                pEntry->key.~KeyType();
            }
            ++pEntry;
        }
        AllocatorType::Deallocate(pTable);
        pTable = 0;
        this->uiSize = 0;
    }
    else
    {
        this->uiSize = 0;
    }
    this->uiFree = this->uiLastFree = this->uiSize;
}

typedef BSTSmallSharedArray<BSScript::BoundScriptPtr> BoundScriptArray;

typedef BSTScatterTableTraits<unsigned __int64, BoundScriptArray, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BoundScriptArray, BSTScatterTableDefaultKVStorage> >, 8>
    AttachedScriptTraits;

// src: PC_PDB_2019 (class BSScript::IVirtualMachine: the shared header's virtual list, with the hash policy written as the class template it is)
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0> class BSScrapArray;
template<class T0, class T1> class BSTSet;
template<class T0, class T1, unsigned int T2> class BSTObjectArena;
template<class T0, class T1> class BSTScrapHashMap;
template<class T0> class BSTThreadScrapFunction;
namespace BSContainer { enum ForEachResult : int; }
namespace BSJobs { class JobList; }

namespace BSScript
{
    struct ILoader;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class Variable;
    class IFunction;
    class BoundScript;
    class IStackCallbackFunctor;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    class ISavePatcherInterface;
    struct LogEvent;
    struct StatsEvent;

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
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(BSFixedString const&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(BSFixedString const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(BSFixedString const&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy<BSFixedString> > const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(BSFixedString const&, BSTSmartPointer<StructTypeInfo, ::BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(BSFixedString const&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(BSFixedString const&, BSTScrapHashMap<BSFixedString, Variable> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(BSFixedString const&, BSTSmartPointer<Struct, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, BSFixedString const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo const&, unsigned int, BSTSmartPointer<Array, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, BSTThreadScrapFunction<BSContainer::ForEachResult __cdecl(Object*)> const&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, Variable const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool GetPropertyValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, const char*, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool GetVariableValue(unsigned __int64, BSFixedString const&, unsigned int, Variable&) const = 0;
        virtual bool GetVariableValue(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, unsigned int, Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, BSFixedString const&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, BSFixedString const&, BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual void RemoveAllEventRelays(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual void SendEvent(unsigned __int64, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchStaticCall(BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, BSFixedString const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchMethodCall(BSTSmartPointer<Object, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, BSTSmartPointer<BoundScript, ::BSTSmartPointerIntrusiveRefCount> const&, BSFixedString const&, BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)> const&, BSTSmartPointer<IStackCallbackFunctor, ::BSTSmartPointerIntrusiveRefCount> const&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, Variable const&) = 0;
        virtual ErrorLogger& GetErrorLogger() = 0;
        virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
    };
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    __forceinline void clear()
    {
        if (this->data)
        {
            T* pItem = static_cast<T*>(this->data);
            unsigned int uiCount = this->size;
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                pItem->~T();
                ++pItem;
            }
            this->size = 0;
        }
    }
};

namespace BSScript
{
    namespace
    {
        // src: PDB 1.10.155 (the functor that copies the merged table into the output array)
        class ConvertScriptMapToList
        {
        public:
            ConvertScriptMapToList(BSScrapArray<MergedBoundScript>& arList, bool abIncludeDeleted)
                : pList(&arList), bIncludeDeleted(abIncludeDeleted) {}

            BSScrapArray<MergedBoundScript>* pList;
            bool bIncludeDeleted;
        };
    }

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int, unsigned __int64) const = 0;
        virtual bool GetHandleType(unsigned __int64, unsigned int&) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int, const void*) const = 0;
        virtual bool HasParent(unsigned __int64) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64) const = 0;
    };

    class IVMObjectBindInterface;

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();

        void GetBoundInfoImpl(unsigned __int64 auiCObjHandle, bool abIncludeDeleted, BSScrapArray<MergedBoundScript>& arBoundScripts) const;

        IVirtualMachine* pVM;                                    // 08
        IVMObjectBindInterface* pBindInterface;                  // 10
        mutable BSSpinLock kAttachedScriptsLock;                 // 18
        BSTHashMap<AttachedScriptTraits> kAttachedScripts; // 20
    };

    void ObjectBindPolicy::GetBoundInfoImpl(unsigned __int64 auiCObjHandle, bool abIncludeDeleted, BSScrapArray<MergedBoundScript>& arBoundScripts) const // src: PC_PDB_2019 0x1426e4f60
    {
        arBoundScripts.clear();

        IObjectHandlePolicy& rkHandlePolicy = pVM->GetObjectHandlePolicy(); // Q14: the handle policy read once
        if (auiCObjHandle != rkHandlePolicy.EmptyHandle())
        {
            AutoMemContext kMemContext(MC_VM_BIND, true, 0, 0);
            unsigned __int64 uiParentHandle = rkHandlePolicy.GetParentHandle(auiCObjHandle); // Q14: the parent handle read once

            BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);

            BoundScriptArray attachedChildScripts;
            kAttachedScripts.GetAt(auiCObjHandle, attachedChildScripts);

            BoundScriptArray attachedParentScripts;
            if (uiParentHandle != rkHandlePolicy.EmptyHandle())
                kAttachedScripts.GetAt(uiParentHandle, attachedParentScripts);

            BSTHashMap<MergedScriptTraits> kmergedScripts(attachedChildScripts.QSize() + attachedParentScripts.QSize());
            BSTHashMap<ChildScriptTraits> kchildScripts(attachedChildScripts.QSize());

            for (unsigned int i = 0; i < attachedChildScripts.QSize(); ++i)
            {
                BoundScriptPtr pcurScript = attachedChildScripts[i];
                kchildScripts.SetAt(pcurScript->QType(), pcurScript);
                kmergedScripts.SetAt(pcurScript->QType(), MergedBoundScript(pcurScript, BoundScriptPtr()));
            }

            for (unsigned int i = 0; i < attachedParentScripts.QSize(); ++i)
            {
                BoundScriptPtr spchildScript;
                BoundScriptPtr pcurScript = attachedParentScripts[i];
                if (kchildScripts.GetAt(pcurScript->QType(), spchildScript) && spchildScript)
                {
                    BoundScript::DiffType eDiffType = spchildScript->QDiffType();
                    if (eDiffType != BoundScript::DT_FULL && eDiffType != BoundScript::DT_NONE)
                        kmergedScripts.SetAt(pcurScript->QType(), MergedBoundScript(spchildScript, pcurScript));
                }
                else
                {
                    kmergedScripts.SetAt(pcurScript->QType(), MergedBoundScript(BoundScriptPtr(), pcurScript));
                }
            }

            arBoundScripts.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arBoundScripts),
                arBoundScripts.QAllocSize(), kmergedScripts.QCount(), sizeof(MergedBoundScript));

            ConvertScriptMapToList kfunctor(arBoundScripts, abIncludeDeleted);
            kmergedScripts.ForEach(kfunctor);
        }
    }
}

