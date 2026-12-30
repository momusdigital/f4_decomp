// Functions of game/script/eventhandlers/BGSGameScriptTimerEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"

// @f4 0x14146e7c0  game/script/eventhandlers/BGSGameScriptTimerEventHandler.cpp:770
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};



namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() { T* p = 0; if (size) p = (T*)QBuffer(); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)QBuffer() + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::kContinue)
                break;
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

namespace BSScript
{
    class Object
    {
    public:
        uint64_t GetHandle() const;
    };

    bool IsTypeOrParentType(const BSFixedString& arTypeName, const Object& arObject);

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };

        void PostError(const ICachedErrorMessage& arMessage, Severity aeSeverity) { PostCachedError(arMessage, aeSeverity); }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
    };
}

template <class T, class Compare, class Heap>
class BSTPriorityQueue : public BSTArray<T, BSTArrayHeapAllocator>
{
};

struct BSTDefaultBinaryHeap;

class GameVM
{
public:
    uint32_t GetCurrentVMTime() const;
    uint32_t GetCurrentVMGameTime() const;
};

// the game's VM
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// the dump format
extern const char str_s_7[];

// vftable of the CachedErrorMessageImpl holding the header lambda
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_vftable[];

typedef BSStringT<char, 64, FixedLengthMemoryManagementPol> DumpString;

// the header lambda: captures the line's prefix
struct DumpHeaderLambda
{
    explicit DumpHeaderLambda(const char* apLinePrefix) : pLinePrefix(apLinePrefix) {}

    const char* pLinePrefix;
};

namespace BSScript
{
    namespace Internal
    {
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        class __declspec(novtable) DumpHeaderMessage : public CachedErrorMessageBase
        {
        public:
            explicit DumpHeaderMessage(const DumpHeaderLambda& arFunctor) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_be00e65b_vftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const DumpHeaderLambda& rFunctor;   // +0x08
            BSFixedString sMessage;             // +0x10
        };
    }
}

namespace GameScript
{
    namespace Internal
    {
        class ScriptTimer;
    }

    typedef BSTSmartPointer<Internal::ScriptTimer> ScriptTimerPtr;

    // dumps one real-time timer
    struct DumpTimerLambda
    {
        DumpTimerLambda(uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger, DumpString& arPrefix, uint32_t auiTime)
            : uiObject(aObject), rScriptName(aScriptName), rLogger(arLogger), rPrefix(arPrefix), uiTime(auiTime) {}

        BSContainer::ForEachResult BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call(const ScriptTimerPtr& arspTimer) const;
        BSContainer::ForEachResult operator()(const ScriptTimerPtr& arspTimer) const { return BGSGameScriptTimerEventHandler_lambda_94ff71a3_operator_call(arspTimer); }

        uint64_t uiObject;
        const BSFixedString& rScriptName;
        BSScript::ErrorLogger& rLogger;
        DumpString& rPrefix;
        uint32_t uiTime;
    };

    // dumps one game-time timer
    struct DumpGameTimerLambda
    {
        DumpGameTimerLambda(uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger, DumpString& arPrefix, uint32_t auiTime)
            : uiObject(aObject), rScriptName(aScriptName), rLogger(arLogger), rPrefix(arPrefix), uiTime(auiTime) {}

        BSContainer::ForEachResult BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call(const ScriptTimerPtr& arspTimer) const;
        BSContainer::ForEachResult operator()(const ScriptTimerPtr& arspTimer) const { return BGSGameScriptTimerEventHandler_lambda_bab57426_operator_call(arspTimer); }

        uint64_t uiObject;
        const BSFixedString& rScriptName;
        BSScript::ErrorLogger& rLogger;
        DumpString& rPrefix;
        uint32_t uiTime;
    };

    class TimerEventHandler
    {
    public:
        struct ScriptTimerCompare;

        void DumpEventInformationToLog(const char* apLinePrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw();

        uint64_t uiUnk00[14];                                                                                       // +0x00
        mutable BSSpinLock TimerLock;                                                                               // +0x70
        mutable BSTPriorityQueue<ScriptTimerPtr, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueue;              // +0x78
        mutable BSTPriorityQueue<ScriptTimerPtr, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerGameTimeQueue;      // +0x90
    };
}

// src: PC_PDB_2019 0x14146e7c0
void GameScript::TimerEventHandler::DumpEventInformationToLog(const char* apLinePrefix, uint64_t aObject, const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const throw()
{
    DumpString indentedPrefix;
    indentedPrefix.SPrintF(str_s_7, apLinePrefix);
    arLogger.PostError(BSScript::Internal::DumpHeaderMessage(DumpHeaderLambda(apLinePrefix)), BSScript::ErrorLogger::kInfo);
    uint32_t uiTime = BSTSingletonSDMBase_pinstanceS_GameVM->GetCurrentVMTime();
    uint32_t uiGameTime = BSTSingletonSDMBase_pinstanceS_GameVM->GetCurrentVMGameTime();
    BSAutoLock<BSSpinLock> kLock(TimerLock);
    DumpTimerLambda kTimerFunctor(aObject, aScriptName, arLogger, indentedPrefix, uiTime);
    TimerQueue.ForEach(kTimerFunctor);
    DumpGameTimerLambda kGameTimerFunctor(aObject, aScriptName, arLogger, indentedPrefix, uiGameTime);
    TimerGameTimeQueue.ForEach(kGameTimerFunctor);
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
