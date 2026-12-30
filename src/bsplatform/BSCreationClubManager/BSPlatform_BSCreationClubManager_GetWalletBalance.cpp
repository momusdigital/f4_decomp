#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include <new>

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

// GetWalletBalance's lambda: captures the result and the balance out-parameter by reference
struct WalletBalanceLambda
{
    WalletBalanceLambda(BSPlatform::BNetResult& aeresult, int& arBalance) : eresult(aeresult), arBalanceOut(arBalance) {}

    BSPlatform::BNetResult& eresult;
    int& arBalanceOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, int>
class __declspec(novtable) WalletBalanceFunctionImplBase
{
public:
    virtual WalletBalanceFunctionImplBase* _Copy(void* apWhere);
    virtual WalletBalanceFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, int aiBalance);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    WalletBalanceFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetWalletBalance's lambda
extern const void* const std_Func_impl_vftable_lambda_e3889e3f[];

// the allocator of the _Func_impl: the game's operator new
struct WalletBalanceLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x20, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetWalletBalance's lambda
class __declspec(novtable) WalletBalanceLambdaImpl : public WalletBalanceFunctionImplBase
{
public:
    WalletBalanceLambdaImpl(const WalletBalanceLambda& arLambda, const WalletBalanceLambdaAllocator& arAllocator)
        : WalletBalanceFunctionImplBase(std_Func_impl_vftable_lambda_e3889e3f), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    WalletBalanceLambda kLambda;
    WalletBalanceLambdaAllocator kAllocator;
};

// std::_Func_class<void, BNetResult, uint64_t, int>: storage of the std::function
class WalletBalanceFuncClass
{
public:
    ~WalletBalanceFuncClass() { _Tidy(); }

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
    WalletBalanceFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BNetResult, uint64_t, int)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, int)> : public WalletBalanceFuncClass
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
            WalletBalanceLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) WalletBalanceLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSCreationClubManager
    {
    public:
        BNetResult GetWalletBalance(int& arBalanceOut);
        uint64_t GetWalletBalanceAsync(std::function<void(BNetResult, uint64_t, int)> aCallback);

        BSBethesdaPlatform* pParent;              // +0x00
        BSBNetAccountManager* pAccountManager;    // +0x08
    };
}

// src: PC_PDB_2019 0x1425c4710
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetWalletBalance(int& arBalanceOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arBalanceOut = 0;
    if (pParent && pParent->bFlag0A && pAccountManager && pAccountManager->IsLoggedIn(true))
    {
        const uint64_t uiRequestID = GetWalletBalanceAsync(WalletBalanceLambda(eresult, arBalanceOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            return eresult;
        }
        return static_cast<BNetResult>(2);
    }
    return static_cast<BNetResult>(7);
}
