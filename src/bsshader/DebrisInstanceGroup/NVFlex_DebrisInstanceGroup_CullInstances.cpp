#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <functional>
#include <new>
#include "NiPointer.h"


template <unsigned int ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator;
};

template <class T, class A>
class BSTArray;

namespace NVFlex
{
    struct DebrisData;
    class DebrisInstanceGroup;
    class DebrisInstanceNode;

    typedef BSTArray<DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> DebrisDataArray;
}

// std::_Func_base<void, NVFlex::DebrisDataArray&>
class __declspec(novtable) DebrisWriteFunctionImplBase
{
public:
    virtual DebrisWriteFunctionImplBase* _Copy(void* apWhere);
    virtual DebrisWriteFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(NVFlex::DebrisDataArray& arDebris);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);
};

// CullInstances' lambda: captures the group and the cull test by reference
struct CullInstancesLambda
{
    NVFlex::DebrisInstanceGroup* pGroup;
    std::function<bool(NVFlex::DebrisInstanceNode&)>* pFunction;
};

// vftable of the _Func_impl holding CullInstances' lambda
extern const void* const std_Func_impl_vftable_lambda_2f6d6b02[];

// the allocator of the _Func_impl: the game's operator new
struct DebrisWriteLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding CullInstances' lambda, which captures the draw callback and the pass
class __declspec(novtable) DebrisWriteLambdaImpl : public DebrisWriteFunctionImplBase
{
public:
    DebrisWriteLambdaImpl(CullInstancesLambda&& arLambda, const DebrisWriteLambdaAllocator& arAllocator)
    {
        *(const void**)this = std_Func_impl_vftable_lambda_2f6d6b02;
        (&kLambda.pGroup)[0] = arLambda.pGroup;
        kLambda.pFunction = arLambda.pFunction;
    }

    CullInstancesLambda kLambda;
    DebrisWriteLambdaAllocator kAllocator;
};

namespace std
{
    // std::function<void(NVFlex::DebrisDataArray&)> as built from CullInstances' lambda
    template <>
    class function<void(NVFlex::DebrisDataArray&)>
    {
    public:
        template <class F>
        function(F aFunc)
        {
            _Reset(static_cast<F&&>(aFunc));
        }
        template <class F>
        void _Reset(F&& aVal)
        {
            _Reset_alloc(static_cast<F&&>(aVal), DebrisWriteLambdaAllocator());
        }
        template <class F>
        void _Reset_alloc(F&& aVal, DebrisWriteLambdaAllocator aAx)
        {
            _Do_alloc(static_cast<F&&>(aVal), aAx);
        }
        template <class F>
        void _Do_alloc(F&& aVal, DebrisWriteLambdaAllocator aAx)
        {
            void* _Vptr = 0;
            DebrisWriteLambdaImpl* _Ptr = 0;
            DebrisWriteLambdaAllocator _Al = aAx;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) DebrisWriteLambdaImpl(static_cast<F&&>(aVal), _Al);
            _Impl = _Ptr;
        }
        function(const function& arFunction);
        ~function();

        union
        {
            void* _Pfnalign;
            char _Alias[24];
        } _Space;
        DebrisWriteFunctionImplBase* _Impl;
    };
}

namespace NVFlex
{
    class DebrisInstanceData : public NiRefObject
    {
    public:
        uint32_t Write(std::function<void(DebrisDataArray&)> aFunction);
    };

    class DebrisInstanceDataOwner
    {
    protected:
        NiPointer<DebrisInstanceData> CreateInstanceData();

    public:
        char pad000[0x180];
    };

    class DebrisInstanceGroup : public DebrisInstanceDataOwner
    {
    private:
        bool CullInstances(std::function<bool(DebrisInstanceNode&)> aFunction) throw();

    public:
        NiPointer<DebrisInstanceData> m_visibleInstances;   // +0x180
    };
}

// src: PC_PDB_2019 0x1428356d0
bool NVFlex::DebrisInstanceGroup::CullInstances(std::function<bool(DebrisInstanceNode&)> aFunction) throw()
{
    NiPointer<DebrisInstanceData> spInstances = CreateInstanceData();
    CullInstancesLambda kLambda = { this, &aFunction };
    uint32_t uiVisible = spInstances->Write(std::function<void(DebrisDataArray&)>(kLambda));
    m_visibleInstances = spInstances;
    return uiVisible != 0;
}
