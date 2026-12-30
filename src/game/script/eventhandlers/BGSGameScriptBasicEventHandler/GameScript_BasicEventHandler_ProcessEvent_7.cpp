#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "types/ScrapHeap.h"

extern __declspec(thread) uint32_t etMemContextS;
extern TESForm* pPlayer_2;
extern const BSFixedString sOnDifficultyChangedEventC;
extern const void* std_Func_impl_vftable_lambda_de53ae05[];

enum BSEventNotifyControl
{
    kContinue = 0,
    kStop = 1
};

namespace PlayerDifficultySettingChanged
{
    struct Event
    {
        int OldDifficulty;
        int NewDifficulty;
    };
}

template <class T>
class BSTEventSource;

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvt, BSTEventSource<T>* apSource) = 0;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript
{
    class Variable;
    class Object;

    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor() {}
        long iRefCount;
    };
}

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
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
            {
                delete p;
            }
        }
    }

    T* pObject;
};

template <class T>
class BSScrapArray;


struct BSTThreadScrapSTLAllocatorVoid
{
    ~BSTThreadScrapSTLAllocatorVoid() {}
};

struct FuncBase
{
    virtual void vfunc00() = 0;
    virtual void vfunc01() = 0;
    virtual void vfunc02() = 0;
    virtual void vfunc03() = 0;
    virtual void DeleteThis(bool abDeallocate) = 0;
};

struct FuncImplBase
{
    const void** vtable;
    FuncImplBase() : vtable(std_Func_impl_vftable_lambda_de53ae05) {}
};

struct DifficultyPackCapture
{
    const PlayerDifficultySettingChanged::Event* pEvt;
    void* pHandler;

    DifficultyPackCapture(const PlayerDifficultySettingChanged::Event* apEvt, void* apHandler)
        : pEvt(apEvt)
        , pHandler(apHandler)
    {
    }
};

template <class Callable>
struct CallableObj
{
    Callable kCallee;
    CallableObj(const Callable& arCallee) : kCallee(arCallee) {}
};

struct DifficultyPackImpl : public FuncImplBase
{
    CallableObj<DifficultyPackCapture> kCallable;
    BSTThreadScrapSTLAllocatorVoid kAlloc;

    DifficultyPackImpl(const DifficultyPackCapture& arCapture, BSTThreadScrapSTLAllocatorVoid aAlloc)
        : kCallable(arCapture)
        , kAlloc(aAlloc)
    {
    }
};

template <class Sig>
class BSTThreadScrapFunction
{
public:
    BSTThreadScrapFunction() : pImpl(0) {}

    template <class F>
    BSTThreadScrapFunction(const F& arCapture)
    {
        ScrapHeap* pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        void* pMem = pHeap->Allocate(sizeof(DifficultyPackImpl), 8);
        FuncBase* pNew = reinterpret_cast<FuncBase*>(
            new (pMem) DifficultyPackImpl(arCapture, BSTThreadScrapSTLAllocatorVoid()));
        pImpl = pNew;
    }

    ~BSTThreadScrapFunction()
    {
        if (pImpl)
        {
            pImpl->DeleteThis(reinterpret_cast<void*>(pImpl) != reinterpret_cast<void*>(storage));
            pImpl = 0;
        }
    }

    uint64_t storage[3];
    FuncBase* pImpl;
};

class GameVM
{
public:
    void SendEventToObjectAndRelated(
        uint64_t aHandle,
        const BSFixedString& arEventName,
        const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgsFunc,
        const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)>& arFilterFunc,
        const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& arCallback) const;
};

struct AllocationContextScope
{
    uint32_t uiPrevContext;

    AllocationContextScope(uint32_t auiContext)
        : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~AllocationContextScope()
    {
        etMemContextS = uiPrevContext;
    }
};

namespace GameScript
{
    class FragmentSystem;
    class ObjectBindPolicy;

    class HandlePolicy
    {
    public:
        virtual ~HandlePolicy();
        virtual void vfunc01();
        virtual void vfunc02();
        virtual void vfunc03();
        virtual void vfunc04();
        virtual void vfunc05();
        virtual void vfunc06();
        virtual uint64_t GetHandleForObject(uint16_t auiTypeID, const void* apObject) const;
    };

    template <int N>
    struct SinkTag {};

    class BasicEventHandler
        : public BSTEventSink<SinkTag<0> >
        , public BSTEventSink<SinkTag<1> >
        , public BSTEventSink<SinkTag<2> >
        , public BSTEventSink<SinkTag<3> >
        , public BSTEventSink<SinkTag<4> >
        , public BSTEventSink<SinkTag<5> >
        , public BSTEventSink<SinkTag<6> >
        , public BSTEventSink<SinkTag<7> >
        , public BSTEventSink<SinkTag<8> >
        , public BSTEventSink<SinkTag<9> >
        , public BSTEventSink<SinkTag<10> >
        , public BSTEventSink<SinkTag<11> >
        , public BSTEventSink<PlayerDifficultySettingChanged::Event>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(
            const PlayerDifficultySettingChanged::Event& arEvt,
            BSTEventSource<PlayerDifficultySettingChanged::Event>* apSource);

        uint64_t otherEventSinks[50];
        GameVM& rGameVM;
        FragmentSystem& rFragmentSystem;
        HandlePolicy& rHandlePolicy;
    };

    // src: PC_PDB_2019 0x141459b40
    BSEventNotifyControl BasicEventHandler::ProcessEvent(
        const PlayerDifficultySettingChanged::Event& arEvt,
        BSTEventSource<PlayerDifficultySettingChanged::Event>*)
    {
        AllocationContextScope kAllocScope(0x12);
        TESForm* pPlayer = pPlayer_2;
        uint16_t uiType = pPlayer->cFormType;
        uint64_t hPlayer = rHandlePolicy.GetHandleForObject(uiType, pPlayer);

        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kPackArgs(DifficultyPackCapture(&arEvt, this));
        BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> pCallback;

        rGameVM.SendEventToObjectAndRelated(hPlayer, sOnDifficultyChangedEventC, kPackArgs, kFilter, pCallback);
        return kContinue;
    }
}
