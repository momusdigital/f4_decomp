#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include <utility>
#include <new>
#include <intrin.h>
#include "shared/ConditionCheckParams.h"
#include "types/ScrapHeap.h"


// The allocator behind BSTThreadScrapFunction: the thread's scrap heap.  // src: PDB 1.10.155
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&)
    {
    }
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t auiCount) { return (T*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(auiCount * sizeof(T), 8); }
};

// What a BSTThreadScrapFunction points at. The destructor slot takes the
// delete-this flag; the last slot destroys the callable.  // src: PDB 1.10.155
template <class R, class A>
class __declspec(novtable) ScrapFunctionImplBase
{
public:
    virtual ScrapFunctionImplBase* _Copy(void* apWhere);
    virtual ScrapFunctionImplBase* _Move(void* apWhere);
    virtual R _Do_call(A aArg);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    ScrapFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

template <class F>
class BSTThreadScrapFunction;

// BSTThreadScrapFunction<R(A)>: the engine's callable with the thread scrap heap
// as its allocator. A callable that does not fit in the 24-byte buffer inside
// goes on the heap.  // src: PDB 1.10.155
template <class R, class A>
class BSTThreadScrapFunction<R(A)>
{
public:
    typedef ScrapFunctionImplBase<R, A> ImplBase;

    template <class _Fx>
    BSTThreadScrapFunction(_Fx Func)
    {
        _Reset_alloc(Func, BSTThreadScrapSTLAllocator<void>());
    }
    void Release()
    {
        _Tidy();
    }

    template <class _Fty, class _Alloc>
    void _Reset_alloc(_Fty&& Val, _Alloc Ax)
    {
        _Do_alloc(std::forward<_Fty>(Val), Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(_Fty&& Val, _Alloc Ax)
    {
        typedef typename std::decay<_Fty>::type::Impl _Myimpl;
        void* Vptr = 0;
        _Myimpl* Ptr = 0;
        if (sizeof(_Myimpl) <= sizeof(_Space))
        {
            Vptr = &_Space;
            Ptr = ::new (Vptr) _Myimpl(std::forward<_Fty>(Val));
        }
        else
        {
            BSTThreadScrapSTLAllocator<_Myimpl> Al = Ax;
            Vptr = Al.allocate(1);
            Ptr = ::new (Vptr) _Myimpl(std::forward<_Fty>(Val), Al);
        }
        _Impl = Ptr;
    }
    void _Tidy()
    {
        if (_Impl != 0)
            _Impl->_Delete_this(!_Local());
    }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ImplBase* _Impl;
};

namespace BSContainer
{
    // What a callable returns to say whether the walk goes on.  // src: PDB 1.10.155
    enum ForEachResult
    {
    };
}

// Intrusive reference count of the script engine's objects.  // src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    uint32_t uiRefCount;
};

namespace BSScript
{
    class Object;

    // Turns an in-game object into the handle the VM uses.  // src: PDB 1.10.155
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };

    // The script virtual machine; only the slots this function calls are named.  // src: PDB 1.10.155
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void ForEachBoundObject(uint64_t aHandle, const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& arFunctor);
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();

    };
}

// Reference counting of the engine's smart pointer: the object counts itself.  // src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// BSTSmartPointer: one reference-counted pointer, released by hand here.  // src: PDB 1.10.155
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }
    void Release()
    {
        T* p = pObject;
        if (p)
            TRefCountPolicy<T>::Release(p);
    }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// The game VM singleton: the script VM hangs off +0xb0.  // src: reasoned
