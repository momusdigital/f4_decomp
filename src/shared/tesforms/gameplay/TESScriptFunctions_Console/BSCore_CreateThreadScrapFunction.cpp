#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <new>
#include <intrin.h>
#include "types/ScrapHeap.h"


namespace BSScript
{
    class Object;
}

namespace BSContainer
{
    enum ForEachResult
    {
    };
}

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

// the reference-counted target of a VMReference
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    uint32_t uiRefCount;
};

// a counted reference to a script object
struct VMReference
{
    VMReference(const VMReference& arRhs) : pTarget(arRhs.pTarget)
    {
        if (pTarget)
            _InterlockedIncrement(reinterpret_cast<long*>(&pTarget->uiRefCount));
    }
    ~VMReference()
    {
        IVirtualMachine* p = pTarget;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }

    IVirtualMachine* pTarget;
};

// std::_Func_base<BSContainer::ForEachResult, BSScript::Object*>
class __declspec(novtable) VarFunctionImplBase
{
public:
    virtual VarFunctionImplBase* _Copy(void* apWhere);
    virtual VarFunctionImplBase* _Move(void* apWhere);
    virtual BSContainer::ForEachResult _Do_call(BSScript::Object* apObject);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    VarFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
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

// sets a script variable on each object it is called with
struct SetPapyrusVarFunctor
{
    VMReference kValue;
    BSFixedString kVarName;
    const char* pValueText;
};

// vftable of the _Func_impl holding the lambda
extern const void* const std_Func_impl_vftable_SetPapyrusVarFunctor[];

// the _Func_impl holding the lambda
class __declspec(novtable) SetPapyrusVarImpl : public VarFunctionImplBase
{
public:
    SetPapyrusVarImpl(SetPapyrusVarFunctor& arLambda, const BSTThreadScrapSTLAllocator<void>& arAllocator)
        : VarFunctionImplBase(std_Func_impl_vftable_SetPapyrusVarFunctor), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    SetPapyrusVarFunctor kLambda;
    BSTThreadScrapSTLAllocator<SetPapyrusVarImpl> kAllocator;
};

// std::_Func_class<BSContainer::ForEachResult, BSScript::Object*>
class VarFuncClass
{
public:
    ~VarFuncClass() throw() { _Tidy(); }

    void _Resetm(VarFuncClass&& _Right)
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
        SetPapyrusVarImpl* _Ptr = 0;
        BSTThreadScrapSTLAllocator<SetPapyrusVarImpl> _Al = _Ax;
        _Vptr = _Al.allocate(1);
        _Ptr = ::new (_Vptr) SetPapyrusVarImpl(std::forward<_Fty>(_Val), _Al);
        _Set(_Ptr);
    }

    void _Set(VarFunctionImplBase* _Ptr) { _Impl = _Ptr; }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    VarFunctionImplBase* _Impl;
};

// std::function<BSContainer::ForEachResult(BSScript::Object*)>
class VarFunction : public VarFuncClass
{
public:
    template <class _Fx, class _Alloc>
    VarFunction(_Fx _Func, const _Alloc& _Ax)
    {
        this->_Reset_alloc(_Func, _Ax);
    }
    ~VarFunction() throw() { this->_Tidy(); }
};

// BSTThreadScrapFunction<BSContainer::ForEachResult(BSScript::Object*)>
class VarScrapFunction : public VarFuncClass
{
public:
    VarScrapFunction* BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(const SetPapyrusVarFunctor& arFunc) throw();
};

VarScrapFunction* VarScrapFunction::BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(const SetPapyrusVarFunctor& arFunctor) throw()
{
    _Resetm(VarFunction(arFunctor, BSTThreadScrapSTLAllocator<void>()));
    return this;
}
