#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include "BSHandleRefObject.h"
#include "BSTSingletonSDM.h"

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRhs);

    void* pData;
};

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor);
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class Object;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}


template <class T>
class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvt, BSTEventSource<T>* apSource) = 0;
};

struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;

// the per-thread memory context id
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};


class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint64_t uiUnk08;
    uint32_t uiFormFlags;     // +0x10
    uint32_t uiFormID;        // +0x14
    uint16_t usUnk18;         // +0x18
    uint8_t cFormType;        // +0x1a
    uint8_t ucUnk1B;
    uint32_t uiUnk1C;
};

class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject kHandleRef;    // +0x20

    void IncRefCount() { kHandleRef.IncRefCount(); }
    void DecRefCount() { kHandleRef.DecRefCount(); }
};

class TESQuest;

class TESTopic
{
public:
    uint64_t uiUnk00[8];
    TESQuest* pOwnerQuest;      // +0x40
};

class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;     // +0x20
    uint64_t uiUnk28;
    uint64_t uiUnk30;
    uint64_t uiUnk38;
    uint32_t uiUnk40;
    uint16_t usTopicFlags;      // +0x44

    TESQuest* GetOwnerQuest() const { return pParentTopic ? pParentTopic->pOwnerQuest : 0; }
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& arRhs)
    {
        T* pObject = arRhs.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback();

        volatile long iRefCount;
    };
}

struct TESTopicInfoEvent
{
    enum TopicInfoEventType
    {
        kBegin = 0,
        kEnd = 1
    };

    NiPointer<TESObjectREFR> hSpeakerRef;                                       // +0x00
    BSTSmartPointer<REFREventCallbacks::IEventCallback> pCallback;              // +0x08
    uint32_t uiTopicInfoFormID;                                                 // +0x10
    TopicInfoEventType eType;                                                   // +0x14
    uint16_t usStage;                                                           // +0x18
};

typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> ScrapArgsFunction;
typedef BSTThreadScrapFunction<void(BSFixedString&)> ScrapNameFunction;

namespace GameScript
{
    class FragmentSystem
    {
    public:
        bool GetTopicInfoBeginFragment(uint32_t auiTopicInfoID, BSFixedString& arObjectName, BSFixedString& arFunctionName) const;
        bool GetTopicInfoEndFragment(uint32_t auiTopicInfoID, BSFixedString& arObjectName, BSFixedString& arFunctionName) const;
    };

    class HandlePolicy;

    // packs the handle of one reference as the event's argument
    class SingleObjectRefrHandleArgument
    {
    public:
        SingleObjectRefrHandleArgument(const NiPointer<TESObjectREFR>& arspRef, BSScript::IVirtualMachine& arVM);
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& arRhs);

        bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

        NiPointer<TESObjectREFR> spRef;          // +0x00
        BSScript::IVirtualMachine* pVM;          // +0x08
    };
}

namespace
{
    // the arguments of a topic info fragment: the speaker and whether the info is shared
    struct TopicInfoEventArguments
    {
        TopicInfoEventArguments(const NiPointer<TESObjectREFR>& arspSpeaker, bool abFlag, BSScript::IVirtualMachine& arVM) : spSpeaker(arspSpeaker), bFlag(abFlag), pVM(&arVM) {}

        bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

        NiPointer<TESObjectREFR> spSpeaker;      // +0x00
        bool bFlag;                              // +0x08
        BSScript::IVirtualMachine* pVM;          // +0x10
    };
}

namespace BSCore
{
    // wraps a functor in a std::function on the thread's scrap heap
    template <class F, class T>
    std::function<F> CreateThreadScrapFunction(T&& arFunctor)
    {
        return std::function<F>(std::forward<T>(arFunctor), BSTThreadScrapSTLAllocator<void>());
    }

}

namespace BSCore
{
    template <>
    std::function<bool(BSScrapArray<BSScript::Variable>&)> CreateThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&), GameScript::SingleObjectRefrHandleArgument>(GameScript::SingleObjectRefrHandleArgument&& arFunctor);
}

// BSCore::CreateThreadScrapFunction<bool(BSScrapArray<Variable>&), TopicInfoEventArguments>
std::function<bool(BSScrapArray<BSScript::Variable>&)> BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(TopicInfoEventArguments&& arFunctor);

template <class F>
template <class T>
BSTThreadScrapFunction<F>::BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
{
}

template <>
template <>
inline ScrapArgsFunction::BSTThreadScrapFunction(GameScript::SingleObjectRefrHandleArgument&& aFunctor)
    : std::function<bool(BSScrapArray<BSScript::Variable>&)>(BSCore::CreateThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>(std::move(aFunctor)))
{
}

template <>
template <>
inline ScrapArgsFunction::BSTThreadScrapFunction(TopicInfoEventArguments&& aFunctor)
    : std::function<bool(BSScrapArray<BSScript::Variable>&)>(BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(std::move(aFunctor)))
{
}

