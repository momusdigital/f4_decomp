#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <functional>
#include <new>
#include <typeinfo>

// BSPlatform/BSCreationClubManager.cpp

namespace BSPlatform
{
    enum BNetResult
    {
        kNetResult_Ok = 0
    };

    class BSCreation
    {
    };

    class BSCreationClubManager;
}

typedef std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const&)> EntitlementListCallback;
typedef std::function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> const&)> CreationListCallback;

namespace BSPlatform
{
    class BSCreationClubManager
    {
    public:
        unsigned __int64 GetVccsCatalogItemEntitlementListAsync(char const* apCatalogItemId, EntitlementListCallback aCallback);
        unsigned __int64 GetBundleChildCreationsAsync(char const* apCatalogItemId, CreationListCallback aCallback);
    };
}

struct FunctionImplBase;

// the storage of a std::function object: room for a small callable, then the pointer to the stored object
struct FunctionStorage
{
    void* _Space[3];            // 0x00
    FunctionImplBase* _Impl;    // 0x18
};

// what a std::function object points at
struct FunctionImplBase
{
    virtual FunctionImplBase* Copy(void* apWhere) = 0;
    virtual FunctionImplBase* Move(void* apWhere) = 0;
    virtual void DoCall(BSPlatform::BNetResult, unsigned __int64, BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> const&) = 0;
    virtual const type_info& TargetType() const = 0;
    virtual void DeleteThis(bool abDeallocate) = 0;
    virtual ~FunctionImplBase()
    {
    }
};

// the game's lambda: remembers the manager and the caller's callback
struct BundleChildCreationsFunctor
{
    void operator()(BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const&) const
    {
    }

    BundleChildCreationsFunctor(BSPlatform::BSCreationClubManager* apManager, const CreationListCallback& arCallback)
        : m_pManager(apManager)
    {
        new (&m_aCallback) CreationListCallback(arCallback);
    }

    ~BundleChildCreationsFunctor()
    {
        if (m_aCallback._Impl != 0)
            m_aCallback._Impl->DeleteThis(m_aCallback._Impl != reinterpret_cast<FunctionImplBase*>(&m_aCallback));
    }

    BSPlatform::BSCreationClubManager* m_pManager;   // 0x00
    FunctionStorage m_aCallback;                     // 0x08
};

// src: PC_PDB_2019 0x1425cf4b0
namespace std_Func_class_Do_alloc_lambda_f0b55f18
{
    // stores a copy of the functor in the function object, using the allocator
    void QDoAlloc(void* apFunction, BundleChildCreationsFunctor* apFunctor, void* apAllocator);
}

namespace std
{
    // the conversion of the game's functor: stores it through the game's allocator helper
    template <>
    template <>
    inline
#ifndef __clang__
    void
#endif
    function<void (BSPlatform::BNetResult, unsigned __int64, BSTArray<unsigned int, BSTArrayHeapAllocator> const&)>::
#ifdef __clang__   // _Reset is a member of the base class, which cannot be specialized through this one
        function(BundleChildCreationsFunctor&& _Val)
#else
        _Reset<BundleChildCreationsFunctor>(BundleChildCreationsFunctor&& _Val)
#endif
    {
        std::allocator<EntitlementListCallback> _Ax;
        std_Func_class_Do_alloc_lambda_f0b55f18::QDoAlloc(this, &_Val, &_Ax);
    }
}

// src: PC_PDB_2019 0x1425c7470
unsigned __int64 BSPlatform::BSCreationClubManager::GetBundleChildCreationsAsync(char const* apCatalogItemId, CreationListCallback aCallback)
{
    return GetVccsCatalogItemEntitlementListAsync(apCatalogItemId, BundleChildCreationsFunctor(this, aCallback));
}
