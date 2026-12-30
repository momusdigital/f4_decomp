#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <functional>
#include <new>
#include "NiPointer.h"


// src: PC_PDB_2019 (BSTAlignedHeapArrayAllocator<16>::Allocator)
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
    class DebrisInstanceGroupPass;
    typedef BSTArray<DebrisData, BSTAlignedHeapArrayAllocator<16>::Allocator> DebrisDataArray;
}

// src: PC_PDB_2019 (lambda capturing draw callback and pass)
struct RenderDebrisLambda
{
    std::function<void(unsigned int)>* pFunction;
    NVFlex::DebrisInstanceGroupPass* pPass;
};

// src: PC_PDB_2019 0x143097888 (std::_Func_impl vftable for Render's lambda)
extern const void* const std_Func_impl_vftable_lambda_0f372fe2[];

// src: PC_PDB_2019 (allocator for std::_Func_impl backed by MemoryManager)
struct DebrisReadLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// src: PC_PDB_2019 (std::_Func_base<void, const NVFlex::DebrisDataArray&>)
class DebrisReadFunctionImplBase
{
public:
    DebrisReadFunctionImplBase() : pVftable(std_Func_impl_vftable_lambda_0f372fe2) {}

    const void* const* pVftable;
};

// src: PC_PDB_2019 (std::_Callable_obj<lambda, false>)
struct DebrisCallableObj
{
    RenderDebrisLambda _Object;

    DebrisCallableObj(RenderDebrisLambda&& arObj) : _Object(arObj) {}
};

// src: PC_PDB_2019 (std::_Func_impl for Render's lambda)
class DebrisReadLambdaImpl : public DebrisReadFunctionImplBase
{
public:
    DebrisReadLambdaImpl(RenderDebrisLambda&& arLambda, const DebrisReadLambdaAllocator& arAl)
        : DebrisReadFunctionImplBase(),
          _Mycallable(static_cast<RenderDebrisLambda&&>(arLambda)),
          _Myalloc(arAl)
    {
    }

    DebrisCallableObj _Mycallable;
    DebrisReadLambdaAllocator _Myalloc;
};

namespace std
{
    template <>
    class function<void(const NVFlex::DebrisDataArray&)>
    {
    public:
        void _Set(DebrisReadFunctionImplBase* apPtr)
        {
            _Impl = apPtr;
        }

        template <class F>
        function(F aFunc)
        {
            _Reset(static_cast<F&&>(aFunc));
        }

        template <class F>
        void _Reset(F&& aVal)
        {
            _Reset_alloc(static_cast<F&&>(aVal), DebrisReadLambdaAllocator());
        }

        template <class F>
        void _Reset_alloc(F&& aVal, DebrisReadLambdaAllocator aAx)
        {
            _Do_alloc(static_cast<F&&>(aVal), aAx);
        }

        template <class F>
        void _Do_alloc(F&& aVal, DebrisReadLambdaAllocator aAx)
        {
            void* pMem = aAx.allocate(1);
            DebrisReadLambdaImpl* pImpl = ::new (pMem) DebrisReadLambdaImpl(static_cast<F&&>(aVal), aAx);
            _Set(pImpl);
        }

        function(const function& arFunction);
        ~function();

        union
        {
            void* _Pfnalign;
            char _Alias[24];
        } _Space;
        DebrisReadFunctionImplBase* _Impl;
    };
}

namespace NVFlex
{
    // src: PC_PDB_2019 0x1428dc350
    class DebrisInstanceData : public NiRefObject
    {
    public:
        void Read(std::function<void(const DebrisDataArray&)> aFunction) const;
    };

    class BSRenderPass;

    // src: PC_PDB_2019 0x142835bd0
    class DebrisInstanceGroupPass : public NiRefObject
    {
    private:
        void Render(std::function<void(unsigned int)> batch);

    public:
        BSRenderPass* m_renderPass;
        NiPointer<DebrisInstanceData> m_visibleInstances;
    };
}

// src: PC_PDB_2019 0x142835bd0
void NVFlex::DebrisInstanceGroupPass::Render(std::function<void(unsigned int)> batch)
{
    NiPointer<DebrisInstanceData> spInstanceData(m_visibleInstances);
    if (m_renderPass && spInstanceData)
    {
        RenderDebrisLambda kLambda = { &batch, this };
        spInstanceData->Read(std::function<void(const DebrisDataArray&)>(kLambda));
    }
}
