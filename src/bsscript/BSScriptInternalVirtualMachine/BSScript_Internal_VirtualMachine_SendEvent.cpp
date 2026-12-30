#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <functional>
#include "shared/BSIntToType.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall Sleep(unsigned long dwMilliseconds);
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
}

// src: PC_PDB_2019 0x1400244d0 (the spin lock's Lock; the kit header declares it only, and this function
// inlines it at the event relay lock below, so the game's body is carried here)
// @f4-second-body 0x1400244d0
void BSSpinLock::Lock(const char*)
{
    const unsigned long dwThreadId = GetCurrentThreadId();
    if (owningThread == dwThreadId)
    {
        _InterlockedIncrement((long*)&lockCount);
    }
    else
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange((long*)&lockCount, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        owningThread = dwThreadId;
        _mm_mfence();
    }
}

// src: PC_PDB_2019 0x142735d50 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

extern __declspec(thread) unsigned int etMemContextS;
extern unsigned int BSTScatterTableKernel_deadbeef_TargetList;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerator the code passes)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (unsigned int)memContext;
    }

    void Leave() { etMemContextS = (unsigned int)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830, 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}


// src: PDB 1.10.155 (function templates CRC: the eight-byte form and the one that picks it by size)
namespace BSCRC32
{
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (member, the default constructor, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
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

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the dereference and the conversions)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    typedef T PtrType;

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apRhs) : pPtr(apRhs) { RefCountPolicy<T>::Acquire(apRhs); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs);

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : protected TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return this->Key; }
    const TStored& QValue() const { return this->Value; }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the constructor, HashToIndex, GetAt and SetAt)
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

    // src: PDB 1.10.155 (static member NoOpFunctor with its parameters)
    static void NoOpFunctor(const KeyType& aKey, const ValueType& aValue);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_TargetList))
    {
    }

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
               TFunctor& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl, SetAtImpl, ClearImpl, Rehash, KillTable and the destructor)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase() : pTable(0) {}

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = KernelType::GetAt(pTable, Hash(aKey), aKey);
        bool bFound = (pEntry != 0);
        if (bFound) aValue = pEntry->QValue();
        return bFound;
    }

    template <class TFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TFunctor& arPreviousValue)
    {
        unsigned int uiHash = Hash(aKey);
        while (!KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue))
            Rehash();
        return true;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor functor;
        return SetAtImpl(aKey, aValue, functor);
    }

    void ClearImpl(bool abFreeMemory) { KillTable(KernelType::NoOpFunctor, abFreeMemory); }

    ~BSTScatterTableBase() { ClearImpl(true); }

private:
    void Rehash();

    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory);

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                                       BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& aKey, ValueType& aValue) const { return GetAtImpl(aKey, aValue); }
    bool SetAt(const KeyType& aKey, const ValueType& aValue) { return SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

class ScrapHeap;

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase: the member, the constructors and the destructor)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    BSTObjectArenaScrapAllocBase(ScrapHeap* apScrapHeap);
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc: the base, the constructors, the destructor, Allocate and Deallocate)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAlloc() {}
    BSTObjectArenaScrapAlloc(const BSTObjectArenaScrapAlloc&);
    ~BSTObjectArenaScrapAlloc() {}
    const BSTObjectArenaScrapAlloc& operator=(const BSTObjectArenaScrapAlloc&);

    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apMemory) const;
};

