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
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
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

extern BSFixedString sOnContainerChangedEventC; // sOnContainerChangedEventC
extern BSFixedString sOnItemAddedEventC; // sOnItemAddedEventC
extern BSFixedString sOnItemRemovedEventC; // sOnItemRemovedEventC

extern void* std_Func_impl_vftable_lambda_3786e970; // container-changed args functor vtable
extern void* std_Func_impl_vftable_lambda_fde5815b; // item-filter functor vtable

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
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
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

// Q14: functor matching the item-argument lambda bound via std::bind before calling std_Func_class_Do_alloc_TESObjectREFR.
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
        : vftable(&std_Func_impl_vftable_lambda_3786e970)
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
        : vftable(&std_Func_impl_vftable_lambda_fde5815b)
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
void std_Func_class_Do_alloc_TESObjectREFR(void* apFunc, const BoundArgsLambda* apBound, BSTThreadScrapSTLAllocator<void> aAlloc);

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
        std_Func_class_Do_alloc_TESObjectREFR(this, reinterpret_cast<const BoundArgsLambda*>(&aBound), BSTThreadScrapSTLAllocator<void>());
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
        virtual void GetFormComponentType();
        virtual void InitializeDataComponent();
        virtual void ClearDataComponent();
        virtual void InitComponent();
        virtual void vf05();
        virtual unsigned __int64 EmptyHandle() const;
        virtual unsigned __int64 GetHandleForObject(unsigned int aTypeID, const void* apObject) const;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void GetFormComponentType();
        virtual void InitializeDataComponent();
        virtual void ClearDataComponent();
        virtual void InitComponent();
        virtual void vf05();
        virtual void vf06();
        virtual void InitializeData();
        virtual void ClearData();
        virtual void Load();
        virtual void LoadPartial();
        virtual void LoadEdit();
        virtual void CreateDuplicateForm();
        virtual void AddChange();
        virtual void RemoveChange();
        virtual void FindInFileFast();
        virtual void CheckSaveGame();
        virtual void SaveGame();
        virtual void LoadGame();
        virtual void InitLoadGame();
        virtual void FinishLoadGame();
        virtual void Revert();
        virtual void InitItemImpl();
        virtual void GetRevertFile();
        virtual void GetDescriptionOwnerFile();
        virtual void GetSavedFormType();
        virtual void GetFormDetailedString();
        virtual void GetKnown();
        virtual void GetRandomAnim();
        virtual void GetPlayable();
        virtual void IsHeadingMarker();
        virtual void IsHeadtrackMarker();
        virtual void GetDangerous();
        virtual void QHasCurrents();
        virtual void GetObstacle();
        virtual void QIsLODLandObject();
        virtual void GetOnLocalMap();
        virtual void GetMustUpdate();
        virtual void SetOnLocalMap();
        virtual void GetIgnoredBySandbox();
        virtual void SetDelete();
        virtual void SetAltered();
        virtual void SaveObjectBound();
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
        static unsigned __int64 GetHandleForInventoryID(unsigned short ausUniqueID, unsigned int auiContainerFormID);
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
            uiNewHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.uiNewContainerFormID);
        else if (arEvt.uiOldContainerFormID != 0)
            uiNewHandle = HandlePolicy::GetHandleForInventoryID(arEvt.usUniqueID, arEvt.uiOldContainerFormID);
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
        pVM->SendEvent(uiNewHandle, sOnContainerChangedEventC, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
    }

    if (uiReferenceHandle != rHandlePolicy.EmptyHandle())
    {
        if (bHasUniqueID)
        {
            BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
            BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(kContainerArgs);
            rGameVM.SendEventToRelated(uiReferenceHandle, sOnContainerChangedEventC, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
        }
        else
        {
            BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter;
            BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(kContainerArgs);
            rGameVM.SendEventToObjectAndRelated(uiReferenceHandle, sOnContainerChangedEventC, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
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
        rGameVM.SendEventToObjectAndRelated(uiOldHandle, sOnItemRemovedEventC, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
    }

    if (pnewContainer)
    {
        unsigned __int64 uiNewContHandle = rHandlePolicy.GetHandleForObject(pnewContainer->cFormType, pnewContainer);
        BSTThreadScrapFunction<bool __cdecl(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&)> kFilter(kItemFilter2);
        BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&)> kArgs(std::bind(kItemArgs, std::placeholders::_1, poldContainer), 0);
        rGameVM.SendEventToObjectAndRelated(uiNewContHandle, sOnItemAddedEventC, kArgs, kFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>());
    }

    return kContinue;
}
