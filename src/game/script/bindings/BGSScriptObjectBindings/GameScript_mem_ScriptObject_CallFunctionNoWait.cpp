#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <functional>
#include "types/ScrapHeap.h"


class BSFixedString;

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
    BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
    {
    }
};

template <class T>
class BSScrapArray;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

namespace BSScript
{
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

        volatile long iRefCount;
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

    private:
        void Cleanup();

        uint64_t uiType;    // +0x00
        uint64_t uiValue;   // +0x08
    };

    template <class T>
    class ArrayWrapper
    {
    public:
        T kWrappedVar;
    };

    class Object
    {
    public:
        ~Object();
        void IncRef();
        uint32_t DecRef();
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        uint32_t uiFlags;           // +0x00
        void* pType;                // +0x08
        BSFixedString sCurrentState;    // +0x10
        void* pLockStructure;       // +0x18
        uint64_t hHandle;           // +0x20
        uint32_t uiRefCountAndHandleLock;   // +0x28
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    class IVirtualMachine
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
        virtual void Unk1E();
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
        virtual bool DispatchMethodCall(const BSTSmartPointer<Object>& arSelf, const BSFixedString& arFunctionName, const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arArgs, const BSTSmartPointer<IStackCallbackFunctor>& arCallback);    // 0x2d
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);    // 0x3c
    };
}

// vftable of the _Func_impl holding the argument packing lambda
extern const void* const std_Func_impl_vftable_lambda_6b0764d4[];
// vftable of the CachedErrorMessageImpl holding the error lambda
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_vftable[];

// packs the call's arguments: captures the argument array and the VM
struct CallFunctionArgsLambda
{
    CallFunctionArgsLambda(BSScript::ArrayWrapper<BSScript::Variable>& arArgs, BSScript::IVirtualMachine* apVM) : rArgs(arArgs), pVM(apVM) {}

    BSScript::ArrayWrapper<BSScript::Variable>& rArgs;
    BSScript::IVirtualMachine* pVM;
};

// the error message lambda: captures the object and the function name
struct CallFunctionErrorLambda
{
    CallFunctionErrorLambda(BSScript::Object* apSelf, const BSFixedString& arName) : pSelf(apSelf), rName(arName) {}

    BSScript::Object* pSelf;
    const BSFixedString& rName;
};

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
    class __declspec(novtable) _Func_impl<_Callable_obj<CallFunctionArgsLambda, false>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
        : public ScrapFuncImplBase<bool, BSScrapArray<BSScript::Variable>&>
    {
    public:
        typedef _Func_base<bool, BSScrapArray<BSScript::Variable>&> _Mybase;
        typedef BSTThreadScrapSTLAllocator<_Func_impl> _Myalty;

        template <class _Other>
        _Func_impl(_Other&& _Val, const _Myalty& _Ax = _Myalty())
            : ScrapFuncImplBase<bool, BSScrapArray<BSScript::Variable>&>(std_Func_impl_vftable_lambda_6b0764d4), _Callee(std::forward<_Other>(_Val)), _Myal(_Ax)
        {
        }

        virtual _Mybase* _Copy(void* _Where);
        virtual _Mybase* _Move(void* _Where);
        virtual bool _Do_call(BSScrapArray<BSScript::Variable>& _Args);
        virtual const type_info& _Target_type() const;
        virtual void _Delete_this(bool _Deallocate);
        virtual const void* _Get() const;

        _Callable_obj<CallFunctionArgsLambda, false> _Callee;
        _Myalty _Myal;
    };
}

namespace BSScript
{
    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<lambda>: builds the message with the lambda
        class __declspec(novtable) CallFunctionErrorMessage : public CachedErrorMessageBase
        {
        public:
            explicit CallFunctionErrorMessage(const CallFunctionErrorLambda& arFunctor) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_vftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const CallFunctionErrorLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                     // +0x10
        };
    }
}

// src: PC_PDB_2019 0x1413d69d0
void GameScript_mem_ScriptObject_CallFunctionNoWait(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BSScript::Object* apSelf, const BSFixedString& arg1, BSScript::ArrayWrapper<BSScript::Variable> arg2) throw()
{
    bool bDispatched = apVM->DispatchMethodCall(BSTSmartPointer<BSScript::Object>(apSelf), arg1, CallFunctionArgsLambda(arg2, apVM), BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    if (!bDispatched)
        apVM->PostError(BSScript::Internal::CallFunctionErrorMessage(CallFunctionErrorLambda(apSelf, arg1)), auiStackID, BSScript::ErrorLogger::kError);
}
