#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "types/BSLog.h"
#include "types/ScrapHeap.h"



namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();
        unsigned __int64 GetHandle() const;
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }
    };
}

template<class T, template<class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(0) { if (apPtr) { pPtr = apPtr; _InterlockedIncrement((long*)&pPtr->uiRefCount); } }
    ~BSTSmartPointer() { T* p = pPtr; if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p; }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template<>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) { BSScript::Object* p = arOther.pPtr; if (arOther.pPtr) arOther.pPtr->IncRef(); pPtr = p; }
    ~BSTSmartPointer() { BSScript::Object* p = pPtr; if (p && p->DecRef() == 0) delete p; }
    operator bool() const { return pPtr != 0; }
    BSScript::Object* operator->() const { return pPtr; }

    BSScript::Object* pPtr;
};

namespace BSScript
{
    class Variable
    {
    public:
        Variable() { *(unsigned __int64*)&VarType = 0; uiValue = 0; *(int*)&VarType = 0; }
        ~Variable() { Cleanup(); }
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

    private:
        void Cleanup();

    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

class GameVM
{
public:
    unsigned char unk00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;   // 0xb0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

template<class Key, class Value>
struct BSTHashMapEntry
{
    Key first;
    Value second;
    BSTHashMapEntry* pNext;
};

inline unsigned int HashKey(unsigned int auiKey) { unsigned int uiCRC; BSCRC32::GenerateCRC(uiCRC, auiKey, 0); return uiCRC; }
inline unsigned int HashKey(unsigned __int64 auiKey) { unsigned int uiCRC; BSCRC32::GenerateCRC(uiCRC, auiKey, 0); return uiCRC; }
inline unsigned int HashKey(const BSFixedString& aKey) { unsigned int uiCRC; BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey.pData), 0); return uiCRC; }
inline bool KeyEqual(unsigned int a, unsigned int b) { return a == b; }
inline bool KeyEqual(unsigned __int64 a, unsigned __int64 b) { return a == b; }
inline bool KeyEqual(const BSFixedString& a, const BSFixedString& b) { return a.pData == b.pData; }

template<class Key, class Value>
class BSTHashMap
{
public:
    typedef BSTHashMapEntry<Key, Value> EntryType;

    __forceinline const EntryType* Find(const EntryType* apTable, unsigned int auiHash, const Key& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (KeyEqual(pEntry->first, aKey))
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

    __forceinline bool GetAt(const Key& aKey, Value& aValue) const
    {
        const EntryType* pEntry = Find(pTable, HashKey(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->second;
        return bFound;
    }

    unsigned int QSize() const { return uiSize - uiFree; }

    void* pVtable;
    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
    void* pAllocator;
    EntryType* pTable;
};

namespace GameScript
{
    namespace Internal
    {
        class IProfileCallQuery
        {
        public:
            virtual void GetSelfVariable(BSScript::Variable& arSelf) const = 0;
            virtual const BSFixedString& GetScriptName() const = 0;
        };
    }

    class Profiler;
}

struct BGSGameScriptProfiler_lambda_be08c49b_operator_call_
{
    char** pslogLine;
    GameScript::Internal::IProfileCallQuery** papQuery;
    GameScript::Profiler* pThis;
    const char** pasPrefix;
    unsigned int* pauiStackID;
    unsigned int* pauiFrameNumber;
};
void BGSGameScriptProfiler_lambda_be08c49b_operator_call(const BGSGameScriptProfiler_lambda_be08c49b_operator_call_* apLambda, BSLog* apLog);

namespace GameScript
{
    class Profiler
    {
    public:
        virtual ~Profiler();

    private:
        void EvaluateStackMessage(const char* asPrefix, unsigned int auiStackID, unsigned int auiFrameNumber, Internal::IProfileCallQuery* apQuery);

        BSSpinLock kDataLock;                                    // 0x08
        BSLog* pGlobalProfilingLog;                              // 0x10
        BSTHashMap<unsigned int, BSLog*> kWatchedStacks;         // 0x18
        BSTHashMap<BSFixedString, BSLog*> kWatchedScripts;       // 0x48
        BSTHashMap<unsigned __int64, BSLog*> kWatchedObjects;    // 0x78
    };
}

// src: PC_PDB_2019 0x141344490
void GameScript::Profiler::EvaluateStackMessage(const char* asPrefix, unsigned int auiStackID, unsigned int auiFrameNumber, Internal::IProfileCallQuery* apQuery)
{
    char* slogLine = 0;
    BGSGameScriptProfiler_lambda_be08c49b_operator_call_ logEvent = { &slogLine, &apQuery, this, &asPrefix, &auiStackID, &auiFrameNumber };

    if (pGlobalProfilingLog)
        BGSGameScriptProfiler_lambda_be08c49b_operator_call(&logEvent, pGlobalProfilingLog);

    BSLog* pLog;
    if (kWatchedStacks.GetAt(auiStackID, pLog) && pLog)
        BGSGameScriptProfiler_lambda_be08c49b_operator_call(&logEvent, pLog);

    if (kWatchedScripts.QSize() != 0)
    {
        BSFixedString sscriptName(apQuery->GetScriptName());
        if (kWatchedScripts.GetAt(sscriptName, pLog) && pLog)
            BGSGameScriptProfiler_lambda_be08c49b_operator_call(&logEvent, pLog);
    }

    if (kWatchedObjects.QSize() != 0)
    {
        BSScript::Variable kself;
        apQuery->GetSelfVariable(kself);
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM(BSTSingletonSDMBase_pinstanceS_GameVM->spVM.pPtr);
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject(kself.AsObjectReference());
        if (spObject)
        {
            if (kWatchedObjects.GetAt(spObject->GetHandle(), pLog) && pLog)
                BGSGameScriptProfiler_lambda_be08c49b_operator_call(&logEvent, pLog);
        }
    }

    if (slogLine)
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(slogLine);
}
