#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

namespace BSPlatform
{
    enum BNetResult
    {
    };

    struct BSExternalServerStatusInfo
    {
        enum Status
        {
        };

        Status eCreationClubStatus;
        Status eModsStatus;
    };

    class BSCoreServicesManager;

    class BSBethesdaPlatform
    {
        friend class BSCoreServicesManager;

    public:
        uint64_t uiFlags00;
        uint8_t ucFlags08;
        uint8_t ucFlags09;
        bool bFlag0A;

    private:
        BNetResult FlushRequest(uint64_t auiRequestID);
    };
}

// GetExternalServerStatus' lambda: captures the result and the status out-parameter by reference
struct ExternalServerStatusLambda
{
    ExternalServerStatusLambda(BSPlatform::BNetResult& aeresult, BSPlatform::BSExternalServerStatusInfo& arStatusInfo) : eresult(aeresult), arStatusInfoOut(arStatusInfo) {}

    BSPlatform::BNetResult& eresult;
    BSPlatform::BSExternalServerStatusInfo& arStatusInfoOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::BSExternalServerStatusInfo&>
class __declspec(novtable) ExternalServerStatusFunctionImplBase
{
public:
    virtual ExternalServerStatusFunctionImplBase* _Copy(void* apWhere);
    virtual ExternalServerStatusFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSPlatform::BSExternalServerStatusInfo& arInfo);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    ExternalServerStatusFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetExternalServerStatus' lambda
extern const void* const std_Func_impl_vftable_lambda_d63480f7[];

// the allocator of the _Func_impl: the game's operator new
struct ExternalServerStatusLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetExternalServerStatus' lambda
class __declspec(novtable) ExternalServerStatusLambdaImpl : public ExternalServerStatusFunctionImplBase
{
public:
    ExternalServerStatusLambdaImpl(const ExternalServerStatusLambda& arLambda, const ExternalServerStatusLambdaAllocator& arAllocator)
        : ExternalServerStatusFunctionImplBase(std_Func_impl_vftable_lambda_d63480f7), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    ExternalServerStatusLambda kLambda;
    ExternalServerStatusLambdaAllocator kAllocator;
};

// std::_Func_class<void, BNetResult, uint64_t, const BSExternalServerStatusInfo&>: storage of the std::function
class ExternalServerStatusFuncClass
{
public:
    ~ExternalServerStatusFuncClass() { _Tidy(); }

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
    ExternalServerStatusFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSExternalServerStatusInfo&)> : public ExternalServerStatusFuncClass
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
            ExternalServerStatusLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) ExternalServerStatusLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCoreServicesManager
    {
    public:
        BNetResult GetExternalServerStatus(BSExternalServerStatusInfo& arStatusInfoOut);
        uint64_t GetExternalServerStatusAsync(std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> aCallback);

        BSBethesdaPlatform* pParent;   // +0x00
        int iMotdProductId;            // +0x08
    };
}

// src: PC_PDB_2019 0x1425da530
BSPlatform::BNetResult BSPlatform::BSCoreServicesManager::GetExternalServerStatus(BSPlatform::BSExternalServerStatusInfo& arStatusInfoOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    BNetResult eReturn = static_cast<BNetResult>(2);
    arStatusInfoOut.eCreationClubStatus = static_cast<BSExternalServerStatusInfo::Status>(2);
    arStatusInfoOut.eModsStatus = static_cast<BSExternalServerStatusInfo::Status>(2);
    if (pParent && pParent->bFlag0A)
    {
        const uint64_t uiRequestID = GetExternalServerStatusAsync(ExternalServerStatusLambda(eresult, arStatusInfoOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            eReturn = eresult;
        }
    }
    else
    {
        eReturn = static_cast<BNetResult>(6);
    }
    return eReturn;
}