// src: PDB 1.10.155 (class template BSTObjectArena: the base, the members, Page with its members, Iterator with its members,
// PageEnd, PageEndT, Reserve, Add, RemoveHeadPage, ClearFront, Clear, QSize, QEmpty, QFront, Begin and End)
template <class T, class TAllocator, unsigned int PageCapacity>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PageCapacity];
        Page* pNext;
    };

    struct Iterator
    {
        T* pCurrPos;
        Page* pCurrPage;

        Iterator() {}
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        bool operator==(const Iterator& aRhs) const { return pCurrPos == aRhs.pCurrPos; }
        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (reinterpret_cast<const char*>(pCurrPos) >= PageEnd(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        T& operator*() { return *pCurrPos; }
        const T& operator*() const { return *pCurrPos; }
        T* operator->() { return pCurrPos; }
        const T* operator->() const { return pCurrPos; }
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena() { Clear(true); }

    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(&apPage->pNext); }
    static const T* PageEndT(const Page* apPage) { return reinterpret_cast<const T*>(apPage->cBuffer) + PageCapacity; }

    void* Reserve()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pAvail->pNext;
            }
            else
            {
                pPage = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
            {
                pCurr = 0;
            }
            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pCurr);
        }

        void* pSpace = pCurrAddPos;
        pCurrAddPos += sizeof(T);
        ++Size;
        return pSpace;
    }

    template <class TArg>
    unsigned int Add(const TArg& arElement)
    {
        T* pElement = static_cast<T*>(Reserve());
        if (pElement)
            new (pElement) T(arElement);
        return Size - 1;
    }

    void RemoveHeadPage(bool abFree)
    {
        Page* pOldHead = pHead;
        Page* pNewHead = pHead->pNext;
        if (pOldHead == pCurr)
        {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = pNewHead->cBuffer;
        }

        if (abFree)
        {
            this->Deallocate(pOldHead);
            pHead = pNewHead;
        }
        else
        {
            pOldHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNewHead;
        }
    }

    unsigned int QSize() const { return Size; }
    bool QEmpty() const { return Size == 0; }
    T& QFront() { return *reinterpret_cast<T*>(pCurrHeadPos); }

    void ClearFront(bool abFree)
    {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= PageEnd(pHead))
            RemoveHeadPage(abFree);
        --Size;
    }

    void Clear(bool abFree)
    {
        while (Size)
            ClearFront(abFree);
        while (pHead)
            RemoveHeadPage(abFree);
        pCurr = 0;
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        while (pAvail)
        {
            Page* pNext = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = pNext;
        }
    }

    Iterator Begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : (T*)0, pHead);
    }

    Iterator End() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr)
        {
            const char* apEnd = PageEnd(pCurr);
            if (reinterpret_cast<const char*>(pPos) >= apEnd)
            {
                const Page* apNext = pCurr->pNext;
                if (apNext)
                    pPos = reinterpret_cast<T*>(const_cast<char*>(apNext->cBuffer));
            }
        }
        return Iterator(pPos, 0);
    }

    Iterator begin() const { return Begin(); }
    Iterator end() const { return End(); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (class template BSTPointerAndFlags: the member, the static masks, the constructors, the destructor, the assignment, QPtr, SetPtr, SetFlag and QFlag)
template <class TSmartPointer, unsigned int FlagCount>
class BSTPointerAndFlags
{
public:
    static const unsigned __int64 uiFlagMaskC = (static_cast<unsigned __int64>(1) << FlagCount) - 1;
    static const unsigned __int64 uiPtrMaskC = ~uiFlagMaskC;

    BSTPointerAndFlags() : uiPtrAndFlagsStorage(0) {}
    BSTPointerAndFlags(typename TSmartPointer::PtrType* apPtr) : uiPtrAndFlagsStorage(reinterpret_cast<unsigned __int64>(apPtr)) {}
    BSTPointerAndFlags(const TSmartPointer& arPtr) : uiPtrAndFlagsStorage(reinterpret_cast<unsigned __int64>(arPtr.pPtr)) {}
    BSTPointerAndFlags(const BSTPointerAndFlags& arOther)
    {
        new (reinterpret_cast<void*>(&uiPtrAndFlagsStorage)) TSmartPointer(arOther.QPtr());
        uiPtrAndFlagsStorage = arOther.uiPtrAndFlagsStorage;
    }
    ~BSTPointerAndFlags()
    {
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        reinterpret_cast<TSmartPointer&>(uiPtrAndFlagsStorage).~TSmartPointer();
    }

    BSTPointerAndFlags& operator=(const BSTPointerAndFlags& arOther)
    {
        unsigned __int64 uiOther = arOther.uiPtrAndFlagsStorage;
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        reinterpret_cast<TSmartPointer&>(uiPtrAndFlagsStorage) = reinterpret_cast<typename TSmartPointer::PtrType*>(uiOther & uiPtrMaskC);
        uiPtrAndFlagsStorage = uiOther;
        return *this;
    }

    typename TSmartPointer::PtrType* QPtr() const { return reinterpret_cast<typename TSmartPointer::PtrType*>(uiPtrAndFlagsStorage & uiPtrMaskC); }
    operator typename TSmartPointer::PtrType*() const { return QPtr(); }
    void SetPtr(const TSmartPointer& arPtr);
    void SetPtr(typename TSmartPointer::PtrType* apPtr);
    void SetFlag(unsigned int aiFlag, bool abValue);
    bool QFlag(unsigned int aiFlag) const { return (uiPtrAndFlagsStorage & (static_cast<unsigned __int64>(1) << aiFlag)) != 0; }

    unsigned __int64 uiPtrAndFlagsStorage;
};

template <class T> class BSScrapArray;
template <class TLookup, template <class> class THashPolicy> class BSTSet;
template <class TKey, class TValue> class BSTScrapHashMap;
template <class T> class BSTThreadScrapFunction;

namespace BSContainer
{
    enum ForEachResult;
}

namespace BSJobs
{
    class JobList;
}

namespace BSScript
{
    class Array;
    class BoundScript;

    // src: PDB 1.10.155 (class ErrorLogger and its nested enumeration Severity)
    class ErrorLogger
    {
    public:
        enum Severity;
    };
    struct LogEvent;
    class ICachedErrorMessage;
    class IClientVM;
    class IFunction;
    struct ILoader;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class IProfilePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class IStackCallbackSaveInterface;
    class ITypeLinkedCallback;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo and its nested enumeration RawType)
    class TypeInfo
    {
    public:
        enum RawType;
    };
    class Variable;

    // src: PDB 1.10.155 (class BSScript::Object, size 0x30; the members used and their offsets)
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        unsigned int bConstructed : 1;
        unsigned int bInitialized : 1;
        unsigned int bValid : 1;
        unsigned int uiRemainingPropsToInit : 29;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
        unsigned int unknown02c;
    };

    // src: PDB 1.10.155 (class IStackCallbackFunctor, size 0x10, base at 8; its virtuals in slot order)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable) = 0;
        virtual bool CanSave() const;
    };

    // src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 61 in the PDB's order (overload groups in descending slot order); the size, 0x10)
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
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&,
                                             BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, Variable>&,
                                  BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const TypeInfo&, unsigned int, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl(Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&,
                                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const Variable&,
                                      const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const char*,
                                      const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, Variable&) const = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>&,
                               const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&)>&,
                               const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>&,
                                        const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>&,
                                        const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&,
                                        const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>&,
                                        const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&,
                                               const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>&,
                                               const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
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

    namespace Internal
    {
        // src: PDB 1.10.155 (class AttachedScript, size 0x8; base, the constructors, member QLoadedFromDisk)
        class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>
        {
        public:
            AttachedScript();
            AttachedScript(Object* apObject, bool abLoadedFromDisk);
            AttachedScript(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arPtr, bool abLoadedFromDisk);
            AttachedScript(const AttachedScript& arOther) : BSTPointerAndFlags<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, 1>(arOther) {}

            void SetLoadedFromDisk(bool abLoadedFromDisk);
            bool QLoadedFromDisk() const;
        };

        // src: PDB 1.10.155 (base, the nested target list, the member, the size 0x38; RelayEvent with its parameters)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            class TargetList;

            void RelayEvent(unsigned __int64 aEventSource, const BSFixedString& aEventName,
                            const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>& aArguments, IVirtualMachine& arVM,
                            const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&)>& apFilter,
                            const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const;

            BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;
        };
    }
}

