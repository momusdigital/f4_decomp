#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

namespace BSPlatform
{
    enum BNetResult
    {
    };

    class BSCreation
    {
    public:
        void Clear();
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

// GetCreation's lambda: captures the result and the out-parameter by reference
struct GetCreationLambda
{
    GetCreationLambda(BSPlatform::BNetResult& aeresult, BSPlatform::BSCreation& arOut) : eresult(aeresult), arCreationOut(arOut) {}

    BSPlatform::BNetResult& eresult;
    BSPlatform::BSCreation& arCreationOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&>
class __declspec(novtable) GetCreationFunctionImplBase
{
public:
    virtual GetCreationFunctionImplBase* _Copy(void* apWhere);
    virtual GetCreationFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const BSPlatform::BSCreation& arCreation);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    GetCreationFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetCreation's lambda
extern const void* const std_Func_impl_vftable_lambda_0334f482[];

// the allocator of the _Func_impl: the game's operator new
struct GetCreationLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetCreation's lambda
class __declspec(novtable) GetCreationLambdaImpl : public GetCreationFunctionImplBase
{
public:
    GetCreationLambdaImpl(const GetCreationLambda& arLambda, const GetCreationLambdaAllocator& arAllocator)
        : GetCreationFunctionImplBase(std_Func_impl_vftable_lambda_0334f482), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    GetCreationLambda kLambda;
    GetCreationLambdaAllocator kAllocator;
};

// std::_Func_class<void, BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&>: storage of the std::function
class GetCreationFuncClass
{
public:
    ~GetCreationFuncClass() { _Tidy(); }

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
    GetCreationFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> : public GetCreationFuncClass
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
            GetCreationLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) GetCreationLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCreationClubManager
    {
    public:
        BNetResult GetCreation(const char* apContentId, BSCreation& arCreationOut);
        uint64_t GetCreationAsync(const char* apContentId, std::function<void(BSPlatform::BNetResult, uint64_t, const BSPlatform::BSCreation&)> aCallback);

        BSBethesdaPlatform* pParent;              // +0x00
        BSBNetAccountManager* pAccountManager;    // +0x08
    };
}

// src: PC_PDB_2019 0x1425c4050
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetCreation(const char* apContentId, BSPlatform::BSCreation& arCreationOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arCreationOut.Clear();
    if (pParent && pParent->bFlag0A && pAccountManager && pAccountManager->IsLoggedIn(true))
    {
        const uint64_t uiRequestID = GetCreationAsync(apContentId, GetCreationLambda(eresult, arCreationOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            return eresult;
        }
        return static_cast<BNetResult>(2);
    }
    return static_cast<BNetResult>(7);
}
