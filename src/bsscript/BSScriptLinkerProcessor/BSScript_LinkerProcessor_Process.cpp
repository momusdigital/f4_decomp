#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x142799b60 (function name, parameter and local names)

extern __declspec(thread) uint32_t etMemContextS;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_vftable[];   // CachedErrorMessageImpl<lambda_5fc1c9001ae0709cbafcd7e84095aa10> vtable

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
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
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (arPtr.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            T* pNewPtr = arPtr.pPtr;
            RefCountPolicy<T>::Acquire(pNewPtr);
            pPtr = pNewPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class TValue>
struct MapEntry
{
    BSFixedString Key;
    TValue Value;
    MapEntry* pNext;
};

template <class TValue>
class MapTable
{
public:
    typedef MapEntry<TValue> EntryType;

    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }

    __forceinline const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == aKey.pData)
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

    __forceinline bool GetAtImpl(const BSFixedString& aKey, TValue& aValue) const
    {
        const EntryType* pEntry = GetAt(pTable, Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
    void* pHeap;
    EntryType* pTable;
};

template <class TValue>
class BSTHashMapS
{
public:
    __forceinline bool GetAt(const BSFixedString& aKey, TValue& aValue) const { return kTable.GetAtImpl(aKey, aValue); }

    void* pPad;
    MapTable<TValue> kTable;
};

template <class T, class TAllocator>
struct BSTArrayS : public TAllocator, public BSTArrayBase
{
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pData = static_cast<T*>(TAllocator::QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pData[i].~T();
    }

    void Clear()
    {
        if (TAllocator::QBuffer())
        {
            DestructItems(0, size);
            TAllocator::Deallocate();
            size = 0;
        }
    }

    void SetAllocSize(unsigned int auiCount)
    {
        unsigned int uiCap = TAllocator::capacity;
        BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), uiCap, auiCount, sizeof(T));
    }

    void Add(const T& aItem)
    {
        unsigned int uiCap = TAllocator::capacity;
        unsigned int idx = AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), uiCap, sizeof(T));
        if (idx != 0xFFFFFFFF)
        {
            T* pSlot = static_cast<T*>(TAllocator::data) + idx;
            if (pSlot)
                new (pSlot) T(aItem);
        }
    }

    T& Back()
    {
        return static_cast<T*>(TAllocator::data)[size - 1];
    }

    void RemoveLast()
    {
        static_cast<T*>(TAllocator::data)[size - 1].~T();
        --size;
    }
};

typedef BSTArrayS<BSFixedString, BSScrapArrayAllocator> BSScrapArray_FS;

namespace BSScript
{
    class IVirtualMachine;
    class ILoader;
    class ITypeLinkedCallback;
    class LinkerProcessor;

    bool StringIsStructType(const char* apName, BSFixedString& arObjectName);

    class StructTypeInfo
    {
    public:
        virtual ~StructTypeInfo();
        unsigned int uiRefCount;
        unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
        unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    };

    typedef BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> StructPtr;

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            static __forceinline void PostCachedError(ErrorLogger& arLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity)
            {
                arLogger.PostCachedError(arMessage, aeSeverity);
            }
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorHead : public ICachedErrorMessage
        {
        public:
            __forceinline LambdaErrorHead(const void* const* apVtable, const TLambda& arLambda)
            {
                *reinterpret_cast<const void* const**>(this) = apVtable;
                pLambda = &arLambda;
            }
            const TLambda* pLambda;
        };

        template <class TLambda>
        class __declspec(novtable) LambdaErrorMessage : public LambdaErrorHead<TLambda>
        {
        public:
            __forceinline LambdaErrorMessage(const void* const* apVtable, const TLambda& arLambda)
                : LambdaErrorHead<TLambda>(apVtable, arLambda)
            {
            }
            virtual void GetErrorMsg(BSFixedString& arMessage) const;
            BSFixedString sCachedValue;
        };

