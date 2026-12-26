#include <functional>
#include <new>
#include <utility>
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "Setting.h"

enum BSEventNotifyControl
{
    kContinue = 0,
    kStop = 1
};

enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

// Sets the thread's memory context for the scope and restores it on exit.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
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
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* pPtr;
};

extern BSFixedString DAT_145adcd70; // sOnContainerChangedEventC
extern BSFixedString DAT_145adcd90; // sOnItemAddedEventC
extern BSFixedString DAT_145adcd98; // sOnItemRemovedEventC

extern void* DAT_142d901e8; // container-changed args functor vtable
extern void* DAT_142d90268; // item-filter functor vtable

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

class ScrapHeap
{
public:
    void* Allocate(size_t aSize, size_t aAlignment);
    void Deallocate(void* apMemory);
};

struct TESContainerChangedEvent
{
    unsigned int uiOldContainerFormID;
    unsigned int uiNewContainerFormID;
    unsigned int uiBaseObjFormID;
    int iItemCount;
    unsigned int uiReferenceFormID;
    unsigned short usUniqueID;
};

class TESObjectREFR;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual TESObjectREFR* IsReference();             // slot 51 (+0x198)
    virtual const TESObjectREFR* IsReference() const; // slot 50 (+0x190)

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned char pad08[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char pad1B[0x5];
};

class TESObjectREFR : public TESForm
{
public:
    unsigned char pad20[0xf0];
};

template <class T0, class T1> struct BSTDefaultScatterTable;
template <class TKey, class TValue, template <class, class> class TTable>
class BSTHashMap { public: unsigned char pad[0x30]; };

template <class T0> class BSTEventSource;
template <class TEvent>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const TEvent& arEvt, BSTEventSource<TEvent>* apSource);
};

namespace BSScript { class Variable; }
namespace GameScript { class InventoryEventHandler; }

// Q14: capture layouts mirroring the out-of-line lambda closures stored in std::function.
struct Closure1
{
    Closure1(TESObjectREFR* const& arNew, GameScript::InventoryEventHandler* apThis, TESObjectREFR* const& arOld)
        : pnewContainer(arNew), pThis(apThis), poldContainer(arOld) {}
    TESObjectREFR* const& pnewContainer;
    GameScript::InventoryEventHandler* pThis;
    TESObjectREFR* const& poldContainer;
};

struct Closure2
{
    Closure2(GameScript::InventoryEventHandler* apThis, TESForm* const& arBaseObj, TESObjectREFR*& arItemRef)
        : pThis(apThis), pbaseObj(arBaseObj), pitemReference(arItemRef) {}
    GameScript::InventoryEventHandler* pThis;
    TESForm* const& pbaseObj;
    TESObjectREFR*& pitemReference;
};

// Q14: functor matching the item-argument lambda bound via std::bind before calling FUN_14132cb40.
struct ItemArgsFunctor
{
    ItemArgsFunctor(GameScript::InventoryEventHandler* apThis, TESForm* const& arBaseObj, const TESContainerChangedEvent& arEvt, TESObjectREFR*& arItemRef)
        : pThis(apThis), pbaseObj(arBaseObj), arEvt(arEvt), pitemReference(arItemRef) {}
    void operator()(BSScrapArray<BSScript::Variable>&, TESObjectREFR* const&) const {}
    GameScript::InventoryEventHandler* pThis;
    TESForm* const& pbaseObj;
    const TESContainerChangedEvent& arEvt;
    TESObjectREFR*& pitemReference;
};

struct FuncBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void Delete_this(bool abDealloc); // slot 4 (+0x20)
};

// Q14: explicit destructor and copy constructor match the thread-scrap STL allocator ABI
// (passed by hidden pointer on x64 and initialized when constructing _Func_impl).
template <class T>
struct BSTThreadScrapSTLAllocator
{
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };
    BSTThreadScrapSTLAllocator() {}
    ~BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    pointer allocate(size_type aCount)
    {
        return static_cast<pointer>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(aCount * sizeof(T), __alignof(T)));
    }
};

template <>
struct BSTThreadScrapSTLAllocator<void>
{
    typedef void value_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };
    BSTThreadScrapSTLAllocator() {}
    ~BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

// Q14: mirrors std::_Callable_obj in VS2012 <functional> for the filter closure wrapper.
template <class T>
struct CallableObj
{
    T _Val;
    template <class U>
    CallableObj(U&& u) : _Val(std::forward<U>(u)) {}
};

// Q14: stand-in _Func_impl wrappers binding the out-of-line lambda dispatch tables directly.
struct Lambda1Impl
{
    template <class C>
    Lambda1Impl(C&& arC, const BSTThreadScrapSTLAllocator<Lambda1Impl>& aAl = BSTThreadScrapSTLAllocator<Lambda1Impl>())
        : vftable(&DAT_142d901e8)
        , kC(std::forward<C>(arC))
        , myAl(aAl)
    {}
    ~Lambda1Impl() {}

