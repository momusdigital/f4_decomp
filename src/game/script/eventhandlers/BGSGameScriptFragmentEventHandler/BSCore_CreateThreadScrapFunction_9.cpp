#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <new>

#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/ScrapHeap.h"

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;





// std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
class __declspec(novtable) ArgumentsFunctionImplBase
{
public:
    virtual ArgumentsFunctionImplBase* _Copy(void* apWhere);
    virtual ArgumentsFunctionImplBase* _Move(void* apWhere);
    virtual bool _Do_call(BSScrapArray<BSScript::Variable>& arArgs);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    ArgumentsFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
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

// builds the arguments of a topic info script event
struct TopicInfoEventArguments
{
    NiPointer<TESObjectREFR> spSpeakerRef;
    bool bFlag08;
    uint64_t uiData10;
};

// vftable of the _Func_impl holding the lambda
extern const void* const std_Func_impl_vftable_TopicInfoEventArguments[];

// the _Func_impl holding the lambda
class __declspec(novtable) TopicInfoArgumentsImpl : public ArgumentsFunctionImplBase
{
public:
    TopicInfoArgumentsImpl(TopicInfoEventArguments& arLambda, const BSTThreadScrapSTLAllocator<void>& arAllocator)
        : ArgumentsFunctionImplBase(std_Func_impl_vftable_TopicInfoEventArguments), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    TopicInfoEventArguments kLambda;
    BSTThreadScrapSTLAllocator<TopicInfoArgumentsImpl> kAllocator;
};

// std::_Func_class<bool, BSScrapArray<BSScript::Variable>&>
class ArgumentsFuncClass
{
public:
    ~ArgumentsFuncClass() throw() { _Tidy(); }

    void _Resetm(ArgumentsFuncClass&& _Right)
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
        TopicInfoArgumentsImpl* _Ptr = 0;
        BSTThreadScrapSTLAllocator<TopicInfoArgumentsImpl> _Al = _Ax;
        _Vptr = _Al.allocate(1);
        _Ptr = ::new (_Vptr) TopicInfoArgumentsImpl(std::forward<_Fty>(_Val), _Al);
        _Set(_Ptr);
    }

    void _Set(ArgumentsFunctionImplBase* _Ptr) { _Impl = _Ptr; }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ArgumentsFunctionImplBase* _Impl;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)>
class ArgumentsFunction : public ArgumentsFuncClass
{
public:
    template <class _Fx, class _Alloc>
    ArgumentsFunction(_Fx _Func, const _Alloc& _Ax)
    {
        this->_Reset_alloc(_Func, _Ax);
    }
    ~ArgumentsFunction() throw() { this->_Tidy(); }
};

// BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>
class ArgumentsScrapFunction : public ArgumentsFuncClass
{
public:
    ArgumentsScrapFunction* BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(const TopicInfoEventArguments& arFunc) throw();
};

ArgumentsScrapFunction* ArgumentsScrapFunction::BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(const TopicInfoEventArguments& arFunctor) throw()
{
    _Resetm(ArgumentsFunction(arFunctor, BSTThreadScrapSTLAllocator<void>()));
    return this;
}
