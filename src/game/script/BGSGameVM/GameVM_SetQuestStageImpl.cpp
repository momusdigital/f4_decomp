#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include "types/ScrapHeap.h"

namespace BSStringPool { class Entry; }
namespace BSScript { class Variable; class IVirtualMachine; class BoundScript; class IStackCallbackFunctor; }

class GameVM;
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

template<class T> class BSScrapArray;


template<class T> class BSTThreadScrapSTLAllocator
{
public:
    typedef void* pointer;
    typedef const void* const_pointer;
    typedef void value_type;
    template<class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };
    BSTThreadScrapSTLAllocator() {}
    template<class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    void* allocate(unsigned __int64 count) { return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(count * sizeof(T), 8); }
    void deallocate(void* ptr, unsigned __int64) { (void)ptr; }
    void destroy(void* ptr) { (void)ptr; }
    template<class U> void construct(void* ptr, const U& value) { new (ptr) U(value); }
    unsigned __int64 max_size() const { return (unsigned __int64)-1 / 8; }
    template<class U> bool operator==(const BSTThreadScrapSTLAllocator<U>&) const { return true; }
    template<class U> bool operator!=(const BSTThreadScrapSTLAllocator<U>&) const { return false; }
};

class BSIntrusiveRefCounted
{
public:
    long refCount;
    long IncRefCount() { return _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Acquire(T* ptr) { ptr->IncRefCount(); }
    template<class T> static long Release(T* ptr) { return ptr->DecRefCount(); }
};

template<class T, class Traits> class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* ptr) : pPtr(ptr) { if (pPtr) Traits::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) { if (pPtr) Traits::Acquire(pPtr); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && Traits::Release(p) == 0)
        {
            p->~T();
            T::operator delete(p);
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            if (pPtr && Traits::Release(pPtr) == 0)
            {
                pPtr->~T();
                T::operator delete(pPtr);
            }
            pPtr = other.pPtr;
            if (pPtr) Traits::Acquire(pPtr);
        }
        return *this;
    }
    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!() const { return pPtr == 0; }
};

template<class Sig> class BSTThreadScrapFunction : public std::function<Sig>
{
public:
    BSTThreadScrapFunction() {}
    template<class Fx> BSTThreadScrapFunction(const Fx& functor)
        : std::function<Sig>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), functor) {}
};

class TESQuest
{
public:
    uint8_t unknown000[0x14];
    uint32_t iFormID;
    uint8_t unknown018[0x2];
    uint8_t cFormType;
    uint8_t unknown01b[0x2f0 - 0x1b];
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_vftable[];

namespace BSScript
{
    class Variable
    {
    public:
        uint8_t unknown000[0x10];
    };

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void unknown028(Variable value) = 0;
        virtual bool CanSave() const;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& outMessage) const = 0;
    };

    class ErrorLogger
    {
    public:
        enum Severity { kSeverity0 = 0 };
    private:
        friend class ::GameVM;
        void PostCachedError(const ICachedErrorMessage& message, Severity severity);
    public:
        virtual ~ErrorLogger();
        virtual void unknown008();
        virtual void unknown010();
    };

    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        enum DiffType { kDiffType0 = 0 };
        static void Create(BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& script, const BSFixedString& type, DiffType diffType);
        void ClearProperties();
        ~BoundScript() { ClearProperties(); }
        static void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }
        BSFixedString sType;
        uint32_t unknown010;
    };

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual unsigned __int64 unknown038(unsigned char formType, const TESQuest* quest);
    };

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
        virtual bool DispatchMethodCall(unsigned __int64 handle, const BSFixedString& scriptName, const BSFixedString& functionName, const BSTThreadScrapFunction<bool (BSScrapArray<Variable>&)>& functor, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& callback);
        virtual bool DispatchUnboundMethodCall(unsigned __int64 handle, const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& script, const BSFixedString& functionName, const BSTThreadScrapFunction<bool (BSScrapArray<Variable>&)>& functor, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& callback);
        virtual void unknown180();
        virtual void unknown188();
        virtual void unknown190();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();
    };
}