        template <class TLambda>
        static __forceinline void PostLambdaError(ErrorLogger& arLogger, const void* const* apVtable, const TLambda& arLambda, ErrorLogger::Severity aeSeverity)
        {
            LambdaErrorMessage<TLambda> kMsg(apVtable, arLambda);
            VirtualMachine::PostCachedError(arLogger, kMsg, aeSeverity);
        }
    }

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
        virtual bool Process(const BSFixedString& asName) = 0;
    };
}

// src: PC_PDB_2019 0x14279f0d0
struct lambda_adca726c99bbb16ae76c37c241f2092b
{
    BSScript::LinkerProcessor* pThis;
    BSContainer::ForEachResult operator()(const BSFixedString& arName) const;
};

struct FSIterBase
{
    ~FSIterBase() {}
};

struct FSIter : public FSIterBase
{
    BSFixedString* p;
    FSIter(BSFixedString* ap = 0) : p(ap) {}
    bool operator!=(const FSIter& arOther) const { return p != arOther.p; }
    FSIter& operator++()
    {
        ++p;
        return *this;
    }
    BSFixedString& operator*() const { return *p; }
};

struct ProcessErrorLambda
{
    bool& bnameIsStruct;
    const BSFixedString& asName;
};

namespace BSScript
{
    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();
        virtual bool Process(const BSFixedString& asName);

    protected:
        void LoadAndLinkClass(const BSFixedString& asName, bool abForceReload);

    public:
        IVirtualMachine* pVM;
        ErrorLogger& rErrorHandler;
        ILoader* pLoader;
        ITypeLinkedCallback* pTypeLinkedCallback;
        bool bForceReload;
        BSScrapArray_FS LoadedParentsA;
        BSScrapArray_FS ObjectsToTypecheckA;
        BSScrapArray_FS ProcessQueueA;
        void* rClassMap;
        BSTHashMapS<StructPtr>& rStructMap;
    };
}

// src: PC_PDB_2019 0x142799b60
bool BSScript::LinkerProcessor::Process(const BSFixedString& asName)
{
    MemoryContextScope kScope(0x15);
    BSFixedString sobjectName;
    bool bnameIsStruct = StringIsStructType(asName.QString(), sobjectName);
    bool bResult = true;
    if (!pLoader)
    {
        ProcessErrorLambda klambda = { bnameIsStruct, asName };
        Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_5fc1c900_vftable, klambda, ErrorLogger::ERR_FATAL);
        bResult = false;
    }
    else
    {
        if (!bnameIsStruct)
            sobjectName = asName;
        LoadedParentsA.SetAllocSize(16);
        ObjectsToTypecheckA.Clear();
        ObjectsToTypecheckA.SetAllocSize(128);
        ProcessQueueA.Clear();
        ProcessQueueA.SetAllocSize(64);
        ProcessQueueA.Add(sobjectName);
        bool bfirst = true;
        do
        {
            BSFixedString stoProcess(ProcessQueueA.Back());
            ProcessQueueA.RemoveLast();
            LoadedParentsA.Clear();
            LoadAndLinkClass(stoProcess, bForceReload && bfirst);
            bfirst = false;
        } while (ProcessQueueA.size > 0);

        lambda_adca726c99bbb16ae76c37c241f2092b kfunctor = { this };
        BSScrapArray_FS* pToCheck = &ObjectsToTypecheckA;
        FSIter kit(!pToCheck->size ? 0 : static_cast<BSFixedString*>(pToCheck->data));
        FSIter kend(!pToCheck->size ? 0 : static_cast<BSFixedString*>(pToCheck->data) + pToCheck->size);
        for (; kit != kend; ++kit)
        {
            if (kfunctor(*kit) != BSContainer::kContinue)
                break;
        }
    }
    LoadedParentsA.Clear();
    ObjectsToTypecheckA.Clear();
    ProcessQueueA.Clear();
    if (bResult && bnameIsStruct)
    {
        StructPtr spstruct;
        bResult = rStructMap.GetAt(asName, spstruct) && spstruct;
    }
    return bResult;
}
