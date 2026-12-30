#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform
{
    enum BNetResult
    {
    };


    class BSCreationClubManager;

    class BSBethesdaPlatform
    {
        friend class BSCreationClubManager;

    public:
        uint64_t uiFlags00;
        uint8_t ucFlags08;
        uint8_t ucFlags09;
        bool bFlag0A;

    private:
        BNetResult FlushRequest(uint64_t auiRequestID);
    };

    class BSBNetAccountManager
    {
    public:
        bool IsLoggedIn(bool abFlag) const;

    };
}

// GetVccsCatalogItemEntitlementList's lambda: captures the result and the out-parameter by reference
struct EntitlementListLambda
{
    EntitlementListLambda(BSPlatform::BNetResult& aeresult, BSTArray<unsigned int>& arOut) : eresult(aeresult), arEntitlementIdListOut(arOut) {}

    BSPlatform::BNetResult& eresult;
    BSTArray<unsigned int>& arEntitlementIdListOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSTArray<unsigned int>&>
class __declspec(novtable) EntitlementListFunctionImplBase
{
public:
    virtual EntitlementListFunctionImplBase* _Copy(void* apWhere);
    virtual EntitlementListFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSTArray<unsigned int>& arList);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    EntitlementListFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetVccsCatalogItemEntitlementList's lambda
extern const void* const std_Func_impl_vftable_lambda_fe01bf3e[];

// the allocator of the _Func_impl: the game's operator new
struct EntitlementListLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetVccsCatalogItemEntitlementList's lambda
class __declspec(novtable) EntitlementListLambdaImpl : public EntitlementListFunctionImplBase
{
public:
    EntitlementListLambdaImpl(const EntitlementListLambda& arLambda, const EntitlementListLambdaAllocator& arAllocator)
        : EntitlementListFunctionImplBase(std_Func_impl_vftable_lambda_fe01bf3e), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    EntitlementListLambda kLambda;
    EntitlementListLambdaAllocator kAllocator;
};

// std::_Func_class<void, BSPlatform::BNetResult, uint64_t, const BSTArray<unsigned int>&>: storage of the std::function
class EntitlementListFuncClass
{
public:
    ~EntitlementListFuncClass() { _Tidy(); }

    bool _Local() const { return _Impl == (const void*)&_Space; }
    void _Tidy()
    {
        if (_Impl != 0)
        {
            _Impl->_Delete_this(!_Local());
            _Impl = 0;
        }
    }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    EntitlementListFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<unsigned int>&)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<unsigned int>&)> : public EntitlementListFuncClass
    {
    public:
        template <class F>
        function(const F& arFunc)
        {
            _Reset(arFunc);
        }
        function(const function& arFunction);
        ~function() { _Tidy(); }

        template <class F>
        void _Reset(const F& arVal)
        {
            EntitlementListLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) EntitlementListLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCreationClubManager
    {
    public:
        BNetResult GetVccsCatalogItemEntitlementList(const char* apCatalogItemId, BSTArray<unsigned int>& arEntitlementIdListOut);
        uint64_t GetVccsCatalogItemEntitlementListAsync(const char* apCatalogItemId, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<unsigned int>&)> aCallback);

        BSBethesdaPlatform* pParent;              // +0x00
        BSBNetAccountManager* pAccountManager;    // +0x08
    };
}

// src: PC_PDB_2019 0x1425c6f40
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetVccsCatalogItemEntitlementList(const char* apCatalogItemId, BSTArray<unsigned int>& arEntitlementIdListOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arEntitlementIdListOut.Clear();
    if (pParent && pParent->bFlag0A)
    {
        const uint64_t uiRequestID = GetVccsCatalogItemEntitlementListAsync(apCatalogItemId, EntitlementListLambda(eresult, arEntitlementIdListOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            return eresult;
        }
        return static_cast<BNetResult>(2);
    }
    return static_cast<BNetResult>(7);
}