// src: PDB 1.10.155 (class template BSTSmallSharedArray, size 0x10; members and operators)
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) reinterpret_cast<T*>(InternalStorage)->~T();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther)
    {
        if (arOther.uiSize == 1)
        {
            if (uiSize == 1)
                *reinterpret_cast<T*>(InternalStorage) = *reinterpret_cast<const T*>(arOther.InternalStorage);
            else
                new (InternalStorage) T(*reinterpret_cast<const T*>(arOther.InternalStorage));
        }
        else
        {
            if (uiSize == 1)
                reinterpret_cast<T*>(InternalStorage)->~T();
            pExternalStorage = arOther.pExternalStorage;
        }
        uiSize = arOther.uiSize;
        return *this;
    }

    const T& operator[](unsigned int aiIndex) const { return QPtr()[aiIndex]; }
    T& operator[](unsigned int aiIndex) { return QPtr()[aiIndex]; }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage); }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }
    unsigned int QSize() const { return uiSize; }
    void Clear();

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

// src: PDB 1.10.155 (class template BSTThreadScrapFunction: the member functor)
template <class TSignature>
class BSTThreadScrapFunction
{
public:
    BSTThreadScrapFunction(const BSTThreadScrapFunction& arOther);
    BSTThreadScrapFunction(BSTThreadScrapFunction&& arOther);
    ~BSTThreadScrapFunction();
    BSTThreadScrapFunction& operator=(const BSTThreadScrapFunction& arOther);
    BSTThreadScrapFunction& operator=(BSTThreadScrapFunction&& arOther);

