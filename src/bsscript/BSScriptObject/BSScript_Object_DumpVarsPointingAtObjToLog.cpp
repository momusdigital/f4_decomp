#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <new>
#include "types/ScrapHeap.h"


namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// the allocator: the thread's scrap heap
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

// std::_Func_base<R, A>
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

// BSTThreadScrapFunction<R(A)>: a std::function on the thread's scrap heap
template <class R, class A>
class BSTThreadScrapFunction<R(A)>
{
public:
    typedef ScrapFunctionImplBase<R, A> ImplBase;

    template <class _Fx>
    BSTThreadScrapFunction(_Fx _Func)
    {
        _Reset_alloc(_Func, BSTThreadScrapSTLAllocator<void>());
    }
    ~BSTThreadScrapFunction() throw() { _Tidy(); }

    template <class _Fty, class _Alloc>
    void _Reset_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        _Do_alloc(std::forward<_Fty>(_Val), _Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        typedef typename std::decay<_Fty>::type::Impl _Myimpl;
        void* _Vptr = 0;
        _Myimpl* _Ptr = 0;
        if (sizeof(_Myimpl) <= sizeof(_Space))
        {
            _Vptr = &_Space;
            _Ptr = ::new (_Vptr) _Myimpl(std::forward<_Fty>(_Val));
        }
        else
        {
            BSTThreadScrapSTLAllocator<_Myimpl> _Al = _Ax;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) _Myimpl(std::forward<_Fty>(_Val), _Al);
        }
        _Impl = _Ptr;
    }
    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ImplBase* _Impl;
};

namespace BSScript
{
    class Object;
    class ErrorLogger;

    class Variable
    {
    public:
        void DumpToLogIfObjIs(ErrorLogger& arLogger, const BSTThreadScrapFunction<bool(const Object&)>& aPredicate, const BSTThreadScrapFunction<void(BSFixedString&)>& aNameGenerator) const;

        uint64_t uiType;     // +0x00
        uint64_t uiValue;    // +0x08
    };

    class ObjectTypeInfo
    {
    public:
        uint32_t GetVariableCount() const;
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// vftables of the _Func_impls holding DumpVarsPointingAtObjToLog's lambdas
extern const void* const std_Func_impl_vftable_lambda_aa508c04[];
extern const void* const std_Func_impl_vftable_lambda_c4dfd8b8[];

struct ObjPredicateLambdaImpl;
struct VarNameLambdaImpl;

// the predicate: is this the object being looked for
struct ObjPredicateLambda
{
    typedef ObjPredicateLambdaImpl Impl;

    explicit ObjPredicateLambda(uint64_t aObject) : aObject(aObject) {}

    uint64_t aObject;
};

// the name generator: names a variable by the object, its index and the line prefix
struct VarNameLambda
{
    typedef VarNameLambdaImpl Impl;

    VarNameLambda(const BSScript::Object* apThis, uint32_t aiIndex, const char* apLinePrefix) : pThis(apThis), uiIndex(aiIndex), pLinePrefix(apLinePrefix) {}

    const BSScript::Object* pThis;
    uint32_t uiIndex;
    const char* pLinePrefix;
};

struct __declspec(novtable) ObjPredicateLambdaImpl : public ScrapFunctionImplBase<bool, const BSScript::Object&>
{
    ObjPredicateLambdaImpl(const ObjPredicateLambda& arLambda, const BSTThreadScrapSTLAllocator<ObjPredicateLambdaImpl>& arAllocator = BSTThreadScrapSTLAllocator<ObjPredicateLambdaImpl>())
        : ScrapFunctionImplBase<bool, const BSScript::Object&>(std_Func_impl_vftable_lambda_aa508c04), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    ObjPredicateLambda kLambda;
    BSTThreadScrapSTLAllocator<ObjPredicateLambdaImpl> kAllocator;
};

struct __declspec(novtable) VarNameLambdaImpl : public ScrapFunctionImplBase<void, BSFixedString&>
{
    VarNameLambdaImpl(const VarNameLambda& arLambda, const BSTThreadScrapSTLAllocator<VarNameLambdaImpl>& arAllocator = BSTThreadScrapSTLAllocator<VarNameLambdaImpl>())
        : ScrapFunctionImplBase<void, BSFixedString&>(std_Func_impl_vftable_lambda_c4dfd8b8), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    // std::_Callable_obj: the wrapper around the stored lambda
    struct Callable
    {
        Callable(const VarNameLambda& arLambda) : kObject(arLambda) {}

        VarNameLambda kObject;
    } kLambda;
    BSTThreadScrapSTLAllocator<VarNameLambdaImpl> kAllocator;
};

namespace BSScript
{
    class Object
    {
    public:
        void DumpVarsPointingAtObjToLog(const char* apLinePrefix, uint64_t aObject, ErrorLogger& arLogger) const throw();

        Variable* GetVariables() const { return (Variable*)(this + 1); }

        uint32_t bConstructed : 1;                  // +0x00
        uint32_t bInitialized : 1;
        uint32_t bValid : 1;
        uint32_t uiRemainingPropsToInit : 29;
        BSTSmartPointer<ObjectTypeInfo> pType;      // +0x08
        BSFixedString sCurrentState;                // +0x10
        void* pLockStructure;                       // +0x18
        uint64_t hHandle;                           // +0x20
        uint32_t uiRefCountAndHandleLock;           // +0x28
    };
}

// src: PC_PDB_2019 0x1426ed860
void BSScript::Object::DumpVarsPointingAtObjToLog(const char* apLinePrefix, uint64_t aObject, ErrorLogger& arLogger) const throw()
{
    if (bConstructed)
    {
        const uint32_t uiCount = pType->GetVariableCount();
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            BSFixedString suffix;
            GetVariables()[i].DumpToLogIfObjIs(arLogger, BSTThreadScrapFunction<bool(const Object&)>(ObjPredicateLambda(aObject)), BSTThreadScrapFunction<void(BSFixedString&)>(VarNameLambda(this, i, apLinePrefix)));
        }
    }
}
