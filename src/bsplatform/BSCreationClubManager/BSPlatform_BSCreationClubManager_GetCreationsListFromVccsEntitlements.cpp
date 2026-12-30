#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

template <class T, int N>
class DynamicMemoryManagementPol
{
};

template <class T, int N, template <class, int> class POLICY>
class BSStringT : public POLICY<T, N>
{
public:
    bool Set(const T* apString, uint64_t auiLength = 0);
    uint16_t QLength() const { return sLen; }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// the empty string
extern const char str_empty[];

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    void Clear()
    {
        T* pBuffer = (T*)this->QBuffer();
        if (pBuffer)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pBuffer[i].~T();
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

    enum BNetPlatform
    {
    };

    struct BNetImage
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> sUrl;
        int iWidth;
        int iHeight;
    };

    class BSCreation
    {
    public:
        ~BSCreation();

        bool bIsBrief;                                            // +0x00
        bool bIsOwned;                                            // +0x01
        bool bIsBundle;                                           // +0x02
        BSStringT<char, -1, DynamicMemoryManagementPol> sTitle;                                             // +0x08
        BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;                                       // +0x18
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorName;                                        // +0x28
        BSStringT<char, -1, DynamicMemoryManagementPol> sAuthorEmail;                                       // +0x38
        BNetImage PreviewImage;                                   // +0x48
        BSTArray<BNetImage> DetailedImages;                       // +0x60
        BNetPlatform Platform;                                    // +0x78
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > Categories;                              // +0x80
        BSStringT<char, -1, DynamicMemoryManagementPol> sContentId;                                         // +0x98
        int iContentId;                                           // +0xa8
        int iEntitlementId;                                       // +0xac
        BSStringT<char, -1, DynamicMemoryManagementPol> sCatalogItemId;                                     // +0xb0
        bool bIsPublished;                                        // +0xc0
        bool bIsPublic;                                           // +0xc1
        BSStringT<char, -1, DynamicMemoryManagementPol> sLastUpdated;                                       // +0xc8
        int iProjectId;                                           // +0xd8
        int iBranchId;                                            // +0xdc
        int iVersion;                                             // +0xe0
        uint64_t uiFileSize;                                      // +0xe8
        bool bOnSale;                                             // +0xf0
        uint32_t uiPriceId;                                       // +0xf4
        uint64_t uiOriginalPrice;                                 // +0xf8
        uint64_t uiCurrentPrice;                                  // +0x100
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

// GetCreationsListFromVccsEntitlements's lambda: captures the result and the out-parameter by reference
struct CreationsListLambda
{
    CreationsListLambda(BSPlatform::BNetResult& aeresult, BSTArray<BSPlatform::BSCreation>& arOut) : eresult(aeresult), arCreationsOut(arOut) {}

    BSPlatform::BNetResult& eresult;
    BSTArray<BSPlatform::BSCreation>& arCreationsOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation>&>
class __declspec(novtable) CreationsListFunctionImplBase
{
public:
    virtual CreationsListFunctionImplBase* _Copy(void* apWhere);
    virtual CreationsListFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSTArray<BSPlatform::BSCreation>& arCreations);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    CreationsListFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetCreationsListFromVccsEntitlements's lambda
extern const void* const std_Func_impl_vftable_lambda_4af6dde3[];

// the allocator of the _Func_impl: the game's operator new
struct CreationsListLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetCreationsListFromVccsEntitlements's lambda
class __declspec(novtable) CreationsListLambdaImpl : public CreationsListFunctionImplBase
{
public:
    CreationsListLambdaImpl(const CreationsListLambda& arLambda, const CreationsListLambdaAllocator& arAllocator)
        : CreationsListFunctionImplBase(std_Func_impl_vftable_lambda_4af6dde3), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    CreationsListLambda kLambda;
    CreationsListLambdaAllocator kAllocator;
};

// std::_Func_class<void, BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation>&>: storage of the std::function
class CreationsListFuncClass
{
public:
    ~CreationsListFuncClass() { _Tidy(); }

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
    CreationsListFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation>&)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation>&)> : public CreationsListFuncClass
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
            CreationsListLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) CreationsListLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCreationClubManager
    {
    public:
        BNetResult GetCreationsListFromVccsEntitlements(const BSTArray<unsigned int>& arEntitlementIdList, BSTArray<BSCreation>& arCreationsOut);
        uint64_t GetCreationsListFromVccsEntitlementsAsync(const BSTArray<unsigned int>& arEntitlementIdList, std::function<void(BSPlatform::BNetResult, uint64_t, const BSTArray<BSPlatform::BSCreation>&)> aCallback);

        BSBethesdaPlatform* pParent;              // +0x00
        BSBNetAccountManager* pAccountManager;    // +0x08
    };
}

// src: PC_PDB_2019 0x1425c68d0
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetCreationsListFromVccsEntitlements(const BSTArray<unsigned int>& arEntitlementIdList, BSTArray<BSPlatform::BSCreation>& arCreationsOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arCreationsOut.Clear();
    if (pParent && pParent->bFlag0A)
    {
        const uint64_t uiRequestID = GetCreationsListFromVccsEntitlementsAsync(arEntitlementIdList, CreationsListLambda(eresult, arCreationsOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            return eresult;
        }
        return static_cast<BNetResult>(2);
    }
    return static_cast<BNetResult>(7);
}