    std::function<TSignature> Functor;
};

namespace BSScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (bases, the destructor, SendEvent with its parameters, the members at their offsets; the size, 0xc080)
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface,
                               private BSTEventSource<StatsEvent>
        {
        public:
            virtual ~VirtualMachine();
            virtual void SendEvent(unsigned __int64 aCObjHandle, const BSFixedString& aEventName,
                                   const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>& aArguments,
                                   const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&)>& aFilter,
                                   const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback);

            mutable uint8_t unknown0080[0xbdf8 - 0x80];
            BSSpinLock kAttachedScriptsLock;
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
            uint8_t unknown0be30[0xbfb0 - 0xbe30];
            BSSpinLock kEventRelayLock;
            BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;
            uint8_t unknown0bfe8[0xc080 - 0xbfe8];

        private:
            bool DispatchMethodCallImpl(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& aspSelf, const BSFixedString& aFuncName,
                                        const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>& aArguments,
                                        const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback,
                                        bool aUnbindSelfAfterCall);
        };
    }
}

// src: PC_PDB_2019 0x142735d50
void BSScript::Internal::VirtualMachine::SendEvent(unsigned __int64 aCObjHandle, const BSFixedString& aEventName,
                                                   const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)>& aArguments,
                                                   const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)>& aFilter,
                                                   const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback)
{
    AutoMemContext memContext(MC_VM_SYSTEM, true, "", 0);
    BSTObjectArena<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> targetObjects;
    {
        BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
        BSTSmallSharedArray<AttachedScript> attachedScripts;
        if (kAttachedScripts.GetAt(aCObjHandle, attachedScripts))
        {
            for (unsigned int uiIndex = 0; uiIndex < attachedScripts.QSize(); ++uiIndex)
            {
                AttachedScript kScript(attachedScripts[uiIndex]);
                targetObjects.Add(kScript);
            }
        }
    }
    if (aspCallback.GetPtr())
        aspCallback->StartMultiDispatch();
    for (BSTObjectArena<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator it = targetObjects.Begin(),
         itEnd = targetObjects.End();
         it != itEnd; ++it)
    {
        if (!aFilter.Functor || aFilter.Functor(*it))
            DispatchMethodCallImpl(*it, aEventName, aArguments, aspCallback, false);
    }
    {
        BSAutoLock<BSSpinLock> lock(kEventRelayLock);
        BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> spRelay;
        if (kEventRelays.GetAt(aCObjHandle, spRelay) && spRelay.GetPtr())
            spRelay->RelayEvent(aCObjHandle, aEventName, aArguments, *this, aFilter, aspCallback);
    }
    if (aspCallback.GetPtr())
        aspCallback->EndMultiDispatch();
}
