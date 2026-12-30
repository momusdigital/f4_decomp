#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include <intrin.h>
#include <stdlib.h>

// src: PC_PDB_2019 0x14279a590 (function name, parameter names)
// src: PDB 1.10.155 (stand-in types; gaps named by offset)

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_vftable[];   // CachedErrorMessageImpl<lambda_2d49...> vftable
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_vftable[];   // CachedErrorMessageImpl<lambda_681e...> vftable

// src: PDB 1.10.155 (function-local static of BSShaderDataEmptyPath)
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PDB 1.10.155 (class template BSScrapArray over the kit's BSTArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T* QData() { return (T*)this->data; }
};

// BSTArray<BSFixedString,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
unsigned int BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(BSTArray<BSFixedString, BSScrapArrayAllocator>* apArray, const BSFixedString& arItem);

struct BSIntrusiveRefCountedStub
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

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
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class TValue>
struct ScatterEntry
{
    BSFixedString Key;
    TValue Value;
    ScatterEntry* pNext;
};

template <class TValue>
class ScatterTable
{
public:
    typedef ScatterEntry<TValue> EntryType;

    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return uiCRC;
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    __forceinline const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[HashToIndex(auiHashValue)];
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
    void* pAllocator;
    EntryType* pTable;
};

template <class TValue>
class BSTHashMap
{
public:
    __forceinline bool GetAt(const BSFixedString& aKey, TValue& aValue) const { return kTable.GetAtImpl(aKey, aValue); }

    void* pPad;
    ScatterTable<TValue> kTable;
};

namespace BSScript
{
    class ObjectTypeInfo : public BSIntrusiveRefCountedStub
    {
    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        virtual ~ObjectTypeInfo();

        LinkValidState GetLinkValid() const { return (LinkValidState)eLinkedValid; }
        bool IsLinked() const { return GetLinkValid() == LINKED_INVALID || GetLinkValid() == LINKED_VALID; }

        char pad0C[0x34];
        unsigned int eLinkedValid : 2;
        unsigned int uiOtherBits : 30;
    };

    typedef BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ObjectTypePtr;

    namespace Internal
    {
        struct LinkedType
        {
            BSFixedString sName;
            ObjectTypePtr pParentTypeInfo;
            char pad010[0x228 - 0x10];
        };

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
    };

    class LinkerProcessor : public IObjectProcessor
    {
    public:
        virtual ~LinkerProcessor();

    protected:
        void LoadAndLinkClass(const BSFixedString& asName, bool abForceReload);
        bool LinkParent(Internal::LinkedType& arLinkerOutput, const BSFixedString& asParent);

    private:
        void* pVM;
        ErrorLogger& rErrorHandler;
        void* pLoader;
        void* pTypeLinkedCallback;
        bool bForceReload;
        BSScrapArray<BSFixedString> LoadedParentsA;
        BSScrapArray<BSFixedString> ObjectsToTypecheckA;
        BSScrapArray<BSFixedString> ProcessQueueA;
        BSTHashMap<ObjectTypePtr>& rClassMap;
        void* rStructMap;
    };
}

struct CircularParentLambda
{
    const BSFixedString& asParent;
    BSScript::Internal::LinkedType& arLinkerOutput;
};

struct InvalidParentLambda
{
    const BSFixedString& asParent;
    BSScript::Internal::LinkedType& arLinkerOutput;
};

// src: PC_PDB_2019 0x14279a590
bool BSScript::LinkerProcessor::LinkParent(Internal::LinkedType& arLinkerOutput, const BSFixedString& asParent)
{
    bool bResult = true;
    ObjectTypePtr pparentType;
    if (asParent.pData != BSShaderDataEmptyPath().pData)
    {
        BSScrapArray<BSFixedString>& rParents = LoadedParentsA;
        BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&rParents, arLinkerOutput.sName);

        unsigned int uiIndex = 0xFFFFFFFF;
        unsigned int uiSize = rParents.size;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (rParents.QData()[i].pData == asParent.pData)
                uiIndex = i;
        }

        if (uiIndex != 0xFFFFFFFF)
        {
            CircularParentLambda klambda = { asParent, arLinkerOutput };
            Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_2d49c3f2_vftable, klambda, ErrorLogger::ERR_ERROR);
            bResult = false;
        }
        else if (!rClassMap.GetAt(asParent, pparentType) || !pparentType || !pparentType->IsLinked())
        {
            LoadAndLinkClass(asParent, false);
            rClassMap.GetAt(asParent, pparentType);
            if (pparentType->GetLinkValid() != ObjectTypeInfo::LINKED_VALID)
            {
                InvalidParentLambda klambda = { asParent, arLinkerOutput };
                Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_681e88a3_vftable, klambda, ErrorLogger::ERR_ERROR);
                bResult = false;
            }
        }

        unsigned int uiLast = rParents.size - 1;
        rParents.QData()[uiLast].~BSFixedString();
        --rParents.size;
    }

    if (bResult)
        arLinkerOutput.pParentTypeInfo = pparentType;
    return bResult;
}