namespace GameScript
{
    unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& virtualMachine);

    template<class T> class SingleSimpleArgument
    {
    public:
        SingleSimpleArgument(T theValue, BSScript::IVirtualMachine* theVirtualMachine)
            : value(theValue), virtualMachine(theVirtualMachine) {}
        SingleSimpleArgument(const SingleSimpleArgument& o)
            : value(o.value), virtualMachine(o.virtualMachine) {}
        bool operator()(BSScrapArray<BSScript::Variable>& arguments) const;
    private:
        T value;
        BSScript::IVirtualMachine* virtualMachine;
    };

    class Logger : public BSScript::ErrorLogger
    {
    };
}

struct QuestStageLambda
{
    const TESQuest* quest;
    unsigned short stage;
    const BSTThreadScrapFunction<void (BSFixedString&)>* setterName;
};

class __declspec(novtable) CachedErrorMessageBase : public BSScript::ICachedErrorMessage
{
public:
    explicit CachedErrorMessageBase(const void* const* apVftable)
    {
        *(const void* const**)this = apVftable;
    }
    virtual void GetErrorMsg(BSFixedString&) const {}
};

class __declspec(novtable) QuestStageCachedError : public CachedErrorMessageBase
{
public:
    explicit QuestStageCachedError(const QuestStageLambda& arFunctor)
        : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_f4e053b2_vftable), rFunctor(arFunctor)
    {
    }
    const QuestStageLambda& rFunctor;
    BSFixedString sCachedValue;
};

struct Z0 { ~Z0() {} };
extern uint16_t TESQuestStage_usInvalidStageIndexC;
extern BSFixedString sQuestScriptC;
extern BSFixedString sSetStageFuncC;

class GameVM
{
private:
    void SetQuestStageImpl(const TESQuest* apQuest, unsigned short aStageToSet, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback, const BSTThreadScrapFunction<void (BSFixedString&)>& aQuestSetterName);
    uint8_t unknown000[0xb0];
public:
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pImpl;
private:
    uint8_t unknown0b8[0x130 - 0xb8];
public:
    __forceinline bool Dispatch1(unsigned __int64 handle, const BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>& fn, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& cb) {
        return pImpl->DispatchMethodCall(handle, sQuestScriptC, sSetStageFuncC, fn, cb);
    }
    __forceinline bool Dispatch2(unsigned __int64 handle, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& sc, const BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>& fn, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& cb) {
        return pImpl->DispatchUnboundMethodCall(handle, sc, sSetStageFuncC, fn, cb);
    }
    GameScript::Logger kLogger;
};

// src: PC_PDB_2019 0x141375e10
void GameVM::SetQuestStageImpl(const TESQuest* apQuest, unsigned short aStageToSet, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback, const BSTThreadScrapFunction<void (BSFixedString&)>& aQuestSetterName)
{
    if (aspCallback)
        aspCallback->StartMultiDispatch();

    if (apQuest && (Z0(), aStageToSet != TESQuestStage_usInvalidStageIndexC))
    {
        unsigned int questFormID = apQuest->iFormID;
        if (GameScript::GetQuestFormIDToTrack(*pImpl) == questFormID)
        {
            QuestStageLambda kLambda = { apQuest, aStageToSet, &aQuestSetterName };
            QuestStageCachedError errorMessage(kLambda);
            kLogger.PostCachedError(errorMessage, static_cast<BSScript::ErrorLogger::Severity>(0));
        }

        BSScript::IObjectHandlePolicy& handlePolicy = pImpl->GetObjectHandlePolicy();
        unsigned __int64 handle = handlePolicy.unknown038(apQuest->cFormType, apQuest);

        GameScript::SingleSimpleArgument<unsigned int> argFunctor(aStageToSet, pImpl.GetPtr());

        if (!Dispatch1(handle, BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>(argFunctor), aspCallback))
        {
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pscript;
            BSScript::BoundScript::Create(pscript, sQuestScriptC, static_cast<BSScript::BoundScript::DiffType>(0));

            Dispatch2(handle, pscript, BSTThreadScrapFunction<bool (BSScrapArray<BSScript::Variable>&)>(argFunctor), aspCallback);
        }
    }

    if (aspCallback)
        aspCallback->EndMultiDispatch();
}
