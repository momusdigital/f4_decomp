#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include <intrin.h>

// src: PC_PDB_2019 0x14279bff0 (function name, parameter and local names)

extern BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;   // sEmptyStateNameC

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_vftable[];

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerRefCounted
{
    BSTSmartPointerRefCounted() : uiRefCount(0) {}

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
        if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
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
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

template <class TValue>
struct ScrapEntry
{
    BSFixedString Key;
    TValue Value;
    ScrapEntry* pNext;
};

template <class TValue>
class ScrapTable
{
public:
    typedef ScrapEntry<TValue> EntryType;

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

    bool BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_5(const BSFixedString& aKey, const TValue& aValue);   // SetAtImpl

    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
    void* pHeap;
    EntryType* pTable;
};

template <class TValue>
class BSTScrapHashMap
{
public:
    __forceinline bool GetAt(const BSFixedString& aKey, TValue& aValue) const { return kTable.GetAtImpl(aKey, aValue); }
    bool SetAt(const BSFixedString& aKey, const TValue& aValue) { return kTable.BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_5(aKey, aValue); }

    void* pPad;
    ScrapTable<TValue> kTable;
};

namespace BSScript
{
    class IFunction : public BSTSmartPointerRefCounted
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual void Unk04() = 0;
        virtual void Unk05() = 0;
        virtual void Unk06() = 0;
        virtual void Unk07() = 0;
        virtual bool GetIsNative() const = 0;
    };

    typedef BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> FunctionPtr;
    typedef BSTScrapHashMap<FunctionPtr> FunctionMap;

    namespace Internal
    {
        struct LinkedType
        {
            char pad000[0x168];
            FunctionMap EmptyState;
            BSTScrapHashMap<FunctionMap*> States;
            char pad1C8[0x228 - 0x1C8];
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
        bool AddFunction(const FunctionPtr& apFunc, Internal::LinkedType& arObjectTypeInfo);
        bool FunctionSignaturesMatch(const IFunction& arFunc1, const IFunction& arFunc2);

    private:
        void* pVM;
        ErrorLogger& rErrorHandler;
    };
}

struct FunctionErrorLambda
{
    const BSFixedString& rFuncName;
    const BSFixedString& rStateName;
    BSScript::Internal::LinkedType& rObjectTypeInfo;
};

// src: PC_PDB_2019 0x14279bff0
bool BSScript::LinkerProcessor::AddFunction(const FunctionPtr& apFunc, Internal::LinkedType& arObjectTypeInfo)
{
    bool bResult = apFunc.pPtr != 0;
    if (bResult)
    {
        const BSFixedString& sfuncName = apFunc->GetName();
        const BSFixedString& sstateName = apFunc->GetStateName();
        FunctionMap* pfuncMap = 0;
        FunctionPtr pexistingFunc;

        if (sstateName.pData == sEmptyStateNameC_BSScriptLinkerProcessor.pData)
            arObjectTypeInfo.EmptyState.GetAt(sfuncName, pexistingFunc);
        else if (arObjectTypeInfo.States.GetAt(sstateName, pfuncMap) && pfuncMap)
            pfuncMap->GetAt(sfuncName, pexistingFunc);
        else
        {
            FunctionErrorLambda klambda = { sfuncName, sstateName, arObjectTypeInfo };
            Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_edce4f99_vftable, klambda, ErrorLogger::ERR_WARNING);
            bResult = false;
        }

        if (bResult && pexistingFunc)
        {
            if (!pexistingFunc->GetIsNative())
            {
                FunctionErrorLambda klambda = { sfuncName, sstateName, arObjectTypeInfo };
                Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_ca150dd4_vftable, klambda, ErrorLogger::ERR_WARNING);
                bResult = false;
            }
            else if (pexistingFunc->GetIsNative() && !apFunc->GetIsNative())
            {
                FunctionErrorLambda klambda = { sfuncName, sstateName, arObjectTypeInfo };
                Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_1ab21519_vftable, klambda, ErrorLogger::ERR_WARNING);
            }
            else if (pexistingFunc->GetIsNative() && apFunc->GetIsNative())
            {
                if (!FunctionSignaturesMatch(*apFunc, *pexistingFunc))
                {
                    FunctionErrorLambda klambda = { sfuncName, sstateName, arObjectTypeInfo };
                    Internal::PostLambdaError(rErrorHandler, BSScript_Internal_CachedErrorMessageImpl_lambda_e8d4e30e_vftable, klambda, ErrorLogger::ERR_ERROR);
                }
                else
                    bResult = false;
            }
        }

        if (bResult)
            (pfuncMap ? &pfuncMap->kTable : &arObjectTypeInfo.EmptyState.kTable)->BSTScatterTableBase_SetAtImpl_BSScriptLinkerProcessor_5(sfuncName, apFunc);
    }
    return bResult;
}