class GameVM
{
public:
    void DispatchFragment(uint32_t auiFormID, const BSFixedString& arObjectName, const BSFixedString& arFunctionName, const ScrapArgsFunction& arArgs, const BSFixedString& arEventName,
                          const ScrapArgsFunction& arEventArgs, const TESQuest* apQuest, uint16_t ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback,
                          const ScrapNameFunction& arNameFunctor);
};

extern const BSFixedString OnBeginEventC;    // OnBeginEventC
extern const BSFixedString OnEndEventC;    // OnEndEventC

// the stage that names no stage
extern const uint16_t TESQuestStage_usInvalidStageIndexC;

// names the fragment from the event
struct TopicInfoNameLambda
{
    explicit TopicInfoNameLambda(const TESTopicInfoEvent& arEvt) : rEvt(arEvt) {}

    const TESTopicInfoEvent& rEvt;
};

// vftable of the _Func_impl holding the name lambda
extern const void* const std_Func_impl_vftable_lambda_837b3483[];

// the _Func_base whose vftable is set by hand
template <class R, class A>
class __declspec(novtable) ScrapFuncImplBase : public std::_Func_base<R, A>
{
protected:
    explicit ScrapFuncImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

namespace std
{
    template <>
    class __declspec(novtable) _Func_impl<_Callable_obj<TopicInfoNameLambda, false>, BSTThreadScrapSTLAllocator<void>, void, BSFixedString&>
        : public ScrapFuncImplBase<void, BSFixedString&>
    {
    public:
        typedef _Func_base<void, BSFixedString&> _Mybase;
        typedef BSTThreadScrapSTLAllocator<_Func_impl> _Myalty;

        template <class _Other>
        _Func_impl(_Other&& _Val, const _Myalty& _Ax = _Myalty())
            : ScrapFuncImplBase<void, BSFixedString&>(std_Func_impl_vftable_lambda_837b3483), _Callee(std::forward<_Other>(_Val)), _Myal(_Ax)
        {
        }

        virtual _Mybase* _Copy(void* _Where);
        virtual _Mybase* _Move(void* _Where);
        virtual void _Do_call(BSFixedString& _Args);
        virtual const type_info& _Target_type() const;
        virtual void _Delete_this(bool _Deallocate);
        virtual const void* _Get() const;

        _Callable_obj<TopicInfoNameLambda, false> _Callee;
        _Myalty _Myal;
    };
}



namespace GameScript
{
    class FragmentEventHandler : public BSTEventSink<TerminalMenuItemRunEvent>,
                                 public BSTEventSink<TESPackageEvent>,
                                 public BSTEventSink<TESPerkEntryRunEvent>,
                                 public BSTEventSink<TESQuestStageEvent>,
                                 public BSTEventSink<TESSceneActionEvent>,
                                 public BSTEventSink<TESSceneEvent>,
                                 public BSTEventSink<TESScenePhaseEvent>,
                                 public BSTEventSink<TESTopicInfoEvent>,
                                 public BSTSingletonSDM<FragmentEventHandler, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESTopicInfoEvent& aEvt, BSTEventSource<TESTopicInfoEvent>*) throw();

        GameVM& rGameVM;                                    // +0x48
        FragmentSystem& rFragmentSystem;                    // +0x50
        HandlePolicy& rHandlePolicy;                        // +0x58
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;    // +0x60
    };
}

// src: PC_PDB_2019 0x141308a90
BSEventNotifyControl GameScript::FragmentEventHandler::ProcessEvent(const TESTopicInfoEvent& aEvt, BSTEventSource<TESTopicInfoEvent>*) throw()
{
    MemoryContextScope kContext(0x12);
    bool bFlag = false;
    TESTopicInfo* pTopicInfo = 0;
    TESForm* pForm = TESForm::GetFormByNumericID(aEvt.uiTopicInfoFormID);
    if (pForm && pForm->cFormType == 0x4f)
    {
        pTopicInfo = static_cast<TESTopicInfo*>(pForm);
        bFlag = (pTopicInfo->usTopicFlags >> 14) & 1;
    }
    const TESQuest* pQuest = 0;
    if (aEvt.usStage != TESQuestStage_usInvalidStageIndexC && pTopicInfo)
        pQuest = pTopicInfo->GetOwnerQuest();
    BSFixedString objectName;
    BSFixedString funcName;
    BSFixedString eventName;
    if (aEvt.eType == TESTopicInfoEvent::kBegin)
    {
        eventName = OnBeginEventC;
        rFragmentSystem.GetTopicInfoBeginFragment(aEvt.uiTopicInfoFormID, objectName, funcName);
    }
    else
    {
        eventName = OnEndEventC;
        rFragmentSystem.GetTopicInfoEndFragment(aEvt.uiTopicInfoFormID, objectName, funcName);
    }
    rGameVM.DispatchFragment(aEvt.uiTopicInfoFormID, objectName, funcName, SingleObjectRefrHandleArgument(aEvt.hSpeakerRef, *spVM.pObject), eventName,
                             TopicInfoEventArguments(aEvt.hSpeakerRef, bFlag, *spVM.pObject), pQuest, aEvt.usStage, aEvt.pCallback, TopicInfoNameLambda(aEvt));
    return BSEventNotifyControl_kContinue;
}
