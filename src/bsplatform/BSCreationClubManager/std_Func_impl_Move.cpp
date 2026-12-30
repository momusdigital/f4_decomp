// std::_Func_impl<_Callable_obj<lambda,0>, allocator<...>, void, BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int>&>::_Copy
// written after the VC11 <functional> _Func_impl::_Copy and _Func_class::_Reset(const _Myt&); the lambda captures a pointer and a std::function
#include "f4_common.h"
#include "MemoryManager.h"

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}
inline void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}
inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}

// the captured std::function (its _Impl at +0x18)
struct FuncBase
{
    virtual FuncBase* _Copy(void* where) = 0;
};

struct FuncClass
{
    __forceinline FuncClass() {}
    ~FuncClass() { _Tidy(); }
    void _Tidy();
    void _Set(FuncBase* p) { _Impl = p; }
    bool _Local() const { return _Impl == (void*)&_Space; }
    __forceinline void _Reset_copy(const FuncClass& rhs)
    {
        if (rhs._Impl == 0)
            _Set(0);
        else if (rhs._Local())
            _Set(rhs._Impl->_Copy((void*)&_Space));
        else
            _Set(rhs._Impl->_Copy(0));
    }

    union { void* _Pfn; char _Pad[0x18]; } _Space;
    FuncBase* _Impl;
};

struct InnerFunction : FuncClass
{
    __forceinline InnerFunction(const InnerFunction& rhs) { this->_Reset_copy(rhs); }
};

struct Lambda
{
    void* pCapture;
    InnerFunction kCallback;
};


template <class T>
struct Alloc
{
    Alloc() {}
    template <class U> Alloc(const Alloc<U>&) {}
    T* allocate(size_t n)
    {
        void* p = 0;
        if (n == 0)
            ;
        else if (((size_t)(-1) / sizeof(T) < n) || (p = ::operator new(n * sizeof(T))) == 0)
            std::_Xbad_alloc();
        return (T*)p;
    }
};

struct ImplBase
{
    __forceinline ImplBase() {}
    virtual ~ImplBase();
};

struct FuncImpl : ImplBase
{
    virtual ~FuncImpl();
    __forceinline FuncImpl(const Lambda& val, const Alloc<FuncImpl>& ax = Alloc<FuncImpl>()) : _Callee(val), _Myal(ax) {}
    FuncBase* std_Func_impl_Move_lambda_f0b55f18(void* _Where);

    Lambda _Callee;
    Alloc<FuncImpl> _Myal;
};

FuncBase* FuncImpl::std_Func_impl_Move_lambda_f0b55f18(void* _Where)
{
    if (_Where == 0)
        _Where = _Myal.allocate(1);
    ::new (_Where) FuncImpl(_Callee);
    return (FuncBase*)_Where;
}