    void* vftable;
    Closure1 kC;
    BSTThreadScrapSTLAllocator<Lambda1Impl> myAl;
};

struct Lambda2Impl
{
    template <class C>
    Lambda2Impl(C&& arC, const BSTThreadScrapSTLAllocator<Lambda2Impl>& aAl = BSTThreadScrapSTLAllocator<Lambda2Impl>())
        : vftable(&DAT_142d90268)
        , kC(std::forward<C>(arC))
        , myAl(aAl)
    {}
    ~Lambda2Impl() {}

    void* vftable;
    CallableObj<Closure2> kC;
    BSTThreadScrapSTLAllocator<Lambda2Impl> myAl;
};

struct BoundArgsLambda
{
    GameScript::InventoryEventHandler* pThis;
    TESForm* const* pbaseObj;
    const TESContainerChangedEvent* pEvt;
    TESObjectREFR** pitemReference;
    TESObjectREFR* pOtherContainer;
    void* pad28;
};

// std::_Func_class<bool, BSScrapArray<BSScript::Variable>&>::_Do_alloc<..., std::_Bind<...>, BSTThreadScrapSTLAllocator<void>>
void FUN_14132cb40(void* apFunc, const BoundArgsLambda* apBound, BSTThreadScrapSTLAllocator<void> aAlloc);

template <class T>
class BSTThreadScrapFunction
{
public:
    BSTThreadScrapFunction() : pImpl(0) {}

    template <class ImplT, class C, class A>
    void DoAlloc(C&& arC, A aAx)
    {
        void* pVptr = 0;
        ImplT* pObj = 0;
        if (sizeof(ImplT) <= sizeof(cStorage))
        {
            pVptr = cStorage;
            pObj = ::new (pVptr) ImplT(std::forward<C>(arC));
        }
        else
        {
            typename A::template rebind<ImplT>::other aAl = aAx;
            pVptr = aAl.allocate(1);
            pObj = ::new (pVptr) ImplT(std::forward<C>(arC), aAl);
        }
        pImpl = reinterpret_cast<FuncBase*>(pObj);
    }

    template <class ImplT, class C, class A>
    void ResetAlloc(C&& arC, A aAx)
    {
        DoAlloc<ImplT>(std::forward<C>(arC), aAx);
    }

    BSTThreadScrapFunction(const Closure1& arC)
    {
        ResetAlloc<Lambda1Impl>(arC, BSTThreadScrapSTLAllocator<void>());
    }

    BSTThreadScrapFunction(const Closure2& arC)
    {
        ResetAlloc<Lambda2Impl>(arC, BSTThreadScrapSTLAllocator<void>());
    }

    // Q14: forwards the std::bind item-argument functor to the out-of-line _Do_alloc helper.
    template <class Fx>
    BSTThreadScrapFunction(Fx aBound, int)
    {
        FUN_14132cb40(this, reinterpret_cast<const BoundArgsLambda*>(&aBound), BSTThreadScrapSTLAllocator<void>());
    }

    ~BSTThreadScrapFunction()
    {
        if (pImpl)
        {
            pImpl->Delete_this(pImpl != reinterpret_cast<FuncBase*>(cStorage));
            pImpl = 0;
        }
    }

    unsigned char cStorage[0x18];
    FuncBase* pImpl;
};

namespace BSScript
{
    class Variable { public: unsigned char pad[0x10]; };

    class Object : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Object();
    };

    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
    };

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual unsigned __int64 EmptyHandle() const;
        virtual unsigned __int64 GetHandleForObject(unsigned int aTypeID, const void* apObject) const;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void vf01();
        virtual void vf02();
        virtual void vf03();
        virtual void vf04();
        virtual void vf05();
        virtual void vf06();
        virtual void vf07();
        virtual void vf08();
        virtual void vf09();
        virtual void vf10();
        virtual void vf11();
        virtual void vf12();
        virtual void vf13();
        virtual void vf14();
        virtual void vf15();
        virtual void vf16();
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual void vf20();
        virtual void vf21();
        virtual void vf22();
        virtual void vf23();
        virtual void vf24();
        virtual void vf25();
        virtual void vf26();
        virtual void vf27();
        virtual void vf28();
        virtual void vf29();
        virtual void vf30();
        virtual void vf31();
        virtual void vf32();
        virtual void vf33();
        virtual void vf34();
        virtual void vf35();
        virtual void vf36();
        virtual void vf37();
        virtual void vf38();
        virtual void vf39();
        virtual void vf40();
        virtual void vf41();
        virtual void vf42();
        virtual void SendEvent(unsigned __int64 auiHandle, const BSFixedString& arsEvent, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<Variable>&)>& akArgs, const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>&)>& akObjects, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback);
    };
}

class GameVM
{
public:
    void SendEventToRelated(unsigned __int64 auiHandle, const BSFixedString& arsEvent, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)>& akArgs, const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)>& akObjects, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const;
    void SendEventToObjectAndRelated(unsigned __int64 auiHandle, const BSFixedString& arsEvent, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)>& akArgs, const BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)>& akObjects, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) const;
};

struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESEquipEvent;

namespace GameScript
{
    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    public:
        // GameScript::HandlePolicy::GetHandleForActiveEffectID
        static unsigned __int64 FUN_1412e3760(unsigned short ausUniqueID, unsigned int auiContainerFormID);
        unsigned char pad08[0xa0];
    };

    namespace Internal { class InventoryFilter; }

    class InventoryEventHandler
        : private BSTEventSink<HolotapeChatterEvent>,
          private BSTEventSink<HolotapePlayEvent>,
          private BSTEventSink<TESContainerChangedEvent>,
          private BSTEventSink<TESEquipEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent& arEvt, BSTEventSource<TESContainerChangedEvent>* __formal);

        unsigned char pad20[0x8];
        GameVM& rGameVM;
        HandlePolicy& rHandlePolicy;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
        BSSpinLock InventoryFilterLock;
        BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<Internal::InventoryFilter, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> InventoryFilters;
    };
}

// src: PC_PDB_2019 0x141327e20
BSEventNotifyControl GameScript::InventoryEventHandler::ProcessEvent(const TESContainerChangedEvent& arEvt, BSTEventSource<TESContainerChangedEvent>* __formal)
{
    MemoryContextScope memContext(MC_VM_SYSTEM);

    unsigned __int64 uiNewHandle = rHandlePolicy.EmptyHandle();
    unsigned __int64 uiReferenceHandle = rHandlePolicy.EmptyHandle();

    bool bHasUniqueID = arEvt.usUniqueID != 0;
    if (bHasUniqueID)
    {
        if (arEvt.uiNewContainerFormID != 0)
            uiNewHandle = HandlePolicy::FUN_1412e3760(arEvt.usUniqueID, arEvt.uiNewContainerFormID);
        else if (arEvt.uiOldContainerFormID != 0)
            uiNewHandle = HandlePolicy::FUN_1412e3760(arEvt.usUniqueID, arEvt.uiOldContainerFormID);
        else
            bHasUniqueID = false;
    }

    TESObjectREFR* pitemReference = 0;
    if (arEvt.uiReferenceFormID != 0)
    {
        TESForm* refForm = TESForm::GetFormByNumericID(arEvt.uiReferenceFormID);
        pitemReference = refForm ? refForm->IsReference() : 0;
        if (pitemReference)
            uiReferenceHandle = rHandlePolicy.GetHandleForObject(pitemReference->cFormType, pitemReference);
    }

    TESForm* pOldForm = TESForm::GetFormByNumericID(arEvt.uiOldContainerFormID);
    TESObjectREFR* const poldContainer = pOldForm ? pOldForm->IsReference() : 0;
    TESForm* pNewForm = TESForm::GetFormByNumericID(arEvt.uiNewContainerFormID);
    TESObjectREFR* const pnewContainer = pNewForm ? pNewForm->IsReference() : 0;

    TESForm* const pbaseObj = TESForm::GetFormByNumericID(arEvt.uiBaseObjFormID);

    Closure1 kContainerArgs(pnewContainer, this, poldContainer);

    if (bHasUniqueID)
    {
        // Q14: named locals keep kArgs destroyed before kFilter.
        BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
        BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(kContainerArgs);
        pVM->SendEvent(uiNewHandle, DAT_145adcd70, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
    }

    if (uiReferenceHandle != rHandlePolicy.EmptyHandle())
    {
        if (bHasUniqueID)
        {
            BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
            BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(kContainerArgs);
            rGameVM.SendEventToRelated(uiReferenceHandle, DAT_145adcd70, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
        }
        else
        {
            BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
            BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(kContainerArgs);
            rGameVM.SendEventToObjectAndRelated(uiReferenceHandle, DAT_145adcd70, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
        }
    }

    ItemArgsFunctor kItemArgs(this, pbaseObj, arEvt, pitemReference);
    Closure2 kItemFilter(this, pbaseObj, pitemReference);
    Closure2 kItemFilter2(this, pbaseObj, pitemReference); // Q14: separate local closure keeps the second filter dispatch independent.

    if (poldContainer)
    {
        unsigned __int64 uiOldHandle = rHandlePolicy.GetHandleForObject(poldContainer->cFormType, poldContainer);
        BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter(kItemFilter);
        BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(std::bind(kItemArgs, std::placeholders::_1, pnewContainer), 0);
        rGameVM.SendEventToObjectAndRelated(uiOldHandle, DAT_145adcd98, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
    }

    if (pnewContainer)
    {
        unsigned __int64 uiNewContHandle = rHandlePolicy.GetHandleForObject(pnewContainer->cFormType, pnewContainer);
        BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter(kItemFilter2);
        BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(std::bind(kItemArgs, std::placeholders::_1, poldContainer), 0);
        rGameVM.SendEventToObjectAndRelated(uiNewContHandle, DAT_145adcd90, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
    }

    return kContinue;
}
