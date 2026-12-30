#include "f4_common.h"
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

namespace BSPlatform
{
    enum BNetResult
    {
    };


    class BSBNetAccountManager;

    class BSBethesdaPlatform
    {
        friend class BSBNetAccountManager;

    public:
        uint64_t uiFlags00;
        uint8_t ucFlags08;
        uint8_t ucFlags09;
        bool bFlag0A;

    private:
        BNetResult FlushRequest(uint64_t auiRequestID);
    };

}

// GetFirstPartyEmailAndCountryCode's lambda: captures the result and the out-parameter by reference
struct EmailLambda
{
    EmailLambda(BSPlatform::BNetResult& aeresult, BSStringT<char, -1, DynamicMemoryManagementPol>& arEmail, BSStringT<char, -1, DynamicMemoryManagementPol>& arCountry) : eresult(aeresult), arEmailAddressOut(arEmail), arCountryCodeOut(arCountry) {}

    BSPlatform::BNetResult& eresult;
    BSStringT<char, -1, DynamicMemoryManagementPol>& arEmailAddressOut;
    BSStringT<char, -1, DynamicMemoryManagementPol>& arCountryCodeOut;
};

// std::_Func_base<void, BSPlatform::BNetResult, uint64_t, const char*, const char*>
class __declspec(novtable) EmailFunctionImplBase
{
public:
    virtual EmailFunctionImplBase* _Copy(void* apWhere);
    virtual EmailFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSPlatform::BNetResult aeResult, uint64_t auiRequestID, const char* apEmail, const char* apCountryCode);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);

protected:
    EmailFunctionImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

// vftable of the _Func_impl holding GetFirstPartyEmailAndCountryCode's lambda
extern const void* const std_Func_impl_vftable_lambda_fb41d256[];

// the allocator of the _Func_impl: the game's operator new
struct EmailLambdaAllocator
{
    void* allocate(size_t auiCount)
    {
        void* pMemory = MemoryManager::Instance().Allocate(auiCount * 0x28, 0, false);
        if (pMemory == 0)
            std::_Xbad_alloc();
        return pMemory;
    }
};

// the _Func_impl holding GetFirstPartyEmailAndCountryCode's lambda
class __declspec(novtable) EmailLambdaImpl : public EmailFunctionImplBase
{
public:
    EmailLambdaImpl(const EmailLambda& arLambda, const EmailLambdaAllocator& arAllocator)
        : EmailFunctionImplBase(std_Func_impl_vftable_lambda_fb41d256), kLambda(arLambda), kAllocator(arAllocator)
    {
    }

    EmailLambda kLambda;
    EmailLambdaAllocator kAllocator;
};

// std::_Func_class<void, BSPlatform::BNetResult, uint64_t, const char*, const char*>: storage of the std::function
class EmailFuncClass
{
public:
    ~EmailFuncClass() { _Tidy(); }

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
    EmailFunctionImplBase* _Impl;
};

namespace std
{
    // std::function<void(BSPlatform::BNetResult, uint64_t, const char*, const char*)> as built from the lambda
    template <>
    class function<void(BSPlatform::BNetResult, uint64_t, const char*, const char*)> : public EmailFuncClass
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
            EmailLambdaAllocator _Al;
            void* _Vptr = _Al.allocate(1);
            _Impl = ::new (_Vptr) EmailLambdaImpl(arVal, _Al);
        }
    };
}

namespace BSPlatform
{
    class BSBNetAccountManager
    {
    public:
        BNetResult GetFirstPartyEmailAndCountryCode(BSStringT<char, -1, DynamicMemoryManagementPol>& arEmailAddressOut, BSStringT<char, -1, DynamicMemoryManagementPol>& arCountryCodeOut);
        uint64_t GetFirstPartyEmailAndCountryCodeAsync(std::function<void(BSPlatform::BNetResult, uint64_t, const char*, const char*)> aCallback) throw() { return (uint64_t)-1; }

        BSBethesdaPlatform* pParent;      // +0x00
        int iEntitlementsProductId;       // +0x08
        void* upUser;                     // +0x10
    };
}

// src: PC_PDB_2019 0x1425b34f0
BSPlatform::BNetResult BSPlatform::BSBNetAccountManager::GetFirstPartyEmailAndCountryCode(BSStringT<char, -1, DynamicMemoryManagementPol>& arEmailAddressOut, BSStringT<char, -1, DynamicMemoryManagementPol>& arCountryCodeOut)
{
    BNetResult eresult = static_cast<BNetResult>(4);
    arEmailAddressOut.Set(str_empty);
    arCountryCodeOut.Set(str_empty);
    if (pParent && pParent->bFlag0A)
    {
        const uint64_t uiRequestID = GetFirstPartyEmailAndCountryCodeAsync(EmailLambda(eresult, arEmailAddressOut, arCountryCodeOut));
        if (uiRequestID != (uint64_t)-1)
        {
            pParent->FlushRequest(uiRequestID);
            return eresult;
        }
        return static_cast<BNetResult>(2);
    }
    return static_cast<BNetResult>(6);
}