class GameVM
{
public:
    uint64_t uiUnk00;    // +0x00
    uint64_t uiUnk08;    // +0x08
    uint64_t uiUnk10;    // +0x10
    uint64_t uiUnk18;    // +0x18
    uint64_t uiUnk20;    // +0x20
    uint64_t uiUnk28;    // +0x28
    uint64_t uiUnk30;    // +0x30
    uint64_t uiUnk38;    // +0x38
    uint64_t uiUnk40;    // +0x40
    uint64_t uiUnk48;    // +0x48
    uint64_t uiUnk50;    // +0x50
    uint64_t uiUnk58;    // +0x58
    uint64_t uiUnk60;    // +0x60
    uint64_t uiUnk68;    // +0x68
    uint64_t uiUnk70;    // +0x70
    uint64_t uiUnk78;    // +0x78
    uint64_t uiUnk80;    // +0x80
    uint64_t uiUnk88;    // +0x88
    uint64_t uiUnk90;    // +0x90
    uint64_t uiUnk98;    // +0x98
    uint64_t uiUnkA0;    // +0xa0
    uint64_t uiUnkA8;    // +0xa8
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;    // +0xb0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// The condition's arguments; only passed through here.  // src: PDB 1.10.155

// The callable's vftable.
extern const void* const std_Func_impl_vftable_lambda_f95be250[];

struct ScriptVariableLambdaImpl;

// What the callback needs while it walks the objects bound to the reference.  // src: reasoned
struct ScriptVariableLambda
{
    typedef ScriptVariableLambdaImpl Impl;

    ScriptVariableLambda(bool& arbFound, uint64_t& arhObjHandle, BSFixedString*& arpString, BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM, float& arfReturnValue)
        : rbfound(arbFound), rhobjHandle(arhObjHandle), rpstring(arpString), rpvm(arVM), rfReturnValue(arfReturnValue)
    {
    }

    bool& rbfound;
    uint64_t& rhobjHandle;
    BSFixedString*& rpstring;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& rpvm;
    float& rfReturnValue;
};

struct __declspec(novtable) ScriptVariableLambdaImpl : public ScrapFunctionImplBase<BSContainer::ForEachResult, BSScript::Object*>
{
    ScriptVariableLambdaImpl(const ScriptVariableLambda& arLambda, const BSTThreadScrapSTLAllocator<ScriptVariableLambdaImpl>& arAllocator = BSTThreadScrapSTLAllocator<ScriptVariableLambdaImpl>())
        : ScrapFunctionImplBase<BSContainer::ForEachResult, BSScript::Object*>(std_Func_impl_vftable_lambda_f95be250), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    // The stored lambda.
    struct Callable
    {
        Callable(const ScriptVariableLambda& arLambda) : kObject(arLambda) {}

        ScriptVariableLambda kObject;
    } kLambda;
    BSTThreadScrapSTLAllocator<ScriptVariableLambdaImpl> kAllocator;
};

// Scripts: one entry per condition function of the object.  // src: PDB 1.10.155
class Script
{
public:
    static bool GetSpecificVMScriptVariableConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// Looks the named script variable up on the objects bound to the reference.
// src: PC_PDB_2019 0x1404c9680
bool Script::GetSpecificVMScriptVariableConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESObjectREFR* pRef = (TESObjectREFR*)apParam1;
    BSFixedString* pstring = (BSFixedString*)apParam2;
    if (pRef && pstring)
    {
        BSScript::IVirtualMachine* pVM = nullptr;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;   // the VM reference this walk keeps
        BSScript::IVirtualMachine* pPtr = BSTSingletonSDMBase_pinstanceS_GameVM->spVM.pObject;
        if (pPtr != nullptr)
        {
            pVM = pPtr;
            pPtr->IncRef();
            pvm.pObject = pPtr;
        }
        uint64_t hobjHandle = pVM->GetObjectHandlePolicy().GetHandleForObject(pRef->cFormType, pRef);
        bool bfound = false;                                                              // set by the callback on a hit
        BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)> kFunctor(ScriptVariableLambda(bfound, hobjHandle, pstring, pvm, afReturnValue));
        pvm.pObject->ForEachBoundObject(hobjHandle, kFunctor);
        kFunctor.Release();
        pvm.Release();
    }
    return true;
}
