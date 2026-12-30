#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <new>
#include "types/ScrapHeap.h"

class ExtraDataList;


namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// std::_Func_base<void, ExtraDataList&>
class __declspec(novtable) ExtraDataFunctionImplBase
{
public:
    virtual ExtraDataFunctionImplBase* _Copy(void* apWhere);
    virtual ExtraDataFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(ExtraDataList& arList);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    ExtraDataFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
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

// the lambda: a name and a value
struct WriteStackLambda
{
    BSFixedString kName;
    uint64_t uiValue;
};

// vftable of the _Func_impl holding the lambda
extern const void* const std_Func_impl_vftable_lambda_d82ec403[];

// the _Func_impl holding the lambda
class __declspec(novtable) WriteStackLambdaImpl : public ExtraDataFunctionImplBase
{
public:
    WriteStackLambdaImpl(WriteStackLambda& arLambda, const BSTThreadScrapSTLAllocator<void>& arAllocator)
        : ExtraDataFunctionImplBase(std_Func_impl_vftable_lambda_d82ec403), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    WriteStackLambda kLambda;
    BSTThreadScrapSTLAllocator<WriteStackLambdaImpl> kAllocator;
};

// std::_Func_class<void, ExtraDataList&>
class ExtraDataFuncClass
{
public:
    ~ExtraDataFuncClass() throw() { _Tidy(); }

    void _Resetm(ExtraDataFuncClass&& _Right)
    {
        if (_Right._Impl == 0)
            _Set(0);
        else if (_Right._Local())
        {
            _Set(_Right._Impl->_Move((void*)&_Space));
            _Right._Tidy();
        }
        else
        {
            _Set(_Right._Impl);
            _Right._Set(0);
        }
    }

    template <class _Fty, class _Alloc>
    void _Reset_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        _Do_alloc(std::forward<_Fty>(_Val), _Ax);
    }

    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }

    template <class _Fty, class _Alloc>
    void _Do_alloc(_Fty&& _Val, _Alloc _Ax)
    {
        void* _Vptr = 0;
        WriteStackLambdaImpl* _Ptr = 0;
        BSTThreadScrapSTLAllocator<WriteStackLambdaImpl> _Al = _Ax;
        _Vptr = _Al.allocate(1);
        _Ptr = ::new (_Vptr) WriteStackLambdaImpl(std::forward<_Fty>(_Val), _Al);
        _Set(_Ptr);
    }

    void _Set(ExtraDataFunctionImplBase* _Ptr) { _Impl = _Ptr; }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ExtraDataFunctionImplBase* _Impl;
};

// std::function<void(ExtraDataList&)>
class ExtraDataFunction : public ExtraDataFuncClass
{
public:
    template <class _Fx, class _Alloc>
    ExtraDataFunction(_Fx _Func, const _Alloc& _Ax)
    {
        this->_Reset_alloc(_Func, _Ax);
    }
    ~ExtraDataFunction() throw() { this->_Tidy(); }
};

// BSTThreadScrapFunction<void(ExtraDataList&)>
class ExtraDataScrapFunction : public ExtraDataFuncClass
{
public:
    ExtraDataScrapFunction* BSCore_CreateThreadScrapFunction_lambda_d82ec403(const WriteStackLambda& arFunc) throw();
};

ExtraDataScrapFunction* ExtraDataScrapFunction::BSCore_CreateThreadScrapFunction_lambda_d82ec403(const WriteStackLambda& arFunctor) throw()
{
    _Resetm(ExtraDataFunction(arFunctor, BSTThreadScrapSTLAllocator<void>()));
    return this;
}
